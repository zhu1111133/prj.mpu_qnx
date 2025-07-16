//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "Ipc_SharedMemory.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "posix/MockSharedMemoryLibrary.h"

using namespace bosch::vrte::saf::ipc;

// Inputs for shared memory test
static int dataShmMmap;
static void *ShmMmapValid_p, *ShmMmapInvalid_p;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of SharedMemory Class
///
/// @page SharedMemoryUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SharedMemory_UT
///      :id: TS_CLASS_SHARED-MEMORY
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IPC
///
///      **Test Scope**
///
///          This unit test case is to verify the creation, deletion and resizing the objects of SharedMemory.
///
///      **Test Design**
///
///          Google test with mocked interfaces for SharedMemory class.
///
///      **Test cases**
///
///      .. doxygenpage:: SharedMemoryUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// Provide access to protected elements of class under test
class SharedMemoryTestWrapper : public SharedMemory
{
public:
};

class SharedMemory_UT : public ::testing::Test
{
public:
protected:
    SharedMemory_UT()
    {
    }
    void SetUp()
    {
        // valid and invalid shared memory pointers
        ShmMmapValid_p = &dataShmMmap;
        ShmMmapInvalid_p = (void*)-1;
    }
    void TearDown()
    {
    }
    ~SharedMemory_UT()
    {
    }

private:
};

/// @page SharedMemoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of SharedMemory object**
///
/// ========= ============================================================== ======== ============== ==================
/// Test Step         Description                                            create() getPointer()   getPath()
/// ========= ============================================================== ======== ============== ==================
///     1     Test for successful creation of shared mem object              True     ShmMmapValid_p "SharedMemoryPath"
///     2     Move construct the object                                      True     ShmMmapValid_p "SharedMemoryPath"
///     3     Simulate failure in creation of shared mem (opening fails)     False    nullptr        -
///     4     Simulate failure in creation of shared mem (truncate fails)    False    nullptr        -
///     5     Simulate failure in creation of shared mem (mapping fails)     False    nullptr        -
///     6     Shared memory was already created (skip creation)              True     ShmMmapValid_p "SharedMemoryPath"
/// ========= ============================================================== ======== ============== ==================
///
/// @endverbatim
TEST_F(SharedMemory_UT, VerifyCreation)
{
    // case 1: test for creation of shared memory object

    // case 1.1: a. successful opening of shared memory object
    //           b. successful update of file length
    //           c. successful mapping of file into memory
    //           Result: successful creation of shared memory object
    SharedMemory* sm1_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    EXPECT_EQ(sm1_p->create(), true);
    EXPECT_EQ(sm1_p->getPointer(), ShmMmapValid_p);
    EXPECT_STREQ(sm1_p->getPath(), "SharedMemoryPath");

    // case 1.2: Move construct
    //           Result: successful creation of shared memory object
    SharedMemory* sm2_p = new SharedMemory(std::move(*sm1_p));

    EXPECT_EQ(sm1_p->getPointer(), nullptr);
    delete sm1_p;

    EXPECT_EQ(sm2_p->getPointer(), ShmMmapValid_p);
    EXPECT_STREQ(sm2_p->getPath(), "SharedMemoryPath");

    delete sm2_p;

    // case 1.3: failed opening of shared memory object
    //           Result: failure in creation of shared memory object
    SharedMemory* sm3_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = -1;

    EXPECT_EQ(sm3_p->create(), false);
    EXPECT_EQ(sm3_p->getPointer(), nullptr);

    delete sm3_p;

    // case 1.4: a. successful opening of shared memory object
    //           b. failed update of file length
    //           Result: failure in creation of shared memory object
    SharedMemory* sm4_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = -1;

    EXPECT_EQ(sm4_p->create(), false);
    EXPECT_EQ(sm4_p->getPointer(), nullptr);

    delete sm4_p;

    // case 1.5: a. successful opening of shared memory object
    //           b. successful update of file length
    //           c. failed mapping of file into memory
    //           Result: failure in creation of shared memory object
    SharedMemory* sm5_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapInvalid_p;

    EXPECT_EQ(sm5_p->create(), false);
    EXPECT_EQ(sm5_p->getPointer(), nullptr);

    delete sm5_p;

    // case 1.6: a. successful opening of shared memory object
    //           b. successful update of file length
    //           c. successful mapping of file into memory
    //           d. Try to open and map the memory again
    //           Result: successful creation of shared memory object
    SharedMemory* sm6_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    EXPECT_EQ(sm6_p->create(), true);
    EXPECT_EQ(sm6_p->getPointer(), ShmMmapValid_p);
    EXPECT_STREQ(sm6_p->getPath(), "SharedMemoryPath");
    // Try to create the shared memory again
    EXPECT_EQ(sm6_p->create(), true);
    EXPECT_EQ(sm6_p->getPointer(), ShmMmapValid_p);
    EXPECT_STREQ(sm6_p->getPath(), "SharedMemoryPath");

    delete sm6_p;
}

