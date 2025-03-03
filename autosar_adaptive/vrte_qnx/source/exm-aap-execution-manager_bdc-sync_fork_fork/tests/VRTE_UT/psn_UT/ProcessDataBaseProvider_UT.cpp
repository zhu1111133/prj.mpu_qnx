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
/// @file      ProcessDataBaseProvider_UT.cpp
/// @brief     Unit tests for the ProcessStateNotifier class
/// @author    Iulian Roman
//====================================================================================

#include "TestLogger.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "Mock_ProcessDatabase.hpp"
#include "utils/PmrTypes.hpp"
#include "gtest/gtest.h"

#define protected public
#define private public

#include "ProcessDataBaseProvider.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace pdbp
{
class ProcessDataBaseProvider_Test : public ProcessDataBaseProvider
{
public:
    ProcessDataBaseProvider_Test() : ProcessDataBaseProvider::ProcessDataBaseProvider()
    {
        // left empty
    }
};
} // namespace pdbp

namespace testing
{

/// @brief   Fixture for Process DataBase Provider unit test

/// @page ProcessDataBaseProvider_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessDataBaseProvider_UT
///      :id: TS_UT_ProcessDataBaseProvider
///      :status: accepted
///      :tests: SC_EXM_PSN
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of ProcessDataBaseProvider_UT class.
///
///      **Test Design**
///
///         Google test for ProcessDataBaseProvider_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDataBaseProvider_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDataBaseProvider_UT
class ProcessDataBaseProvider_UT : public ::testing::Test
{
public:

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        logger.resetLock();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        logger.resetLock();
        ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Clear();
    }

