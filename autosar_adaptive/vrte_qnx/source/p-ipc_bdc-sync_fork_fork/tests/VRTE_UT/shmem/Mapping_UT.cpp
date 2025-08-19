//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/utils/StringView.hpp"

// File under Test
#define private public
#include "pipc/shmem/Mapping.hpp"
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ut
{
// clang-format off
/// @defgroup Mapping_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mapping_UT
///     :id: TS_UT_Mapping
///     :status: accepted
///     :tests: SC_PIPC_SHMEM
///     :tags: test_interface, test_boundary, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check the Shmem Mapping class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is applicable, boundary values tested.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of sd Runtime class are tested.
///
///     **Extended test techniques rationale**
///
///         - void setMockDefaults() helper function does the following
///             - Mock following methods to repeatedly return 0
///                 - mockPsx.close()
///                 - mockPsx.umask()
///                 - mockPsx.shm_open()
///                 - mockPsx.ftruncate()
///                 - mockPsx.munmap()
///                 - mockPsx.mlock()
///                 - mockPsx.shm_unlink()
///
///             - Mock mockPsx.mmap() to repeatedly return (void\*)1
///
///         - pipc::shmem::Mapping::Mapping(Mapping&& other)
///             - equivalence classes testing: not applicable, only valid values used and tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - pipc::shmem::Mapping::Mapping& operator=(Mapping&& other)
///             - equivalence classes testing: applicable, self moving and moving to a new variable tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - int pipc::shmem::Mapping::getFd()
///             - equivalence classes testing: applicable, normal and error use case tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - utils::StringView pipc::shmem::Mapping::getName()
///             - equivalence classes testing: applicable, arbitrary value, smallest value, biggest used value as name of mapping
///             - boundary testing: applicable, empty string, value exceeding maximum length and nullptr used as name of mapping
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - ReturnCode pipc::shmem::Mapping::setName(utils::StringView name)
///             - equivalence classes testing: applicable, arbitrary value, smallest value, biggest used value as name of mapping
///             - boundary testing: applicable, empty string, value exceeding maximum length and nullptr used as name of mapping
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - ReturnCode pipc::shmem::Mapping::create(const char\* name, int oflag, mode_t mode, size_t size)
///             - equivalence classes testing: applicable, normal use case and error encounter testing when creating
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - ReturnCode pipc::shmem::Mapping::open(const char\* name, int oflag, size_t size)
///             - equivalence classes testing: applicable, normal use case and error encounter testing when opening, also different
///               opening modes used and tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - ReturnCode pipc::shmem::Mapping::close()
///             - equivalence classes testing: applicable, normal use case and error encounter when closing are tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///         - inline void\* pipc::shmem::Mapping::get()
///             - equivalence classes testing: not applicable, tested when checking move constructor and move assignment
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Shmem Mapping class and it is tested
///
///     .. doxygengroup:: Mapping_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class Mapping_UT : public ::testing::Test
{
public:
    Mapping_UT()
    {
        pipc::psx::mock::MockPsx = &mockPsx;
        testing::Mock::AllowLeak(&mockPsx);
        setMockDefaults();
    }

    /** @brief Initialize a Mapping. */
    ReturnCode init()
    {
        return mapping.create(defaultName, O_RDWR, defaultMode, defaultSize);
    }

    /** @brief Set Expectations of psx mock to correct default return values. */
    void setMockDefaults()
    {
        EXPECT_CALL(mockPsx, close).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, umask).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, shm_open).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, ftruncate).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, mmap).Times(AnyNumber()).WillRepeatedly(Return((void*)1));
        EXPECT_CALL(mockPsx, munmap).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, mlock).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, shm_unlink).Times(AnyNumber()).WillRepeatedly(Return(0));
    }

    /** @brief The mocked(-in) posix callouts. */
    pipc::psx::mock::Mock_Psx mockPsx;

    /** @brief Unit Under Test. */
    Mapping mapping;

    const char* defaultName = "NEW_MAP";
    mode_t defaultMode      = 0666;
    size_t defaultSize      = 4096;
};

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Move constructor**
///
/// **Test Steps**
///     #. Assert that the object of type Mapping is move constructible, expect true.
///     #. Call init() which creates a mapping with default values: \"NEW_MAP\" name, O_RDWR, 0666 mode, 4096U size.
///     #. Save the name of the current mapping in utils::StringView name by calling mapping.getName().
///     #. Save the address of the current mapping in \*void address by calling mapping.get().
///     #. Declare and initialize Mapping newMapping(std::move(mapping)).
///     #. Assert that the newMapping name is equal to the value saved in *name*.
///     #. Assert that the newMapping address is equal to the value saved in *address*.
///     #. Assert that the initial mapping has no address (nullptr return of mapping.get()).
///
/// **Expected Result**
///     #. Mapping is move constructible and works as described above in test steps.
///
/// @endverbatim
TEST_F(Mapping_UT, moveConstructor)
{
    ASSERT_TRUE(std::is_move_constructible<Mapping>::value);

    init();

    utils::StringView name = mapping.getName();
    void* address          = mapping.get();
    Mapping newMapping(std::move(mapping));

    EXPECT_EQ(newMapping.getName(), name);
    EXPECT_EQ(newMapping.get(), address);
    EXPECT_EQ(mapping.get(), nullptr);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case Move assignment**
///
/// **Test Steps**
///     #. Assert that the object of type Mapping is move assignable, expect true.
///     #. Call init() which creates a mapping with default values: \"NEW_MAP\" name, O_RDWR, 0666 mode, 4096U size.
///     #. Save the current mapping name in utils::StringView name.
///     #. Set the mapping = std::move(mapping).
///     #. Expect equality between mapping.getName() and previously saved *name*.
///     #. Save the address of the current mapping in \*void address by calling mapping.get().
///     #. Declare and initialize Mapping newMapping.
///     #. Set the newMapping = std::move(mapping).
///     #. Assert that the newMapping name is equal to the value saved in *name*.
///     #. Assert that the newMapping address is equal to the value saved in *address*.
///     #. Assert that the initial mapping has no address (nullptr return of mapping.get()).
///
/// **Expected Result**
///     #. Mapping is move assignable and works as described above in test steps.
///
/// @endverbatim
TEST_F(Mapping_UT, moveAssignment)
{
    ASSERT_TRUE(std::is_move_assignable<Mapping>::value);

    init();

    // Self moving
    utils::StringView name = mapping.getName();
    mapping                = std::move(mapping);

    EXPECT_EQ(mapping.getName(), name);

    // Moving to a new variable
    void* address = mapping.get();
    Mapping newMapping;
    newMapping = std::move(mapping);

    EXPECT_EQ(newMapping.getName(), name);
    EXPECT_EQ(newMapping.get(), address);
    EXPECT_EQ(mapping.get(), nullptr);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deleted copy operations**
///
/// **Test Steps**
///     #. Assert that the object of type Mapping is not copy assignable.
///     #. Assert that the object of type Mapping is not copy constructible.
///
/// **Expected Result**
///     #. Mapping is not copy assignable/constructible.
///
/// @endverbatim
TEST_F(Mapping_UT, copyOperations)
{
    ASSERT_FALSE(std::is_copy_assignable<Mapping>::value);
    ASSERT_FALSE(std::is_copy_constructible<Mapping>::value);
}

// clang-format off
/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping::setName() method call check**
///
/// **Test Steps**
///     #. Set the mapping name to an arbitrary value: \"NEW_NAME\", expect that the return code is kOk.
///     #. Expect that the return value of mapping.getName() is equal to \"/NEW_NAME\".
///     #. Set the mapping name to the shortest name: \"N\", expect that the return code is kOk.
///     #. Expect that the return value of mapping.getName() is equal to \"/N\".
///     #. Set the mapping name to the longest name: std::string stringMaxSize(Mapping::*MAX_NAME_SIZE* - 1, 'a') which has 254 chars, expect that
///        the return code is kOk.
///     #. Expect that the return value of mapping.getName() is equal to stringMaxSize with a */* as a prefix.
///
/// **Expected Result**
///     #. Mapping::setName() works as intended with expected values as described above in the test steps.
///     #. Mapping::getName() works as intended and returns the expected value.
///
/// @endverbatim
// clang-format on
TEST_F(Mapping_UT, setName)
{
    // test an arbitrary name
    EXPECT_EQ(mapping.setName(pipc::utils::StringView{"NEW_NAME"}), pipc::ReturnCode::kOk);
    EXPECT_EQ(mapping.getName(), pipc::utils::StringView{"/NEW_NAME"});

    // test the shortest name
    EXPECT_EQ(mapping.setName(pipc::utils::StringView{"N"}), pipc::ReturnCode::kOk);
    EXPECT_EQ(mapping.getName(), pipc::utils::StringView{"/N"});

    // test the longest name
    std::string stringMaxSize(Mapping::MAX_NAME_SIZE - 1, 'a');
    EXPECT_EQ(mapping.setName(pipc::utils::StringView{stringMaxSize.c_str()}), pipc::ReturnCode::kOk);
    std::string expectedString{"/"};
    expectedString += stringMaxSize;
    EXPECT_EQ(mapping.getName(), utils::StringView{expectedString.c_str()});
}

// clang-format off
/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping::setName() limits**
///
/// **Test Steps**
///     #. Set the mapping name to an empty string, expect that the return code is kInvalidInput.
///     #. Check that the mapping name was not set by expecting that the returned value of mapping.getName() has its length 0.
///     #. Set the mapping name to nullptr, expect that the return code is kInvalidInput.
///     #. Check that the mapping name was not set by expecting that the returned value of mapping.getName() has its length 0.
///     #. Set the mapping name to a value that exceeds the maximum limit (254 chars), used value has 255 chars, expect that the return
///        code is kInvalidInput.
///     #. Check that the mapping name was not set by expecting that the returned value of mapping.getName() has its length 0.
///
/// **Expected Result**
///     #. Mapping::setName() works as intended and does not set name of the mapping when given invalid input values.
///
/// @endverbatim
// clang-format on
TEST_F(Mapping_UT, setNameLimits)
{
    // test empty string
    EXPECT_EQ(mapping.setName(pipc::utils::StringView{""}), pipc::ReturnCode::kInvalidInput);
    EXPECT_EQ(mapping.getName().length(), 0);

    // test nullptr
    EXPECT_EQ(mapping.setName(pipc::utils::StringView{nullptr}), pipc::ReturnCode::kInvalidInput);
    EXPECT_EQ(mapping.getName().length(), 0);

    // test string which is too long
    std::string stringTooLong(Mapping::MAX_NAME_SIZE, 'a');
    EXPECT_EQ(mapping.setName(pipc::utils::StringView{stringTooLong.c_str()}), pipc::ReturnCode::kInvalidInput);
    EXPECT_EQ(mapping.getName().length(), 0);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create mapping ok case**
///
/// **Test Steps**
///     #. Call init() which creates a mapping with default values: \"NEW_MAP\" name, O_RDWR, 0666 mode, 4096U size.
///     #. Expect that the return code is kOk.
///     #. Mock mockPsx.shm_open to return 1 once.
///     #. Mock mockPsx.ftruncate() to return 0 once.
///     #. Mock mockPsx.mmap() to return nullptr once.
///     #. Mock mockPsx.mlock() to return 1 once.
///     #. Call mapping.create(\"/\", O_RDWR, defaultMode, defaultSize), default mode is 0666, default size is 4096.
///     #. Expect that the return code is kOk.
///
/// **Expected Result**
///     #. Mapping creation was successful, as described above in the test steps.
///
/// @endverbatim
TEST_F(Mapping_UT, createMappingOk)
{
    // Create new mapping
    ReturnCode isCreated = init();
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(1));
    EXPECT_CALL(mockPsx, ftruncate).WillOnce(Return(0));
    EXPECT_CALL(mockPsx, mmap).WillOnce(Return(nullptr));
    EXPECT_CALL(mockPsx, mlock).WillOnce(Return(1));
    isCreated = mapping.create("/", O_RDWR, defaultMode, defaultSize);
    EXPECT_EQ(isCreated, ReturnCode::kOk);
}

// clang-format off
/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping creation failure test scenarios**
///
/// **Test Steps**
///     #. Call init() which creates a mapping with default values: \"NEW_MAP\" name, O_RDWR, 0666 mode, 4096U size.
///     #. Expect that the return code is kOk.
///     #. Test Case 1: invalid argument
///         #. Call mapping.create(nullptr, O_RDWR, defaultMode, defaultSize).
///         #. Expect that the return code is kInvalidInput.
///
///     #. Test Case 2: wrong name equal to shmem_open returns error
///         #. Mock mockPsx.smh_open() to return \-1 once.
///         #. Call mapping.create(\"/\", O_RDWR, defaultMode, defaultSize).
///         #. Expect that the return code is different than kOk.
///         #. Call setMockDefaults() helper function.
///
///     #. Test Case 3: ftruncate returns error
///         #. Mock mockPsx.ftruncate() to return \-1, expect one call of this function.
///         #. Call mapping.create(\"mapping1\", O_RDWR, defaultMode, defaultSize).
///         #. Expect that the return code is different than kOk.
///         #. Call setMockDefaults() helper function.
///
///     #. Test Case 4: mmap returns error
///         #. Mock mockPsx.mmap() to return MAP_FAILED.
///         #. Call mapping.create(\"mapping3\", O_RDWR, defaultMode, defaultSize).
///         #. Expect that the return code is different than kOk.
///         #. Call setMockDefaults() helper function.
///
///     #. Test Case 5: mlock return error
///         #. Mock mockPsx.mlock() to return \-1, expect one call of this function.
///         #. Call mapping.create(\"mapping4\", O_RDWR, defaultMode, defaultSize).
///         #. Expect that the return code is different than kOk.
///
/// **Expected Result**
///     #. Mapping::create() does not create mappings in the process address space when encountering errors, instead it passes the encountered error to the
///        pipc ReturnCode converter which returns the error as a ReturnCode. Since no errno is set when mocking,
///        the returnCode is expected to be kGeneralError, indirectly tested by expecting that the returnCode is different than kOk.
///     #. Please check extended test techniques rationale for setMockDefault() helper function.
///
/// @endverbatim
// clang-format on
TEST_F(Mapping_UT, createMappingFail)
{
    // Create new mapping
    ReturnCode isCreated = init();
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    // Invalid argument
    isCreated = mapping.create(nullptr, O_RDWR, defaultMode, defaultSize);
    EXPECT_EQ(isCreated, ReturnCode::kInvalidInput);

    // Create mapping with wrong name equal to shmem_open returns -1
    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(-1));
    isCreated = mapping.create("/", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
    setMockDefaults();

    // ftruncate returns error
    EXPECT_CALL(mockPsx, ftruncate).Times(1).WillOnce(Return(-1));
    isCreated = mapping.create("mapping1", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
    setMockDefaults();

    // mmap returns error
    pipc::psx::errno_val = EPERM;
    EXPECT_CALL(mockPsx, mmap).Times(1).WillOnce(Return(MAP_FAILED));
    isCreated = mapping.create("mapping3", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
    setMockDefaults();

    // mlock return error
    pipc::psx::errno_val = EPERM;
    EXPECT_CALL(mockPsx, mlock).Times(1).WillOnce(Return(-1));
    isCreated = mapping.create("mapping4", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping::getFd() method call check**
///
/// **Test Steps**
///     #. Call init() which creates a mapping with default values: \"NEW_MAP\" name, O_RDWR, 0666 mode, 4096U size.
///     #. Call mapping.getFd(), expect that the returned value is greater or equal to 0.
///     #. Mock mockPsx.shm_open() to return \-1 once.
///     #. Call mapping.open(\"nonExistingName\", O_RDWR, defaultSize).
///     #. Call mapping.getFd(), expect that the returned value is equal to \-1.
///
/// **Expected Result**
///     #. Mapping::getFd() returns a valid value in normal use case, and returns \-1 in case of error.
///
/// @endverbatim
TEST_F(Mapping_UT, getFd)
{
    // Create new mapping
    init();
    EXPECT_TRUE(mapping.getFd() >= 0);

    // Get shm_open error by opening unexisting mapping, simulated by mocked return -1.
    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(-1));
    mapping.open("notExistingName", O_RDWR, defaultSize);
    EXPECT_EQ(mapping.getFd(), -1);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping::open() method call check ok**
///
/// **Test Steps**
///     #. Call mapping.open(defaultName, O_RDWR, defaultSize).
///     #. Expect that the return code is kOk.
///
/// **Expected Result**
///     #. Mapping::open() works as expected when encountering no errors.
///
/// @endverbatim
TEST_F(Mapping_UT, openMappingOk)
{
    auto isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping::open() method call check failure**
///
/// **Test Steps**
///     #. Call mapping.open(nullptr, O_RDWR, defaultSize).
///     #. Expect that the return code is kInvalidInput.
///     #. Test Case 1: wrong name equal to shm_open returns error
///         #. Mock mockPsx.shm_open() to return \-1 once.
///         #. Call mapping.open(defaultName, O_RDWR, defaultSize).
///         #. Expect that the return code is different than kOk.
///         #. Call setMockDefaults() helper function.
///
///     #. Test Case 2: shm_open returns EBUSY
///         #. Set the errno to EBUSY.
///         #. Mock mockPsx.shm_open() to repeatedly return \-1, expect 3 calls of this function.
///         #. Call mapping.open(defaultName, O_RDWR, defaultSize).
///         #. Expect that the return code is different than kOk.
///         #. Call setMockDefaults() helper function.
///
///     #. Test Case 3: mmap return error
///         #. Mock mockPsx.mmap() to return MAP_FAILED once.
///         #. Call mapping.open(defaultName, O_RDWR, defaultSize).
///         #. Expect that the return code is different than kOk.
///         #. Call setMockDefaults() helper function.
///
///     #. Test Case 4: mlock returns error
///         #. Mock mockPsx.mlock() to return \-1 once.
///         #. Call mapping.open(defaultName, O_RDWR, defaultSize).
///         #. Expect that the return code is different than kOk.
///
/// **Expected Result**
///     #. Mapping::open() works as intended when encountering errors.
///     #. Please check extended test techniques rationale for setMockDefaults() helper function.
///
/// @endverbatim
TEST_F(Mapping_UT, openMappingFail)
{
    // Invalid argument
    auto isOpened = mapping.open(nullptr, O_RDWR, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kInvalidInput);

    // Create mapping with wrong name equal to shmem_open returns -1
    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(-1));
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
    setMockDefaults();

    // shm_open returns EBUSY
    pipc::psx::errno_val = EBUSY;
    EXPECT_CALL(mockPsx, shm_open).Times(3).WillRepeatedly(Return(-1));
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
    setMockDefaults();

    // mmap returns error
    EXPECT_CALL(mockPsx, mmap).Times(1).WillOnce(Return(MAP_FAILED));
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
    setMockDefaults();

    // mlock return error
    EXPECT_CALL(mockPsx, mlock).Times(1).WillOnce(Return(-1));
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Mapping::close() method call check ok**
///
/// **Test Steps**
///     #. Set the mapping.addr\_ to (void\*)0.
///     #. Set the mapping.create\_ to true.
///     #. Call mapping.close(), expect that the return code is kOk.
///     #. Mock mockPsx.shm_unlink() to repeatedly return \-1, expect 1 call of this function.
///     #. Set the mapping.add\_ to (void\*)1.
///     #. Set the mapping.created\_ to true.
///     #. Call mapping.close(), expect that the return code is different than kOk.
///     #. Expect that the mapping.addr\_ is equal to nullptr.
///
/// **Expected Result**
///     #. Mapping::close() works as intended in normal use case and in case of error encountering.
///
/// @endverbatim
TEST_F(Mapping_UT, close)
{
    mapping.addr_    = (void*)0;
    mapping.created_ = true;
    EXPECT_EQ(mapping.close(), ReturnCode::kOk);

    // shm_unlink return error
    EXPECT_CALL(mockPsx, shm_unlink).Times(1).WillRepeatedly(Return(-1));
    mapping.addr_    = (void*)1;
    mapping.created_ = true;
    EXPECT_NE(mapping.close(), ReturnCode::kOk);
    EXPECT_EQ(mapping.addr_, nullptr);
}

/// @addtogroup Mapping_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Use the Mapping Open function to verify the behavior of attribute settings**
///
/// **Test Steps**
///     #. Declare and initialize const char\* readName = \"NEW_READ_MAP\".
///     #. Declare and initialize const char\* writeName = \"NEW_WRITE_MAP\".
///     #. Call mapping.open(readName, O_RDONLY, defaultSize), expect that the return code is kOk.
///     #. Call mapping.open(writeName, O_WRONLY, defaultSize), expect that the return code is kOk.
///     #. Call mapping.open(defaultName, O_CREAT, defaultSize), expect that the return code is kOk.
///
/// **Expected Result**
///     #. Mapping::open() works as intended in different read/write modes.
///
/// @endverbatim
TEST_F(Mapping_UT, openMappingAttribute)
{
    const char* readName  = "NEW_READ_MAP";
    const char* writeName = "NEW_WRITE_MAP";
    ReturnCode isOpened;

    isOpened = mapping.open(readName, O_RDONLY, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);

    isOpened = mapping.open(writeName, O_WRONLY, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);

    isOpened = mapping.open(defaultName, O_CREAT, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);
}

} // namespace shmem_ut
} // namespace test
