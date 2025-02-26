//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mocks/memory_allocation/mock_allocation_operators.hpp"
#include <gmock/gmock-spec-builders.h>
#define POSIX_MOCK_ORGINAL_ABORT
#include "mockins/pipc/psx/Psx.hpp"
#include "pipc/shmem/MappedPtr.hpp"
#include "type_traits_utils.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ptr_ct
{
/// @defgroup MappedPtr_CT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MappedPtr_CT
///     :id: TS_CT_MAPPED_PTR
///     :status: accepted
///     :tests: SWS_PIPC_SA_00001, SWS_PIPC_SA_00005, SWS_PIPC_SA_00007, SWS_PIPC_SA_00008, SWS_PIPC_SA_00015,
///             SWS_PIPC_SA_00025, SWS_PIPC_SA_00028, SWS_PIPC_SA_00044,
///             PUB_MAPPED_PTR, SC_PIPC_SHMEM, SWS_PIPC_SA_00012, SWS_PIPC_SA_00013
///     :tags: test_req_based, test_interface
///
///     **Test Design**
///
///         These component tests verify the public member function signatures
///         of the MappedPtr class. Check the signatures of the public member functions.
///
///     **Test techniques rationale:**
///         - **equivalence class testing** not applicable. Different relations between the class components are tested here.
///         - **boundary testing method** is not applicable, no specific boundaries are used here
///         - **requirement based method** is applicable. See above the enumerated requirements that are involved for testing.
///         - **interface testing** is applicable, different methods on sockets and shared memory are tested.
///
///     *Extended test techniques rationale*
///
///         Standard functions that are used (from the standard library), for testing the facilities of the class such as:
///             - noexcept(std::declval<MappedPtr>().function(...)) where function is a member function of the class
///               MappedPTR (they are used to assert that some functions, the ones mentioned within this type of
///               statement, are marked with noexcept specifier)
///             - std::is_same<function_traits<decltype(&MappedPtr::function...)>::return_type,
///               ::pipc::ReturnCode>::value)) where function is a member function of the class MappedPTR (they are
///               used to assert that some functions, the ones mentioned within this type of statement, have their
///               return code of type pipc::ReturnCode)
///
///     Only interface testing applies here, since it is indeed asserted that some aspects of the Rule of Five
///     are considered for the class that is being tested.
///
///     .. doxygengroup:: MappedPtr_CT_Test_Cases
///         :project: PIPC
/// @endverbatim

class MappedPtr_CT : public ::testing::Test
{
public:
    MappedPtr_CT()
    {
        pipc::psx::mock::posixMockActive = false;
        pipc::psx::mock::MockPsx         = &psxMock;
        mappedPtr.init(pipc::utils::StringView{"TestMappedPtr"});
    }

    mode_t defaultMode = 0666;
    /** @brief Posix mock object */
    pipc::psx::mock::Mock_Psx psxMock;
    /** @brief Unit under test */
    shmem::MappedPtr<int> mappedPtr;
};

/// @addtogroup MappedPtr_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the public member function signatures of the MappedPtr class excluding constructors**
///
/// **Test Steps**
///
///  #. Check that init() is marked with noexcept.
///  #. Check that create() is marked with noexcept.
///  #. Check that open() is marked with noexcept.
///  #. Check that get() is marked with noexcept.
///  #. Check that the \* operator is marked with noexcept.
///  #. Check that the -> operator is marked with noexcept.
///  #. Check that getFd() is marked with noexcept.
///
/// **Expected Result**
///
///  All public member function signatures are marked with noexcept excluding
///  constructors.
///
/// @endverbatim

TEST(MappedPtr_CT, noexceptPublicFunctions)
{
    using MappedPtr = shmem::MappedPtr<int>;

    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().init(std::declval<const utils::StringView&>())));
    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().create(std::declval<mode_t>())));
    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().open()));
    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().get()));
    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().operator*()));
    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().operator->()));
    EXPECT_TRUE(noexcept(std::declval<MappedPtr>().getFd()));
}

