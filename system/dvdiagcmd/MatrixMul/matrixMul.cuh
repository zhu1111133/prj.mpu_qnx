#ifndef MATRIXMUL_CUH
#define MATRIXMUL_CUH

#include <assert.h>
#include <stdio.h>
#include <time.h>
#include <chrono>

extern "C" int Matrix_test(unsigned int wA, unsigned int hA, unsigned int wB, unsigned int hB, int duration);

#endif