#include <stdio.h>
#include <string.h>
#include <limits.h>

#define INPUT_SIZE 256
/* 最长的整数结果是二进制，预留一位存放字符串结束符。 */
#define RESULT_SIZE (sizeof(unsigned long long) * CHAR_BIT + 1)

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

/* 除 2 取余：把余数存进数组，最后反向读取。 */
void convert_binary(unsigned long long value)
{
    int remainder[RESULT_SIZE];
    unsigned long long quotient;
    int count = 0, i;

    puts("\n除 2 取余步骤：");
    do {
        quotient = value / 2;
        remainder[count] = value % 2;
        printf("第 %d 步：%llu / 2 = %llu，余 %d\n",
               count + 1, value, quotient, remainder[count]);
        count++;
        value = quotient;
    } while (value != 0);
    puts("将余数从下往上读。");
    printf("转换结果（2 进制）：");
    for (i = count - 1; i >= 0; i--)
        printf("%d", remainder[i]);
    putchar('\n');
}

int main(void)
{
    char text[INPUT_SIZE];
    unsigned long long value;

    puts("=== 十进制转二进制步骤演示器 V1 ===");
    printf("请输入非负十进制整数：");
    if (read_line(text) != 1 || !parse_decimal(text, &value)) {
        puts("错误：请输入范围内的非负十进制整数。");
        return 1;
    }
    convert_binary(value);
    return 0;
}
