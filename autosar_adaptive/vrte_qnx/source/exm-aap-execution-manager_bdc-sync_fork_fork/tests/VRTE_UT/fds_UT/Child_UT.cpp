//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Child_UT.cpp
/// @brief     main entry point for FDS tests
/// @author    Arnaud Riess
//====================================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"
#include "FileOpen.hpp"

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int argc;
char** argv;
int read_fd;
int write_fd;

int main(int argc_, char* argv_[])
{
    argc = argc_;
    argv = argv_;

    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("Child_UT");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

    return 0;
}

/// @page FDS_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check Arguments**
///
/// @endverbatim
/// @}
TEST(T_FDS_Child, CheckArguments)
{
    ASSERT_EQ(argc, 3);                             // check a number of parameters
    ASSERT_STREQ(argv[0], "./Child_UT");            // argument 0 must coincide with the name of the executable
    ASSERT_EQ(sscanf(argv[1], "%d", &read_fd), 1);  // in the first argument pipe read FD is transferred
    ASSERT_EQ(sscanf(argv[2], "%d", &write_fd), 1); // in the second argument pipe write FD is transferred
}

/// @page FDS_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check if the private pipe is NOT working**
///
/// @endverbatim
/// @}
// check if the private pipe is NOT working
TEST(T_FDS_Child, CheckPrivatePipe)
{
    const char tx_char = 'x';
    char rx_char = 0;

    printf("write_fd = %d \n", write_fd);
    printf("read_fd = %d \n", read_fd);

    ssize_t ret_tx = write(write_fd, &tx_char, sizeof(tx_char));
    ASSERT_EQ(ret_tx, -1); // write_fd is closed

    ssize_t ret_rx = read(read_fd, &rx_char, sizeof(rx_char));
    ASSERT_EQ(ret_rx, -1); // read_fd is closed
}

/// @page FDS_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check the number of opened FDs**
///
/// @endverbatim
/// @}
// check the number of opened FDs
TEST(T_FDS_Child, CheckFDs)
{
    const int n_of_opened_fd = get_n_of_opened_files();

    // Here we expect 3 file descriptors to be opened:
    //    - 0, 1 and 2 for stdin, stderr, stdout
    ASSERT_EQ(n_of_opened_fd, 3);
}