#!/usr/bin/env bash
set -eu
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o build/app

count=0
for input in tests/input*.txt; do
    n=${input#tests/input}
    n=${n%.txt}
    ./build/app < "$input" > "build/actual$n.txt"
    diff -u "tests/expected$n.txt" "build/actual$n.txt"
    echo "Test $n passed"
    count=$((count + 1))
done

if [ "$count" -eq 0 ]; then
    echo "No tests found" >&2
    exit 1
fi
echo "All acceptance tests passed ($count tests)"
