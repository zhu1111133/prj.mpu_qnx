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

// File under Test
#define private public
#include "pipc/shmem/MappedPtr.hpp"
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
/// @defgroup MappedPtr_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MappedPtr_UT
///     :id: TS_UT_MappedPtr
///     :status: accepted
///     :tests: SWS_PIPC_SA_00006, SC_PIPC_SHMEM
///     :tags: test_interface, test_equi_class, test_req_based
///
///     **Test Design**
///         The main scope of this test is to check the Shmem MappedPtr class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is applicable. For class mapping there is the need to check the error code of the create/open method before getFD is called (US 58833).
///         - **interface testing** is applicable, all public functions of sd Runtime class are tested.
///
///     **Extended test techniques rationale**
///
///         - pipc::shmem::MappedPtr::MappedPtr(utils::StringView name)
///             - equivalence classes testing: applicable, valid and not valid values used and tested
///             - interface testing: applicable, this is the constructor of MappedPtr class and it is tested
///
///         - ReturnCode pipc::shmem::MappedPtr::init(utils::StringView name) noexcept
///             - equivalence classes testing: applicable, valid and not valid values used and tested, this method is called in the constructor
///               of the MappedPtr class
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - ReturnCode pipc::shmem::MappedPtr::getStatus()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - ReturnCode pipc::shmem::MappedPtr::create(mode_t mode, Args&&.\.. args)
///             - equivalence classes testing: applicable, default value used here, test scenarios generated and tested different return 
///               codes for this function
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - ReturnCode pipc::shmem::MappedPtr::open()
///             - equivalence classes testing: applicable, test scenarios generated and tested different return codes for this function
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - T\* pipc::shmem::MappedPtr::get()
///             - equivalence classes testing: applicable, nullptr and valid values returned and tested
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - T& pipc::shmem::MappedPtr::operator\*()
///             - equivalence classes testing: not applicable, only valid values checked as a return of this function
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - T\* pipc::shmem::MappedPtr::operator->()
///             - equivalence classes testing: applicable, nullptr and valid values returned and tested
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///         - int pipc::shmem::MappedPtr::getFd()
///             - equivalence classes testing: not applicable, only valid values checked as a return of this function
///             - interface testing: applicable, this is a public function of the MappedPtr class and it is tested
///
///     .. doxygengroup:: MappedPtr_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class MappedPtr_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        pipc::psx::mock::MockPsx = &psxMock;
        ASSERT_EQ(mappedPtr.getStatus(), pipc::ReturnCode::kOk);
    }

    const char* defaultName = "NEW_MAP_PTR";
    mode_t defaultMode      = 0777;

    /** @brief posix Mock. */
    pipc::psx::mock::Mock_Psx psxMock;

    /** @brief Unit Under Test. */
    MappedPtr<int> mappedPtr{pipc::utils::StringView{defaultName}};

};

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr::create() method call check ok**
///
/// **Test Steps**
///     #. Mock psxMock.umask() to repeatedly return 0, expect 2 calls of this function.
///     #. Mock psxMock.shm_open() to return 1.
///     #. Mock psxMock.ftruncate() to return 0.
///     #. Declare int data.
///     #. Mock psxMock.mmap() to return reference to data.
///     #. Mock psxMock.mlock() to return 1.
///     #. Call mappedPtr.create(defaultMode), expect that the return code is kOk, defaultMode is 0777.
///     #. Expect one call of psxMock.close(), psxMock.munmap(), psxMock.shm_unlink().
///
/// **Expected Result**
///     #. MapperPtr::create() works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, createMappedPtrOk)
{
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(1));
    EXPECT_CALL(psxMock, ftruncate).WillOnce(Return(0));
    int data;
    EXPECT_CALL(psxMock, mmap).WillOnce(Return(&data));
    EXPECT_CALL(psxMock, mlock).WillOnce(Return(1));
    EXPECT_EQ(mappedPtr.create(defaultMode), ReturnCode::kOk);

    // Calls during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
    EXPECT_CALL(psxMock, shm_unlink(_)).Times(1);
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr::create() method call check failure**
///
/// **Test Steps**
///     #. Mock psxMock.umask() to repeatedly return 0, expect 2 calls of this function.
///     #. Set the errno to EINVAL.
///     #. Mock psxMock.shm_open() to return \-1 once.
///     #. Call mappedPtr.create(defaultMode), expect that the return code is different that kOk.
///
/// **Expected Result**
///     #. MappedPtr::create() works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, createMappedPtrNOk)
{
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));
    errno = EINVAL;
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));
    EXPECT_NE(mappedPtr.create(defaultMode), ReturnCode::kOk);
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr::create() method call check when mappedPtr is not initialized**
///
/// **Test Steps**
///     #. Declare MappedPtr<int> newMappedPtr{}.
///     #. Call newMappedPtr.getStatus(), expect that the return code is kNotInitialized.
///     #. Call newMappedPtr.create(defaultMode), expect that the return code is kNotInitialized.
///     #. Call newMappedPtr.open(), expect that the return code is kNotInitialized.
///
/// **Expected Result**
///     #. MappedPtr::create() works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, createMappedPtrUninitialized)
{
    MappedPtr<int> newMappedPtr{};
    EXPECT_EQ(newMappedPtr.getStatus(), ReturnCode::kNotInitialized);

    EXPECT_EQ(newMappedPtr.create(defaultMode), ReturnCode::kNotInitialized);
    EXPECT_EQ(newMappedPtr.open(), ReturnCode::kNotInitialized);
}

