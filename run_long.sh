#!/bin/bash
# Order 3, colors turned: all classes of fourth planes. Resumable: one FINISHED line per part
# in logs/order3_turned/turn_done.txt; run again after a stop. THREADS per part (default 2).
set -e; cd "$(dirname "$0")"; TH=${THREADS:-2}; L=$PWD/logs/order3_turned; mkdir -p "$L"; touch "$L/turn_done.txt"
W=$(mktemp -d); cp src/turnall.cpp src/turnall2.cpp data/norm_21_*.txt "$W"/; cd "$W"
g++ -O2 -march=native -fopenmp -o turnall turnall.cpp; g++ -O3 -march=native -fopenmp -o turnall2 turnall2.cpp
part(){ grep -q "$2 from $3 step $4:" "$L/turn_done.txt" || { ./$1 $2 $3 $4 $TH > "$L/part_$3_$2.log" 2>&1; grep FINISHED "$L/part_$3_$2.log" >> "$L/turn_done.txt"; }; }
for i in $(seq 0 9); do part turnall norm_21_3.txt $i 10; done
for i in $(seq 0 39); do part turnall2 norm_21_0.txt $i 40; done
rm -rf "$W"; grep -c FINISHED "$L/turn_done.txt"
