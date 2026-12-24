#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

#define INPUT_SIZE 256
#define FRACTION_LIMIT 24
/* 最长的整数结果是二进制，预留一位存放字符串结束符。 */
#define RESULT_SIZE (sizeof(unsigned long long) * CHAR_BIT + 1)

const char DIGITS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

/* 0 为完整展示，1 为单步演示。每一轮重新选择。 */
int step_mode = 0;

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

/* 去掉首尾空白字符，中间的空白仍然属于非法输入。 */
void trim(char text[])
{
    int start = 0, end = (int)strlen(text), i;
    while (start < end && isspace((unsigned char)text[start]))
        start++;
    while (end > start && isspace((unsigned char)text[end - 1]))
        end--;
    for (i = 0; start + i < end; i++)
        text[i] = text[start + i];
    text[i] = '\0';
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

/* 转换整数。返回 1 表示成功，0 表示非法数位，-1 表示溢出。 */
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
            return -1;
        *value = *value * base + digit;
    }
    return 1;
}

int parse_base(char text[], int *base)
{
    unsigned long long value;
    trim(text);
    if (parse_integer(text, 10, &value) != 1 || value < 2 || value > 36)
        return 0;
    *base = (int)value;
    return 1;
}

int read_base(char prompt[], int *base)
{
    char text[INPUT_SIZE];
    printf("%s", prompt);
    return read_line(text) == 1 && parse_base(text, base);
}

/* 选择演示方式，输入结束时返回 0。 */
int choose_mode(void)
{
    char text[INPUT_SIZE];
    int status;
    while (1) {
        printf("演示方式（1 完整展示，2 单步演示）：");
        status = read_line(text);
        if (status == 0)
            return 0;
        if (status == 1) {
            trim(text);
            if (strcmp(text, "1") == 0 || strcmp(text, "2") == 0) {
                step_mode = (text[0] == '2');
                return 1;
            }
        }
        puts("请输入 1 或 2。");
    }
}

/* 单步模式下，显示下一行之前等待回车。q 立即展示剩余步骤。 */
void wait_step(void)
{
    char text[INPUT_SIZE];
    int status;
    while (step_mode) {
        printf("[回车：下一步；q：展示剩余步骤] ");
        status = read_line(text);
        if (status == 0) {
            step_mode = 0;
            return;
        }
        if (status == 1) {
            trim(text);
            if (text[0] == '\0')
                return;
            if (strcmp(text, "q") == 0 || strcmp(text, "Q") == 0) {
                step_mode = 0;
                return;
            }
        }
        puts("请输入回车或 q。");
    }
}

