#include <stdio.h>
#include <ctype.h>

/* 递归下降四则运算计算器：支持 + - * /、括号、小数和优先级 */
static const char *p;              /* 当前扫描位置 */

static double expr(void);          /* 前向声明 */

static void skip(void) {
    while (isspace((unsigned char)*p)) p++;
}

/* factor := [+|-] number | '(' expr ')' */
static double factor(void) {
    skip();
    double v = 0;
    if (*p == '+') { p++; return factor(); }
    if (*p == '-') { p++; return -factor(); }
    if (*p == '(') {
        p++;
        v = expr();
        skip();
        if (*p == ')') p++;
        return v;
    }
    while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
    if (*p == '.') {
        p++;
        double s = 0.1;
        while (isdigit((unsigned char)*p)) { v += (*p++ - '0') * s; s *= 0.1; }
    }
    return v;
}

/* term := factor ((*|/) factor)* */
static double term(void) {
    double v = factor();
    for (;;) {
        skip();
        if (*p == '*') { p++; v *= factor(); }
        else if (*p == '/') {
            p++;
            double d = factor();
            if (d == 0) { puts("错误：除数不能为 0"); return 0; }
            v /= d;
        } else break;
    }
    return v;
}

/* expr := term ((+|-) term)* */
static double expr(void) {
    double v = term();
    for (;;) {
        skip();
        if (*p == '+') { p++; v += term(); }
        else if (*p == '-') { p++; v -= term(); }
        else break;
    }
    return v;
}

int main(void) {
    char line[256];
    puts("四则运算计算器（输入 q 退出）");
    for (;;) {
        printf("> ");
        if (!fgets(line, sizeof line, stdin)) break;
        p = line;
        skip();
        if (*p == 'q' || *p == 'Q') break;
        if (*p == '\0' || *p == '\n') continue;
        printf("= %g\n", expr());
    }
    return 0;
}
