#!/bin/bash
GREEN='\033[0;32m'; RED='\033[0;31m'; NC='\033[0m'
PASSED=0; FAILED=0

echo "Line1" > t1.txt
echo "" > t2.txt
echo "Line3" >> t2.txt
echo "" >> t2.txt
echo "" >> t2.txt
echo "Line6" >> t2.txt

run_test() {
    ./s21_cat $2 $3 > my.txt 2>/dev/null
    cat $2 $3 > orig.txt 2>/dev/null
    if diff -q my.txt orig.txt > /dev/null 2>&1; then
        echo -e "${GREEN}✓ PASS${NC}: $1"
        ((PASSED++))
    else
        echo -e "${RED}✗ FAIL${NC}: $1"
        ((FAILED++))
    fi
}

run_test "No flags" "" "t1.txt"
run_test "-n flag" "-n" "t2.txt"
run_test "-b flag" "-b" "t2.txt"
run_test "-s flag" "-s" "t2.txt"

rm -f t1.txt t2.txt my.txt orig.txt
echo "=== RESULTS: $PASSED passed, $FAILED failed ==="
exit $FAILED