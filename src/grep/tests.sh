#!/usr/bin/env bash

S21_GREP="./s21_grep"
GREP="grep"
TESTS_DIR="./tests"
LOG="s21_grep_test.log"

GREEN="\033[32m"
RED="\033[31m"
RESET="\033[0m"

SUCCESS=0
FAIL=0
TOTAL=0

> "$LOG"

runtest() {
    ((TOTAL++))

    local flags="$1"
    local pattern="$2"
    local files="$3"
    local desc="$4"

    local cmd_s21="$S21_GREP $flags $pattern $files"
    local cmd_sys="$GREP $flags $pattern $files"

    $cmd_s21 > s21_output.txt 2>&1
    local ret_s21=$?

    $cmd_sys > sys_output.txt 2>&1
    local ret_sys=$?

    if diff -q s21_output.txt sys_output.txt > /dev/null && [ "$ret_s21" -eq "$ret_sys" ]; then
        echo -e "> ${GREEN}PASS${RESET} $desc"
        echo "PASS: $cmd_s21" >> "$LOG"
        ((SUCCESS++))
    else
        echo -e "> ${RED}FAIL${RESET} $desc"
        echo "=========================================" >> "$LOG"
        echo "FAIL: $cmd_s21" >> "$LOG"
        echo "----- Ожидалось (grep) -----" >> "$LOG"
        cat sys_output.txt >> "$LOG"
        echo "----- Получено (s21_grep) -----" >> "$LOG"
        cat s21_output.txt >> "$LOG"
        echo "Коды возврата: s21_grep=$ret_s21  grep=$ret_sys" >> "$LOG"
        echo "-----------------------------------------" >> "$LOG"
        ((FAIL++))
    fi

    rm -f s21_output.txt sys_output.txt
}

echo "Запуск тестов s21_grep"
echo

runtest "" "pet" "$TESTS_DIR/test1.txt" "01. Простой поиск (pet)"
runtest "-e" "horse" "$TESTS_DIR/test1.txt" "02. Флаг -e"
runtest "-e apple -e banana" "" "$TESTS_DIR/test2.txt" "03. Несколько -e"
runtest "-i" "apple" "$TESTS_DIR/test2.txt" "04. Флаг -i (игнор регистра)"
runtest "-v" "apple" "$TESTS_DIR/test2.txt" "05. Флаг -v (инверсия)"
runtest "-c" "apple" "$TESTS_DIR/test2.txt" "06. Флаг -c (количество)"
runtest "-l" "apple" "$TESTS_DIR/test1.txt $TESTS_DIR/test2.txt $TESTS_DIR/test4.txt" "07. Флаг -l (имена файлов)"
runtest "-n" "banana" "$TESTS_DIR/test2.txt" "08. Флаг -n (номера строк)"
runtest "-in" "apple" "$TESTS_DIR/test2.txt" "09. Комбинация -i -n"
runtest "-cv" "apple" "$TESTS_DIR/test2.txt" "10. Комбинация -c -v"
runtest "-il" "APPLE" "$TESTS_DIR/test2.txt $TESTS_DIR/test4.txt" "11. Комбинация -i -l"
runtest "" "^apple$" "$TESTS_DIR/test2.txt" "12. Точное совпадение строки"
runtest "-e" "a.*e" "$TESTS_DIR/test2.txt"  "13. Регулярка . и *"
runtest "" "apple" "$TESTS_DIR/test1.txt $TESTS_DIR/test2.txt" "14. Несколько файлов"
runtest "-n" "the" "$TESTS_DIR/test1.txt" "15. Несколько файлов + -n"
runtest "" "test" "non_existent.txt $TESTS_DIR/test1.txt" "16. Несуществующий файл"
runtest "-v -e apple -e banana" "" "$TESTS_DIR/test2.txt" "17. -v + несколько -e"

echo
echo -e "Успешно: ${GREEN}$SUCCESS${RESET}  |  Провалено: ${RED}$FAIL${RESET}  |  Всего: $TOTAL"
if [ $FAIL -eq 0 ]; then
    echo -e "${GREEN}Все тесты прошли успешно!${RESET}"
else
    echo -e "${RED} Log file: $LOG${RESET}"
fi

exit $FAIL