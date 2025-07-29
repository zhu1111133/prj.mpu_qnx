#pragma once

#include <cstdio>
#include <cstdlib>

#define ASSERT(x) ((void)((x) || (AssertFail(#x, __FILE__, __LINE__), 0)))

[[noreturn]] inline void AssertFail(const char* expr, const char* file, int line)
{
    fprintf(stderr, "Assertion failed: %s (%s:%d)\n", expr, file, line);
    abort();
}
