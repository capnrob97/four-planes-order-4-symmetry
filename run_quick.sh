#!/bin/bash
# Reruns every part that takes minutes, from the files in src/ only. Output goes to logs/.
# Needs: g++ with OpenMP, Python 3 with python-sat (pysat) and numpy.
# CORES: how many cores to use (default 2), e.g.  CORES=8 ./run_quick.sh
set -e; cd "$(dirname "$0")"; C=${CORES:-2}; T="taskset -c 0-$((C-1))"
W=$(mktemp -d); cp src/* data/* "$W"/; L=$PWD/logs; mkdir -p "$L"; cd "$W"
for x in plane2 quad lift3 control3 turnall; do g++ -O2 -march=native -fopenmp -o $x $x.cpp; done
g++ -O3 -march=native -fopenmp -o turnall2 turnall2.cpp
sha256sum *.cpp *.py > "$L/sources_used.txt"
# 0. the known 13 x 13 table (three planes of order 3) passes the checker
python3 check.py known13.txt > "$L/check_known13.log"
# 1. SAT, controls with known answers, then orders 7 and 5
for a in "7 3 2 1 3 0 1,2" "13 4 3 1 3 0 2,3,1" "13 4 3 1 3 0 1,2,3" "21 5 2 7 2 0 1,2" \
         "21 5 4 0 7 0 1,2,3,4" "21 5 4 1 5 0 1,2,3,4"; do $T python3 satgen.py $a; done > "$L/sat_orders_7_5.log" 2>&1
# 2. orders 7 and 5 again: list all planes with the symmetry (plane2, step 1 only), then quad
for c in "p7 7,7,7 7 0" "p5 1,5,5,5,5 5 1"; do set -- $c
  timeout 3000 $T ./plane2 $1 21 5 4 $2 --dump dump_$1.txt > "$L/plane2_$1.log" 2>&1 & pid=$!
  until grep -q "STEP1 FINISHED" "$L/plane2_$1.log"; do sleep 5; kill -0 $pid 2>/dev/null || break; done; sleep 5; kill $pid 2>/dev/null || true; wait $pid 2>/dev/null || true
  $T ./quad dump_$1.txt $3 $4 > "$L/quad_$1.log" 2>&1; rm -f dump_$1.txt; done
# 3. order 3, colors kept: lift3 (search) and control3 (count of all planes with this symmetry, against theory)
$T ./lift3 > "$L/lift3.log" 2>&1; $T ./control3 > "$L/control3.log" 2>&1
# 4. order 2, 7 fixed points, two colors swapped: the whole kind in one SAT run
$T python3 sat2all.py > "$L/sat2all.log" 2>&1
# 5. order 3, colors turned, 13 x 13 control (must find the known tables)
$T ./turnall 13 > "$L/turnall_control13.log" 2>&1
echo "QUICK PART DONE $(date)" >> "$L/sources_used.txt"; rm -rf "$W"
