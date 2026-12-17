#!/usr/bin/perl
use 5.8.1; use strict; use warnings; 

my ($cmd, $path_exe, $path_in, $path_bed, $path_out, $genome_fa, $prepare_genome, $bed_list_file, $black_or_white, $check_overlap, $bed_chipseq_file, $genome, $gb_fold, $gb_limit, $len_back, $gb_att_per_one, $din_type, $gb_mono, $gb_done, $gb_mah);
my ($bedext, $faext, $chr, $backext, $noovext, $bederr, $gb_ext1, $gb_ext2, $gb_ext3);
my ($file_overlap_sta, $bed_list_file_sorted, $bed_list_file_old, $bed_list_file_new, $bed_chipseq_file_old, $bed_chipseq_file_new, $bed_list_file_sorted_no_over);

if(scalar(@ARGV)==0){ die "Wrong arguments!";}

$path_exe=           $ARGV[0]; # path to executable: fasta_muliplefiles.exe, bed_chr_separation.exe, background_genome_mono.exe, fasta_to_plain0.exe, longext_many.exe, bed_chr_mask.exe, bed_sort.exe
$path_in=            $ARGV[1]; # reference genome in FASTA format, respective genome in PLAIN format also will be there
$path_bed=           $ARGV[2]; # path for whitelisted/blacklisted BED, ChIP-seq BED
$path_out=           $ARGV[3]; # output path, masked genome also will be there
$genome_fa=          $ARGV[4]; # reference genome in FASTA format, should be placed in the folder $path_in (see below), e.g. Homo_sapiens.GRCh38.dna.primary_assembly.fa from https://ftp.ensembl.org/pub/release-110/fasta/homo_sapiens/dna/Homo_sapiens.GRCh38.dna.primary_assembly.fa.gz
$prepare_genome=     $ARGV[5]; # 1 = start from the reference genome in FASTA, 0 = genome is already done in PLAIN format
$bed_list_file=      $ARGV[6]; # BED file, blacklisted or whitellisted regions
$black_or_white=     $ARGV[7]; # -1 = blacklist, 1 = whitelist
$check_overlap=      $ARGV[8]; # check self-overlaps in blacklist or whitelist files
$bed_chipseq_file=   $ARGV[9]; # BED file tested, without extention ".bed"
$genome=             $ARGV[10]; # genome, hg38 mm10 rn6 zf11 dm6 ce235 sc64 sch294 at10 gm21 zm73 mp61
$gb_fold=            $ARGV[11]; # int, number of found background sequences per one foreground sequence, (default value 5)
$gb_limit=           $ARGV[12];# int, total number of attempts per one sequence (default value 20000)
$len_back=           $ARGV[13]; # int, 0 means exact correspondence between forground and background, ny other value greater than zero will set the length of sequences in the background set 
$gb_att_per_one=     $ARGV[14];# int, no. of attempts to check success rate of found sequences. It is used to calculate SuccessRate  = (found_seq - found_seq_pre) / (attempts - attempts_pre)
$din_type=           $ARGV[15];# int, type of dinucleotide statistics, allowed values of 1, 4 and 10 respect {CG}, {CG,GC,AT,TA}, {all ten}$gb_done=            $ARGV[15];# the fraction of completely processed input sequences allowing to stop calculations (default value 0.99)
$gb_mono=            $ARGV[16]; # double, G/C percent precision, default 0.01
$gb_done=            $ARGV[17]; # double, fraction of completely processed input sequences allowing to stop calculations (default value 0.99)
$gb_mah=             $ARGV[18]; # double, maximal percentiile fraction of Mahalanobis Distnace distribution for positive sequences from their average (default value 0.99)

$bedext = ".bed", $faext = ".fa", $chr = "chr", $backext = "_gb", $noovext = "_no_over_", $bederr = "bed_errors.txt", $gb_ext1 = ".outm", $gb_ext2 = ".outd", $gb_ext3 = ".outlog";
$file_overlap_sta = "area_self_overlap.txt";

