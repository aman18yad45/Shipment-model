#!/usr/bin/env bash
# Builds, tests and regenerates output/ and evidence/.
set -u
cd "$(dirname "$0")"
mkdir -p build output evidence
: > evidence/test-log.txt
F="-std=c++17 -Wall -Wextra -pedantic -Iinclude"
L="src/Shipment.cpp src/Vehicle.cpp src/CsvLoader.cpp"
g++ $F $L src/main.cpp -o build/shipment_model || exit 1
g++ $F $L tests/tests.cpp -o build/tests || exit 1

run() {  # run <test id> <input> <output>
  { echo "== $1: $2"; build/shipment_model "$2" "$3" 2>&1; echo "exit=$?"; } | tee -a evidence/test-log.txt
}
run T01 data/practice-data.csv output/shipments-validated.csv
run T02 data/synthetic-missing.csv build/t02.csv
run T03 data/synthetic-over-capacity.csv build/t03.csv
build/tests | tee -a evidence/test-log.txt
exit "${PIPESTATUS[0]}"