/* 展示各数位的位权，再从高位向低位计算累计值。 */
void show_expansion(char text[], int base)
{
    int i, digit, len = (int)strlen(text);
    unsigned long long total = 0, next;

    printf("\n第一阶段：%d 进制转十进制（按位权展开）\n", base);
    if (len == 0) {
        puts("整数部分省略，按十进制 0 处理。");
        return;
    }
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
        wait_step();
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
        wait_step();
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

/* 检查小数位，同时把小写字母改为大写，去掉末尾的零。 */
int prepare_fraction(char fraction[], int base)
{
    int i, digit, len = (int)strlen(fraction);
    for (i = 0; i < len; i++) {
        digit = digit_value(fraction[i]);
        if (digit < 0 || digit >= base)
            return 0;
        fraction[i] = DIGITS[digit];
    }
    while (len > 0 && fraction[len - 1] == '0') {
        len--;
        fraction[len] = '\0';
    }
    return 1;
}

/* 展示小数部分的负指数位权。每一项都是一个精确的分数。 */
void show_fraction_expansion(char fraction[], int base)
{
    int i, digit;
    if (fraction[0] == '\0')
        return;
    puts("\n小数位权展开（以下各项相加即为小数的十进制值）：");
    for (i = 0; fraction[i] != '\0'; i++) {
        digit = digit_value(fraction[i]);
        wait_step();
        printf("第 %d 步：%d × %d^(-%d) = %d/%d^%d\n",
               i + 1, digit, base, i + 1, digit, base, i + 1);
    }
}

/* 检查小数各位是否都为 0。 */
int fraction_is_zero(char fraction[])
{
    int i;
    for (i = 0; fraction[i] != '\0'; i++) {
        if (fraction[i] != '0')
            return 0;
    }
    return 1;
}

/* 乘基取整：用竖式乘法，从最右边小数位向左进位。
   最后留下的进位就是目标进制的下一位，剩余小数保存在原数组中。
   例如十进制 0.625 × 2：从最右侧小数位向左计算，得到 1 + 0.250。
   这样只需小整数的乘除，不会产生浮点舍入误差。 */
void convert_fraction(char fraction[], int source, int target, char result[])
{
    int len = (int)strlen(fraction);
    int count = 0, i, product, carry;
    /* 同进制转换不丢失有效小数位。 */
    int limit = source == target ? len : FRACTION_LIMIT;

    if (len > 0) {
        printf("\n%s：乘 %d 取整（小数部分）\n",
               target == 10 ? "第二阶段" : "第三阶段", target);
        puts("每次乘目标进制，取出整数位，保留剩余的原进制小数。");
    }
    while (count < limit && !fraction_is_zero(fraction)) {
        wait_step();
        printf("第 %d 步：0.%s（%d 进制） × %d = ",
               count + 1, fraction, source, target);
        carry = 0;
        for (i = len - 1; i >= 0; i--) {
            product = digit_value(fraction[i]) * target + carry;
            fraction[i] = DIGITS[product % source];
            carry = product / source;
        }
        result[count] = DIGITS[carry];
        count++;
        printf("%d + 0.%s（%d 进制），取 %c\n",
               carry, fraction, source, DIGITS[carry]);
    }
    result[count] = '\0';
    if (count > 0)
        puts("将整数位从上往下读。");
}

/* 拆分整数和小数，检查数值并完成一次转换。 */
int convert_number(char text[], int source, int target)
{
    char result[RESULT_SIZE], fraction_result[INPUT_SIZE];
    char *number, *fraction;
    unsigned long long value = 0;
    int negative, status = 1;

    trim(text);
    number = text;
    negative = (number[0] == '-');
    if (number[0] == '+' || number[0] == '-')
        number++;

    /* 用字符串结束符把小数点两边拆成两个字符串。 */
    fraction = strchr(number, '.');
    if (fraction != NULL) {
        *fraction = '\0';
        fraction++;
    } else {
        fraction = number + strlen(number);
    }
    if (number[0] == '\0' && fraction[0] == '\0') {
        puts("错误：数值不能为空。");
        return 0;
    }
    if (number[0] != '\0')
        status = parse_integer(number, source, &value);
    if (status == 0 || !prepare_fraction(fraction, source)) {
        puts("错误：空数值或含有原进制不允许的数字。");
        return 0;
    }
    if (status == -1) {
        puts("错误：整数部分超出无符号整数范围。");
        return 0;
    }
    if (value == 0 && fraction[0] == '\0')
        negative = 0;
    if (!choose_mode())
        return -1;
    if (negative)
        puts("负数：先转换绝对值，最后在结果前加负号。");
    show_expansion(number, source);
    show_fraction_expansion(fraction, source);
    convert_integer(value, target, result);
    convert_fraction(fraction, source, target, fraction_result);
    printf("转换结果（%d 进制）：", target);
    if (negative)
        putchar('-');
    printf("%s", result);
    if (fraction_result[0] != '\0')
        printf(".%s", fraction_result);
    if (!fraction_is_zero(fraction))
        printf("...\n小数已保留前 %d 位（直接截断）。", FRACTION_LIMIT);
    putchar('\n');
    return 1;
}

int main(void)
{
    char text[INPUT_SIZE];
    int source, target, status;

    puts("=== 任意进制转换步骤演示器 V6 ===");
    puts("支持 2～36 进制、正负整数和小数；原进制处输入 q 退出。");
    while (1) {
        printf("\n请输入原进制（2～36，q 退出）：");
        status = read_line(text);
        if (status == 0)
            break;
        if (status == 1) {
            trim(text);
            if (strcmp(text, "q") == 0 || strcmp(text, "Q") == 0)
                break;
        }
        if (status != 1 || !parse_base(text, &source) ||
            !read_base("请输入目标进制（2～36）：", &target)) {
            puts("错误：进制必须是 2～36 的整数。");
            continue;
        }
        printf("请输入数值（可带正负号和小数点）：");
        status = read_line(text);
        if (status == 0)
            break;
        if (status == -1) {
            puts("错误：输入过长。");
            continue;
        }
        if (convert_number(text, source, target) == -1)
            break;
    }
    puts("演示结束。");
    return 0;
}