/// @page SharedMemoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify deletion/unmapping of shared memory object**
///
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |Test Step|        Description                                           |    Expected Result               |
/// +=========+==============================================================+==================================+
/// |*Test Scenario 1: Test the deletion of shared memory based on object creation*                             |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |    1.1  |a. Successful creation of shared memory object                |                                  |
/// |         |b. Invoke destroy on the shared memory object                 |destroy() returns TRUE            |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |    1.2  |a. Failed creation of shared memory object                    |                                  |
/// |         |b. Invoke destroy on the shared memory object                 |destroy() returns FALSE           |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |*Test Scenario 2: Test the deletion of shared memory based on unmapping and unlinking*                     |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |    2.1  |a. Failed unlinking of shared memory                          |                                  |
/// |         |b. Invoke destroy on the shared memory object                 |destroy() returns FALSE           |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |    2.2  |a. Successful unmapping and unlinking of shared memory        |                                  |
/// |         |b. Invoke destroy on the shared memory object                 |destroy() returns TRUE            |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |    2.3  |a. Failed unmapping and failed unlinking of shared memory     |                                  |
/// |         |b. Invoke destroy on the shared memory object                 |destroy() returns FALSE           |
/// +---------+--------------------------------------------------------------+----------------------------------+
///
/// @endverbatim
TEST_F(SharedMemory_UT, VerifyDestroy)
{
    // 1: Test the deletion of shared memory based on object creation
    // case 1.1: a. successful creation of shared memory object
    //           b. successful unlinking of shared memory object
    //           Result: successful deletion of shared memory object
    SharedMemory* sm1_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;
    mockReturnShmUnlink = 0;

    sm1_p->create();

    EXPECT_EQ(sm1_p->destroy(), true);

    delete sm1_p;

    // case 1.2: failed creation of shared memory object
    //           Result: failure in deletion of shared memory object
    SharedMemory* sm2_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = -1;

    sm2_p->create();

    EXPECT_EQ(sm2_p->destroy(), false);

    delete sm2_p;

    // 2: Test the deletion of shared memory based on shared memory unmapping and unlinking
    // case 2.1: a. successful creation of shared memory object
    //           b. failed unlinking of shared memory object
    //           Result: failure in deletion of shared memory object
    SharedMemory* sm3_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;
    mockReturnShmUnlink = -1;

    sm3_p->create();

    EXPECT_EQ(sm3_p->destroy(), false);

    delete sm3_p;

    // case 2.2:   a. successful creation of shared memory object
    //             b. successful unmapping of shared memory
    //             Result: successful deletion of shared memory object
    SharedMemory* sm4_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;
    mockReturnMunmap = 0;
    mockReturnShmUnlink = 0;

    sm4_p->create();

    EXPECT_EQ(sm4_p->destroy(), true);

    delete sm4_p;

    // case 2.3: a. successful creation of shared memory object
    //           b. failed unmapping of shared memory
    //           c. failed unlinking of shared memory
    //           Result: failure in deletion of shared memory object
    SharedMemory* sm5_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;
    mockReturnMunmap = -1;
    mockReturnShmUnlink = -1;

    sm5_p->create();

    EXPECT_EQ(sm5_p->destroy(), false);

    delete sm5_p;
}

