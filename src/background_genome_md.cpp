#define _CRT_SECURE_NO_WARNINGS

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include  <time.h>
#include "chromosome_name.h"
#include "chromosome_len.h"
#define Min(a,b) ((a)>(b))? (b):(a);
#define Max(a,b) ((a)>(b))? (a):(b);
#define SEQLEN 5000
#define TEN 10 // no. of din. compl. pairs
#define NCHR 190
#define NBIN 50
#define NBINZS 25
#define SPACESIZE 11 // 10 di + 1 mo
double uw[SPACESIZE][SPACESIZE];

int compare_qq(const void* X1, const void* X2)
{
	double X = (*(double*)X1 - *(double*)X2);
	if (X > 0)return 1;
	if (X < 0)return -1;
	return 0;
}
struct seqm {
	int len;//length	
	int hei;
	int num;
	double rm;
	double fcg;
};
int compare_len1(const void* X1, const void* X2)
{
	struct seqm* S1 = (struct seqm*)X1;
	struct seqm* S2 = (struct seqm*)X2;
	if (S1->len - S2->len > 0)return 1;
	if (S1->len - S2->len < 0)return -1;
	if (S1->fcg - S2->fcg > 0)return 1;
	if (S1->fcg - S2->fcg < 0)return -1;
	return 0;
}
char* TransStr(char* d)
{
	int i, c, lens;
	lens = (int)strlen(d);
	for (i = 0; i < lens; i++)
	{
		c = int(d[i]);
		if (c < 97) d[i] = char(c + 32);
		//else break;
	}
	return(d);
}
void DelChar(char* str, char c)
{
	int i, lens, size;

	size = 0;
	lens = (int)strlen(str);
	for (i = 0; i < lens; i++)
	{
		if (str[i] != c)str[size++] = str[i];
	}
	str[size] = '\0';
}
int CheckStr(char* file, char* d, int n, int& bad)
{
	int i, len, ret, di;
	len = (int)strlen(d);
	ret = 1;
	char alfavit11a[] = "wsrmkybvhd";
	char alfavit11b[] = "WSRMKYBVHD";
	for (i = 0; i < len; i++)
	{
		di = (int)(d[i]);
		if (strchr("atgcATGC", di) != NULL)continue;
		if (strchr("nN", di) != NULL) bad++;
		else
		{
			if (strchr(alfavit11a, di) != NULL)
			{
				bad++;
				d[i] = 'n';
				continue;
			}
			if (strchr(alfavit11b, di) != NULL)
			{
				bad++;
				d[i] = 'N';
				continue;
			}
			printf("File %s; sequence %d position %d (%c) bad. Sequence too bad!\n", file, n, i + 1, d[i]);
			exit(1);
		}
	}
	if (bad > 0)
	{
		//if (print == 1)printf("File %s; sequence %d, %d positions are bad. Sequence processed!\n", file, n, bad);
		return 1;
	}
	return(ret);
}
void EvalSeq(char* file, int& nseq, int olen, int len_max, int& bad_seq)
{
	char l[SEQLEN], d[SEQLEN], head[400];
	int fl = 0;
	FILE* in;

	if ((in = fopen(file, "rt")) == NULL)
	{
		printf("Input file %s can't be opened!\n", file);
		exit(1);
	}
	char symbol = fgetc(in);
	rewind(in);
	nseq = 0;
	int n = 0;
	memset(d, 0, sizeof(d));
	while (n >= 0)
	{
		if (fgets(l, sizeof(l), in) == NULL) fl = -1;
		if (*l == '\n' && fl != -1)continue;
		if (((*l == symbol) || (fl == -1)) && (fl != 0))
		{
			int lenx = (int)strlen(d);
			int bad = 0;
			int check = CheckStr(file, d, n, bad);
			lenx -= bad;
			if ((lenx <len_max && lenx >= olen) && check == 1)nseq++;
			else bad_seq++;
			n++;
			if (fl == -1)
			{
				fclose(in);
				break;
			}
		}
		if (*l == symbol)
		{
			memset(head, 0, sizeof(head));
			DelChar(l, '\n');
			DelChar(l, '\r');
			strcpy(head, l);
			fl = 0; continue;
		}
		if (fl == 0)
		{
			memset(d, 0, sizeof(d));
			DelChar(l, '\n');
			DelChar(l, '\r');
			strcpy(d, l);
			fl = 1; continue;
		}
		if (strlen(d) + strlen(l) > sizeof(d))
		{
			printf("Size is large...");
			printf("l:%s\nstrlen(l):%zu\n", l, strlen(l));
			printf("d:%s\nstrlen(d):%zu\n", d, strlen(d));
			exit(1);
		}
		DelChar(l, '\n');
		DelChar(l, '\r');
		strcat(d, l);
	}
}
void EvalLen(char* file, int* len, int* bad, int olen, int len_max)
{
	char l[SEQLEN], d[SEQLEN], head[400];
	int fl = 0;
	FILE* in;

	if ((in = fopen(file, "rt")) == NULL)
	{
		printf("Input file %s can't be opened!\n", file);
		exit(1);
	}
	char symbol = fgetc(in);
	rewind(in);
	memset(d, 0, sizeof(d));
	int nn = 0, n = 0;
	while (n >= 0)
	{
		if (fgets(l, sizeof(l), in) == NULL) fl = -1;
		if (*l == '\n' && fl != -1)continue;
		if (((*l == symbol) || (fl == -1)) && (fl != 0))
		{
			int lenx = (int)strlen(d);
			int bad1 = 0;
			int check = CheckStr(file, d, n, bad1);
			int lenx_pure = lenx - bad1;
			if ((lenx_pure < len_max && lenx_pure >= olen) && check == 1)
			{
				len[n] = lenx;
				bad[n] = bad1;
				n++;
			}
			nn++;
			if (fl == -1)
			{
				fclose(in);
				break;
			}
		}
		if (*l == symbol)
		{
			memset(head, 0, sizeof(head));
			DelChar(l, '\n');
			DelChar(l, '\r');
			strcpy(head, l);
			fl = 0; continue;
		}
		if (fl == 0)
		{
			memset(d, 0, sizeof(d));
			DelChar(l, '\n');
			DelChar(l, '\r');
			strcpy(d, l);
			fl = 1; continue;
		}
		if (strlen(d) + strlen(l) > sizeof(d))
		{
			printf("Size is large...");
			printf("l:%s\nstrlen(l):%zu\n", l, strlen(l));
			printf("d:%s\nstrlen(d):%zu\n", d, strlen(d));
			exit(1);
		}
		DelChar(l, '\n');
		DelChar(l, '\r');
		strcat(d, l);
	}
}
char* TransStrBack(char* d)
{
	int i, c, lens;
	lens = (int)strlen(d);
	for (i = 0; i < lens; i++)
	{
		c = int(d[i]);
		if (c >= 97) d[i] = char(c - 32);
		//else break;
	}
	return(d);
}
int ComplStr(char* d)
{
	int i, len;
	len = (int)strlen(d);
	char d1[SEQLEN];
	strcpy(d1, d);
	//	memset(d,0,sizeof(d));
	for (i = 0; i < len; i++)
	{
		switch (d1[len - i - 1])
		{
		case 'A': { d[i] = 'T'; break; }
		case 'T': { d[i] = 'A'; break; }
		case 'C': { d[i] = 'G'; break; }
		case 'G': { d[i] = 'C'; break; }
		default: d[i] = 'N';
		}
	}
	return 1;
}
void ReadSeq(char* file, int* len, char*** peak_real, int olen, int len_max)
{
	char l[SEQLEN], d[2][SEQLEN], head[400];
	int fl = 0, j;
	FILE* in;

	if ((in = fopen(file, "rt")) == NULL)
	{
		printf("Input file %s can't be opened!\n", file);
		exit(1);
	}
	char symbol = fgetc(in);
	rewind(in);
	int nn = 0, n = 0;
	while (n >= 0)
	{
		if (fgets(l, sizeof(l), in) == NULL) fl = -1;
		if (*l == '\n' && fl != -1)continue;
		if (((*l == symbol) || (fl == -1)) && (fl != 0))
		{
			int lenx = (int)strlen(d[0]);
			int bad = 0;
			int check = CheckStr(file, d[0], n,bad);
			lenx -= bad;
			nn++;
			if ((lenx < len_max && lenx >= olen) && check == 1)
			{
				TransStrBack(d[0]);
				d[0][len[n]] = '\0';
				strcpy(d[1], d[0]);
				ComplStr(d[1]);
				d[1][len[n]] = '\0';
				for (j = 0; j < 2; j++)
				{
					strcpy(peak_real[j][n], d[j]);
					peak_real[j][n][len[n]] = '\0';
				}
				n++;
			}
			else
			{
				//	if (lenx < olen)printf("Short peak %d (Len %d) ignored\n", n + 1, lenx);
				//	if (check == -1)printf("Unusual symbol, peak %d ignored\n%s\n", n + 1, d[0]);
			}
			if (fl == -1)
			{
				fclose(in);
				break;
			}
		}
		if (*l == symbol)
		{
			memset(head, 0, sizeof(head));
			DelChar(l, '\n');
			DelChar(l, '\r');
			strcpy(head, l);
			fl = 0; continue;
		}
		if (fl == 0)
		{
			memset(d[0], 0, sizeof(d[0]));
			DelChar(l, '\n');
			DelChar(l, '\r');
			strcpy(d[0], l);
			fl = 1; continue;
		}
		if (strlen(d[0]) + strlen(l) > sizeof(d[0]))
		{
			printf("Size is large...");
			printf("l:%s\nstrlen(l):%zu\n", l, strlen(l));
			printf("d:%s\nstrlen(d):%zu\n", d[0], strlen(d[0]));
			exit(1);
		}
		DelChar(l, '\n');
		DelChar(l, '\r');
		strcat(d[0], l);
	}
}
int IdeLet(char c)
{
	int ret;
	switch (c) {
	case 'A': ret = 0; break;
	case 'C': ret = 1; break;
	case 'G': ret = 2; break;
	case 'T': ret = 3; break;
	case 'N': ret = -1; break;
	default: ret = -2;
	}
	return(ret);
}
void GetSost(char* d, int word, int size, int* sost)
{
	int i, j, k, i_sost, let;
	char letter[5] = "ACGT";
	int ten[8] = { 1, 4, 16, 64, 256, 1024, 4096, 16384 };
	int lens = (int)strlen(d);
	for (i = 0; i < size; i++)sost[i] = 0;
	int word1 = word - 1;
	int befo = 0, test = 0;
	for (i = 0; i < lens - word1; i++)
	{
		i_sost = 0;
		int coden = IdeLet(d[i + word1]);
		if (befo == 1 && coden >= 0)test = 1;
		if (befo == 0)
		{
			test = 1;
			for (j = 0; j < word; j++)
			{
				int codei = IdeLet(d[i + j]);
				if (codei < 0)
				{
					test = 0;
					break;
				}
			}
		}
		if (test == 1)
		{
			let = 0;
			for (j = word1; j >= 0; j--)
			{
				for (k = 0; k < 4; k++)
				{
					if (d[i + j] == letter[k]) { let = k; break; }
				}
				i_sost += ten[word - 1 - j] * let;
			}
			sost[i_sost]++;
		}
	}
}
void Mix(char* a, char* b)
{
	char buf = *a;
	*a = *b;
	*b = buf;
}
void BigMix1(char* d, int len)
{
	int r;
	for (r = 0; r < len - 1; r++) Mix(&d[r], &d[1 + r + (rand() % (len - 1 - r))]);
}
double BackLaplace(double u)
{
	const double pi = 3.141592653589793;
	const double step = 0.0001;
	double x, y;
	if (u <= 0) return(-10000);
	if (u >= 1) return(-10000);
	x = 0;
	y = 0.5;
	double mnoj = 1 / sqrt(2 * pi);
	if (u < 0.5)
	{
		while (y > u)
		{
			x -= step / 2;
			y -= step * mnoj * exp(-x * x / 2);
			x -= step / 2;
		}
	}
	else
	{
		while (y < u)
		{
			x += step / 2;
			y += step * mnoj * exp(-x * x / 2);
			x += step / 2;
		}
	}
	return(x);
}
void MinusStr1(int size, int j, int j0, double buf, double b[SPACESIZE][SPACESIZE])
{
	int k;
	b[j][j0] = 0;
	for (k = j0 + 1; k < size; k++)
	{
		if (b[j0][k] == 0)continue;
		b[j][k] -= buf * b[j0][k];
	}
}
void MinusStr2(int j, int j0, double buf, double b[SPACESIZE][SPACESIZE])
{
	int k;
	b[j][j0] = 0;
	for (k = j - 1; k >= j0; k--)
	{
		if (b[j0][k] == 0)continue;
		b[j][k] -= buf * b[j0][k];
	}
}
void MinusStr(int size, int j, int j0, double buf, double b[SPACESIZE][SPACESIZE])
{
	int k;
	for (k = 0; k < size; k++)
	{
		if (b[j0][k] == 0)continue;
		b[j][k] -= buf * b[j0][k];
	}
}
int BackMat(int size)
{
	int i, j;
	double buf, b[SPACESIZE][SPACESIZE];
	if (size == 1)
	{
		uw[0][0] = 1 / uw[0][0];
		return 1;
	}
	for (j = 0; j < size; j++)
	{
		for (i = 0; i < size; i++)
		{
			b[i][j] = 0;
		}
	}
	for (i = 0; i < size; i++)b[i][i] = 1;
	for (j = 0; j < size - 1; j++)
	{
		for (i = j + 1; i < size; i++)
		{
			if (uw[i][j] == 0)continue;
			buf = uw[i][j] / uw[j][j];
			MinusStr1(size, i, j, buf, uw);
			MinusStr(size, i, j, buf, b);
			if (fabs(buf) < 1e-035)
			{
				printf("\n1back %g(%d,%d) bij%g(%d,%d)\t", uw[i][j], i, j, b[i][j], i, j);
				//fprintf(out,"%g(%d)\n",uw[j][j],j);
				return -1;
				//
			}
			uw[i][j] = 0;
		}
	}
	for (j = size - 1; j > 0; j--)
	{
		for (i = j - 1; i >= 0; i--)
		{
			if (uw[i][j] == 0)continue;
			buf = uw[i][j] / uw[j][j];
			MinusStr2(i, j, buf, uw);
			MinusStr(size, i, j, buf, b);
			if (fabs(buf) < 1e-035)
			{
				printf("\n2back %g(%d,%d) bij%g(%d,%d)\t", uw[i][j], i, j, b[i][j], i, j);
				//fprintf(out,"%g(%d)\n",uw[j][j],j);
				//
				return -1;
			}
			uw[i][j] = 0;
		}
	}
	for (i = 0; i < size; i++)
	{
		buf = uw[i][i];
		if (fabs(buf) < 1e-030)
		{
			printf("\nback3 %g %d\t", uw[i][i], i);
			return -1;
		}
		for (j = 0; j < size; j++)
		{
			uw[i][j] /= buf;
			b[i][j] /= buf;
		}
	}
	/*
	for(i=0;i<size;i++)
	{

	for(j=0;j<size;j++)
	{
	fprintf(out,"%.2e ",uw[i][j]);
	}
	fprintf(out,"\n");
	}
	fprintf(out,"\n");
	for(i=0;i<size;i++)
	{
	for(j=0;j<size;j++)
	{
	fprintf(out,"%.1e ",b[i][j]);
	}
	fprintf(out,"\n");
	}
	fprintf(out,"\n");
	int n;
	for(i=0;i<size;i++)
	{
	for(j=0;j<size;j++)
	{
	double x=0;
	for(n=0;n<size;n++)x+=uw0[j][n]*b[n][i];
	fprintf(out,"%.1e ",x);
	}
	fprintf(out,"\n");
	}
	*/
	for (i = 0; i < size; i++)
	{
		for (j = 0; j < size; j++)
		{
			uw[i][j] = b[i][j];
		}
	}
	return 1;
}
int main(int argc, char* argv[])
{
	int i, j, k;
	char d[SEQLEN], filesta[10], fileend[10], genome[10], filefasext[10], filebedext[10];
	char filei[500], fileofas[500], fileobed[500], fileosta_mo[500], fileosta_di[500], file_log[500], filechr[NCHR][500], path_fasta[500], message[300], dmaska[SPACESIZE];
	FILE *out_fas, *out_bed, *in_seq[NCHR], *outm, *outd, *out_log;
	if (argc != 16)
	{
		puts("Sintax: 1 path_genome 2file in_fa, 3file out_fa 4char genome (hg38 mm10 etc.) 5int height 6int max no. of attempts per one sequence");		
		puts("7int sequence_length (the same OR (>0 && <3000) 8int big_step max number of attepmts without success 9char dinucleotide types {from 0000000001 to 1111111111}");
		puts("10double mono_precision 11double stop_fraction 12double fraction of distribution(positive sequences) ");
		puts("13,14file_out (mono-, di-) x (forground_vs_background, statistics) 15file_out log");
		exit(1);
	}
	//for (i = 1; i < argc; i++)printf("%d\t%s\n", i,argv[i]);

	strcpy(filesta, "chr");
	strcpy(fileend, ".plain");
	strcpy(filebedext, ".bed");
	strcpy(filefasext, ".fa");
	char name_chr[NCHR][20];
	int sizelo1[NCHR], sizelo2[NCHR];//lengths in bp, Mb
	int n_chr = 0;
	strcpy(path_fasta, argv[1]);
	strcpy(filei, argv[2]);//in_file
	strcpy(fileofas, argv[3]);//out_file seq	
	strcat(fileofas, filefasext);//out_file bed
	strcpy(fileobed, argv[3]);//out_file seq
	strcat(fileobed, filebedext);//out_file bed
	strcpy(genome, argv[4]);
	int height = atoi(argv[5]);
	int attepmt_per_one_seq = atoi(argv[6]);// default 20000 Total number of attempts per one sequence	= advanced options
	int len_back = atoi(argv[7]); //length of background sequences, The value 0 means exact correspondence of sequence lengths in the foreground and background sets, any other value set a fixed length	
	int big_step2 = atoi(argv[8]);// default, 500000 no. of attempts to check success rate of found sequences. It is used to calculate SuccessRate  = (found_seq - found_seq_pre) / (attempts - attempts_pre) = advanced option
	//int ndity = atoi(argv[9]);// 1 {CG}, 4 {AT TA CG GC}, 10 all ten complementary pairs = basic option
	strcpy(dmaska, argv[9]);
	dmaska[TEN] = '\0';
	double mono_prec = atof(argv[10]);
	double stop_thr = atof(argv[11]);//1 fraction of peaks 100% covered with height background sequences	= advanced option
	double fraction_positive_dist = atof(argv[12]);//default 0.99 maximal percentiile fraction of Mahalanobis Distnace distribution for positive sequences from their average = advanced option
	strcpy(fileosta_mo, argv[13]);//out_file sta success rate
	strcpy(fileosta_di, argv[14]);//out_file sta success rate
	strcpy(file_log, argv[15]);//out_file sta dinucl content		

	int len_peak_max = 3000; //max_peak_length
	{
		out_log = fopen(file_log, "wt");
		if (out_log == NULL)
		{
			printf("Error: Input file %s can't be opened!\n", file_log);
			exit(1);
		}
		fclose(out_log);
	}
	int ndity = 0;
	{
		char y = '1', n = '0';
		for (i = 0; i < TEN; i++)
		{
			char di = dmaska[i];
			if (di == y)ndity++;
			else
			{
				if (di != n)
				{
					printf("Wrong symbols in the dinucleotide mask %s, only %c and %c are allowed for AA/TT AC/GT AG/CT AT CA/TG CC/GG CG GA/TC GC TA\n", dmaska,y,n);
					exit(1);
				}
			}
		}
	}
	int space_size = 1 + ndity, space_size1 = ndity;	
	if(fraction_positive_dist <= 0 || fraction_positive_dist >1)
	{
		printf("Fraction of the distribution for positive sequences %f is wrong! It should be > 0 and <=1\n", fraction_positive_dist);
		fraction_positive_dist = 0.99;
		printf("Default size %f is accepted!", fraction_positive_dist);		
	}
	int big_step1 = big_step2 / 50;	// big_step1 = 25000, big_step2 = 20*big_step1 = 500000 default
	if (attepmt_per_one_seq < 10000)
	{
		printf("Total number of attempts per one sequence %d is too small!", attepmt_per_one_seq);
		attepmt_per_one_seq = 10000;
		printf("Default size %d is accepted!", attepmt_per_one_seq);
	}
	if (mono_prec >= 0.1 || mono_prec <= 0)
	{
		printf("Mononucleotide precision %f is wrong!\n", mono_prec);
		mono_prec = 0.01;
		printf("Default size %f is accepted!", mono_prec);		
	}
	if (height > 1000 || height <= 0)
	{
		printf("Maximal number of background sequences per one foreground sequence: %d is wrong or too large!\n", height);
		height = 5;
		printf("Default size %d is accepted!", height);		
	}		
	if (stop_thr > 1 || stop_thr <= 0)
	{
		printf("Fraction of peaks %f is wrong!\n", stop_thr);
		stop_thr = 1;
		printf("Default size %f is accepted!", stop_thr);
	}
	int genome_rec = 0;	
	if (strcmp(genome, "at10") == 0)
	{
		genome_rec = 1;
		n_chr = n_chr_at;
		for (i = 0; i < n_chr; i++)
		{
			sizelo1[i] = sizelo_at10[i];
			strcpy(name_chr[i], name_chr_at[i]);
		}
	}
	else
	{
		if (strcmp(genome, "hg38") == 0)
		{			
			genome_rec = 1;
			n_chr = n_chr_hg;
			for (i = 0; i < n_chr; i++)
			{
				sizelo1[i] = sizelo_hg38[i];
				strcpy(name_chr[i], name_chr_hg[i]);
			}
		}
		else
		{
			if (strncmp(genome, "mm", 2) == 0)
			{				
				if (strcmp(genome, "mm10") == 0)
				{
					genome_rec = 1;
					n_chr = n_chr_mm;
					for (i = 0; i < n_chr; i++)
					{
						sizelo1[i] = sizelo_mm10[i];
						strcpy(name_chr[i], name_chr_mm[i]);
					}
				}
				if (strcmp(genome, "mm39") == 0)
				{
					genome_rec = 1;
					n_chr = n_chr_mm;
					for (i = 0; i < n_chr; i++)
					{
						sizelo1[i] = sizelo_mm39[i];
						strcpy(name_chr[i], name_chr_mm[i]);
					}
				}
			}
			else
			{
				if (strncmp(genome, "rn", 2) == 0)
				{					
					if (strcmp(genome, "rn6") == 0)
					{
						genome_rec = 1;
						n_chr = n_chr_rn;
						for (i = 0; i < n_chr; i++)
						{
							sizelo1[i] = sizelo_rn6[i];
							strcpy(name_chr[i], name_chr_rn[i]);
						}
					}
					if (strcmp(genome, "rn72") == 0)
					{
						genome_rec = 1;
						n_chr = n_chr_rn;
						for (i = 0; i < n_chr; i++)
						{
							sizelo1[i] = sizelo_rn72[i];
							strcpy(name_chr[i], name_chr_rn[i]);
						}
					}
				}
				else
				{
					if (strcmp(genome, "dm6") == 0)
					{
						genome_rec = 1;
						n_chr = n_chr_dm;
						for (i = 0; i < n_chr; i++)
						{
							sizelo1[i] = sizelo_dm6[i];
							strcpy(name_chr[i], name_chr_dm[i]);
						}
					}
					else
					{
						if (strcmp(genome, "ce235") == 0)// nematoda
						{
							genome_rec = 1;
							n_chr = n_chr_ce;
							for (i = 0; i < n_chr; i++)
							{
								sizelo1[i] = sizelo_ce235[i];
								strcpy(name_chr[i], name_chr_ce[i]);
							}
						}
						else
						{
							if (strcmp(genome, "sc64") == 0)	//yeast Saccharomyces cerevisiae R64-1-1
							{
								genome_rec = 1;
								n_chr = n_chr_sc;
								for (i = 0; i < n_chr; i++)
								{
									sizelo1[i] = sizelo_sc64[i];
									strcpy(name_chr[i], name_chr_sc[i]);
								}
							}
							else
							{
								if (strcmp(genome, "sch294") == 0)	//yeast Schizosaccharomyces pombe ASM294v2 
								{
									genome_rec = 1;
									n_chr = n_chr_sch;
									for (i = 0; i < n_chr; i++)
									{
										sizelo1[i] = sizelo_sch294[i];
										strcpy(name_chr[i], name_chr_sch[i]);
									}
								}
								else
								{
									if (strcmp(genome, "gm21") == 0)//soybean Glycine_max_v2.1
									{
										genome_rec = 1;
										n_chr = n_chr_gm;
										for (i = 0; i < n_chr; i++)
										{
											sizelo1[i] = sizelo_gm21[i];
											strcpy(name_chr[i], name_chr_gm[i]);
										}
									}
									else
									{
										if (strcmp(genome, "mp61") == 0)	//Marchantia polymorpha 6.1
										{
											genome_rec = 1;
											n_chr = n_chr_mp;
											for (i = 0; i < n_chr; i++)
											{
												sizelo1[i] = sizelo_mp61[i];
												strcpy(name_chr[i], name_chr_mp[i]);
											}
										}
										else
										{
											if (strcmp(genome, "zm73") == 0)//zea mays
											{
												genome_rec = 1;
												n_chr = n_chr_zm;
												for (i = 0; i < n_chr; i++)
												{
													sizelo1[i] = sizelo_zm73[i];
													strcpy(name_chr[i], name_chr_zm[i]);
												}
											}
											else
											{
												if (strcmp(genome, "zf11") == 0)//zebrafish
												{
													genome_rec = 1;
													n_chr = n_chr_zf;
													for (i = 0; i < n_chr; i++)
													{
														sizelo1[i] = sizelo_zf11[i];
														strcpy(name_chr[i], name_chr_zf[i]);
													}
												}
												else
												{
													if (strcmp(genome, "sb3") == 0)
													{
														genome_rec = 1;
														n_chr = n_chr_sb;
														for (i = 0; i < n_chr_sb; i++)
														{
															sizelo1[i] = sizelo_sb3[i];
															strcpy(name_chr[i], name_chr_sb[i]);
														}
													}
													else
													{
														if (strcmp(genome, "sl3") == 0)
														{
															genome_rec = 1;
															n_chr = n_chr_sl;
															for (i = 0; i < n_chr_sl; i++)
															{
																sizelo1[i] = sizelo_sl3[i];
																strcpy(name_chr[i], name_chr_sl[i]);
															}
														}
														else
														{
															if (strcmp(genome, "oz1") == 0)
															{
																genome_rec = 1;
																n_chr = n_chr_oz;
																for (i = 0; i < n_chr_oz; i++)
																{
																	sizelo1[i] = sizelo_oz1[i];
																	strcpy(name_chr[i], name_chr_oz[i]);
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}	
	if (genome_rec == 0)
	{
		printf("Genome %s is not recognized\n", genome);
		exit(1);
	}
	int rand_max_win_linux = 32767;
	for (i = 0; i < n_chr; i++)sizelo2[i] = sizelo1[i] / rand_max_win_linux;
	int win_gomol = 50;//to compare homology and min peak length	
	srand((unsigned)time(NULL));
	for (i = 0; i < n_chr; i++)
	{
		strcpy(filechr[i], path_fasta);
		strcat(filechr[i], filesta);
		strcat(filechr[i], name_chr[i]);
		strcat(filechr[i], fileend);
		if ((in_seq[i] = fopen(filechr[i], "rt")) == NULL)
		{
			printf("Input file %s can't be opened!\n", filechr[i]);
			exit(1);
		}
	}	
	int tot_len = 0;
	for (i = 0; i < n_chr; i++)tot_len += sizelo2[i];
	int* len, nseq = 0, olen = win_gomol, * bad, bad_seq = 0;
	EvalSeq(filei, nseq, olen, len_peak_max, bad_seq);
	len = new int[nseq];
	if (len == NULL) { puts("Out of memory..."); exit(1); }
	bad = new int[nseq];
	if (bad == NULL) { puts("Out of memory..."); exit(1); }	
	EvalLen(filei, len, bad, olen, len_peak_max);
	//	int *hei;
	//	hei = new int[nseq];
	//	if (hei == NULL) { puts("Out of memory..."); exit(1); }
	char*** peak_real;
	peak_real = new char** [2];
	if (peak_real == NULL) { puts("Out of memory..."); exit(1); }
	for (i = 0; i < 2; i++)
	{
		peak_real[i] = new char* [nseq];
		for (j = 0; j < nseq; j++)
		{
			peak_real[i][j] = new char[len[j] + bad[j] + 1];
			if (peak_real[i][j] == NULL) { puts("Out of memory..."); exit(1); }
		}
	}
	ReadSeq(filei, len, peak_real, win_gomol, len_peak_max);		
	{		
		if ((out_log = fopen(file_log, "at")) == NULL)
		{
			printf("Input file %s can't be opened!\n", file_log);
			exit(1);
		}
		fprintf(out_log, "Genomic sequences passed the length restriction\t%d", nseq);
		if (bad_seq > 0)fprintf(out_log, "\tIgnored due to length or non-standard symbols outside 15-letter alphabet\t%d\t", bad_seq);
		else fprintf(out_log, "\tNo ignored due to length or polyN\t\t");
		fprintf(out_log, "\t");
		fclose(out_log);
	}	
	double fr_all_for[NBIN], fr_all_back[NBIN], val[NBIN], vald[NBIN];
	double fr_all_ford[TEN][NBIN], fr_all_backd[TEN][NBIN];
	{
		double step_fr = 1 / (double)NBIN, step_frd = 2 * step_fr;
		for (i = 0; i < NBIN; i++)fr_all_for[i] = fr_all_back[i] = 0;
		val[0] = step_fr;
		for (i = 1; i < NBIN; i++)val[i] = val[i - 1] + step_fr;
		vald[0] = step_frd;
		for (i = 1; i < NBIN; i++)vald[i] = vald[i - 1] + step_frd;
		for (j = 0; j < TEN; j++)for (i = 0; i < NBIN; i++)fr_all_ford[j][i] = fr_all_backd[j][i] = 0;
	}
	double** vec_up;
	vec_up = new double* [nseq];
	if (vec_up == NULL) return -1;
	for (i = 0; i < nseq; i++)
	{
		vec_up[i] = new double[space_size];
		if (vec_up[i] == NULL) return -1;
	}		
	seqm* sort;
	sort = new seqm[nseq];
	if (sort == NULL) { puts("Out of memory..."); exit(1); }
	int nbin1 = NBIN - 1;	
	{                  // di  0aa/tt 1ac/gt 2ag/ct 3at 4ca/tg  5cc/gg  6cg  7ga/tc 8gc   9ta
		int di_inx[TEN][2] = { {0,15},{1,11},{2,7},{3,3},{4,14},{5,10},{6,6},{8,13},{9,9},{12,12} };
		int mo_inx[TEN] =    {  0,     1,     1,    0,    1,     2,     2,    1,     2,    0 };
		int moc[4], dic[16];
		for (i = 0; i < nseq; i++)
		{
			GetSost(peak_real[0][i], 1, 4, moc);
			int mat = moc[0] + moc[3];
			int mcg = moc[1] + moc[2];
			int len_acgt = mat + mcg;
			sort[i].len = len_acgt;			
			sort[i].hei = 0;
			sort[i].num = i;
			GetSost(peak_real[0][i], 2, 16, dic);
			double mocf[2];
			mocf[0] = (double)mat / len_acgt;
			mocf[1] = vec_up[i][space_size1] = sort[i].fcg = (double)mcg / len_acgt;
			double dexp[3];// di  0aa/tt 1ac/gt 2ag/ct 3at 4ca/tg 5cc/gg 6cg 7ga/tc 8gc 9ta
			dexp[0] = mocf[0] * mocf[0] / 4;
			dexp[1] = mocf[0] * mocf[1] / 4;
			dexp[2] = mocf[1] * mocf[1] / 4;
			int len_acgt1 = len_acgt - 1;
			int jj = 0;
			for(j = 0;j < TEN; j++)
			{ 
				if (dmaska[j] == '1')
				{
					vec_up[i][jj] = (double)(dic[di_inx[j][0]] + dic[di_inx[j][1]]) / len_acgt1 / dexp[mo_inx[j]] / 2;
					jj++;
				}
			}
			/*if (ndity == 10)
			{
				vec_up[i][0] = (double)(dic[0] + dic[15]) / len_acgt1 / dexp[0] / 2; //0aa/tt
				vec_up[i][1] = (double)(dic[1] + dic[11]) / len_acgt1 / dexp[1] / 2;//1ac/gt
				vec_up[i][2] = (double)(dic[2] + dic[7]) / len_acgt1 / dexp[1] / 2;//ag/ct
				vec_up[i][3] = (double)dic[3] / len_acgt1 / dexp[0];//at
				vec_up[i][4] = (double)(dic[4] + dic[14]) / len_acgt1 / dexp[1] / 2;//ca/gt
				vec_up[i][5] = (double)(dic[5] + dic[10]) / len_acgt1 / dexp[2] / 2;//cc/gg
				vec_up[i][6] = (double)dic[6] / len_acgt1 / dexp[2];//cg
				vec_up[i][7] = (double)(dic[8] + dic[13]) / len_acgt1 / dexp[1] / 2;//ga/tc
				vec_up[i][8] = (double)dic[9] / len_acgt1 / dexp[2];//gc
				vec_up[i][9] = (double)dic[12] / len_acgt1 / dexp[0];//ta				
			}
			else
			{
				if (ndity == 1)
				{
					vec_up[i][0] = (double)dic[6] / len_acgt1 / dexp[2];
				}
				else
				{
					vec_up[i][0] = (double)dic[3] / len_acgt1 / dexp[0];//at
					vec_up[i][1] = (double)dic[6] / len_acgt1 / dexp[2];//cg
					vec_up[i][2] = (double)dic[8] / len_acgt1 / dexp[2];//gc
					vec_up[i][3] = (double)dic[9] / len_acgt1 / dexp[0];//ta
				}
			}*/
			{
				double valx = vec_up[i][space_size1];
				if (valx == 0)fr_all_for[0]++;
				else
				{
					int jk = nbin1;
					for (j = 1; j < NBIN; j++)
					{
						if (valx <= val[j])
						{
							jk = j;
							break;
						}
					}
					fr_all_for[jk]++;
				}
			}			
			{
				double valx[TEN];
				valx[0] = (double)(dic[0] + dic[15]) / len_acgt1 / dexp[0] / 2; //0aa/tt
				valx[1] = (double)(dic[1] + dic[11]) / len_acgt1 / dexp[1] / 2;//1ac/gt
				valx[2] = (double)(dic[2] + dic[7]) / len_acgt1 / dexp[1] / 2;//ag/ct
				valx[3] = (double)dic[3] / len_acgt1 / dexp[0];//at
				valx[4] = (double)(dic[4] + dic[14]) / len_acgt1 / dexp[1] / 2;//ca/gt
				valx[5] = (double)(dic[5] + dic[10]) / len_acgt1 / dexp[2] / 2;//cc/gg
				valx[6] = (double)dic[6] / len_acgt1 / dexp[2];//cg
				valx[7] = (double)(dic[8] + dic[13]) / len_acgt1 / dexp[1] / 2;//ga/tc
				valx[8] = (double)dic[9] / len_acgt1 / dexp[2];//gc
				valx[9] = (double)dic[12] / len_acgt1 / dexp[0];//ta				
				for (k = 0; k < TEN; k++)
				{					
					if (valx[k] == 0)fr_all_ford[k][0]++;
					else
					{
						int jk = nbin1;
						for (j = 1; j < NBIN; j++)
						{
							if (valx[k] <= vald[j])
							{
								jk = j;
								break;
							}
						}
						fr_all_ford[k][jk]++;
					}
				}				
			}
		}
	}	
	for (i = 0; i < NBIN; i++)fr_all_for[i] /= nseq;
	for (k = 0; k < TEN; k++)for (i = 0; i < NBIN; i++)fr_all_ford[k][i] /= nseq;
	double av_up[SPACESIZE];
	double uw_up[SPACESIZE][SPACESIZE];
	for (k = 0; k < space_size; k++)av_up[k] = 0;
	for (k = 0; k < space_size; k++)
	{
		for (i = 0; i < space_size; i++)uw_up[k][i] = 0;
	}
	double vec_up1[SPACESIZE], vec_dif[SPACESIZE], vec_x[SPACESIZE];
	for (j = 0; j < nseq; j++)
	{
		for (k = 0; k < space_size; k++)
		{
			for (i = 0; i < space_size; i++)uw_up[k][i] += vec_up[j][k] * vec_up[j][i];
		}
		for (k = 0; k < space_size; k++)av_up[k] += vec_up[j][k];
	}
	for (k = 0; k < space_size; k++)av_up[k] /= nseq;
	for (k = 0; k < space_size; k++)
	{
		for (i = 0; i < space_size; i++)
		{
			uw_up[k][i] -= space_size * av_up[k] * av_up[i];
		}
	}
	for (k = 0; k < space_size; k++)
	{
		for (i = 0; i < space_size; i++)
		{
			uw_up[k][i] /= space_size1;
		}
	}
	for (k = 0; k < space_size; k++)
	{
		for (i = 0; i < space_size; i++)uw[k][i] = uw_up[k][i];
	}	
	if (BackMat(space_size) == -1)
	{
		printf("BackMat Error %s\n", filei);		
		return -1;
	}
	for (k = 0; k < space_size; k++)
	{
		for (i = 0; i < space_size; i++)uw_up[k][i] = uw[k][i];
	}
	double* rmp;
	rmp = new double[nseq];
	if (rmp == NULL) { printf("Not  enough memory!"); return -1; }		
	for (i = 0; i < nseq; i++)
	{
		sort[i].rm = 0;
		for (k = 0; k < space_size; k++)vec_up1[k] = vec_up[i][k];		
		for (k = 0; k < space_size; k++)vec_dif[k] = vec_up1[k] - av_up[k];
		for (k = 0; k < space_size; k++)
		{
			double buf = 0;
			for (j = 0; j < space_size; j++)buf += uw_up[k][j] * vec_dif[j];
			sort[i].rm += buf * vec_dif[k];
		}
		sort[i].rm = rmp[i] = sqrt(sort[i].rm);		// 
		//	printf("%d\t%d\t%d\t%d\t%f\t%f\t%f\t%g\t%f\n", i + 1, gene[i].gen_type,gene[i].num, gene[i].type, gene[i].rm_up, gene[i].rm_do, gene[i].rm2, gene[i].padj, gene[i].log2fc);
	}
	qsort(rmp, nseq, sizeof(double), compare_qq);
	double avr_up = 0, std_up = 0;
	for (i = 0; i < nseq; i++)
	{
		avr_up += sort[i].rm;
		std_up += sort[i].rm * sort[i].rm;
	}
	avr_up /= nseq;
	std_up = (std_up - nseq * avr_up * avr_up) / (nseq - 1);
	std_up = sqrt(std_up);	
	double thr_md_up, thr_md_up_prev;
	int sco_thr_prev = 0, dsco_thr_prev = (int)(0.001 *nseq);				
	if (dsco_thr_prev < 1)dsco_thr_prev = 1;
	thr_md_up = thr_md_up_prev = rmp[sco_thr_prev];	
	int len_max = 0, len_min = 0;
	if (len_back > 0)
	{
		for (i = 0; i < nseq; i++)sort[i].len = len_back;
		len_max = len_min = len_back;
	}
	else
	{
		qsort((void*)(&sort[0]), nseq, sizeof(sort[0]), compare_len1);
		len_max = sort[nseq - 1].len;
		len_min = sort[0].len;
	}	
	if ((out_fas = fopen(fileofas, "wt")) == NULL)
	{
		printf("Input file %s can't be opened!", fileofas);
		exit(1);
	}
	if ((out_bed = fopen(fileobed, "wt")) == NULL)
	{
		printf("Input file %s can't be opened!", fileobed);
		exit(1);
	}
	memset(message, '\0', sizeof(message));
	int found_backs = 0;		
	int found_backs_pre1 = 0, found_backs_pre2 = 0;// for big_step1, big_step2
	int attempt = 0;
	int attempt_pre = 0;
	int attempt_max = nseq * attepmt_per_one_seq;
	int gomol = 0;	
	int nseqb = height * nseq;		
	int nseq_thr = nseq - 1;
	{
		int nseq1 = nseq - 1;
		nseq_thr = (int)(fraction_positive_dist * nseq1);// move up to 95% percentile		
		if (nseq_thr >= nseq1)
		{
			nseq_thr = nseq1;
		}
	}
	double sucrate_dif_thr = 1 / (double)big_step2;// 1/200000 
	double sucrate_dif = 1;// differential of success rate per big step2	
	double fr_completed = 0;		//fraction of completed sequences with required height
	int found_bacs_step = nseqb / 10;	
	while ((attempt < attempt_max && found_backs < nseqb) && (fr_completed < stop_thr && sucrate_dif >= sucrate_dif_thr))
	{
		//printf("Start peak %d Hei %d\t",t+1, sort[t].hei);
		int rr = rand();
		int chr_z = 1, sum = 0, ra = rr % tot_len;
		for (i = 0; i < n_chr; i++)
		{
			sum += sizelo2[i];
			if (ra < sum)
			{
				chr_z = i;
				break;
			}
		}
		//printf("Chr %s\t", name_chr[chr_z]);
		int z_len = sizelo2[chr_z];
		rr = rand();
		int rb = rr % z_len;
		rb *= rand_max_win_linux;		
		rr = rand();
		rb += rr % rand_max_win_linux;
		//printf("Pos %d\n", rb);
		fseek(in_seq[chr_z], (long)(rb), SEEK_SET);						
		if(fgets(d, len_max + 1, in_seq[chr_z]) != NULL)
		{
			TransStrBack(d);
			d[len_max] = '\0';				
			int pure = 0;
			{
				char xa = 'A', xc = 'C', xg = 'G', xt = 'T';
				for (k = 0; k < len_max; k++)
				{
					char dk = d[k];
					if ((dk == xa || dk == xc) || (dk == xg || dk == xt))
					{
						continue;						
					}
					else
					{
						pure = 1;
						break;
					}
				}
			}
			if (pure == 0)
			{					
				char dc[2][SEQLEN];
				for (k = 0; k < 2; k++)
				{
					strncpy(dc[k], d, len_max);
					dc[k][len_max] = '\0';
				}
				ComplStr(dc[1]);
				attempt++;		
				char dmin[2][SEQLEN];
				int dic[2][16], nten[2][10];
				for (k = 0; k < 2; k++)
				{
					strncpy(dmin[k], d, len_min);
					dmin[k][len_min] = '\0';
					GetSost(dmin[k], 2, 16, dic[k]);
					nten[k][0] = dic[k][0] + dic[k][15];//aa/tt
					nten[k][1] = dic[k][1] + dic[k][11];//ac/gt
					nten[k][2] = dic[k][2] + dic[k][7];//ag/ct
					nten[k][3] = dic[k][3];          //at
					nten[k][4] = dic[k][4] + dic[k][14];//ca/gt
					nten[k][5] = dic[k][5] + dic[k][10];//cc/gg
					nten[k][6] = dic[k][6];          //cg
					nten[k][7] = dic[k][8] + dic[k][13];//ga/tc
					nten[k][8] = dic[k][9];          //gc
					nten[k][9] = dic[k][12];         //ta		
				}
				int nat1[2] = { 0,0 }, ncg1[2] = { 0,0 }, len_acgt1[2] = { 0,0 };				
				double fcgcur_min[2] = { 0,0 }, fcgcur_max[2] = { 0,0 };				
				for (k = 0; k < 2; k++)
				{
					int nat = 0, ncg = 0;
					for (i = 0; i < len_min; i++)
					{
						if (dc[k][i] == 'A' || dc[k][i] == 'T')nat++;
						else if (dc[k][i] == 'C' || dc[k][i] == 'G')ncg++;
					}
					double fcgcur_1 = (double)ncg / (nat + ncg);
					nat1[k] = nat, ncg1[k] = ncg, len_acgt1[k] = nat + ncg;
					for (i = len_min; i < len_max; i++)
					{
						if (dc[k][i] == 'A' || dc[k][i] == 'T')nat++;
						else if (dc[k][i] == 'C' || dc[k][i] == 'G')ncg++;
					}
					double fcgcur_2 = (double)ncg / (nat + ncg);
					fcgcur_min[k] = Min(fcgcur_1, fcgcur_2);
					fcgcur_max[k] = Max(fcgcur_1, fcgcur_2);
					fcgcur_min[k] -= mono_prec;
					fcgcur_max[k] += mono_prec;
					if (fcgcur_min[k] < 0)fcgcur_min[k] = 0;
					if (fcgcur_max[k] > 1)fcgcur_max[k] = 1;
				}
				int done = 0;
				double mono_dif = 1, fcgcur_here = 0;
				int i_best = -1;						
				double dexp[3] = { 1,1,1 };// di  0aa/tt 1ac/gt 2ag/ct 3at 4ca/tg 5cc/gg 6cg 7ga/tc 8gc 9ta
				double rmj_min = thr_md_up;
				int ib_cou = 0;				
				int ori = -1;
				double vec_x_di_best[TEN];//TEN
				int di_inx[TEN][2] = { {0,15},{1,11},{2,7},{3,3},{4,14},{5,10},{6,6},{8,13},{9,9},{12,12} };
				int mo_inx[TEN] = { 0,     1,     1,    0,    1,     2,     2,    1,     2,    0 };
				for (i = 0; i < nseq; i++)
				{
					if (sort[i].hei >= height)continue;
					for (k = 0; k < 2; k++)
					{
						if (sort[i].fcg < fcgcur_min[k] || sort[i].fcg > fcgcur_max[k])continue;
						int dif_len = sort[i].len - len_acgt1[k];
						for (j = 0; j < dif_len; j++)
						{
							int j1 = len_acgt1[k] + j;
							int j0 = j1 - 1;
							//if (d[j1] == 'A' || d[j1] == 'T')nat1++;
							//else if (d[j1] == 'C' || d[j1] == 'G')ncg1++;
							switch (dc[k][j0])
							{
							case 'A':
							{
								switch (dc[k][j1])
								{
								case 'A': {
									nten[k][0]++; nat1[k]++;
									break;
								}
								case 'C': {
									nten[k][1]++; ncg1[k]++;
									break;
								}
								case 'G': {
									nten[k][2]++; ncg1[k]++;
									break;
								}
								case 'T': {
									nten[k][3]++; nat1[k]++;
									break;
								}
								default: {
									printf("It is impossible! %c\n", dc[k][j1]);
									exit(1);
								}
								}
								break;
							}//A
							case 'C':
							{
								switch (dc[k][j1])
								{
								case 'A': {
									nten[k][4]++; nat1[k]++;
									break;
								}
								case 'C': {
									nten[k][5]++; ncg1[k]++;
									break;
								}
								case 'G': {
									nten[k][6]++; ncg1[k]++;
									break;
								}
								case 'T': {
									nten[k][2]++; nat1[k]++;
									break;
								}
								default: {
									printf("It is impossible! %c\n", dc[k][j1]);
									exit(1);
								}
								}
								break;
							}//C
							case 'G':
							{
								ncg1[k]++;
								switch (dc[k][j1])
								{
								case 'A': {
									nten[k][7]++; nat1[k]++;
									break;
								}
								case 'C': {
									nten[k][8]++; ncg1[k]++;
									break;
								}
								case 'G': {
									nten[k][5]++; ncg1[k]++;
									break;
								}
								case 'T': {
									nten[k][1]++; nat1[k]++;
									break;
								}
								default: {
									printf("It is impossible! %c\n", dc[k][j1]);
									exit(1);
								}
								}
								break;
							}//G
							case 'T': {
								nat1[k]++;
								switch (dc[k][j1])
								{
								case 'A': {
									nten[k][9]++; nat1[k]++;
									break;
								}
								case 'C': {
									nten[k][7]++; ncg1[k]++;
									break;
								}
								case 'G': {
									nten[k][4]++; ncg1[k]++;
									break;
								}
								case 'T': {
									nten[k][0]++; nat1[k]++;
									break;
								}
								default: {
									printf("It is impossible! %c\n", dc[k][j1]);
									exit(1);
								}
								}
								break;
							}//T
							default: {
								printf("It is impossible! %c\n", dc[k][j0]);
								exit(1);
							}//default
							}//end switch
						}
						len_acgt1[k] = nat1[k] + ncg1[k];
						fcgcur_here = (double)ncg1[k] / len_acgt1[k];
						int len_acgt_m1 = len_acgt1[k] - 1;
						mono_dif = fabs(fcgcur_here - sort[i].fcg);
						if (mono_dif < mono_prec)
						{
							ori = k;
							double mocf[2];
							mocf[0] = (double)nat1[k] / len_acgt1[k];
							mocf[1] = fcgcur_here;
							dexp[0] = mocf[0] * mocf[0] / 4;
							dexp[1] = mocf[0] * mocf[1] / 4;
							dexp[2] = mocf[1] * mocf[1] / 4;
							double vec_x_test[SPACESIZE], vec_x_di[TEN];
							{
								vec_x_di[0] = (double)nten[k][0] / len_acgt_m1 / dexp[0] / 2; //aa/tt
								vec_x_di[1] = (double)nten[k][1] / len_acgt_m1 / dexp[1] / 2;//ac/gt
								vec_x_di[2] = (double)nten[k][2] / len_acgt_m1 / dexp[1] / 2;//ag/ct
								vec_x_di[3] = (double)nten[k][3] / len_acgt_m1 / dexp[0];//at
								vec_x_di[4] = (double)nten[k][4] / len_acgt_m1 / dexp[1] / 2;//ca/gt
								vec_x_di[5] = (double)nten[k][5] / len_acgt_m1 / dexp[2] / 2;//cc/gg
								vec_x_di[6] = (double)nten[k][6] / len_acgt_m1 / dexp[2];//cg
								vec_x_di[7] = (double)nten[k][7] / len_acgt_m1 / dexp[1] / 2;//ga/tc
								vec_x_di[8] = (double)nten[k][8] / len_acgt_m1 / dexp[2];//gc
								vec_x_di[9] = (double)nten[k][9] / len_acgt_m1 / dexp[0];//ta												
							}
							vec_x_test[space_size1] = fcgcur_here;
							int m, q;
							int mm = 0;
							for (m = 0; m < TEN; m++)
							{
								if (dmaska[m] == '1')
								{
									vec_x_test[mm] = (double)(nten[k][di_inx[m][0]] + nten[k][di_inx[m][1]]) / len_acgt_m1 / dexp[mo_inx[m]] / 2;
									mm++;
								}
							}
							/*if (ndity == 10)
							{
								for (m = 0; m < 10; m++)vec_x_test[m] = vec_x_di[m];								
							}
							else
							{
								if (ndity == 1)
								{
									vec_x_test[0] = (double)nten[k][6] / len_acgt_m1 / dexp[2];
								}
								else
								{
									vec_x_test[0] = (double)nten[k][3] / len_acgt_m1 / dexp[0];
									vec_x_test[1] = (double)nten[k][6] / len_acgt_m1 / dexp[2];
									vec_x_test[2] = (double)nten[k][8] / len_acgt_m1 / dexp[2];
									vec_x_test[3] = (double)nten[k][9] / len_acgt_m1 / dexp[0];
								}
							}*/
							double rm_j = 0;							
							for (m = 0; m < space_size; m++)vec_dif[m] = vec_x_test[m] - vec_up[i][m];
							for (m = 0; m < space_size; m++)
							{
								double buf = 0;
								for (q = 0; q < space_size; q++)buf += uw_up[m][q] * vec_dif[q];
								rm_j += buf * vec_dif[m];
							}
							rm_j = sqrt(rm_j);
							if (rm_j < rmj_min)
							{
								rmj_min = rm_j;
								i_best = i;
								ib_cou++;								
								for (m = 0; m < space_size; m++)vec_x[m] = vec_x_test[m];
								for (m = 0; m < TEN; m++)vec_x_di_best[m] = vec_x_di[m];
							}
						}
					}
				}				
				if (i_best != -1 && rmj_min < thr_md_up)
				{					
					int gom = 0;
					char d1[SEQLEN];
					strncpy(d1, dc[ori], sort[i_best].len);
					d1[sort[i_best].len] = '\0';
					int win_gomol2 = win_gomol / 2;
					for (i = 0; i < nseq; i++)
					{
						int jmax = len[i] - win_gomol + 1;
						for (k = 0; k < 2; k++)
						{
							for (j = 0; j < jmax; j += win_gomol2)
							{
								if (strncmp(d1, &peak_real[k][i][j], win_gomol) == 0)
								{
									gom = 1;
									break;
								}
							}
							if (gom == 1)break;
						}
						if (gom == 1)break;
					}
					if (gom == 1)
					{
						gomol++;
					}
					else
					{
						sort[i_best].hei++;
						found_backs++;
						fprintf(out_fas, ">peak_%d_seq_%d\tchr%s\t%d\t%d\tRM_%f\n", sort[i_best].num, sort[i_best].hei, name_chr[chr_z], rb, rb + sort[i_best].len, rmj_min);
						fprintf(out_fas, "%s\n", d1);
						fprintf(out_bed, "chr%s\t%d\t%d\n", name_chr[chr_z], rb, rb + sort[i_best].len);
						{
							double valx = vec_x[space_size1];
							if (valx == 0)
							{
								fr_all_back[0]++;
								//	printf("Mono 0\t");
							}
							else
							{
								int jk = nbin1;
								for (j = 1; j < NBIN; j++)
								{
									if (valx <= val[j])
									{
										jk = j;
										break;
									}
								}
								fr_all_back[jk]++;
								//printf("Mono %d\t", jk);
							}
						}						
						//printf("Di");
						for (k = 0; k < TEN; k++)
						{

							if (vec_x_di_best[k] == 0)
							{
								fr_all_backd[k][0]++;
								//			printf("\t0");
							}
							else
							{
								int jk = nbin1;
								for (j = 1; j < NBIN; j++)
								{
									if (vec_x_di_best[k] <= vald[j])
									{
										jk = j;
										break;
									}
								}
								//	printf("\t%d",jk);
								fr_all_backd[k][jk]++;
							}
						}						
						if (found_backs == nseqb)
						{
							sprintf(message, "All %d sequences are found", found_backs);
						}
						else
						{
							if (found_backs % found_bacs_step == 0)
							{
								if (len_back == 0)
								{
									for (i = 0; i < nseq; i++)
									{
										if (sort[i].hei < height)
										{
											len_min = sort[i].len;
											break;
										}
									}
									for (i = nseq - 1; i >= 0; i--)
									{
										if (sort[i].hei < height)
										{
											len_max = sort[i].len;
											break;
										}
									}
								}
							}
						}
					}
				}
				if (attempt % big_step1 == 0)
				{
					int zero_peaks[6] = { 0,0,0,0,0,0 };
					for (i = 0; i < nseq; i++)
					{
						if (sort[i].hei <= 5)zero_peaks[sort[i].hei]++;
					}							
					int dfound_backs1 = found_backs - found_backs_pre1;
					int sco_thr_redone1 = sco_thr_prev;
					if (dfound_backs1 >= 25)
					{
						sco_thr_redone1 += dsco_thr_prev;
					}
					else
					{
						if (dfound_backs1 >= 10)
						{
							sco_thr_redone1 += 2 * dsco_thr_prev;
						}
						else
						{
							if (dfound_backs1 >= 5)
							{
								sco_thr_redone1 += 4 * dsco_thr_prev;
							}
							else
							{
								if (dfound_backs1 >= 3)
								{
									sco_thr_redone1 += 7 * dsco_thr_prev;
								}
								else
								{
									if (dfound_backs1 >= 2)
									{
										sco_thr_redone1 += 10 * dsco_thr_prev;										
									}
									else
									{
										if (dfound_backs1 >= 1)
										{
											sco_thr_redone1 += 20 * dsco_thr_prev;
										}
										else
										{
											sco_thr_redone1 += 40 * dsco_thr_prev;
										}
									}
								}
							}
						}
					}
					if (sco_thr_redone1 > nseq_thr)sco_thr_redone1 = nseq_thr;
					thr_md_up = (thr_md_up + rmp[sco_thr_redone1]) / 2;
					int sco_thr_redone = sco_thr_prev;
					for (i = 1; i < nseq; i++)
					{
						if (rmp[i] > thr_md_up)
						{
							sco_thr_redone = i - 1;
							break;
						}
					}
					fr_completed = (double)found_backs / nseqb;					
					printf("Attempt %d\t Found %d\tT S(Pr,Cu) %.6f,%.6f\t%d,%d\tHom %d\t", attempt, found_backs, thr_md_up_prev, thr_md_up, sco_thr_prev, sco_thr_redone, gomol);
					printf("Occupied01.. %% ");
					thr_md_up_prev = thr_md_up;
					sco_thr_prev = sco_thr_redone;
					int hei1 = Min(height, 5);
					hei1++;
					printf("%.2f", 100 * (double)zero_peaks[0] / nseq);
					for (i = 1; i < hei1; i++)
					{
						printf(",");
						printf("%.2f", 100 * (double)zero_peaks[i] / nseq);
					}
					printf("\tCompleted %% %.2f", 100 * fr_completed);//Homol %d\t  gomol	
					found_backs_pre1 = found_backs;
					if (attempt % big_step2 == 0)
					{										
						double sucrate = (double)found_backs / attempt;
						int dfound_backs2 = found_backs - found_backs_pre2;
						sucrate_dif = (double)(dfound_backs2) / (attempt - attempt_pre);
						printf("\tBigCyc %d found,%d attempts\tSucRate(Abs,100Dif) %% %.2f,%.2f", found_backs - found_backs_pre2, big_step2, 100 * sucrate, 10000 * sucrate_dif);						
						found_backs_pre2 = found_backs;
						attempt_pre = attempt;
						if (sucrate_dif < sucrate_dif_thr)
						{
							sprintf(message, "Success Rate %f is reached, Success Rate threshold %f came", sucrate_dif, sucrate_dif_thr);
							/*
							if (sucrate_dif < sucrate_dif_thr)
							{
								printf("SucRateDif %f is reached, SucRate thr %f came\n", sucrate_dif, sucrate_dif_thr);
							}*/							
						}
					}					
					printf("\n");
					if (fr_completed >= stop_thr)
					{
						/*if (fr_completed > stop_thr)
							{
								printf("Fraction %f is reached, thr stop %f came\n", fr_completed, stop_thr);
							}*/
						sprintf(message, "Fraction %f is reached, stop point %f came", fr_completed, stop_thr);						
					}
				}
				if (attempt >= attempt_max)
				{
					sprintf(message, "Upper limit %d of attempts is reached", attempt_max);					
				}
			}				
		}																	
	}			
	printf("%s\n", message);	
	//qsort((void*)(&sele[0]), pr_tot, sizeof(sele[0]), compare_num);
	for (i = 0; i < n_chr; i++)fclose(in_seq[i]);
	fclose(out_fas);
	fclose(out_bed);	
	if ((outm = fopen(fileosta_mo, "wt")) == NULL)
	{
		printf("Input file %s can't be opened!", fileosta_mo);
		exit(1);
	}
	if ((outd = fopen(fileosta_di, "wt")) == NULL)
	{
		printf("Input file %s can't be opened!", fileosta_di);
		exit(1);
	}		
	for (i = 0; i < NBIN; i++)fr_all_back[i] /= found_backs;
	for (k = 0; k < TEN; k++)for (i = 0; i < NBIN; i++)fr_all_backd[k][i] /= found_backs;
	int ista_m = 0, iend_m = NBIN - 1, dbin = NBIN / 10;
	for (i = 0; i < NBIN; i++)
	{
		int rest = (i + 1) % dbin;
		if (rest == 0)ista_m = i;
		if (fr_all_for[i] != 0 || fr_all_back[i] != 0)
		{
			break;
		}
	}
	for (i = NBIN - 1; i >= 0; i--)
	{
		int rest = (i + 1) % dbin;
		if (rest == 0)iend_m = i;
		if (fr_all_for[i] != 0 || fr_all_back[i] != 0)
		{
			break;
		}
	}
	/*int ista_d = 0, iend_d = NBIN - 1;
	for (i = 0; i < NBIN; i++)
	{
		int rest = (i + 1) % dbin;
		if (rest == 0)ista_d = i;		
		int gom = 0;
		for (k = 0; k < TEN; k++)
		{
			if (fr_all_ford[k][i] != 0 || fr_all_backd[k][i] != 0)
			{
				gom = 1;
				break;
			}
		}
		if (gom == 1)break;
	}
	for (i = NBIN - 1; i >= 0; i--)
	{
		int rest = (i + 1) % dbin;
		if (rest == 0)iend_d = i;
		int gom = 0;
		for (k = 0; k < TEN; k++)
		{
			if (fr_all_ford[k][i] != 0 || fr_all_backd[k][i] != 0)
			{
				gom = 1;
				break;
			}
		}
		if (gom == 1)break;
	}*/	
	double lambda_kholm_smirm = 0, lambda_kholm_smird[TEN] = { 0,0,0,0,0,0,0,0,0,0};
	double pvalue_kholm_smirm = 1, pvalue_kholm_smird[TEN] = { 1,1,1,1,1,1,1,1,1,1};
	{		
		// start value 0.2, step value 0.01
		double stat_holm_smir_min = 0.2, stat_holm_smir_max = 2.49, step_holm_smir = 0.01;
		double pval_holm_smir[230] = {
		1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 0.999999, 0.999996,
		0.999991, 0.999979, 0.999954, 0.999909, 0.999829, 0.999697, 0.999489, 0.999174, 0.998715, 0.998071,
		0.997192, 0.996028, 0.994524, 0.992623, 0.990270, 0.987411, 0.983995, 0.979978, 0.975318, 0.969983,
		0.963945, 0.957186, 0.949694, 0.941466, 0.932503, 0.922817, 0.912423, 0.901344, 0.889606, 0.877240,
		0.864282, 0.850771, 0.836745, 0.822248, 0.807323, 0.792013, 0.776363, 0.760418, 0.744220, 0.727812,
		0.711235, 0.694529, 0.677735, 0.660886, 0.644019, 0.627167, 0.610360, 0.593628, 0.576998, 0.560495,
		0.544142, 0.527961, 0.511972, 0.496191, 0.480635, 0.465318, 0.450255, 0.435455, 0.420929, 0.406685,
		0.392731, 0.379072, 0.365715, 0.352663, 0.339919, 0.327485, 0.315164, 0.303555, 0.292059, 0.280874,
		0.270000, 0.259434, 0.249175, 0.239219, 0.229564, 0.220206, 0.211140, 0.202363, 0.193870, 0.185657,
		0.177718, 0.170049, 0.162644, 0.155498, 0.148605, 0.141960, 0.135557, 0.129390, 0.123454, 0.117742,
		0.112250, 0.106970, 0.101898, 0.096027, 0.092352, 0.087866, 0.083565, 0.079443, 0.075494, 0.071712,
		0.068092, 0.064629, 0.061318, 0.058153, 0.055129, 0.052242, 0.049486, 0.046856, 0.044349, 0.041959,
		0.039682, 0.037513, 0.035449, 0.033485, 0.031617, 0.029841, 0.028154, 0.026552, 0.025031, 0.023587,
		0.022218, 0.020920, 0.019690, 0.018525, 0.017421, 0.016377, 0.015390, 0.014456, 0.013573, 0.012739,
		0.011952, 0.011209, 0.010508, 0.009846, 0.009223, 0.008636, 0.008083, 0.007562, 0.007072, 0.006611,
		0.006177, 0.005770, 0.005388, 0.005028, 0.004691, 0.004375, 0.004078, 0.003800, 0.003540, 0.003296,
		0.003068, 0.002854, 0.002654, 0.002467, 0.002293, 0.002130, 0.001977, 0.001835, 0.001703, 0.001579,
		0.001464, 0.001356, 0.001256, 0.001163, 0.001076, 0.000996, 0.000921, 0.000851, 0.000787, 0.000727,
		0.000671, 0.000619, 0.000571, 0.000527, 0.000486, 0.000447, 0.000412, 0.000380, 0.000349, 0.000321,
		0.000295, 0.000272, 0.000250, 0.000229, 0.000210, 0.000193, 0.000177, 0.000163, 0.000149, 0.000137,
		0.000126, 0.000114, 0.000105, 0.000096, 0.000088, 0.000080, 0.000073, 0.000067, 0.000061, 0.000056,
		0.000051, 0.000046, 0.000042, 0.000039, 0.000035, 0.000032, 0.000029, 0.000026, 0.000024, 0.000022,
		0.000020, 0.000018, 0.000016, 0.000015, 0.000013, 0.000012, 0.000011, 0.000010, 0.000009, 0.000008 };
		double mnoj = sqrt((double)nseq * found_backs / (nseq + found_backs));
		double sum_form = 0, sum_backm = 0;
		for (i = 0; i < NBIN; i++)
		{
			sum_form += fr_all_for[i];
			sum_backm += fr_all_back[i];
			double dif = fabs(sum_form - sum_backm);
			if (dif > lambda_kholm_smirm)lambda_kholm_smirm = dif;
		}
		lambda_kholm_smirm *= mnoj;
		if (lambda_kholm_smirm >= stat_holm_smir_max)pvalue_kholm_smirm = pval_holm_smir[229];
		else
		{
			if (lambda_kholm_smirm <= stat_holm_smir_min)pvalue_kholm_smirm = 1;
			else
			{
				if (lambda_kholm_smirm > stat_holm_smir_min && lambda_kholm_smirm < stat_holm_smir_max)
				{
					double stat_holm_smir = stat_holm_smir_min;
					for (i = 1; i < 230; i++)
					{
						stat_holm_smir += step_holm_smir;
						if (stat_holm_smir > lambda_kholm_smirm)
						{
							pvalue_kholm_smirm = pval_holm_smir[i - 1];
							break;
						}
					}
				}
			}
		}
		for (j = 0; j < TEN; j++)
		{
			double sum_ford = 0, sum_backd = 0;
			for (i = 0; i < NBIN; i++)
			{
				sum_ford += fr_all_ford[j][i];
				sum_backd += fr_all_backd[j][i];
				double dif = fabs(sum_ford - sum_backd);
				if (dif > lambda_kholm_smird[j])lambda_kholm_smird[j] = dif;
			}
			lambda_kholm_smird[j] *= mnoj;
			if (lambda_kholm_smird[j] >= stat_holm_smir_max)pvalue_kholm_smird[j] = pval_holm_smir[229];
			else
			{
				if (lambda_kholm_smird[j] <= stat_holm_smir_min)pvalue_kholm_smird[j] = 1;
				else
				{
					if (lambda_kholm_smird[j] > stat_holm_smir_min && lambda_kholm_smird[j] < stat_holm_smir_max)
					{
						double stat_holm_smir = stat_holm_smir_min;
						for (i = 1; i < 230; i++)
						{
							stat_holm_smir += step_holm_smir;
							if (stat_holm_smir > lambda_kholm_smird[j])
							{
								pvalue_kholm_smird[j] = pval_holm_smir[i - 1];
								break;
							}
						}
					}
				}
			}
		}
	}
	{
		int perfect = 0, notzero = 0;
		for (i = 0; i < nseq; i++)
		{
			if (sort[i].hei > 0)
			{
				notzero++;
				if (sort[i].hei == height)perfect++;
			}
		}
		if ((out_log = fopen(file_log, "at")) == NULL)
		{
			printf("Input file %s can't be opened!\n", file_log);
			exit(1);
		}
		fprintf(out_log, "Required %d\tAt least 1 genome sequences\t%d\t%d", height, perfect, notzero);
		fprintf(out_log, "\t%f\t%g\t", lambda_kholm_smirm, pvalue_kholm_smirm);
		for (j = 0; j < TEN; j++)fprintf(out_log, "\t%f", lambda_kholm_smird[j]);
		fprintf(out_log, "\t");
		for (j = 0; j < TEN; j++)fprintf(out_log, "\t%g",pvalue_kholm_smird[j]);
		fprintf(out_log, "\t%s\n", message);
		//fprintf(out_log, "\n");
		fclose(out_log);
	}
	// di  0aa/tt 1ac/gt 2ag/ct 3at 4ca/tg 5cc/gg 6cg 7ga/tc 8gc 9ta
	char dinu[TEN][6] = { "AA/TT","AC/GT","AG/CT","AT","CA/TG","CC/GG","CG","GA/TC","GC","TA"};
	{
		fprintf(outm, "G/C content (%%): Foreground set vs. Background set\t%f\t%f\n\tForeground\tBackground\n", 100 * val[ista_m], 100 * val[iend_m]);
		for (i = ista_m; i <= iend_m; i++)
		{
			fprintf(outm, "%f\t%f\t%f\n", 100 * val[i], 100 * fr_all_for[i], 100 * fr_all_back[i]);
		}
	}
	fclose(outm);
	fprintf(outd, "Dincucleotide odd ratios: Foreground set vs. Background set\n");
	{		
		fprintf(outd, "Foreground\n");
		for (i = 0; i < NBIN; i++)fprintf(outd, "\t%f", vald[i]);
		fprintf(outd, "\n");
		for (k = 0; k < TEN; k++)
		{
			fprintf(outd, "%s", dinu[k]);
			//for (i = 0; i < ista_d; i++)fprintf(outd, "\t");
			for (i = 0; i < NBIN; i++)fprintf(outd, "\t%f", fr_all_ford[k][i]);
			//for (i = iend_d + 1; i < NBIN; i++)fprintf(outd, "\t");
			fprintf(outd, "\n");
		}
		fprintf(outd, "Background\n");
		for (i = 0; i < NBIN; i++)fprintf(outd, "\t%f", vald[i]);
		fprintf(outd, "\n");		
		for (k = 0; k < TEN; k++)
		{
			fprintf(outd, "%s", dinu[k]);
			//for (i = 0; i < ista_d; i++)fprintf(outd, "\t");
			for (i = 0; i < NBIN; i++)fprintf(outd, "\t%f", fr_all_backd[k][i]);
			//for (i = iend_d + 1; i < NBIN; i++)fprintf(outd, "\t");
			fprintf(outd, "\n");
		}
	}
	fclose(outd);
	for (k = 0; k < 2; k++)
	{
		for (i = 0; i < nseq; i++)
		{
			delete[] peak_real[k][i];
		}
		delete[] peak_real[k];
	}
	delete[] peak_real;
	for (i = 0; i < nseq; i++)
	{
		delete[] vec_up[i];
	}
	delete[] vec_up;
	delete[] len;
	delete[] bad;
	delete[] sort;
	delete[] rmp;
	return 0;
}