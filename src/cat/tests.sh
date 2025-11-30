#!/usr/bin/env bash

S21_CAT="./s21_cat"
CAT="cat"
TESTS_DIR="./tests"
LOG="s21_cat_test.log"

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
    local files="$2"
    local desc="$3"

    local cmd_s21="$S21_CAT $flags $files"
    local cmd_sys="$CAT $flags $files"

    $cmd_s21 > s21_output.txt 2>&1
    local ret_s21=$?

    $cmd_sys > sys_output.txt 2>&1
    local ret_sys=$?

    if diff -q s21_output.txt sys_output.txt > /dev/null && [ "$ret_s21" -eq "$ret_sys" ]; then
        echo -e "${GREEN}PASS${RESET} $desc"
        echo "PASS: $cmd_s21" >> "$LOG"
        ((SUCCESS++))
    else
        echo -e "${RED}FAIL${RESET} $desc"
        echo "=========================================" >> "$LOG"
        echo "FAIL: $cmd_s21" >> "$LOG"
        echo "----- Ожидалось (cat) -----" >> "$LOG"
        cat sys_output.txt >> "$LOG"
        echo "----- Получено (s21_cat) -----" >> "$LOG"
        cat s21_output.txt >> "$LOG"
        echo "Коды возврата: s21_cat=$ret_s21  cat=$ret_sys" >> "$LOG"
        echo "-----------------------------------------" >> "$LOG"
        ((FAIL++))
    fi

    rm -f s21_output.txt sys_output.txt
}

echo "Запуск тестов для s21_cat"
echo "Тестовые файлы: $TESTS_DIR"
echo

runtest "" "$TESTS_DIR/test2.txt" "01. Простой вывод"
runtest "-n" "$TESTS_DIR/test2.txt" "02. Флаг -n"
runtest "-b" "$TESTS_DIR/test2.txt" "03. Флаг -b (перебивает -n)"
runtest "-s" "$TESTS_DIR/test2.txt" "04. Флаг -s"
runtest "-e" "$TESTS_DIR/test4.txt" "05. Флаг -e"
runtest "-E" "$TESTS_DIR/test2.txt" "06. Флаг -E"
runtest "-t" "$TESTS_DIR/test4.txt" "07. Флаг -t"
runtest "-T" "$TESTS_DIR/test4.txt" "08. Флаг -T"
runtest "-v" "$TESTS_DIR/test4.txt" "09. Флаг -v"

runtest "-ben" "$TESTS_DIR/test2.txt" "10. -b -e -n (b должен перебить n)"
runtest "-s -n" "$TESTS_DIR/test2.txt" "11. -s -n"
runtest "-n -E -T" "$TESTS_DIR/test2.txt" "12. -n -E -T"
runtest "-v -t" "$TESTS_DIR/test4.txt" "13. -v -t (дублирование v не ломает)"
runtest "-vet" "$TESTS_DIR/test4.txt" "14. -v -e -t"

runtest "-n" "$TESTS_DIR/test2.txt $TESTS_DIR/test4.txt" "15. Несколько файлов + -n"
runtest "" "$TESTS_DIR/test1.txt" "16. Пустой файл"
runtest "-s" "$TESTS_DIR/test3.txt" "17. Только пустые строки + -s"

echo
echo -e "Успешно: ${GREEN}$SUCCESS${RESET}  |  Провалено: ${RED}$FAIL${RESET}  |  Всего: $TOTAL"
if [ $FAIL -eq 0 ]; then
    echo -e "${GREEN}Все тесты прошли успешно! s21_cat готов к сдаче!${RESET}"
else
    echo -e "${RED}Log file: $LOG ${RESET}"
fi

exit $FAIL