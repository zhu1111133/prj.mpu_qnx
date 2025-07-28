
// Mockins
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

#include "mockins/pipc/shmem/MappedPtr.hpp"
// Units under Test
#define private public
#define protected public
#include "UserMappedPtr.hpp"
#undef private
#undef protected
#include "pipc/Config.hpp"

#include "gtest/gtest.h"
#include <string.h>

#define PIPC_EXPECT_OK(expr) EXPECT_EQ((expr), pipc::ReturnCode::kOk)
#define PIPC_EXPECT_GENERAL_ERROR(expr) EXPECT_EQ((expr), pipc::ReturnCode::kGeneralError)

namespace test
{
/// @defgroup Mock_MappedPtr_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mock_MappedPtr_UT
///     :id: TS_Mock_MappedPtr_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Test Design**
///
///         This test is about checking the functionalities of the MappedPtr object that are defined as mocks.
///         Main operations that are checked are about creating the object, opening it, some getters for the
///         object itself, some custom operators that are overloaded for the object (star and arrow), and 
///         the getter function of retrieving the internal underlying file descriptor of the object.
///
///     .. doxygengroup:: Mock_MappedPtr_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim

class Mock_MappedPtr_UT : public testing::Test
{
public:
    UserMappedPtr usermappedPtr;
    const char* defaultName = "MOCK_MAP_PTR";
    mode_t defaultMode      = 0666;
};

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create and initialise the mapped ptr object with the default name and default user permissions.**
///
/// **Test Steps**
///     #. Create and initialize a mapped ptr with the default name.
///     #. Create the name flag, representing the user's permissions that are set for the mapped ptr object.
///
/// **Expected Result:**
///     #. Mapped ptr object is created and initialised with the default name and the default permissions.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, create)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, init);
    usermappedPtr.user_init(pipc::utils::StringView{defaultName});

    EXPECT_CALL(usermappedPtr.mappedPtr, create_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    usermappedPtr.user_createNameFlag();
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Open successfully the mapped ptr object.**
///
/// **Test Steps**
///     #. Open the mapped ptr object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Created mapped ptr object is opened successfully.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, open)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, open).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    usermappedPtr.user_open();
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getter method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the get method call (marked with const) on the mapped ptr object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Created mapped ptr object is fetched successfully via const getter method call.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, getConst)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, get());
    usermappedPtr.user_getConst();
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getter method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the get method call (the standard one; not marked with const) on the mapped ptr object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Created mapped ptr object is fetched successfully via standard getter method call.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, getNonConst)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, get());
    usermappedPtr.user_getNonConst();
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const arrow operator (->) of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the arrow operator (custom defined, marked with const) on the mapped ptr object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Arrow operator (custom defined, marked with const) works as intended on the mapped ptr object.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, opArrowConst)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, operatorArrow_());
    usermappedPtr.user_operatorArrowConst();
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The arrow operator (->) of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the arrow operator (custom defined, not marked with const) on the mapped ptr object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Arrow operator (custom defined, not marked with const) works as intended on the mapped ptr object.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, opArrowNonConst)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, operatorArrow_());
    usermappedPtr.user_operatorArrowNonConst();
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const star operator (*) of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying internal value of the object to 50.
///     #. Invoke the star operator (custom defined, marked with const) on the mapped ptr object. This will fetch the internal underlying value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Star operator (custom defined, marked with const) works as intended on the mapped ptr object. It fetches the internal underlying value of the object, in this case, 50.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, opStarConst)
{
    int value = 50;
    EXPECT_CALL(usermappedPtr.mappedPtr, operatorStar_()).WillOnce([&]() -> int& { return value; });
    EXPECT_EQ(usermappedPtr.user_operatorStarConst(), 50);
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The star operator (*) of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying internal value of the object to 20.
///     #. Invoke the star operator (custom defined, not marked with const) on the mapped ptr object. This will fetch the internal underlying value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Star operator (custom defined, not marked with const) works as intended on the mapped ptr object. It fetches the internal underlying value of the object, in this case, 20.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, opStarNonConst)
{
    int value_ = 20;
    EXPECT_CALL(usermappedPtr.mappedPtr, operatorStar_()).WillOnce([&]() -> int& { return value_; });
    EXPECT_EQ(usermappedPtr.user_operatorStarNonConst(), 20);
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getFd method of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying file descriptor value of the object to 42.
///     #. Invoke the getFd method (custom defined, not marked with const) on the mapped ptr object. This will fetch the internal underlying file descriptor value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getFd method (custom defined, not marked with const) works as intended on the mapped ptr object. It fetches the internal underlying file descriptor value of the object, in this case, 42.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, getFdConst)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, getFd).WillOnce(testing::Return(42));
    EXPECT_EQ(usermappedPtr.user_getFdConst(), 42);
}

/// @addtogroup Mock_MappedPtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getFd method of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying file descriptor value of the object to 42.
///     #. Invoke the getFd method (custom defined, not marked with const) on the mapped ptr object. This will fetch the internal underlying file descriptor value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getFd method (custom defined, not marked with const) works as intended on the mapped ptr object. It fetches the internal underlying file descriptor value of the object, in this case, 42.
///
/// @endverbatim
TEST_F(Mock_MappedPtr_UT, getFdNonConst)
{
    EXPECT_CALL(usermappedPtr.mappedPtr, getFd).WillOnce(testing::Return(42));
    EXPECT_EQ(usermappedPtr.user_getFdNonConst(), 42);
}

} // namespace test