/// @page SharedMemoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify read-write and resize operations of shared memory object**
///
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |Test Step|        Description                                           |    Expected Result               |
/// +=========+==============================================================+==================================+
/// |*Test Scenario 1: Test for read-write connection*                       |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      1  |Creation of shared memory object                              |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      2  |Verify successful connection for read-write                   |connectReadWrite() returns TRUE   |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      3  |Mock the return of ShmOpen as -1                              |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      4  |Test for failure of read-write connection                     |connectReadWrite() returns FALSE  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |*Test Scenario 2: Test for resize of shared memory*                     |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      1  |Creation of shared memory object                              |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      2  |Pass a valid resize value(20) for the shared memory           |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      3  |Verify if the resizing of shared memory is successful         |resizeReadWrite(20) returns TRUE  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      4  |Pass a invalid resize value(0) for the shared memory          |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      5  |Verify if the resizing of shared memory is unsuccessful       |resizeReadWrite( ) returns FALSE  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      6  |Mock failed mapping of file with ReturnMmap_p                 |                                  |
/// |         |set as ShmMmapInvalid_p                                       |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      7  |Pass a valid resize value(20) for the shared memory           |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      8  |Verify if the resizing of shared memory is unsuccessful       |resizeReadWrite( ) returns FALSE  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      9  |Try to resize a shared memory which was not created           |resizeReadWrite( ) returns FALSE  |
/// +---------+--------------------------------------------------------------+----------------------------------+
///
/// @endverbatim
TEST_F(SharedMemory_UT, VerifyReadWriteAndResize)
{
    // 3.1: test for read-write connection

    // case 3.1.1: a. successful creation of shared memory object
    //             b. successful connection for read-write
    //             Result: successful read-write operation of shared memory object
    SharedMemory* sm1_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    sm1_p->create();

    EXPECT_EQ(sm1_p->connectReadWrite(), true);

    delete sm1_p;

    // case 3.1.2: a. successful creation of shared memory object
    //             b. failed shared memory opening during read-write connection
    //             Result: failure in read-write operation of shared memory object
    SharedMemory* sm2_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    sm2_p->create();

    mockReturnShmOpen = -1;

    EXPECT_EQ(sm2_p->connectReadWrite(), false);

    delete sm2_p;

    // 3.2: test for resize of shared memory

    // case 3.2.1: a. successful creation of shared memory object
    //             b. successful resize of shared memory
    //             Result: successful resize operation of shared memory object
    SharedMemory* sm3_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    sm3_p->create();

    EXPECT_EQ(sm3_p->resizeReadWrite(20), true);

    delete sm3_p;

    // case 3.2.2: failed mapping of file in memory and invalid resize value
    //             Result: failure in resize operation of shared memory object
    SharedMemory* sm4_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapInvalid_p;

    sm4_p->create();

    EXPECT_EQ(sm4_p->resizeReadWrite(0), false);

    delete sm4_p;

    // case 3.2.3: a. successful creation of shared memory object
    //             b. failed mapping of file in memory during resizing
    //             Result: failure in resize operation of shared memory object
    SharedMemory* sm5_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    sm5_p->create();

    mockReturnMmap_p = ShmMmapInvalid_p;

    EXPECT_EQ(sm5_p->resizeReadWrite(20), false);

    delete sm5_p;

    // case 3.2.4: a. successful creation of shared memory object
    //             b. failed mapping of file in memory during resizing
    //             Result: failure in resize operation of shared memory object
    SharedMemory* sm6_p = new SharedMemory("SharedMemoryPath", 10);

    mockReturnShmOpen = 30;
    mockReturnFtruncate = 0;
    mockReturnMmap_p = ShmMmapValid_p;

    mockReturnMmap_p = ShmMmapInvalid_p;

    EXPECT_EQ(sm6_p->resizeReadWrite(20), false);

    delete sm6_p;
}
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();
    return testResult;
}
