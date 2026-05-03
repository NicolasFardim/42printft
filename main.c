#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Colors
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define CYAN    "\033[0;36m"
#define RESET   "\033[0m"

static int g_pass = 0;
static int g_fail = 0;

// Compares return values and visual output side by side
#define TEST(label, fmt, ...) do { \
    printf(CYAN "%-40s" RESET, label); \
    printf("printf  | "); \
    int r1 = printf(fmt, ##__VA_ARGS__); \
    printf(YELLOW " (ret:%d)\n" RESET, r1); \
    printf("%-40s", ""); \
    printf("ft_printf| "); \
    int r2 = ft_printf(fmt, ##__VA_ARGS__); \
    printf(YELLOW " (ret:%d)\n" RESET, r2); \
    if (r1 == r2) { printf(GREEN "  RETURN OK\n" RESET); g_pass++; } \
    else          { printf(RED   "  RETURN MISMATCH\n" RESET); g_fail++; } \
    printf("\n"); \
} while (0)

int main(void)
{
    void *null_ptr = NULL;
    void *some_ptr = (void *)0x4242;
    int  some_int  = 42;

    printf("=== %%c ===\n");
    TEST("basic char",          "%c", 'A');
    TEST("char zero",           "%c", 0);
    TEST("char space",          "%c", ' ');
    TEST("char newline",        "%c", '\n');

    printf("=== %%s ===\n");
    TEST("basic string",        "%s", "hello");
    TEST("empty string",        "%s", "");
    TEST("null string",         "%s", (char *)NULL);
    TEST("longer string",       "%s", "ft_printf tester 42");

    printf("=== %%d / %%i ===\n");
    TEST("zero",                "%d", 0);
    TEST("positive",            "%d", 42);
    TEST("negative",            "%d", -42);
    TEST("INT_MAX",             "%d", INT_MAX);
    TEST("INT_MIN",             "%d", INT_MIN);
    TEST("minus one",           "%d", -1);
    TEST("big positive",        "%d", 1000000);
    TEST("%%i alias",           "%i", -99);

    printf("=== %%u ===\n");
    TEST("zero",                "%u", 0u);
    TEST("basic",               "%u", 42u);
    TEST("UINT_MAX",            "%u", UINT_MAX);
    TEST("INT_MAX as uint",     "%u", (unsigned int)INT_MAX);
    TEST("cast of -1",          "%u", (unsigned int)-1);

    printf("=== %%x / %%X ===\n");
    TEST("zero",                "%x", 0u);
    TEST("basic lowercase",     "%x", 255u);
    TEST("basic uppercase",     "%X", 255u);
    TEST("UINT_MAX lower",      "%x", UINT_MAX);
    TEST("UINT_MAX upper",      "%X", UINT_MAX);
    TEST("deadbeef",            "%x", 0xdeadbeef);
    TEST("DEADBEEF upper",      "%X", 0xdeadbeef);
    TEST("cast of -1",          "%x", (unsigned int)-1);
    TEST("one",                 "%x", 1u);
    TEST("16",                  "%x", 16u);

    printf("=== %%p ===\n");
    TEST("null pointer",        "%p", null_ptr);
    TEST("small address",       "%p", some_ptr);
    TEST("stack variable addr", "%p", (void *)&some_int);
    TEST("main address",        "%p", (void *)main);

    printf("=== %%%% ===\n");
    TEST("single percent",      "%%");
    TEST("percent in string",   "100%%");
    TEST("double percent",      "%%%%");

    printf("=== mixed ===\n");
    TEST("char + str",          "%c %s", 'X', "hello");
    TEST("d + u + x",          "%d %u %x", -1, 42u, 255u);
    TEST("str + d + percent",   "%s = %d%%", "score", 99);
    TEST("all specifiers",      "%c %s %d %i %u %x %X %%",
         'Z', "42", -1, -2, 99u, 0xffu, 0xFFu);
    TEST("no specifier",        "just a plain string");
    TEST("multiple strings",    "%s and %s", "foo", "bar");

    printf("=== edge cases ===\n");
    TEST("empty format",        "");
    TEST("only newline",        "\n");
    TEST("zero hex",            "%x", 0u);
    TEST("negative as hex",     "%x", (unsigned int)-42);

    printf("\n");
    printf(GREEN "PASS: %d" RESET " | " RED "FAIL: %d" RESET "\n",
           g_pass, g_fail);
    return (g_fail > 0 ? 1 : 0);
}
