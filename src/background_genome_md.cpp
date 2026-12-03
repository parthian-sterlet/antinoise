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
#define SEQLEN 12000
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
	double rm;
};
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
int CheckStr(char* file, char* d, int n, int print, int& bad)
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
			int check = CheckStr(file, d, n, 1, bad);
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
			int check = CheckStr(file, d, n, 0, bad1);
			lenx -= bad1;
			if ((lenx < len_max && lenx >= olen) && check == 1)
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

void ReadSeq(char* file, int nseq, int* len, char*** peak_real, int olen, int len_max)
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
			int check = CheckStr(file, d[0], n, 0, bad);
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
void MinusStr2(int size, int j, int j0, double buf, double b[SPACESIZE][SPACESIZE])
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
int BackMat(int size, FILE* out)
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
				fprintf(out, "\n1back %g(%d,%d) bij%g(%d,%d)\t", uw[i][j], i, j, b[i][j], i, j);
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
			MinusStr2(size, i, j, buf, uw);
			MinusStr(size, i, j, buf, b);
			if (fabs(buf) < 1e-035)
			{
				fprintf(out, "\n2back %g(%d,%d) bij%g(%d,%d)\t", uw[i][j], i, j, b[i][j], i, j);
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
			fprintf(out, "\nback3 %g %d\t", uw[i][i], i);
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
	char d[SEQLEN], d1[SEQLEN], filesta[10], fileend[10], genome[10], filefasext[10], filebedext[10];
	char filei[500], fileofas[500], fileobed[500], fileosta_mo[500], fileosta_di[500], file_log[500], filechr[NCHR][500], path_fasta[500];
	FILE* out_fas, * out_bed, * in_seq[NCHR], * outm, * outd;
	if (argc != 12)
	{
		puts("Sintax: 1 path_genome 2file in_fa, 3file out_fa 4int height 5char genome (hg38 mm10 rn6 zf11 dm6 ce235 sc64 sch294 at10 gm21 zm73 mp61) 6double  stop_fraction");
		puts("7#dinucleotide types {1CG 4AT,TA,CG,GC 10All10} 8int sequence_length (the same OR (>0 && <3000) 9,10file_out (mono-, di-) x (forground_vs_background, statistics) 11file_out log");
		exit(1);
	}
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
	int height = atoi(argv[4]);
	strcpy(genome, argv[5]);
	double stop_thr = atof(argv[6]);//0.99;// fraction of peaks 100% covered with height background sequences	
	int ndity = atoi(argv[7]);// 1 CG, 4 AT TA CG GC, 10 all ten complementary pairs	
	int len_back = atoi(argv[8]); //length of background sequences, The value 0 means exact correspondence of sequence lengths in the foreground and background sets, any other value set a fixed length
	strcpy(fileosta_mo, argv[9]);//out_file sta success rate
	strcpy(fileosta_di, argv[10]);//out_file sta success rate
	strcpy(file_log, argv[11]);//out_file sta dinucl content	

	int space_size = 1 + ndity, space_size1 = ndity;
	//double fractionZ0 = 0.1;
//	double fractionZ1 = fractionZ0;// start fraction of positive set to set Z-score threshold
	{
	//	double fractionZZ[3] = { 0.33, 0.5, 0.67 };
		int allowv[3] = { 1,4,10 };
		int ndity_test = 0;
		for (i = 0; i < 3; i++)
		{
			if (ndity == allowv[i]) {
		//		fractionZ = fractionZZ[i];
				ndity_test = 1; 
				break;
			}
		}
		if (ndity_test == 0)
		{
			printf("Wrong number of dinucleotide types %d, only 1, 4 and 10 are allowed for {CG}, {AT,TA,CG,GC} and All 10 dinicleotidr complementary pairs\n", ndity);
			exit(1);
		}
	}
//	double z_sco_thr0 = BackLaplace(fractionZ0); //first 
	//double z_sco_thr1 = BackLaplace(fractionZ1); // nest
	double completed_perc0[NBINZS] = { 0.75,0.76,0.77,0.78,0.79,0.8,0.81,0.82,0.83,0.84,0.85,0.86,0.87,0.88,0.89,0.9,0.91,0.92,0.93,0.94,0.95,0.96,0.97,0.98,0.99 };
//	double thr_perc[NBINZS] = { 0.67448975, 0.706302563, 0.738846849, 0.772193214, 0.806421247, 0.841621234, 0.877896295, 0.915365088, 0.954165253, 0.994457883, 1.036433389,
	//	 1.080319341, 1.126391129, 1.174986792, 1.22652812, 1.281551566, 1.340755034, 1.40507156, 1.475791028, 1.554773595, 1.644853627, 1.750686071, 1.880793608, 2.053748911,2.326347874 };
		//for(i=0;i< NBINZS;i++)thr_perc[i] = BackLaplace(completed_perc0[i]);		
	if (height > 1000 || height <= 0)
	{
		printf("Maximal number of background sequences per one foreground sequence: %d is wrong or too large!\n", height);
		exit(1);
	}
	FILE* out_log;
	if ((out_log = fopen(file_log, "wt")) == NULL)
	{
		fprintf(out_log, "Input file %s can't be opened!\n", file_log);
		exit(1);
	}
	fclose(out_log);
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
	{
		FILE* out_log;
		if ((out_log = fopen(file_log, "wt")) == NULL)
		{
			fprintf(out_log, "Error: Input file %s can't be opened!\n", file_log);
			exit(1);
		}
		fclose(out_log);
	}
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
	int* len, nseq = 0, olen = win_gomol, * bad, bad_seq = 0, len_peak_max = 3000;
	EvalSeq(filei, nseq, olen, len_peak_max, bad_seq);
	len = new int[nseq];
	if (len == NULL) { puts("Out of memory..."); exit(1); }
	bad = new int[nseq];
	if (bad == NULL) { puts("Out of memory..."); exit(1); }
	int dnseq = 0;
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
	ReadSeq(filei, nseq, len, peak_real, win_gomol, len_peak_max);	
	{
		FILE* out_log;
		if ((out_log = fopen(file_log, "at")) == NULL)
		{
			fprintf(out_log, "Input file %s can't be opened!\n", file_log);
			exit(1);
		}
		fprintf(out_log, "Totally %d genomic sequences passed the length restriction", nseq);
		if (bad_seq > 0)fprintf(out_log, "; %d sequences are ignored due to length or high content of polyN tracts", bad_seq);
		fprintf(out_log, "\n");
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
	int len_min = 10000, len_max = 0;
	{
		int moc[4], dic[16];
		//int twin[6] = { 0,1,2,4,5,7 };
		for (i = 0; i < nseq; i++)
		{
			GetSost(peak_real[0][i], 1, 4, moc);
			int mat = moc[0] + moc[3];
			int mcg = moc[1] + moc[2];
			int len_acgt = mat + mcg;
			if (len_acgt < len_min)len_min = len_acgt;
			if (len_acgt > len_max)len_max = len_acgt;
			if (len_back > 0)sort[i].len = len_back;
			else sort[i].len = len_acgt;			
			sort[i].hei = 0;
			GetSost(peak_real[0][i], 2, 16, dic);
			double mocf[2];
			mocf[0] = (double)mat / len_acgt;
			mocf[1] = vec_up[i][space_size1] = (double)mcg / len_acgt;
			double dexp[3];// di  0aa/tt 1ac/gt 2ag/ct 3at 4ca/tg 5cc/gg 6cg 7ga/tc 8gc 9ta .., popolam 012 457
			dexp[0] = mocf[0] * mocf[0] / 4;
			dexp[1] = mocf[0] * mocf[1] / 4;
			dexp[2] = mocf[1] * mocf[1] / 4;
			int len_acgt1 = len_acgt - 1;
			if (ndity == 10)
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
			}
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
				{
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
				}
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
	if (BackMat(space_size, out_log) == -1)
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
	double avr_up = 0, std_up = 0, thr_md_up, thr_md_up_prev;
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
	for (i = 0; i < nseq; i++)
	{
		avr_up += sort[i].rm;
		std_up += sort[i].rm * sort[i].rm;
	}
	avr_up /= nseq;
	std_up = (std_up - nseq * avr_up * avr_up) / (nseq - 1);
	std_up = sqrt(std_up);
	//thr_md_up = avr_up + z_sco_thr0 * std_up;
	//if (thr_md_up <= 0)
	double rank_fraction = 0.005;
	int sco_thr_prev = int(rank_fraction * nseq);
	int dsco_thr_prev = sco_thr_prev;
	thr_md_up = thr_md_up_prev = rmp[sco_thr_prev];
	
	if (len_back > 0 && len_min > len_back)
	{
		printf("Background sequences cannot be found since their required length %d exceeds the minimal length %d of foreground sequences!\n", len_back, len_min);
		exit(1);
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
	int found_backs = 0;		
	int gomol = 0;
	seqm sortb;
	int attempt = 0;
	int cycle = 0;	
	int nseqb = height * nseq, nseqb1 = nseqb -1;
	int nseqb_max = nseq * 5000;
	int found_backs_pre = 0;
	int attempt_pre = 0;
	double sucrate_dif_thr = 0.00001;// 1/100000 
	double sucrate_dif = 1;
	int big_step1 = 20000, big_step2 = 10*big_step1;// (int)(1 / (double)sucrate_dif_thr);
	double fr_completed = 0;
	//while(attempt >= 0)
	{
		cycle++;
		int t = 0;
		while ((t < nseq && attempt < nseqb_max) || found_backs < nseqb)
		{
			if (fr_completed > stop_thr || sucrate_dif < sucrate_dif_thr)
			{				
				if (fr_completed > stop_thr)
				{
					printf("Fraction %f is reached, thr stop %f came\n", fr_completed, stop_thr);
				}
				if (sucrate_dif < sucrate_dif_thr)
				{
					printf("SucRateDif %f is reached, SucRate thr %f came\n", sucrate_dif, sucrate_dif_thr);
				}
				break;
			}
			if (sort[t].hei >= height)
			{
				//printf("Peak %d ended\n", t + 1);
				t++;
				if (t == nseq)
				{
					t=0;
					cycle++;
				}
				continue;
			}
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
			int rest_space = sizelo1[chr_z] - rb;
			rr = rand();
			rb += rr % rand_max_win_linux;
			//printf("Pos %d\n", rb);
			fseek(in_seq[chr_z], (long)(rb), SEEK_SET);
			//char alfavit4[] = "ATGCatgc";
			int len_cur = sort[t].len + 1;
			int len_cur1 = len_max - 1;
			int check = 0;
			while (fgets(d, len_max, in_seq[chr_z]) != NULL)
			{
				/*{
					int good = 0;
					int lend = (int)strlen(d);
					if (lend != len_cur1)break;
					else
					{
						for (i = 0; i < len_cur1; i++)
						{
							int di = (int)d[i];
							if (strchr(alfavit4, di) != NULL)good++;
							else break;
						}
					}
					if (good != len_cur1)break;
				}*/
				//check = CheckStr(filechr[chr_z], d, 0, 0,len_max);
				//if (check == 1)break;
				TransStrBack(d);
				if (strchr(d, 'N') != NULL)
				{
					check = 1;
					break;
				}
				attempt++;
				if (attempt % big_step1 == 1 && attempt > 1)
				{
					int zero_peaks[6] = { 0,0,0,0,0,0 };
					for (i = 0; i < nseq; i++)
					{
						if (sort[i].hei <= 5)zero_peaks[sort[i].hei]++;
					}
					int attempt1 = attempt - 1;
					int dfound_backs = found_backs - found_backs_pre;
					fr_completed = (double)found_backs / nseqb;					
					int sco_thr_redone1 = sco_thr_prev;
					if (fr_completed > completed_perc0[0])
					{
						if (dfound_backs < 10)
						{
							double perc_reached = completed_perc0[0];
							for (i = 0; i < NBINZS; i++)
							{
								if (fr_completed < completed_perc0[i])break;
								perc_reached = completed_perc0[i];
							}
							int sco_thr_redone1a = (int)(nseq * (perc_reached - completed_perc0[0])/(1 - completed_perc0[0])/2) - 1;
							int sco_thr_redone1b = sco_thr_prev + 5*dsco_thr_prev;
							sco_thr_redone1 = Min(sco_thr_redone1a, sco_thr_redone1a);
							if (sco_thr_redone1 >= nseqb1)sco_thr_redone1 = nseqb1;
						}
						else
						{
							sco_thr_redone1++;
							if (sco_thr_redone1 >= nseqb1)sco_thr_redone1 = nseqb1;
						}
					}
					else
					{						
						int nseq1 = nseq - 1;
						if (dfound_backs < 100)
						{
							sco_thr_redone1 += dsco_thr_prev;
							if (sco_thr_redone1 >= nseqb1)sco_thr_redone1 = nseqb1;
							//double fraction_here = fr_completed / 4;
							//sco_thr_redone1 = (int)(fraction_here*nseq);							
						}
						else
						{
							sco_thr_redone1++;														
							if (sco_thr_redone1 >= nseqb1)sco_thr_redone1 = nseqb1;
						}						
						if (sco_thr_redone1 >= nseq1)sco_thr_redone1 = nseq1;
						//if (z_sco_thr_prev == z_sco_thr0 && dfound_backs < 50)thr_md_up = avr_up + z_sco_thr1 * std_up;
						//if (z_sco_thr_prev == z_sco_thr1 && dfound_backs < 25)thr_md_up = avr_up; //z-sco =0 fractionZ = 0.5
						//thr_md_up = avr_up + z_sco_thr_redone * std_up;
					}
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
					printf("Attempt %d\t Found %d\tT S(Pr,Cu) %g,%g\t%d,%d\t", attempt1, found_backs, thr_md_up_prev, thr_md_up, sco_thr_prev, sco_thr_redone);
					printf("Occupied01.. %% ");
					for (i = 0; i < height + 1; i++)
					{
						printf("%.2f", 100 * (double)zero_peaks[i] / nseq);
						if (i != height)printf(",");
					}
					printf("\tCompleted %% %.2f\tCyc%d", 100 * fr_completed, cycle);//Homol %d\t  gomol,
					thr_md_up_prev = thr_md_up;
					sco_thr_prev = sco_thr_redone;
					if (attempt % big_step2 == 1)
					{
						double sucrate = (double)found_backs / attempt1;
						sucrate_dif = (double)(dfound_backs) / (attempt - attempt_pre);
						printf("\tBigCyc %d found,%d attempts\tSucRate(Abs,100Dif) %% %.2f,%.2f", found_backs - found_backs_pre, big_step2, 100 * sucrate, 10000 * sucrate_dif);
						found_backs_pre = found_backs;
						attempt_pre = attempt;						
						if (fr_completed > stop_thr || sucrate_dif < sucrate_dif_thr)
						{
							if (fr_completed > stop_thr)
							{
								printf("Fraction %f is reached, thr stop %f came\n", fr_completed, stop_thr);
							}
							if (sucrate_dif < sucrate_dif_thr)
							{
								printf("SucRateDif %f is reached, SucRate thr %f came\n", sucrate_dif, sucrate_dif_thr);
							}
							break;
						}
					}	
					printf("\n");
				}				
				/*int gom = 0;
				for (i = 0; i < nseq; i++)
				{
					for (k = 0; k < 2; k++)
					{
						for (j = 0; j < len[i] - win_gomol + 1; j++)
						{
							if (strncmp(d, &peak_real[k][i][j], win_gomol) == 0)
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
					break;
					gomol++;
				}
				*/
				int moc[4], dic[16];
		//		int twin[6] = { 0,1,2,4,5,7 };					
				GetSost(d, 1, 4, moc);
				int mat = moc[0] + moc[3];
				int mcg = moc[1] + moc[2];
				int len_acgt = mat + mcg;
				if (len_back > 0)sortb.len = len_back;
				else sortb.len = len_acgt;
				vec_x[space_size1] = (double)mcg / len_acgt;
				GetSost(d, 2, 16, dic);
				double mocf[2];
				mocf[0] = (double)mat / len_acgt;
				mocf[1] = vec_x[space_size1];
				double dexp[3];// di  0aa/tt 1ac/gt 2ag/ct 3at 4ca/tg 5cc/gg 6cg 7ga/tc 8gc 9ta .., popolam 012 457
				dexp[0] = mocf[0] * mocf[0] / 4;
				dexp[1] = mocf[0] * mocf[1] / 4;
				dexp[2] = mocf[1] * mocf[1] / 4;
				int len_acgt1 = len_acgt - 1;
				if (ndity == 10)
				{
					vec_x[0] = (double)(dic[0] + dic[15]) / len_acgt1 / dexp[0] / 2; //0aa/tt
					vec_x[1] = (double)(dic[1] + dic[11]) / len_acgt1 / dexp[1] / 2;//1ac/gt
					vec_x[2] = (double)(dic[2] + dic[7]) / len_acgt1 / dexp[1] / 2;//ag/ct
					vec_x[3] = (double)dic[3] / len_acgt1 / dexp[0];//at
					vec_x[4] = (double)(dic[4] + dic[14]) / len_acgt1 / dexp[1] / 2;//ca/gt
					vec_x[5] = (double)(dic[5] + dic[10]) / len_acgt1 / dexp[2] / 2;//cc/gg
					vec_x[6] = (double)dic[6] / len_acgt1 / dexp[2];//cg
					vec_x[7] = (double)(dic[8] + dic[13]) / len_acgt1 / dexp[1] / 2;//ga/tc
					vec_x[8] = (double)dic[9] / len_acgt1 / dexp[2];//gc
					vec_x[9] = (double)dic[12] / len_acgt1 / dexp[0];//ta				
				}
				else
				{
					if (ndity == 1)
					{
						vec_x[0] = (double)dic[6] / len_acgt1 / dexp[2];
					}
					else
					{
						vec_x[0] = (double)dic[3] / len_acgt1 / dexp[0];
						vec_x[1] = (double)dic[6] / len_acgt1 / dexp[2];
						vec_x[2] = (double)dic[8] / len_acgt1 / dexp[2];
						vec_x[3] = (double)dic[9] / len_acgt1 / dexp[0];
					}
				}
				double thr_here = thr_md_up;
				//double completed = (double)found_backs / nseqb;
				/*if(completed > 0.99)
				{
					int rank = (int)(nseq * completed);
					thr_here = Max(thr_here, rmp[rank]);
				}
				*/int ibest = -1;
				int ib_cou = 0;				
				double rmj_min = thr_here;
				for(i = 0;i < nseq;i++)
				{					
					if (sort[i].hei >= height)continue;
					double rm_j = 0;					
					for (k = 0; k < space_size; k++)vec_dif[k] = vec_x[k] - vec_up[i][k];
					for (k = 0; k < space_size; k++)
					{
						double buf = 0;
						for (j = 0; j < space_size; j++)buf += uw_up[k][j] * vec_dif[j];
						rm_j += buf * vec_dif[k];
					}
					rm_j = sqrt(rm_j);
					if (rm_j < rmj_min)
					{
						ibest = i;
						rmj_min = rm_j;
						ib_cou++;
						if (found_backs == 1999)
						{
							int yy = 1;
						}
					//	printf("%d\t%d\t%f\n", i, ib_cou, sortb.rm);
					}					
				}
				if (ib_cou == 0)
				{
					//printf("Bad take chr %d pos %d\n", chr_z,rb);
					break;
				}
				sort[ibest].hei++;		
				found_backs++;
				t++;
				if (t == nseq)
				{
					cycle++;
					t = 0;
				}
				sortb.rm = rmj_min;
				//printf("Peak %d\tCatched for it %d\tHei %d\tTotal %d\tRM %f\t", ibest, ib_cou, sort[ibest].hei, found_backs, sortb.rm);
				strncpy(d1, d, len_cur1);
				d1[len_cur1] = '\0';
				fprintf(out_fas, ">peak_%d_seq_%d\tchr%s\t%d\t%d\tRM_%f\n", ibest, sort[ibest].hei, name_chr[chr_z], rb, rb + len_cur1, sortb.rm);
				fprintf(out_fas, "%s\n", d1);
				fprintf(out_bed, "chr%s\t%d\t%d\n", name_chr[chr_z], rb, rb + len_cur1);								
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
				{
					double valx[TEN];
					{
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
					}
					//printf("Di");
					for (k = 0; k < TEN; k++)
					{
						
						if (valx[k] == 0)
						{
							fr_all_backd[k][0]++;
				//			printf("\t0");
						}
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
						//	printf("\t%d",jk);
							fr_all_backd[k][jk]++;
						}
					}					
				}
				//printf("Success!\n");
				break;
			}
			if (fr_completed > stop_thr || sucrate_dif < sucrate_dif_thr)
			{
				if (fr_completed > stop_thr)
				{
					printf("Fraction %f is reached, thr stop %f came\n", fr_completed, stop_thr);
				}
				if (sucrate_dif < sucrate_dif_thr)
				{
					printf("SucRateDif %f is reached, SucRate thr %f came\n", sucrate_dif, sucrate_dif_thr);
				}
				break;
			}
			if (attempt >= nseqb_max)
			{
				printf("Upper limit %d of attempts\n", nseqb_max);
				break;
			}
			if (found_backs == nseqb)
			{
				printf("All %d sequences found\n", found_backs);
				break;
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
		FILE* out_log;
		if ((out_log = fopen(file_log, "at")) == NULL)
		{
			fprintf(out_log, "Input file %s can't be opened!\n", file_log);
			exit(1);
		}
		fprintf(out_log, "Calculations are completed. Required %d / at least 1 genome sequences are found for %d / %d input sequences\n", height, perfect, notzero);
		//fprintf(out_log, "\n");
		fclose(out_log);
	}
	//qsort((void*)(&sele[0]), pr_tot, sizeof(sele[0]), compare_num);
	for (i = 0; i < n_chr; i++)fclose(in_seq[i]);
	fclose(out_fas);
	fclose(out_bed);	
	int success = 0, no_success = 0;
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
	int ista_d = 0, iend_d = NBIN - 1;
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
	fprintf(outd, "Dincucleotide odd ratios: Foreground set vs. Background set\n\tForeground\n");
	{		
		for (k = 0; k < TEN; k++)
		{
			fprintf(outd, "%s", dinu[k]);
			//for (i = 0; i < ista_d; i++)fprintf(outd, "\t");
			for (i = ista_d; i <= iend_d; i++)fprintf(outd, "\t%f", fr_all_ford[k][i]);
			//for (i = iend_d + 1; i < NBIN; i++)fprintf(outd, "\t");
			fprintf(outd, "\n");
		}
		fprintf(outd, "\tBackground\n");
		for (k = 0; k < TEN; k++)
		{
			fprintf(outd, "%s", dinu[k]);
			//for (i = 0; i < ista_d; i++)fprintf(outd, "\t");
			for (i = ista_d; i <= iend_d; i++)fprintf(outd, "\t%f", fr_all_backd[k][i]);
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