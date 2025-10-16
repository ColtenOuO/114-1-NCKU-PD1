#!/bin/bash

# Color definition
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
MAGENTA='\033[0;35m'
BOLD='\033[1m'
NC='\033[0m' # No Color

# Test case directory
TESTCASE_DIR="/share/HW3_TC/testcase"

# User's HW3 directory
USER_HW3_DIR="$HOME/HW3"

echo -e "${CYAN}${BOLD}"
echo "============================================================"
echo "           Homework 3 Judge System"
echo "============================================================"
echo -e "${NC}\n"

echo -e "${BLUE}User: ${BOLD}$USER${NC}"
echo -e "${BLUE}Working Directory: ${BOLD}$USER_HW3_DIR${NC}\n"

# Check if HW3 directory exists
if [ ! -d "$USER_HW3_DIR" ]; then
    echo -e "${RED}${BOLD}✗ Error: Directory $USER_HW3_DIR does not exist${NC}"
    echo -e "${YELLOW}Please create the directory and place your main.c inside.${NC}\n"
    exit 1
fi

# Change to HW3 directory
cd "$USER_HW3_DIR" || {
    echo -e "${RED}${BOLD}✗ Error: Cannot access directory $USER_HW3_DIR${NC}\n"
    exit 1
}

# Check for main.c
if [ ! -f "main.c" ]; then
    echo -e "${RED}${BOLD}✗ Error: main.c not found in $USER_HW3_DIR${NC}"
    echo -e "${YELLOW}Please make sure main.c exists in your HW3 directory.${NC}\n"
    exit 1
fi

echo -e "${YELLOW}Found main.c, start compiling...${NC}"
echo -e "${BLUE}    Source File: main.c${NC}"

gcc -o program main.c -lm -std=c11 -Wall
if [ $? -ne 0 ]; then
    echo -e "${RED}${BOLD}✗ Compile Error${NC}\n"
    exit 1
fi

echo -e "${GREEN}${BOLD}✓ Compile Success${NC}\n"
EXECUTABLE="./program"

# Check if test case directory exists
if [ ! -d "$TESTCASE_DIR" ]; then
    echo -e "${RED}${BOLD}✗ Error: Test case directory $TESTCASE_DIR not found${NC}"
    echo -e "${YELLOW}Please contact the administrator.${NC}\n"
    rm -f program
    exit 1
fi

# Execute test
echo -e "${CYAN}${BOLD}------------------------------------------------------------${NC}\n"
echo -e "${BOLD}Start Testing${NC}\n"

PASSED=0
FAILED=0
TOTAL=0
declare -a TEST_RESULTS

col_width=18

# Table title
echo "+--------------------+--------------------+--------------------+--------------------+"
printf "| %-18s | %-18s | %-18s | %-18s |\n" "Test Case" "Test Type" "Result" "Time (s)"
echo "+--------------------+--------------------+--------------------+--------------------+"