if($black_or_white == 1){
$bed_list_file_sorted = "whitelist_sorted";
}
else{
$bed_list_file_sorted = "blacklist_sorted";
}

$bed_list_file_old =  $path_bed . $bed_list_file;
$bed_list_file_new =  $path_out . $bed_list_file;

$bed_chipseq_file_old = $path_bed . $bed_chipseq_file;
$bed_chipseq_file_old = $bed_chipseq_file_old . $bedext;
$bed_chipseq_file_new = $path_out . $bed_chipseq_file;
$bed_chipseq_file_new = $bed_chipseq_file_new . $bedext;

if ( -d "$path_out"){
    print "Directory already exist.\n";
}
else{
   mkdir($path_out)
   or die("Can't create directory \"$path_out\": $!\n");
}

if($prepare_genome == 1){

$cmd= "$path_exe/fasta_muliplefiles.exe ${path_in}${genome_fa} ${path_in}${chr} 0 .fa";
print "$cmd\n";
system $cmd;

$cmd= "$path_exe/fasta_to_plain0.exe ${path_in} ${genome}";
print "$cmd\n";
system $cmd;

}

$cmd= "cp $bed_list_file_old $bed_list_file_new";
print "$cmd\n";
system $cmd;

$cmd= "cp $bed_chipseq_file_old $bed_chipseq_file_new";
print "$cmd\n";
system $cmd;

$cmd= "$path_exe/bed_sort.exe ${path_out}${bed_list_file} ${path_out}${bed_list_file_sorted}${bedext} ${genome}";
print "$cmd\n";
system $cmd;

$cmd= "$path_exe/bed_chr_separation.exe ${path_out}${bed_list_file_sorted}${bedext} ${path_out}${bed_list_file_sorted} ${genome}";
print "$cmd\n";
system $cmd;

if($check_overlap == 1)
{
$bed_list_file_sorted_no_over = $bed_list_file_sorted . $noovext;
$cmd= "$path_exe/area_self_overlap.exe ${path_out}${bed_list_file_sorted} ${path_out}${bed_list_file_sorted_no_over} ${genome} ${path_out}${file_overlap_sta}";
print "$cmd\n";
system $cmd;

}

else{

$bed_list_file_sorted_no_over = $bed_list_file_sorted;

}

$cmd= "$path_exe/bed_chr_mask.exe ${path_in} ${path_out} ${bed_list_file_sorted_no_over} ${chr} ${chr} ${black_or_white} ${genome}";
print "$cmd\n";
system $cmd;

$cmd= "$path_exe/longext_many.exe ${path_in} ${path_out}${bed_chipseq_file}${bedext} ${path_out}${bed_chipseq_file}${faext} 0 0 3000 ${genome} ${path_out}${bederr}";
print "$cmd\n";
system $cmd;

$cmd= "$path_exe/background_genome_md.exe ${path_out} ${path_out}${bed_chipseq_file}${faext} ${path_out}${bed_chipseq_file}${backext} ${genome} ${gb_fold} ${gb_limit} ${len_back} ${gb_att_per_one} ${din_type} ${gb_mono} ${gb_done} ${gb_mah} ${path_out}${bed_chipseq_file}${gb_ext1} ${path_out}${bed_chipseq_file}${gb_ext2} ${path_out}${bed_chipseq_file}${gb_ext3}";
print "$cmd\n";
system $cmd; 

#Sintax: 1 path_genome 2file in_fa, 3file out_fa 4char genome (hg38 mm10 etc.) 5int height 6int max no. of attempts per one sequence");		
#7int sequence_length (the same OR (>0 && <3000) 8int big_step max number of attepmts without success 9#dinucleotide types {1CG 4AT,TA,CG,GC 10All10}
#10double mono_precision 11double stop_fraction 12double fraction of distribution(positive sequences) ");
#13,14file_out (mono-, di-) x (forground_vs_background, statistics) 15file_out log");

