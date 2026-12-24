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

/* 把数字字符转换成它代表的数值，非法字符返回 -1。 */
int digit_value(char ch)
{
    if (ch >= '0' && ch <= '9')
        return ch - '0';
    if (ch >= 'A' && ch <= 'Z')
        return ch - 'A' + 10;
    if (ch >= 'a' && ch <= 'z')
        return ch - 'a' + 10;
    return -1;
}

/* 将任意原进制的整数转为十进制值。 */
int parse_integer(char text[], int base, unsigned long long *value)
{
    int i, digit;
    *value = 0;
    if (text[0] == '\0')
        return 0;
    for (i = 0; text[i] != '\0'; i++) {
        digit = digit_value(text[i]);
        if (digit < 0 || digit >= base)
            return 0;
        /* 先判断再乘加，防止超过整数类型的最大值。 */
        if (*value > (ULLONG_MAX - digit) / base)
            return 0;
        *value = *value * base + digit;
    }
    return 1;
}

/* 读取原进制或目标进制，进制编号必须是 2～36 的十进制整数。 */
int read_base(char prompt[], int *base)
{
    char text[INPUT_SIZE];
    unsigned long long value;
    printf("%s", prompt);
    if (read_line(text) != 1 || !parse_integer(text, 10, &value) ||
        value < 2 || value > 36)
        return 0;
    *base = (int)value;
    return 1;
}

/* 展示各数位的位权，再从高位向低位计算累计值。 */
void show_expansion(char text[], int base)
{
    int i, digit, len = (int)strlen(text);
    unsigned long long total = 0, next;

    printf("\n第一阶段：%d 进制转十进制（按位权展开）\n", base);
    printf("位权展开式：");
    for (i = 0; i < len; i++) {
        if (i > 0)
            printf(" + ");
        printf("%d × %d^%d", digit_value(text[i]), base, len - i - 1);
    }
    putchar('\n');
    puts("从高位到低位：累计值 = 上一步累计值 × 原进制 + 当前数位。");
    for (i = 0; i < len; i++) {
        digit = digit_value(text[i]);
        next = total * base + digit;
        printf("第 %d 步：%llu × %d + %d = %llu\n",
               i + 1, total, base, digit, next);
        total = next;
    }
    printf("十进制整数值 = %llu\n", total);
}

/* 通用除基取余：按照数值查表，将余数转成 0～9、A～Z。 */
void convert_integer(unsigned long long value, int base, char result[])
{
    int remainder[RESULT_SIZE];
    unsigned long long quotient;
    int count = 0, i;

    if (base == 10) {
        snprintf(result, RESULT_SIZE, "%llu", value);
        return;
    }
    printf("\n第二阶段：除 %d 取余（整数部分）\n", base);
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
    int source, target;

    puts("=== 任意进制整数转换步骤演示器 V3 ===");
    if (!read_base("请输入原进制（2～36）：", &source) ||
        !read_base("请输入目标进制（2～36）：", &target)) {
        puts("错误：进制必须是 2～36 的整数。");
        return 1;
    }
    printf("请输入非负整数：");
    if (read_line(text) != 1 || !parse_integer(text, source, &value)) {
        puts("错误：数字无效或数值超出范围。");
        return 1;
    }
    show_expansion(text, source);
    convert_integer(value, target, result);
    printf("转换结果（%d 进制）：%s\n", target, result);
    return 0;
}
