#!/bin/sh

chmod a+x simple1.pl
chmod a+x simple2.pl
chmod a+x command_line_simple1
chmod a+x command_line_simple2
chmod a+x mask1.pl
chmod a+x no_mask1.pl
chmod a+x command_line_no_mask1
chmod a+x command_line_blacklisted1
chmod a+x command_line_whitelisted1
chmod a+x mask2.pl
chmod a+x no_mask2.pl
chmod a+x command_line_no_mask2
chmod a+x command_line_blacklisted2
chmod a+x command_line_whitelisted2

g++ -o area_self_overlap.exe ../src/area_self_overlap.cpp
g++ -o background_genome_mono.exe ../src/background_genome_mono.cpp
g++ -o background_genome_md.exe ../src/background_genome_md.cpp
g++ -o bed_chr_mask.exe ../src/bed_chr_mask.cpp
g++ -o bed_chr_separation.exe ../src/bed_chr_separation.cpp
g++ -o bed_sort.exe ../src/bed_sort.cpp
g++ -o fasta_muliplefiles.exe ../src/fasta_muliplefiles.cpp
g++ -o fasta_to_plain0.exe ../src/fasta_to_plain0.cpp
g++ -o longext_many.exe ../src/longext_many.cpp
g++ -o mix0.exe ../src/mix0.cpp

chmod a+x area_self_overlap.exe
chmod a+x background_genome_mono.exe
chmod a+x background_genome_md.exe
chmod a+x bed_chr_mask.exe
chmod a+x bed_chr_separation.exe
chmod a+x bed_sort.exe
chmod a+x fasta_muliplefiles.exe
chmod a+x fasta_to_plain0.exe
chmod a+x longext_many.exe
chmod a+x mix0.exe

chmod a+x ../bin/linux/area_self_overlap.exe
chmod a+x ../bin/linux/background_genome_mono.exe
chmod a+x ../bin/linux/background_genome_md.exe
chmod a+x ../bin/linux/bed_chr_mask.exe
chmod a+x ../bin/linux/bed_chr_separation.exe
chmod a+x ../bin/linux/bed_sort.exe
chmod a+x ../bin/linux/fasta_muliplefiles.exe
chmod a+x ../bin/linux/fasta_to_plain0.exe
chmod a+x ../bin/linux/longext_many.exe
chmod a+x ../bin/linux/mix0.exe
