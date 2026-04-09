#include <stdio.h>
#include <stdint.h>
#include "cmd_line.h"

// Sửa hàm test để khớp kiểu int32_t và in ra thông báo
int32_t func_led(uint8_t* arg) {
    printf("  [Execute] Dang bat/tat LED với tham so: %s\n", arg);
    return 0;
}

int32_t func_reset(uint8_t* arg) {
    printf("  [Execute] Dang khoi dong lai he thong...\n");
    return 0;
}

// Khai báo bảng lệnh
cmd_line_t test_table[] = {
    {(const int8_t*)"led",   func_led,   (const int8_t*)"Dieu khien LED"},
    {(const int8_t*)"reset", func_reset, (const int8_t*)"Reset thiet bi"},
    {NULL, NULL, NULL}
};

void run_unit_tests() {
    uint8_t res;

    printf("--- BAT DAU KIEM TRA COMMAND LINE ---\n");

    // Test 1: Lệnh hợp lệ
    printf("Test 1: Goi lenh 'led on'\n");
    res = cmd_line_parser(test_table, (uint8_t*)"led on");
    printf("Result Code: %d (Success = 1)\n\n", res);

    // Test 2: Lệnh không tồn tại
    printf("Test 2: Goi lenh 'hello'\n");
    res = cmd_line_parser(test_table, (uint8_t*)"hello");
    printf("Result Code: %d (Not Found = 2)\n\n", res);

    // Test 3: Lệnh quá dài
    printf("Test 3: Goi lenh qua dai 'this_is_a_very_long_command'\n");
    res = cmd_line_parser(test_table, (uint8_t*)"this_is_a_very_long_command");
    printf("Result Code: %d (Too Long = 3)\n\n", res);

    printf("--- KIEM TRA HOAN TAT ---\n");
}

int main() {
    run_unit_tests();
    return 0;
}