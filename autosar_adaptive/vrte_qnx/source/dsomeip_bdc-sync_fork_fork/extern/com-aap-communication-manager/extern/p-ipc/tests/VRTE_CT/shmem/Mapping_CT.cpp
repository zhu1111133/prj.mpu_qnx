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

#include "pipc/shmem/Mapping.hpp"

#include <gtest/gtest.h>
#include <climits> // POSIX NAME_MAX

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ct
{
/// @defgroup Mapping_CT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mapping_CT
///     :id: TS_MAPPING_CT
///     :status: accepted
///     :tests: SC_PIPC_SHMEM, SWS_PIPC_SA_00015, SWS_PIPC_SA_00053
///     :tags: test_equi_class, test_req_based, test_interface
///
///     **Test design**
///         The test refers to the Mapping class and tests the handling of shared memory.
///         The test facilitates the mapping class and checks that the shared memory is created with the correct modes, permissions and names. Additionally it tests the required public functions signature and behaviour to behave as specified.
///
///     *Test techniques rationale:*
///            - **equivalence class testing** is applicable. Different classes for different methods are identified and tested (some in the current CT while the others, in UT Mapping).
///            - **boundary testing method** is not applicable, no superior or inferior limits involved in testing.
///            - **requirement based testing** is applicable, see SWS_PIPC_SA_00015 defined in PIPC General Requirements.
///            - **interface testing** is applicable, different methods on sockets and shared memory are tested.
///
///     *Extended test techniques rationale*
///
///     - int pipc::shmem::Mapping::getFd() const
///         - equivalence classes: applicable. Following equi classes are identified:
///             - getFd() -- fd returning a valid file descriptor (if the shared memory exists and is allocated in the file system)
///             - getFd() -- ifd returning an invalid file descriptor (if the shared memory does not exist or it was not successfully created on the file system)
///
///         Both equi classes are tested in this CT, for this function.
///         - interface testing: applicable. The result of the function is fetched and being asserted, so class function is tested.
///
///     - int fstat(int __fd, stat \*__buf) - Where fd used in this case is referring to the shared memory fd allocated (or not) on the file system.
///         - equivalence classes: applicable. Following equi classes are identified:
///             - fstat(fd, &statObj) where fd is a valid descriptor (representing an existing shared memory on the file system)
///             - fstat(iFd, &statObj) where fd is an invalid descriptor (representing a non existing shared memory on the file system -- either it does not exist or the creation of it did not succeed)
///
///           In this CT, only the first equi class is being tested. The other is tested in tests like MappedPtr UT and Mapping UT.
///         - interface testing: applicable. The result of the function is fetched and being asserted, so class function is tested.
///
///     - pipc::ReturnCode pipc::shmem::Mapping::create(const char* name, int oflag, mode_t mode, size_t size)
///         - equivalence classes: applicable. Following equi classes are identified:
///             - create(nullptr,...) try to allocate the shared memory segment with path set to nullptr. This will lead to kInvalidArgument ReturnCode.
///             - create(validPath,...) try to create the shared memory segment with a valid path
///                 - create(ValidPath,...) set the permissions for both current process and standard ones (user, group, other) correctly, and size also correctly. Will lead to the successful creation of the object.
///                 - create(ValidPath,O_WRONGFLAG,...) set the wrong permissions for current process. this covers also the equi classes for which other permissions than that are set wrong. The creation will fail and ReturnCode will be set accordingly to errno.
///                 - create(ValidPath,O_CORRECTFLAG,WRONG_PERMS,...) set the correct permissions for current process but set wrong permissions to standard ones (either group, user, other). This covers also the case in which next parameters are set wrong.
///                 - create(ValidPath,O_CORRECTFLAG,CORRECT_PERMS,WRONG_size) set a wrong value for the size (for example, a negative one). The creation will also fail in this case.
///                 - create(ValidPath,O_CORRECTFLAG,CORRECT_PERMS,CORRECT_size) call with all values correctly set. Object is created successfully.
///
///             - create(invalidPath,...) if the path is invalid (eg. in a wrong folder or place, that does not exist on the system), creation will also fail.
///
///           In this CT, only the scenario that leads to the proper creation of the object (ie. all given values for the parameters are valid) is tested. In other tests like UT MappedPtr or UT Mapping, some other equi classes are tested as well.
///         - interface testing: applicable. The result of the function is fetched and being asserted, so class function is tested.
///
///     - utils::StringView getName() const
///         - equivalence classes: not applicable. This is only a getter function, thus returning the internal underlying value for the corresponding field of the class.
///         - interface testing: applicable. The result of the function is fetched and being asserted, so class function is tested.
///
///     - inline void \*pipc::shmem::Mapping::get() const
///         - equivalence classes: applicable. Following equi classes are identified:
///             - get() -- nullptr: returned if the object is not allocated in the memory.
///             - get() -- addr: the address of the object is returned in the case of it's existence in the memory.
///
///         For this CT, both equi classes are being tested.
///         - interface testing: applicable. The result of the function is fetched and being asserted, so class function is tested.
///
///     Standard functions that are used (from the standard library), for testing the facilities of the class, such as:
///             - std::is_move_constructible<Mapping>()
///             - std::is_copy_constructible<Mapping>()
///             - std::is_copy_assignable<Mapping>()
///
///         Only interface testing applies here, since it is indeed asserted that some aspects of the Rule of Five are
///         considered for the class that is being tested.
///
///     .. doxygengroup:: CT_Mapping_Test_Cases
///         :project: PIPC
/// @endverbatim
class Mapping_CT : public ::testing::Test
{
public:
    Mapping_CT()
    {
    }

    /** @brief Initialize a Mapping. */
    ReturnCode init()
    {
        return mappingServer.create(defaultName, O_RDWR, defaultMode, defaultSize);
    }

    /** @brief Deinitialize a Mapping. */
    ReturnCode deinit()
    {
        return mappingServer.close();
    }

    /** @brief Unit Under Test. */
    Mapping mappingServer;
    Mapping mappingClient;

    const char* defaultName = "NEW_MAP";
    mode_t defaultMode      = 0666;
    size_t defaultSize      = 4096;
};

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic function test for the Mapping class parametrized over permissions.**
///
/// **Test Steps**
///     TODO
///
/// **Expected Result:**
///     TODO
///
/// @endverbatim
class Mapping_CT_ParametrizedPermissions : public Mapping_CT,
                                           public ::testing::WithParamInterface<std::tuple<mode_t, mode_t>>
{
};

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test mapping creation with various permissions.**
///
/// **Test Steps**
///     #. Set the permissions and the expected permissions.
///     #. Create a copy of the mask of permissions.
///     #. Create a mapping with the default name, read and write permissions for current test, with given permissions
///        and with default size.
///     #. Check that creation was successful.
///     #. Expect that the mask was successfully  reset to the previous value.
///     #. Extract the permissions from the mapping.
///     #. Make sure that the permissions were set accordingly to the mapping, and they match the expected permissions.
///     #. Deinitialize the mapping to allow creation in other test cases.
///
/// **Expected Result:**
///     Mapping is created accordingly (with expected permissions) and mask was reset.
///
/// @endverbatim
TEST_P(Mapping_CT_ParametrizedPermissions, createMapping)
{
    auto mode                = std::get<0>(GetParam());
    auto expectedPermissions = std::get<1>(GetParam());

    int newMask      = 0077U;
    int originalMask = umask(newMask);

    ReturnCode isCreated = mappingServer.create(defaultName, O_RDWR, mode, defaultSize);
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    // Ensure that the umask was properly reset to the previous value.
    EXPECT_EQ(umask(originalMask), newMask);

    struct stat statData;
    EXPECT_EQ(fstat(mappingServer.getFd(), &statData), 0);
    EXPECT_EQ(statData.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO), expectedPermissions);
    deinit();
}

