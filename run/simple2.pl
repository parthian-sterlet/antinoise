#!/usr/bin/perl
use 5.8.1; use strict; use warnings;

my ($cmd, $path_exe, $path_in, $path_bed, $path_out, $chipseq_file, $bed_or_fasta, $len_back, $genome, $gb_fold, $gb_limit, $len_back, $gb_att_per_one, $din_type, $gb_mono, $gb_done, $gp_mah);
my ($bedext, $faext, $backext, $gb_ext1, $gb_ext2, $gb_ext3, $bederr, $chipseq_file_old, $chipseq_file_new);

if(scalar(@ARGV)==0){ die "Wrong arguments!";}

$path_exe=           $ARGV[0]; # char, path to executable: fasta_muliplefiles.exe, bed_chr_separation.exe, background_genome_mono.exe, fasta_to_plain0.exe, longext_many.exe, bed_chr_mask.exe, bed_sort.exe
$path_in=            $ARGV[1]; # char, reference genome in FASTA format, respective genome in PLAIN format also will be there
$path_bed=           $ARGV[2]; # char, path for whitelisted/blacklisted BED, ChIP-seq BED
$path_out=           $ARGV[3]; # char, output path, place balacklist file there, masked genome also will be there
$chipseq_file=       $ARGV[4]; # char, FASTA or BED file tested, without extention ".bed"
$bed_or_fasta=       $ARGV[5]; # char, chipseq file extention: ".bed" = BED file, otherwise ".fa" or ".seq" = FASTA file
$genome=             $ARGV[6]; # char, genome, hg38 mm10 rn6 zf11 dm6 ce235 sc64 sch294 at10 gm21 zm73 mp61
$gb_fold=            $ARGV[7]; # int, number of found background sequences per one foreground sequence, (default value 5)
$gb_limit=           $ARGV[8]; # int, number of attempts per one sequence (default value 20000)
$len_back=           $ARGV[9]; # int, 0 means exact correspondence between forground and background, any other value greater than zero will set the length of sequences in the background set
$gb_att_per_one=     $ARGV[10];# int, no. of attempts to check success rate of found sequences. It is used to calculate SuccessRate  = (found_seq - found_seq_pre) / (attempts - attempts_pre)
$din_type=           $ARGV[11];# int, type of dinucleotide statistics, allowed values of 1, 4 and 10 respect {CG}, {CG,GC,AT,TA}, {all ten}
$gb_mono=            $ARGV[12]; # double, deviation of the G/C nucleotide content of a background sequence from that for a foreground sequence, (default value 0.01)
$gb_done=            $ARGV[13]; # double, fraction of completely processed input sequences allowing to stop calculations (default value 0.99)
$gb_mah=             $ARGV[14]; # double, maximal percentiile fraction of Mahalanobis Distnace distribution for positive sequences from their average (default value 0.99)

$bedext = ".bed", $faext = ".fa", $backext = "_gb", $gb_ext1 = ".outm", $gb_ext2 = ".outd", $gb_ext3 = ".outlog", $bederr = "bed_errors.txt";

$chipseq_file_old = $path_bed . $chipseq_file;
$chipseq_file_old = $chipseq_file_old . $bed_or_fasta;
$chipseq_file_new = $path_out . $chipseq_file;
$chipseq_file_new = $chipseq_file_new . $bed_or_fasta;

if ( -d "$path_out"){
    print "Directory already exist.\n";
}
else{
   mkdir($path_out)
   or die("Can't create directory \"$path_out\": $!\n");
}

$cmd= "cp $chipseq_file_old $chipseq_file_new";
print "$cmd\n";
system $cmd;

if($bed_or_fasta eq $bedext){
$cmd= "$path_exe/longext_many.exe ${path_in} ${path_out}${chipseq_file}${bedext} ${path_out}${chipseq_file}${faext} 0 0 3000 ${genome} ${path_out}${bederr}";
print "$cmd\n";
system $cmd;
}

else{
$faext = $bed_or_fasta;
}

$cmd= "$path_exe/background_genome_md.exe ${path_in} ${path_out}${chipseq_file}${faext} ${path_out}${chipseq_file}${backext} ${genome} ${gb_fold} ${gb_limit} ${len_back} ${gb_att_per_one} ${din_type} ${gb_mono} ${gb_done} ${gb_mah} ${path_out}${chipseq_file}${gb_ext1} ${path_out}${chipseq_file}${gb_ext2} ${path_out}${chipseq_file}${gb_ext3}";
print "$cmd\n";
system $cmd;

#Sintax background_genome_md.exe: 1 path_genome 2file in_fa, 3file out_fa 4char genome (hg38 mm10 rn6 zf11 dm6 ce235 sc64 sch294 at10 gm21 zm73 mp61) 5int height 6int max no. of attempts per one sequence
#7int sequence_length (the same OR (>0 && <3000) 8int big_step max number of attepmts without success 9#dinucleotide types {1CG 4AT,TA,CG,GC 10All10}");
#10double mono_precision 11double stop_fraction 12double fraction of distribution(positive sequences) ");
#13,14file_out (mono-, di-) x (forground_vs_background, statistics) 15file_out log");


