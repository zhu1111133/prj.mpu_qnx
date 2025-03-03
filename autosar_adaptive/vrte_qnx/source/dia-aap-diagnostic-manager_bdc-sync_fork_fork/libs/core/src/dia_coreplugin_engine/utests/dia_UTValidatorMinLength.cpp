/*!
 * \file
 *
 * \brief     Unit test for ValidatorMinLength
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_InterfaceManager.h>
#include <dia_MessageBufferUDS.h>
#include <dia_MockServiceAccessInfo.h>
#include <dia_MockMessageBuffer.h>
#include <interfaces/dia_IMockValidationResultListener.h>

namespace dia {

namespace engine {

class UTvalidatorMinLength
   : public ::testing::Test
{
public:
   UTvalidatorMinLength()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorMinLength();
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorMinLength, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SessionControl_CorrectLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SessionControl_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SessionControl_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, 0x01U, 0x55U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_EcuReset_CorrectLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ECU_RESET, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_EcuReset_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ECU_RESET } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_EcuReset_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ECU_RESET, 0xF1U, 0x90U, 0x55U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReadDataByID_CorrectLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, 0xF1U, 0x90U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReadDataByID_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, 0xF1U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReadDataByID_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, 0xF1U, 0x90U, 0x55 } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReadDTC_CorrectLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReadDTC_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ClearDTC_CorrectLen_4 )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ClearDTC_CorrectLen_5 )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0x01U, 0x02U, 0x03U, 0x04U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ClearDTC_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SecurityAccess_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SecurityAccess_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SecurityAccess_SmallerLen_ValidationResultListener )
{
   std::vector<uint8_t> const             byteBuffer { defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS };
   MessageBuffer::tFuncSendResponse const pFuncResponseSend { nullptr };

   dia::engine::MockMessageBuffer msgBuffer( byteBuffer, pFuncResponseSend );

   msgBuffer.m_TestServiceId = defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS;

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IValidationResultListener, IValidationResultNotifier>() ) );

   IMockValidationResultListener mockValidationResultListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IValidationResultListener>( &mockValidationResultListener ) );

   IValidationResultListener* pListener { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IValidationResultListener>( &pListener ) ) && ( nullptr != pListener ) )
   {
      tDiaResult const retCode { DIA_SUCCESS };
      pListener->vOnValidatedRequestResult( retCode, msgBuffer );
   }
   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IValidationResultListener>( &mockValidationResultListener ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_SecurityAccess_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ControlDTC_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ControlDTC_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ControlDTC_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TransferExit_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TRANSFER_EXIT } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TransferExit_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TRANSFER_EXIT, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TransferData_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TRANSFER_DATA, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TransferData_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TRANSFER_DATA } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TransferData_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TRANSFER_DATA, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TesterPresent_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT, 0x00U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TesterPresent_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_TesterPresent_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT, 0x00U, 0xAAU } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_RequestFileTransfer_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER, 0x01U, 0x02U, 0x03U, 0x04U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_RequestFileTransfer_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_RequestFileTransfer_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_RoutineControl_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_RoutineControl_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_RoutineControl_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x01U, 0x02U, 0x03U, 0x04U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_WriteDataByID_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_WriteDataByID_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0x01U, 0x02U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_WriteDataByID_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0x01U, 0x02U, 0x03U, 0x04U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReqDataUpload_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_UPLOAD, 0x01U, 0x02U, 0x03U, 0x04U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReqDataUpload_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_UPLOAD, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReqDataUpload_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_UPLOAD, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReqDataDownload_MinLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x01U, 0x02U, 0x03U, 0x04U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReqDataDownload_SmallerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_ReqDataDownload_LargerLen )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_DefaultBranch )
{
   uint8_t          id = std::numeric_limits<uint8_t>::max();
   MessageBufferUDS msgBuffer( { id } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_DefaultBranch_LengthCheckSuccess )
{
   std::shared_ptr<MockServiceAccessInfo> mockServiceAccessInfo { std::make_shared<MockServiceAccessInfo>() };

   Validator::setAccessInformationServiceLevel( mockServiceAccessInfo );

   uint8_t          id = std::numeric_limits<uint8_t>::max();
   MessageBufferUDS msgBuffer( { id } );

   EXPECT_CALL( (MockServiceAccessInfo&) *mockServiceAccessInfo, getSubDIDSize() ).WillOnce( testing::Return( 0U ) );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   // cleanup
   Validator::setAccessInformationServiceLevel( nullptr );
   mockServiceAccessInfo = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorMinLength, test_DefaultBranch_LengthCheckFailed )
{
   std::shared_ptr<MockServiceAccessInfo> mockServiceAccessInfo { std::make_shared<MockServiceAccessInfo>() };

   Validator::setAccessInformationServiceLevel( mockServiceAccessInfo );

   uint8_t          id = std::numeric_limits<uint8_t>::max();
   MessageBufferUDS msgBuffer( { id } );

   EXPECT_CALL( (MockServiceAccessInfo&) *mockServiceAccessInfo, getSubDIDSize() ).WillOnce( testing::Return( 3U ) );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );

   // cleanup
   Validator::setAccessInformationServiceLevel( nullptr );
   mockServiceAccessInfo = nullptr;
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorMinLength
 */
TEST_F( UTvalidatorMinLength, test_addValidatorMinLength_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorMinLength( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