INSTANTIATE_TEST_CASE_P(createMapping,
                        Mapping_CT_ParametrizedPermissions,
                        ::testing::Values(std::make_tuple(0642, 0640),
                                          std::make_tuple(0666, 0660),
                                          std::make_tuple(0777, 0660)));

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test mapping creation with a wrong name.**
///
/// **Test Steps**
///     #. Create a mapping with wrong path, with read and write permissions for current test, with default mode and size.
///     #. Expect that return code is other than Ok.
///
/// **Expected Result:**
///     For a mapping with wrong path, expect that it cannot be created.
///
/// @endverbatim

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test mapping creation with the same name**
///
/// **Test Steps**
///     #. Create a mapping with the default name, read and write permissions for current test, with given permissions
///        and with default size.
///     #. Check that creation was successful.
///     #. Try to create second shared memory object with the same name (defaultName).
///     #. Check that creation fails with kExists.
///     #. Deinitialize the mapping to allow creation in other test cases.
///
/// **Expected Result:**
///     #. Mapping is not created if the same name is used.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00053]}
TEST_F(Mapping_CT, createMapping_SameNameFailure)
{
    ReturnCode isCreated = mappingServer.create(defaultName, O_RDWR, defaultMode, defaultSize);
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    // try to create a second shared memory object with the same name
    isCreated = mappingClient.create(defaultName, O_RDWR, defaultMode, defaultSize);
    EXPECT_EQ(isCreated, ReturnCode::kExists);

    deinit();
}