// clang-format off
/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr constructor check with valid and invalid name**
///
/// **Test Steps**
///     #. Valid name
///         #. Declare and initialize MappedPtr<int> newMappedPtr{defaultName}, default name is \"NEW_MAP_PTR\".
///         #. Declare and initialize utils::FixedString<64> expectedMappingName to \"\/\", then append the default name to it.
///         #. Compare the result of newMappedPtr.mapping\_.getName() call with expectedMappingName, expect that they are equal.
///
///     #. Invalid name
///         #. Declare and initialize MappedPtr<int> newMappedPtr{\"\"}.
///         #. Call newMappedPtr.getStatus(), expect that the return code is kInvalidInput.
///
/// **Expected Result**
///     #. MappedPtr constructor works as expected with valid and invalid name given as input parameter.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
// clang-format on
TEST_F(MappedPtr_UT, constructorWithName)
{
    {
        // valid name
        MappedPtr<int> newMappedPtr{pipc::utils::StringView{defaultName}};
        utils::FixedString<64> expectedMappingName = "/";
        expectedMappingName += defaultName;

        EXPECT_EQ(newMappedPtr.mapping_.getName(), static_cast<pipc::utils::StringView>(expectedMappingName));
    }

    {
        // invalid name
        MappedPtr<int> newMappedPtr{pipc::utils::StringView{""}};

        EXPECT_EQ(newMappedPtr.getStatus(), pipc::ReturnCode::kInvalidInput);
    }
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr::open() method call check ok**
///
/// **Test Steps**
///     #. Mock psxMock.shm_open() to return 1 once.
///     #. Mock psxMock.mmap() to return nullptr once.
///     #. Mock psxMock.mlock() to return 1 once.
///     #. Call mappedPtr.open(), expect that the return code is kOk.
///
/// **Expected Result**
///     #. MappedPtr::open() works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, openMappedPtrOk)
{
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(1));
    EXPECT_CALL(psxMock, mmap).WillOnce(Return(nullptr));
    EXPECT_CALL(psxMock, mlock).WillOnce(Return(1));
    EXPECT_EQ(mappedPtr.open(), ReturnCode::kOk);
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr::open() method call check failure**
///
/// **Test Steps**
///     #. Set the errno to EINVAL.
///     #. Mock psxMock.shm_open() to return \-1 once.
///     #. Call mappedPtr.open(), expect that the return code is different that kOk.
///
/// **Expected Result**
///     #. MappedPtr::open() works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, openMappedPtrFail)
{
    errno = EINVAL;
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));
    EXPECT_NE(mappedPtr.open(), ReturnCode::kOk);
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MappedPtr::get() method call check**
///
/// **Test Steps**
///     #. Call mappedPtr.get(), expect that the returned value is equal to nullptr (initially there is no address mapping).
///     #. Declare int data.
///     #. Set the mappedPtr.mapping\_.addr to &data.
///     #. Call mappedPtr.get(), expect that the returned value is equal to &data.
///     #. Call mappedPtr.getFd(), expect that the returned value is equal to mappedPtr.mapping\_.fd.
///     #. Expect one call of psxMock.close() and psxMock.munmap().
///
/// **Expected Result**
///     #. MappedPtr::get() works as intended, as described above in the test steps.
///     #. MappedPtr::getFd() works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, getOperator)
{
    // Initially no address mapping
    EXPECT_EQ(mappedPtr.get(), nullptr);

    // Set start address of the mapping
    int data;
    mappedPtr.mapping_.addr_ = &data;
    EXPECT_EQ(mappedPtr.get(), &data);

    // Check getFd function
    EXPECT_EQ(mappedPtr.getFd(), mappedPtr.mapping_.fd_);

    // Calls during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Dereference operator check**
///
/// **Test Steps**
///     #. Declare int data.
///     #. Set the mappedPtr.mapping\_.addr do &data.
///     #. Expect that the \*mappedPtr is equal to data.
///     #. Expect one call of psxMock.close() and psxMock.munmap().
///
/// **Expected Result**
///     #. Dereference operator works as intended, as described above in the test steps**.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, dereferenceOperator)
{
    // Set start address of the mapping
    int data;
    mappedPtr.mapping_.addr_ = &data;
    EXPECT_EQ(*mappedPtr, data);

    // Calls during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
}

/// @addtogroup MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the arrow operator for MappedPtr**
///
/// **Test Steps**
///     #. Declare and initialize const char\* defaultName1 to \"NEW_NAME\".
///     #. Declare vector<int> data1.
///     #. Declare and initialize MappedPtr<std::vector<int>> mappedPtrVector{defaultName1}.
///     #. Check that the mappedPtrVector.operator->() returns nullptr (no address mapping at this point).
///     #. Mock psxMock.umask() to repeatedly return 0, expect 2 calls of this function.
///     #. Mock psxMock.shm_open() to return 1 once.
///     #. Mock psxMock.ftruncate() to return 0 once.
///     #. Mock psxMock.mmap() to return reference to data1.
///     #. Mock psxMock.mlock() to return 1.
///     #. Call mappedPtrVector.create(), expect that the return code is kOk.
///     #. Call mappedPtrVector->push_back(1).
///     #. Call mappedPtrVector->size(), expect the that returned value is 1.
///     #. Check that the mappedPtrVector.operator->() is equal to mappedPtrVector.get().
///     #. Expect one call of psxMock.close(), psxMock.munmap(), psxMock.shm_unlink().
///
/// **Expected Result**
///     #. MappedPtr arrow operator works as intended, as described above in the test steps.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(MappedPtr_UT, arrowOperator)
{
    const char* defaultName1 = "NEW_NAME";
    std::vector<int> data1;
    MappedPtr<std::vector<int>> mappedPtrVector{pipc::utils::StringView{defaultName1}};

    // Initially no address mapping.(use arrowOperator)
    EXPECT_EQ(mappedPtrVector.operator->(), nullptr);

    // Call initialize and create function.
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(1));
    EXPECT_CALL(psxMock, ftruncate).WillOnce(Return(0));
    EXPECT_CALL(psxMock, mmap).WillOnce(Return(&data1));
    EXPECT_CALL(psxMock, mlock).WillOnce(Return(1));
    EXPECT_EQ(mappedPtrVector.create(defaultMode), ReturnCode::kOk);

    // Call push_back(use arrowOperator)
    mappedPtrVector->push_back(1);

    // Call size(using arrowOperator) and check the value.
    EXPECT_EQ(mappedPtrVector->size(), 1);

    // Call get to check the address mapping (using arrowOperator).
    EXPECT_EQ(mappedPtrVector.operator->(), mappedPtrVector.get());

    // Call during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
    EXPECT_CALL(psxMock, shm_unlink(_)).Times(1);
}

} // namespace shmem_ut
} // namespace test
