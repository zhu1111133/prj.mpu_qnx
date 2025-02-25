#include <sys/time.h>
#include "gtest/gtest.h"
#define protected public
#define private public
#include "HrTimeMaker.hpp"

using namespace com::bosch::timesync;
class HrTimeMakerUT : public ::testing::Test
{
protected:
    void SetUp()
    {

    }
    void TearDown()
    {

    }

};

TEST_F(HrTimeMakerUT, getHrCurrentTime_test)
{
    struct timespec ts;
    HrTimeMaker test_timemaker;
    /*fake libhbtimesynchal.a first run both return ok,
    second run timesyncGetCurrentTime return false,
    3rd run both return false
    */
    test_timemaker.getHrCurrentTime(ts);
    test_timemaker.getHrCurrentTime(ts);
    test_timemaker.getHrCurrentTime(ts);
}