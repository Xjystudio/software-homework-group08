#include <stdio.h>
#include <string.h>
#include <limits.h>

#define INPUT_SIZE 256
/* 最长的整数结果是二进制，预留一位存放字符串结束符。 */
#define RESULT_SIZE (sizeof(unsigned long long) * CHAR_BIT + 1)

const char DIGITS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

/* 读取一行。返回 1 表示成功，0 表示输入结束，-1 表示输入过长。 */
int read_line(char text[])
{
    int len, ch;
    fflush(stdout);
    if (fgets(text, INPUT_SIZE, stdin) == NULL)
        return 0;
    len = (int)strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
        return 1;
    }
    ch = getchar();
    if (ch == '\n' || ch == EOF)
        return 1;
    while (ch != '\n' && ch != EOF)
        ch = getchar();
    return -1;
}

/* 从左向右读十进制数，乘以 10 再加上新的一位。 */
int parse_decimal(char text[], unsigned long long *value)
{
    int i, digit;
    *value = 0;
    if (text[0] == '\0')
        return 0;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9')
            return 0;
        digit = text[i] - '0';
        /* 先判断再乘加，防止超过整数类型的最大值。 */
        if (*value > (ULLONG_MAX - digit) / 10)
            return 0;
        *value = *value * 10 + digit;
    }
    return 1;
}

/* 读取目标进制，进制编号必须是 2～36 的十进制整数。 */
int read_base(char prompt[], int *base)
{
    char text[INPUT_SIZE];
    unsigned long long value;
    printf("%s", prompt);
    if (read_line(text) != 1 || !parse_decimal(text, &value) ||
        value < 2 || value > 36)
        return 0;
    *base = (int)value;
    return 1;
}

/* 通用除基取余：按照数值查表，将余数转成 0～9、A～Z。 */
void convert_integer(unsigned long long value, int base, char result[])
{
    int remainder[RESULT_SIZE];
    unsigned long long quotient;
    int count = 0, i;

    printf("\n除 %d 取余步骤：\n", base);
    do {
        quotient = value / base;
        remainder[count] = value % base;
        printf("第 %d 步：%llu / %d = %llu，余 %d (%c)\n",
               count + 1, value, base, quotient,
               remainder[count], DIGITS[remainder[count]]);
        count++;
        value = quotient;
    } while (value != 0);
    for (i = 0; i < count; i++)
        result[i] = DIGITS[remainder[count - 1 - i]];
    result[count] = '\0';
    puts("将余数从下往上读。");
}

int main(void)
{
    char text[INPUT_SIZE], result[RESULT_SIZE];
    unsigned long long value;
    int target;

    puts("=== 十进制转多进制步骤演示器 V2 ===");
    if (!read_base("请输入目标进制（2～36）：", &target)) {
        puts("错误：进制必须是 2～36 的整数。");
        return 1;
    }
    printf("请输入非负十进制整数：");
    if (read_line(text) != 1 || !parse_decimal(text, &value)) {
        puts("错误：请输入范围内的非负十进制整数。");
        return 1;
    }
    convert_integer(value, target, result);
    printf("转换结果（%d 进制）：%s\n", target, result);
    return 0;
}