    pdbp::ProcessDataBaseProvider_Test pdb_linux{};
};

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoInitSucceed)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    ara::core::Result<void> retObject = pdb_linux.Init();
    EXPECT_TRUE(retObject.HasValue());
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Init returns failure*
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoInitFailure)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kQueueEmpty));
    ara::core::Result<void> retObject = pdb_linux.Init();
    EXPECT_FALSE(retObject.HasValue());
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendProcessWithId passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendProcessWithIdSucceeded)
{
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    bool retObject = pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    EXPECT_EQ(retObject, true);
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendProcessWithId failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendProcessWithIdFailed)
{
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    bool retObject = pdb_linux.AppendProcessWithId(f_processArPath, f_processId);
    retObject = pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    EXPECT_EQ(retObject, false);
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendFuncGroupStateWithId pass**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendFuncGroupStateWithIdSucceeded)
{
    const utils::PmrString& f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    bool retObject = pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

    EXPECT_EQ(retObject, true);
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendFuncGroupStateWithId fail**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendFuncGroupStateWithIdFailed)
{   
    const utils::PmrString& f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    bool retObject = pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);
    retObject = pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);
    EXPECT_EQ(retObject, false);
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CleanProcessDataBase**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoCleanProcessDataBase)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    pdb_linux.Init();

    exm::psc::ProcessDatabase* process_db_holder = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(process_db_holder);
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, operatorArrow_())
        .WillRepeatedly(::testing::Return(process_db_holder));
    ara::core::Result<void> retObject = pdb_linux.CleanProcessDataBase();
    EXPECT_EQ(retObject.HasValue(), true);
    delete process_db_holder;
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WriteProcessDataBase**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoWriteProcessDataBase)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    pdb_linux.Init();
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    const utils::PmrString& f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

    exm::psc::ProcessDatabase* process_db_holder = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(process_db_holder);
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, operatorArrow_())
        .WillRepeatedly(::testing::Return(process_db_holder));    
    ara::core::Result<void> retObject = pdb_linux.WriteProcessDataBase();
    EXPECT_EQ(retObject.HasValue(), true);
    delete process_db_holder;
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WriteProcessDataBase max processId**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoWriteProcessDataBase_MaxProcessId)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    pdb_linux.Init();
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};


    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
    {
        utils::PmrString val{ara::core::to_string(i), utils::DaemonMemoryPool::get().get_memory_resource()};

        pdb_linux.AppendProcessWithId(
                f_processArPath + val, static_cast<exm::AppInstId>(static_cast<uint32_t>(f_processId) + i));
    }

    const utils::PmrString& f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

    exm::psc::ProcessDatabase* process_db_holder = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(process_db_holder);
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, operatorArrow_())
        .WillRepeatedly(::testing::Return(process_db_holder));   
    ara::core::Result<void> retObject = pdb_linux.WriteProcessDataBase();
    EXPECT_EQ(retObject.HasValue(), true);
    delete process_db_holder;
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WriteProcessDataBase setProc error**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoWriteProcessDataBase_setProcError)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    pdb_linux.Init();
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
    {   
        utils::PmrString val{ara::core::to_string(i), utils::DaemonMemoryPool::get().get_memory_resource()};

        pdb_linux.AppendProcessWithId(
                f_processArPath + val, static_cast<exm::AppInstId>(static_cast<uint32_t>(f_processId) + i));
    }

    const utils::PmrString& f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

   Mock_ProcessDatabase* process_db_holder = new Mock_ProcessDatabase();
    ::testing::DefaultValue<Mock_ProcessDatabase const*>::Set(process_db_holder);
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, operatorArrow_())
        .WillRepeatedly(::testing::Return(process_db_holder));
    EXPECT_CALL(*process_db_holder, setProc(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(false));    
    ara::core::Result<void> retObject = pdb_linux.WriteProcessDataBase();
    EXPECT_EQ(retObject.HasValue(), false);
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kGeneralError);
    delete process_db_holder;
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WriteProcessDataBase setState error**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoWriteProcessDataBase_setStateError)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    pdb_linux.Init();
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
    {   
        utils::PmrString val{ara::core::to_string(i), utils::DaemonMemoryPool::get().get_memory_resource()};
        
        pdb_linux.AppendProcessWithId(
                f_processArPath + val, static_cast<exm::AppInstId>(static_cast<uint32_t>(f_processId) + i));
    }

    const utils::PmrString& f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

   Mock_ProcessDatabase* process_db_holder = new Mock_ProcessDatabase();
    ::testing::DefaultValue<Mock_ProcessDatabase const*>::Set(process_db_holder);
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, operatorArrow_())
        .WillRepeatedly(::testing::Return(process_db_holder));
    EXPECT_CALL(*process_db_holder, setProc(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(true));
    EXPECT_CALL(*process_db_holder, setState(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(false));      
    ara::core::Result<void> retObject = pdb_linux.WriteProcessDataBase();
    EXPECT_EQ(retObject.HasValue(), false);
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kGeneralError);
    delete process_db_holder;
}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WriteProcessDataBase max funcGroupStateId**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoWriteProcessDataBase_MaxFuncGroupStateId)
{
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, create(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    pdb_linux.Init();
    const utils::PmrString& f_processArPath{"xaap/proc1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    utils::PmrString f_funcGroupStateArPath{"xaap/func1", utils::DaemonMemoryPool::get().get_memory_resource()};

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);
    
    for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
    {
        utils::PmrString val{ara::core::to_string(i), utils::DaemonMemoryPool::get().get_memory_resource()};

        pdb_linux.AppendFuncGroupStateWithId(
                f_funcGroupStateArPath + val, static_cast<int16_t>(f_funcGroupStateId) + i);
    }
    exm::psc::ProcessDatabase* process_db_holder = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(process_db_holder);
    EXPECT_CALL(pdb_linux.m_ProcessDatabaseMap, operatorArrow_())
        .WillRepeatedly(::testing::Return(process_db_holder));   
    ara::core::Result<void> retObject = pdb_linux.WriteProcessDataBase();
    EXPECT_EQ(retObject.HasValue(), true);
    delete process_db_holder;
}

} // namespace testing
} // namespace exm
