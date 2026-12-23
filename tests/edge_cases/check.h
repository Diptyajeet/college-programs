// A very small test helper for C and C++.
// CHECK prints a message when the condition is false.
#include <stdio.h>

static int failed_checks = 0;

#define CHECK(condition)                                               \
    do                                                                 \
    {                                                                  \
        if (!(condition))                                              \
        {                                                              \
            failed_checks++;                                           \
            printf("Line %d is wrong: %s\n", __LINE__, #condition);    \
        }                                                              \
    } while (0)

// Use at the end of main: exit code 0 = all fine, 1 = something is wrong
#define RESULT (failed_checks ? 1 : 0)