# Traverse all .in files (sorted)
for input_file in $(ls "$TESTCASE_DIR"/*.in | sort); do
    if [ -f "$input_file" ]; then
        test_name=$(basename "$input_file" .in)
        output_file="$TESTCASE_DIR/$test_name.ans"
        
        if [ ! -f "$output_file" ]; then
            continue
        fi
        
        TOTAL=$((TOTAL + 1))
        
        start_time=$(date +%s.%N)
        timeout 0.5s $EXECUTABLE < "$input_file" > temp_output.txt 2>&1
        exit_code=$?
        end_time=$(date +%s.%N)
        execution_time=$(echo "$end_time - $start_time" | bc)
        
        if [ $exit_code -eq 124 ]; then
            result="TIMEOUT"
            FAILED=$((FAILED + 1))
            TEST_RESULTS+=("$test_name|TIMEOUT")
        elif [ $exit_code -ne 0 ]; then
            result="ERROR"
            FAILED=$((FAILED + 1))
            TEST_RESULTS+=("$test_name|ERROR")
        else
            diff -wB temp_output.txt "$output_file" > /dev/null 2>&1
            if [ $? -eq 0 ]; then
                result="PASS"
                PASSED=$((PASSED + 1))
                TEST_RESULTS+=("$test_name|PASS")
            else
                result="FAIL"
                FAILED=$((FAILED + 1))
                TEST_RESULTS+=("$test_name|FAIL")
            fi
        fi

        # Show test result row
        case $result in
            PASS)
                printf "| %-18s | %-18s | ${GREEN}%-18s${NC} | %-18s |\n" "$test_name" "$test_name" "Correct" "$execution_time"
                ;;
            FAIL)
                printf "| %-18s | %-18s | ${RED}%-18s${NC} | %-18s |\n" "$test_name" "$test_name" "Incorrect" "$execution_time"
                ;;
            ERROR)
                printf "| %-18s | %-18s | ${RED}%-18s${NC} | %-18s |\n" "$test_name" "$test_name" "Error" "$execution_time"
                ;;
            TIMEOUT)
                printf "| %-18s | %-18s | ${RED}%-18s${NC} | %-18s |\n" "$test_name" "$test_name" "Timeout" ">0.5"
                ;;
        esac
    fi
done

echo "+--------------------+--------------------+--------------------+--------------------+"
echo

# Check if any test was executed
if [ $TOTAL -eq 0 ]; then
    echo -e "${YELLOW}${BOLD}⚠ Warning: No test cases found in $TESTCASE_DIR${NC}\n"
    rm -f program
    exit 1
fi

# Show failed test details
if [ $FAILED -gt 0 ]; then
    echo -e "${YELLOW}${BOLD}------------------------------------------------------------${NC}"
    echo -e "${YELLOW}${BOLD}Failed Test Details:${NC}\n"
    
    for result_entry in "${TEST_RESULTS[@]}"; do
        test_name=$(echo "$result_entry" | cut -d'|' -f1)
        status=$(echo "$result_entry" | cut -d'|' -f2)
        
        if [ "$status" != "PASS" ]; then
            echo -e "${RED}${BOLD}▸ $test_name${NC}"
            input_file="$TESTCASE_DIR/$test_name.in"
            output_file="$TESTCASE_DIR/$test_name.ans"
            
            timeout 0.5s $EXECUTABLE < "$input_file" > temp_output.txt 2>&1
            
            echo -e "${BLUE}  Expected Output:${NC}"
            head -8 "$output_file" | sed 's/^/    /'
            if [ $(wc -l < "$output_file") -gt 8 ]; then
                echo -e "    ${BLUE}... (Total $(wc -l < "$output_file") lines)${NC}"
            fi
            
            echo -e "${MAGENTA}  Actual Output:${NC}"
            head -8 temp_output.txt | sed 's/^/    /'
            if [ $(wc -l < temp_output.txt) -gt 8 ]; then
                echo -e "    ${MAGENTA}... (Total $(wc -l < temp_output.txt) lines)${NC}"
            fi
            echo ""
        fi
    done
fi

rm -f temp_output.txt

# Show test result summary
echo -e "${CYAN}${BOLD}------------------------------------------------------------${NC}"
echo -e "${BOLD}Test Result Summary${NC}\n"

if [ $TOTAL -gt 0 ]; then
    PASS_RATE=$((PASSED * 100 / TOTAL))
else
    PASS_RATE=0
fi

echo -e "  Total Test Cases: ${BOLD}$TOTAL${NC}"
echo -e "  ${GREEN}✓ Pass: $PASSED${NC}"
echo -e "  ${RED}✗ Fail: $FAILED${NC}"
echo -e "  Pass Rate: ${BOLD}$PASS_RATE%${NC}"
echo -e "${CYAN}${BOLD}------------------------------------------------------------${NC}"

# Clean up
rm -f program

if [ $FAILED -eq 0 ]; then
    echo -e "${GREEN}${BOLD}============================================================${NC}"
    echo -e "${GREEN}${BOLD} Congratulations! All tests passed! ${NC}"
    echo -e "${GREEN}${BOLD}============================================================${NC}\n"
    exit 0
else
    echo -e "${RED}${BOLD}============================================================${NC}"
    echo -e "${RED}${BOLD} Some tests failed ${NC}"
    echo -e "${RED}${BOLD}============================================================${NC}\n"
    exit 1
fi