TEST_F(Mapping_CT, createMappingWithWrongName)
{
    // Create mapping with wrong name equal to shmem_open returns -1
    ReturnCode isCreated = mappingServer.create("/", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
}

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test move constructor.**
///
/// **Test Steps**
///     #. Make sure that the constructor exists
///     #. initialize a mapping to be valid
///     #. construct a new mapping object using the move constructor
///     #. check that the new mapping object has the same member values than the moved object
///     #. check the moved object to be invalid
///
/// **Expected Result:**
///
///     #. the move constructor exists
///     #. the move constructor successfully constructs a new mapping object. the member values are equal to the moved
///        object.
///     #. the moved object mapping address is nullptr, all other members are invalidated.
///
/// @endverbatim
TEST_F(Mapping_CT, moveConstructor)
{
    ASSERT_TRUE(std::is_move_constructible<Mapping>::value);

    init();

    utils::StringView name = mappingServer.getName();
    void* address          = mappingServer.get();
    Mapping newMapping(std::move(mappingServer));

    EXPECT_EQ(newMapping.getName(), name);
    EXPECT_EQ(newMapping.get(), address);
    EXPECT_EQ(mappingServer.get(), nullptr);
}

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test move constructor.**
///
/// **Test Steps**
///     #. Make sure the moving operation is enabled (class has move constructor defined).
///     #. Get the corresponding fields and check if after moving them, they preserve the same values.
///
/// **Expected Result:**
///     After moving the values, attributes preserve the original values (move constructor behaves accordingly).
///
/// @endverbatim
TEST_F(Mapping_CT, moveAssignment)
{
    ASSERT_TRUE(std::is_move_assignable<Mapping>::value);

    init();

    // Self moving
    utils::StringView name = mappingServer.getName();
    mappingServer          = std::move(mappingServer);

    EXPECT_EQ(mappingServer.getName(), name);

    // Moving to a new variable
    void* address = mappingServer.get();
    Mapping newMapping;
    newMapping = std::move(mappingServer);

    EXPECT_EQ(newMapping.getName(), name);
    EXPECT_EQ(newMapping.get(), address);
    EXPECT_EQ(mappingServer.get(), nullptr);
}

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test deleted copy constructor and copy assignment operator.**
///
/// **Test Steps**
///     #. Make sure copy constructor is deleted (not enabled)
///     #. Make sure copy assignment operator is deleted (not enabled)
///
/// **Expected Result:**
///     Copy constructor and assignment operator are deleted.
///
/// @endverbatim
TEST_F(Mapping_CT, copyOperations)
{
    ASSERT_FALSE(std::is_copy_assignable<Mapping>::value);
    ASSERT_FALSE(std::is_copy_constructible<Mapping>::value);
}

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test get file descriptor.**
///
/// **Test Steps**
///     #. Create new mapping
///     #. Make sure that file descriptor that was allocated is greater than 0 (successful operation)
///     #. Open an inexisting mapping from client side
///     #. Make sure that file descriptor is less than 0 (error occured when tried to open inexistent file)
///     #. Deinitialize the mapping to allow creation in other test cases.
///
/// **Expected Result:**
///     When creating a new mapping, expect a file descriptor greater than 0. When trying to open an inexistent
///     mapping, expect a file descriptor less than 0.
///
/// @endverbatim
TEST_F(Mapping_CT, getFd)
{
    // Create new mapping
    EXPECT_EQ(init(), ReturnCode::kOk);
    EXPECT_TRUE(mappingServer.getFd() >= 0);

    // Get shm_open error by opening unexisting mapping.
    mappingClient.open("notExistingName", O_RDWR, defaultSize);
    EXPECT_EQ(mappingClient.getFd(), -1);
    deinit();
}

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test set name.**
///
/// **Test Steps**
///     #. Set a valid name
///     #. Set a name with length NAME_MAX - 1 (POSIX limit - 1 for leading slash)
///     #. Set a name with length NAME_MAX (POSIX limit exceeded)
///     #. Deinitialize the mapping to allow creation in other test cases.
///
/// **Expected Result:**
///     #. Expect kOk and new name set with leading slash
///     #. Expect kOk and new name set with leading slash
///     #. Expect kInvalidInput
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00015]}
TEST_F(Mapping_CT, setName)
{
    {
        // normal case
        EXPECT_EQ(mappingServer.setName(pipc::utils::StringView{"NEW_NAME"}), pipc::ReturnCode::kOk);
        EXPECT_EQ(mappingServer.getName(), pipc::utils::StringView{"/NEW_NAME"});
    }

    {
        // POSIX NAME_MAX - 1 (limit)
        std::string stringNameMax(NAME_MAX - 1, 'A');
        EXPECT_EQ(mappingServer.setName(pipc::utils::StringView{stringNameMax.c_str()}), pipc::ReturnCode::kOk);
        std::string expectedName{"/"};
        expectedName += stringNameMax;
        EXPECT_EQ(mappingServer.getName(), pipc::utils::StringView{expectedName.c_str()});
    }

    {
        // POSIX NAME_MAX (limit exceeded)
        std::string stringNameMax(NAME_MAX, 'A');
        EXPECT_EQ(mappingServer.setName(pipc::utils::StringView{stringNameMax.c_str()}),
                  pipc::ReturnCode::kInvalidInput);
        deinit();
    }
}

/// @addtogroup CT_Mapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test mapping opening.**
///
/// **Test Steps**
///     #. Open the mapping, expect the operation is successfully done.
///     #. Reset the mapping, expect the operation is successfully done.
///     #. Try to open again the mapping that was being reset.
///     #. Expect failure of the operation (mapping does not exist anymore, it was reset).
///     #. Deinitialize the mapping to allow creation in other test cases.
///
/// **Expected Result:**
///     For existing mapping, if opening it, expect return code set to ok. For mapping that
///     was being reset and opened again, expect error code NOT to be set to ok (mapping being reset,
///     it does not exist anymore).
///
/// @endverbatim
TEST_F(Mapping_CT, openMapping)
{
    init();
    ReturnCode isOpened = mappingClient.open(defaultName, O_RDWR, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);

    deinit();

    const char* resetName = "RESET_MAP";
    mappingServer.create(resetName, O_RDWR, defaultMode, defaultSize);
    isOpened = mappingClient.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
    deinit();
}
} // namespace shmem_ct
} // namespace test
