#!/bin/bash

GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m'

BINARY="./build/libs/cli/no_sql_dbms"
DB_NAME="./build/test_complex_db"

rm -rf $DB_NAME

echo -e "${YELLOW}=== Starting Comprehensive DBMS Tests ===${NC}\n"

run_cmd() {
    local DESC=$1
    local CMD_ARGS=$2
    echo -e "${YELLOW}[TASK] ${DESC}${NC}"
    echo -e "Command: ${BINARY} ${DB_NAME} ${CMD_ARGS}"
    
    RAW_OUT=$(eval "${BINARY} ${DB_NAME} ${CMD_ARGS}" 2>&1)
    EXIT_CODE=$?
    
    echo -e "Output: ${RAW_OUT}"

    if [ $EXIT_CODE -ne 0 ]; then
        echo -e "${RED}[FAIL] Command exited with error code ${EXIT_CODE}${NC}"
        exit 1
    fi
    
    return $EXIT_CODE
}

assert_contains() {
    if [[ $RAW_OUT == *"$1"* ]]; then
        echo -e "${GREEN}[PASS] Found: $1${NC}\n"
    else
        echo -e "${RED}[FAIL] Expected to find: $1${NC}\n"
        echo -e "${RED}Full output was: ${RAW_OUT}${NC}"
        exit 1
    fi
}

assert_not_contains() {
    if [[ $RAW_OUT != *"$1"* ]]; then
        echo -e "${GREEN}[PASS] Correctly excluded: $1${NC}\n"
    else
        echo -e "${RED}[FAIL] Should not have found: $1${NC}\n"
        exit 1
    fi
}

# --- НАЧАЛО ТЕСТОВ ---

# 1. Вставка данных
run_cmd "Inserting initial data" "insert '{\"name\": \"Alice\", \"age\": 25, \"tags\": [\"c++\", \"db\"], \"city\": \"London\"}'"
run_cmd "Inserting Bob" "insert '{\"name\": \"Bob\", \"age\": 30, \"city\": \"Paris\"}'"
run_cmd "Inserting Charlie" "insert '{\"name\": \"Charlie\", \"age\": 20, \"city\": \"Berlin\"}'"

# 2. Тест $eq (неявный)
run_cmd "Testing \$eq (Implicit)" "find '{\"name\": \"Alice\"}'"
assert_contains "Alice"

# 3. Тест $gt
run_cmd "Testing \$gt (age > 22)" "find '{\"age\": {\"\$gt\": 22}}'"
assert_contains "Alice"
assert_contains "Bob"
assert_not_contains "Charlie"

# 4. Тест $lt
run_cmd "Testing \$lt (age < 22)" "find '{\"age\": {\"\$lt\": 22}}'"
assert_contains "Charlie"
assert_not_contains "Bob"

# 5. Тест $in
run_cmd "Testing \$in (city in [Paris, Berlin])" "find '{\"city\": {\"\$in\": [\"Paris\", \"Berlin\"]}}'"
assert_contains "Bob"
assert_contains "Charlie"
assert_not_contains "Alice"

# 6. Тест $like
run_cmd "Testing \$like (name starts with Ali%)" "find '{\"name\": {\"\$like\": \"Ali%\"}}'"
assert_contains "Alice"
assert_not_contains "Bob"

run_cmd "Testing \$like (city with _aris)" "find '{\"city\": {\"\$like\": \"_aris\"}}'"
assert_contains "Paris"

# 7. Тест $and (явный и неявный)
run_cmd "Testing implicit AND (age > 18 AND city is London)" "find '{\"age\": {\"\$gt\": 18}, \"city\": \"London\"}'"
assert_contains "Alice"
assert_not_contains "Bob"

# 8. Тест $or
run_cmd "Testing \$or (age 20 OR age 30)" "find '{\"\$or\": [{\"age\": 20}, {\"age\": 30}]}'"
assert_contains "Charlie"
assert_contains "Bob"
assert_not_contains "Alice"

# 9. Удаление по условию
run_cmd "Deleting people from Paris" "delete '{\"city\": \"Paris\"}'"
assert_contains "1"

run_cmd "Verifying Bob is gone" "find '{\"name\": \"Bob\"}'"
assert_contains "[]"

echo -e "${GREEN}=== ALL TESTS PASSED SUCCESSFULLY ===${NC}"