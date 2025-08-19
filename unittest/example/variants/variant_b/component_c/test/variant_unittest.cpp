#include "variant.h"

/* pragma qas cantata testscript start */

#include <cstdint>

#include "gtest/gtest.h"

// CANTATA yes or no
//#define WITH_CANTATA

#if defined(WITH_CANTATA)
#include <cantpp.h>
#endif


// | Testcase n° | A:(a==10) | B:(b>10) | C:(c<10) | D:(d==10) | ((A||B)&&(C||D))
// |    1        |  F        |  F       |   F      |    F      |    F
// |    2*       |  F        |  F       |   F      |    T      |    F
// |    3        |  F        |  F       |   T      |    -      |    F
// |    4        |  F        |  T       |   F      |    F      |    F
// |    5*       |  F        |  T       |   F      |    T      |    T
// |    6        |  F        |  T       |   T      |    -      |    T
// |    7*       |  T        |  -       |   F      |    F      |    F
// |    8*       |  T        |  -       |   F      |    T      |    T
// |    9*       |  T        |  -       |   T      |    -      |    T
// * =  to ensure Modified condition/decision coverage we just need the testcases marked with *

////////////////////////////////////////////////
// example gtest test cases
////////////////////////////////////////////////
namespace unittest
{
    TEST(test_component_c, test_case_1)
    {
        bool i = variant::func_mcdc(0, 0, 20, 0);
        ASSERT_EQ(false, i);
    }

    TEST(test_component_c, test_case_2)
    {
        bool i = variant::func_mcdc(0, 0, 0, 10);
        ASSERT_EQ(false, i);
    }

    TEST(test_component_c, test_case_3)
    {
        bool i = variant::func_mcdc(0, 0, 0, 5);
        ASSERT_EQ(false, i);
    }

    TEST(test_component_c, test_case_4)
    {
        bool i = variant::func_mcdc(0, 20, 20, 0);
        ASSERT_EQ(false, i);
    }

    TEST(test_component_c, test_case_5)
    {
        bool i = variant::func_mcdc(0, 20, 20, 10);
        ASSERT_EQ(true, i);
    }

    TEST(test_component_c, test_case_6)
    {
        bool i = variant::func_mcdc(0, 20, 0, 5);
        ASSERT_EQ(true, i);
    }

    TEST(test_component_c, test_case_7)
    {
        bool i = variant::func_mcdc(10, 5, 20, 0);
        ASSERT_EQ(false, i);
    }

    TEST(test_component_c, test_case_8)
    {
        bool i = variant::func_mcdc(10, 5, 0, 10);
        ASSERT_EQ(true, i);
    }

    TEST(test_component_c, test_case_9)
    {
        bool i = variant::func_mcdc(10, 5, 0, 5);
        ASSERT_EQ(true, i);
    }

} // namespace unittest

////////////////////////////////////////////////
// example cantata test cases
////////////////////////////////////////////////
#if defined(WITH_CANTATA)

void test_variant_1(int);
void test_variant_2(int);
void test_variant_3(int);
void test_variant_4(int);
void test_variant_5(int);
void test_variant_6(int);
void test_variant_7(int);
void test_variant_8(int);
void test_variant_9(int);

/*****************************************************************************/
/* Test Control                                                              */
/*****************************************************************************/
void run_cant_tests()
{
    test_variant_1(1);
    test_variant_2(1);
    test_variant_3(1);
    test_variant_4(1);
    test_variant_5(1);
    test_variant_6(1);
    test_variant_7(1);
    test_variant_8(1);
    test_variant_9(1);
}

/*****************************************************************************/
/* Test Cases                                                                */
/*****************************************************************************/

void test_variant_1(int)
{
    START_TEST("test_variant", "testcase_1");
    bool i = variant::func_mcdc(0, 0, 20, 0);
    CHECK(i, false);
    END_TEST();
}

void test_variant_2(int)
{
    START_TEST("test_variant", "testcase_2");
    bool i = variant::func_mcdc(0, 0, 0, 10);
    CHECK(i, false);
    END_TEST();
}

void test_variant_3(int)
{
    START_TEST("test_variant", "testcase_3");
    bool i = variant::func_mcdc(0, 0, 0, 5);
    CHECK(i, false);
    END_TEST();
}

void test_variant_4(int)
{
    START_TEST("test_variant", "testcase_4");
    bool i = variant::func_mcdc(0, 20, 20, 0);
    CHECK(i, false);
    END_TEST();
}

void test_variant_5(int)
{
    START_TEST("test_variant", "testcase_5");
    bool i = variant::func_mcdc(0, 20, 20, 10);
    CHECK(i, true);
    END_TEST();
}

void test_variant_6(int)
{
    START_TEST("test_variant", "testcase_6");
    bool i = variant::func_mcdc(0, 20, 0, 5);
    CHECK(i, true);
    END_TEST();
}

void test_variant_7(int)
{
    START_TEST("test_variant", "testcase_7");
    bool i = variant::func_mcdc(10, 5, 20, 0);
    CHECK(i, false);
    END_TEST();
}

void test_variant_8(int)
{
    START_TEST("test_variant", "testcase_8");
    bool i = variant::func_mcdc(10, 5, 0, 10);
    CHECK(i, true);
    END_TEST();
}

void test_variant_9(int)
{
    START_TEST("test_variant", "testcase_9");
    bool i = variant::func_mcdc(10, 5, 0, 5);
    CHECK(i, true);
    END_TEST();
}



/*****************************************************************************/
/* Call Interface Control                                                    */
/*****************************************************************************/

#endif

/* pragma qas cantata testscript end */
#ifdef __COVERAGESCANNER__
    static int csfputs(const char *s, void *stream)
    {
      return fputs(s, (FILE *)stream);
    }

    static void *csfopenappend(const char *path)
    {
      return (void*)fopen(path,"a+");
    }

    static int csfclose(void *fp)
    {
      return fclose((FILE*)fp);
    }
    #endif