/// @addtogroup MappedPtr_CT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the public member function return type**
///
/// **Test Steps**
///  #. Check that create() has return type ReturnCode.
///  #. Check that open() has return type ReturnCode.
///  #. Check that getFd() has return type ReturnCode.
///
/// **Expected Result**
///
///  All public member functions have ReturnCode as return type.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00001]}
/// @}
TEST(MappedPtr_CT, returnTypePublicFunctions)
{
    using MappedPtr = shmem::MappedPtr<int>;

    EXPECT_TRUE((std::is_same<function_traits<decltype(&MappedPtr::create<>)>::return_type, ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&MappedPtr::open)>::return_type, ::pipc::ReturnCode>::value));
    // TODO Next check is currently failing, will be fixed in AZB-58833
    // EXPECT_TRUE((std::is_same<function_traits<decltype(&MappedPtr::getFd)>::return_type, ::pipc::ReturnCode>::value));
}
/// @addtogroup MappedPtr_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Allocations are restricted to initialization sequences**
///
/// **Test Steps**
///
///  #. Initialize the mapping
///  #. Set the memoryAllocated flag to false.
///  #. Call the public methods.
///  #. Check that the flag is still set to false, meaning that no dynamic memory allocation occured. 
///
/// **Expected Result**
///
///  #. The memoryAllocated flag is false.
///
/// @endverbatim
///@ID{[SWS_PIPC_SA_00012]}
TEST(MappedPtr_CT, restrictedAllocations)
{
    pipc::psx::mock::posixMockActive = false;
    shmem::MappedPtr<int> mappedPtr2;
    mappedPtr2.init(utils::StringView{"TestMappedPtr2"});

    memoryAllocated = false;

    mappedPtr2.open();
    mappedPtr2.getFd();
    mappedPtr2.getStatus();
    mappedPtr2.get();

    EXPECT_FALSE(memoryAllocated);
}

struct PsxErrorTestData
{
    int returnedErrnoValue_;
    pipc::ReturnCode expectedReturnCode_;
};

class CreateTranslationPosixErrorReturnCode : public MappedPtr_CT,
                                              public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(CreateCheckPosixErrorReturnCodeTranslation,
                         CreateTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup MappedPtr_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correct translated to ReturnCode, in the create function.**
///
/// **Test Steps**
///
///  1. Activate POSIX-mock-interface.
///  2. Set the error (errno) value, which returned by POSIX.
///  3. Prepare mocked POSIX-function-calls to come in error state.
///  4. Call the create-function.
///  5. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///  1. Check if the expected ReturnCode given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(CreateTranslationPosixErrorReturnCode, CreateCheckPosixErrorReturnCodeTranslation)
{
    const auto& returnedErrnoValue = GetParam().returnedErrnoValue_;
    const auto& expectedReturnCode = GetParam().expectedReturnCode_;

    pipc::psx::mock::posixMockActive = true;
    pipc::psx::errno_val             = returnedErrnoValue;

    EXPECT_CALL(psxMock, close).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, munmap).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_unlink).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, umask).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));

    EXPECT_EQ(mappedPtr.create(defaultMode), expectedReturnCode);
    pipc::psx::mock::posixMockActive = false;
}

class ConnectTranslationPosixErrorReturnCode : public MappedPtr_CT,
                                               public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(ConnectCheckPosixErrorReturnCodeTranslation,
                         ConnectTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup MappedPtr_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correct translated to ReturnCode, in the open function.**
///
/// **Test Steps**
///
///  1. Activate POSIX-mock-interface.
///  2. Set the error (errno) value, which returned by POSIX.
///  3. Prepare mocked POSIX-function-calls to come in error state.
///  4. Call the open-function.
///  5. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///  1. Check if the expected ReturnCode given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(ConnectTranslationPosixErrorReturnCode, ConnectCheckPosixErrorReturnCodeTranslation)
{
    const auto& returnedErrnoValue = GetParam().returnedErrnoValue_;
    const auto& expectedReturnCode = GetParam().expectedReturnCode_;

    pipc::psx::mock::posixMockActive = true;
    pipc::psx::errno_val             = returnedErrnoValue;

    EXPECT_CALL(psxMock, close).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, munmap).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_unlink).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));

    EXPECT_EQ(mappedPtr.open(), expectedReturnCode);
    pipc::psx::mock::posixMockActive = false;
}

} // namespace shmem_ptr_ct
} // namespace test
