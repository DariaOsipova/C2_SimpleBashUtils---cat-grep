#!/bin/bash
GREEN='\033[0;32m'; RED='\033[0;31m'; NC='\033[0m'
PASSED=0; FAILED=0

echo "Hello World" > t1.txt
echo "Hello hello HELLO" > t2.txt

run_test() {
    ./s21_grep $2 "$3" $4 > my.txt 2>/dev/null
    grep $2 "$3" $4 > orig.txt 2>/dev/null
    if diff -q my.txt orig.txt > /dev/null 2>&1; then
        echo -e "${GREEN}✓ PASS${NC}: $1"
        ((PASSED++))
    else
        echo -e "${RED}✗ FAIL${NC}: $1"
        ((FAILED++))
    fi
}

run_test "Basic search" "" "Hello" "t1.txt"
run_test "-i flag" "-i" "hello" "t1.txt"
run_test "-v flag" "-v" "Hello" "t1.txt"
run_test "-c flag" "-c" "Hello" "t2.txt"
run_test "-n flag" "-n" "Hello" "t2.txt"

rm -f t1.txt t2.txt my.txt orig.txt
echo "=== RESULTS: $PASSED passed, $FAILED failed ==="
exit $FAILED