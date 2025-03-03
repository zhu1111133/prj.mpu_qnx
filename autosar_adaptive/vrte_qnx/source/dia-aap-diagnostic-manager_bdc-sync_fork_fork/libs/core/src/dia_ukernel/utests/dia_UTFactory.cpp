/*!
 * \file
 *
 * \brief      UT for Factory Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2015 - 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"


#include <dia_core.h>

#include <dia_Factory.h>
#include <dia_defsUds.h>

namespace dia {

using namespace engine::defsUds;
namespace ukernel {

class TestObject
   : public Factory
{
   tDiaResult makeAdapters() override
   {
      return DIA_SUCCESS;
   };

   tDiaResult makeConfigurations() override
   {
      return DIA_SUCCESS;
   };

   tDiaResult makePlugins() override
   {
      return DIA_SUCCESS;
   };

   tDiaResult makeEngines() override
   {
      return DIA_SUCCESS;
   };
   tDiaResult makeProperties() override
   {
      return DIA_SUCCESS;
   };
   tDiaResult makeServiceHandlers() override
   {
      return DIA_SUCCESS;
   };
   tDiaResult makeEvents() override
   {
      return DIA_SUCCESS;
   };
};

class UTFactory
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestObject> m_TestObj { nullptr };

public:

   //! static Dummy Service Factory method
   static tDiaResult customFactoryServiceStatic( std::vector<std::string> const& f_Path );

   //! Dummy Service Factory method
   tDiaResult customFactoryService( std::vector<std::string> const& f_Path ) const;

   // suboptimal: copy&pasted from dia_ProtoFactory.cpp
   // const NRCConfig
   std::vector<NRCConfig> aTestNRCMapping = {
      { DIA_E_CONDITIONS_NOT_CORRECT,                         DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_OUT_OF_RANGE,                                   DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_SEQUENCE_ERROR,                                 DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_BUSY_REPEAT,                                    DIA_E_U8_UDS_BUSY_REPEAT                                    },
      { DIA_E_GENERAL_REJECT,                                 DIA_E_U8_UDS_GENERAL_REJECT                                 },
      { DIA_E_GENERAL_PROGRAMMING_FAILURE,                    DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                    },
      { DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT,       DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT       },
      { DIA_E_ROUTINE_NOT_COMPLETE,                           DIA_E_U8_UDS_ROUTINE_NOT_COMPLETE                           },
      { DIA_E_SECURITY_ACCESS_DENIED,                         DIA_E_U8_UDS_SECURITY_ACCESS_DENIED                         },
      { DIA_E_INVALID_SECURITY_KEY,                           DIA_E_U8_UDS_INVALID_KEY                                    },
      { DIA_E_EXCEED_NUMBER_OF_ATTEMPTS,                      DIA_E_U8_UDS_EXCEED_NUMBER_OF_ATTEMPTS                      },
      { DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED,                DIA_E_U8_UDS_REQUIRED_TIME_DELAY_NOT_EXPIRED                },
      { DIA_E_SERVICE_NOT_SUPPORTED,                          DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED                          },
      { DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION,        DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION        },
      { DIA_E_SUBFUNCTION_NOT_SUPPORTED,                      DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      },
      { DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION,    DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION    },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED,                   DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_DIR_READ,          DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_ADD,          DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_DELETE,       DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_READ,         DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_REPLACE,      DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER,                    DIA_E_U8_UDS_WRONG_BLOCK_SEQUENCE_NUMBER                    },
      { DIA_E_TRANSFER_DATA_SUSPENDED,                        DIA_E_U8_UDS_TRANSFER_DATA_SUSPENDED                        },
      { DIA_E_ENGINE_IS_RUNNING,                              DIA_E_U8_UDS_ENGINE_IS_RUNNING                              },
      { DIA_E_VEHICLE_SPEED_TOO_HIGH,                         DIA_E_U8_UDS_VEHICLE_SPEED_TOO_HIGH                         },
      { DIA_E_VOLTAGE_TOO_LOW,                                DIA_E_U8_UDS_VOLTAGE_TOO_LOW                                },
      { DIA_E_VOLTAGE_TOO_HIGH,                               DIA_E_U8_UDS_VOLTAGE_TOO_HIGH                               },
      { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED,                   DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED                          },
      { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION,        DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION        },
      { DIA_E_ACCESS_DID_NOT_SUPPORTED,                       DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION,            DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED,                   DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      },
      { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION,        DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION    },
      { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION,    DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL,              DIA_E_U8_UDS_SECURITY_ACCESS_DENIED                         },
      { DIA_E_ACCESS_INVALID_FORMAT,                          DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT       },
      { DIA_E_ACCESS_GENERAL_PROGRAMMING_FAILURE,             DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                    },
      { DIA_E_SERVICE_HANDLER_NOT_AVAILABLE,                  DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_IOCTRL_PRECONDITIONS_NOT_MATCHED,               DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL,    DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_UPLOAD_DOWNLOAD_REQUEST_NO_STRATEGY,            DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_UPLOAD_DOWNLOAD_TRANSFER_NO_STRATEGY,           DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_UPLOAD_DOWNLOAD_EXIT_NO_STRATEGY,               DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED,              DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      },
      { DIA_E_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION, DIA_E_U8_UDS_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION },
      { DIA_E_STORING_FAILED,                                 DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                    }
   };
   // end suboptimal
};

// ----------------------------------------------------------------------------

void UTFactory::SetUp()
{
   m_TestObj = std::make_shared<TestObject>();
   // load common NRC mapping
   m_TestObj->loadNRCMappings( aTestNRCMapping );
}

// ----------------------------------------------------------------------------

void UTFactory::TearDown()
{
   m_TestObj->clearNRCmappings();
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------

tDiaResult UTFactory::customFactoryServiceStatic( std::vector<std::string> const& /*f_Path*/ )
{
   // just a test method
   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTFactory::customFactoryService( std::vector<std::string> const& /*f_Path*/ ) const
{
   // just a test method
   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with incorrect conditions.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT value.
TEST_F( UTFactory, makeNRC_ConditionsNotCorrect_22 )
{
   EXPECT_EQ( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, m_TestObj->makeNRC( DIA_E_CONDITIONS_NOT_CORRECT ) );
   EXPECT_EQ( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, m_TestObj->makeNRC( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION ) );
   EXPECT_EQ( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, m_TestObj->makeNRC( DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with out of Range input.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_OUT_OF_RANGE value.
TEST_F( UTFactory, makeNRC_OutOfRange_31 )
{
   EXPECT_EQ( DIA_E_U8_UDS_OUT_OF_RANGE, m_TestObj->makeNRC( DIA_E_OUT_OF_RANGE ) );
   EXPECT_EQ( DIA_E_U8_UDS_OUT_OF_RANGE, m_TestObj->makeNRC( DIA_E_ACCESS_DID_NOT_SUPPORTED ) );
   EXPECT_EQ( DIA_E_U8_UDS_OUT_OF_RANGE, m_TestObj->makeNRC( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION ) );
   EXPECT_EQ( DIA_E_U8_UDS_OUT_OF_RANGE, m_TestObj->makeNRC( DIA_E_SERVICE_HANDLER_NOT_AVAILABLE ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with wrong sequence.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_SEQUENCE_ERROR value.
TEST_F( UTFactory, makeNRC_SequenceError_24 )
{
   EXPECT_EQ( DIA_E_U8_UDS_SEQUENCE_ERROR, m_TestObj->makeNRC( DIA_E_SEQUENCE_ERROR ) );
   EXPECT_EQ( DIA_E_U8_UDS_SEQUENCE_ERROR, m_TestObj->makeNRC( DIA_E_IOCTRL_PRECONDITIONS_NOT_MATCHED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with busy repeat.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_BUSY_REPEAT value.
TEST_F( UTFactory, makeNRC_BusyRepeat_21 )
{
   EXPECT_EQ( DIA_E_U8_UDS_BUSY_REPEAT, m_TestObj->makeNRC( DIA_E_BUSY_REPEAT ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with general reject.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_GENERAL_REJECT value.
TEST_F( UTFactory, makeNRC_GeneralReject_10 )
{
   EXPECT_EQ( DIA_E_U8_UDS_GENERAL_REJECT, m_TestObj->makeNRC( DIA_E_GENERAL_REJECT ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with general programming failure.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE value.
TEST_F( UTFactory, makeNRC_GeneralProgrammingFailure_72 )
{
   EXPECT_EQ( DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE, m_TestObj->makeNRC( DIA_E_GENERAL_PROGRAMMING_FAILURE ) );
   EXPECT_EQ( DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE, m_TestObj->makeNRC( DIA_E_ACCESS_GENERAL_PROGRAMMING_FAILURE ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with invalid length and invalid format.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT value.
TEST_F( UTFactory, makeNRC_InvalidLengthOrFormat_13 )
{
   EXPECT_EQ( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_TestObj->makeNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT ) );
   EXPECT_EQ( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_TestObj->makeNRC( DIA_E_ACCESS_INVALID_FORMAT ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with storing failed.
///
/// Expected result:
///    Function returns DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE value.
TEST_F( UTFactory, makeNRC_EventMemoryStoringFailed )
{
   EXPECT_EQ( DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE, m_TestObj->makeNRC( DIA_E_STORING_FAILED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with unsupported subfunction.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED value.
TEST_F( UTFactory, makeNRC_SubfunctionNotSupported_12 )
{
   EXPECT_EQ( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED, m_TestObj->makeNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ) );
   EXPECT_EQ( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED, m_TestObj->makeNRC( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED ) );
   EXPECT_EQ( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED, m_TestObj->makeNRC( DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with subfunction not supported in active session.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION value.
TEST_F( UTFactory, makeNRC_SubfunctionNotSupportedInActiveSession_7E )
{
   EXPECT_EQ( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION, m_TestObj->makeNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION ) );
   EXPECT_EQ( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION, m_TestObj->makeNRC( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with service not supported.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED value.
TEST_F( UTFactory, makeNRC_ServiceNotSupported_11 )
{
   EXPECT_EQ( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED, m_TestObj->makeNRC( DIA_E_SERVICE_NOT_SUPPORTED ) );
   EXPECT_EQ( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED, m_TestObj->makeNRC( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with service not supported in active session.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION value.
TEST_F( UTFactory, makeNRC_ServiceNotSupportedInActiveSession_7F )
{
   EXPECT_EQ( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION, m_TestObj->makeNRC( DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION ) );
   EXPECT_EQ( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION, m_TestObj->makeNRC( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with security access denied.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_SECURITY_ACCESS_DENIED value.
TEST_F( UTFactory, makeNRC_SecurityAccessDenied_33 )
{
   EXPECT_EQ( DIA_E_U8_UDS_SECURITY_ACCESS_DENIED, m_TestObj->makeNRC( DIA_E_SECURITY_ACCESS_DENIED ) );
   EXPECT_EQ( DIA_E_U8_UDS_SECURITY_ACCESS_DENIED, m_TestObj->makeNRC( DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with routine not complete.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_ROUTINE_NOT_COMPLETE value.
TEST_F( UTFactory, makeNRC_RoutineNotComplete_23 )
{
   EXPECT_EQ( DIA_E_U8_UDS_ROUTINE_NOT_COMPLETE, m_TestObj->makeNRC( DIA_E_ROUTINE_NOT_COMPLETE ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with invalid key.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_INVALID_KEY value.
TEST_F( UTFactory, makeNRC_InvalidSecurityKey_35 )
{
   EXPECT_EQ( DIA_E_U8_UDS_INVALID_KEY, m_TestObj->makeNRC( DIA_E_INVALID_SECURITY_KEY ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with exceed number of attempts.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_EXCEED_NUMBER_OF_ATTEMPTS value.
TEST_F( UTFactory, makeNRC_ExceedNumberOfAttempts_36 )
{
   EXPECT_EQ( DIA_E_U8_UDS_EXCEED_NUMBER_OF_ATTEMPTS, m_TestObj->makeNRC( DIA_E_EXCEED_NUMBER_OF_ATTEMPTS ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with required time delay not expired.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_REQUIRED_TIME_DELAY_NOT_EXPIRED value.
TEST_F( UTFactory, makeNRC_RequiredTimeDelayNotExpired_37 )
{
   EXPECT_EQ( DIA_E_U8_UDS_REQUIRED_TIME_DELAY_NOT_EXPIRED, m_TestObj->makeNRC( DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with upload / download not accepted.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED value.
TEST_F( UTFactory, makeNRC_UploadDownloadNotAccepted_70 )
{
   EXPECT_EQ( DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED, m_TestObj->makeNRC( DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with wrong block sequence number.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_WRONG_BLOCK_SEQUENCE_NUMBER value.
TEST_F( UTFactory, makeNRC_WrongBlockSequenceNumber_73 )
{
   EXPECT_EQ( DIA_E_U8_UDS_WRONG_BLOCK_SEQUENCE_NUMBER, m_TestObj->makeNRC( DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with transferred data suspended.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_TRANSFER_DATA_SUSPENDED value.
TEST_F( UTFactory, makeNRC_TransferDataSuspended_71 )
{
   EXPECT_EQ( DIA_E_U8_UDS_TRANSFER_DATA_SUSPENDED, m_TestObj->makeNRC( DIA_E_TRANSFER_DATA_SUSPENDED ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with engine is running.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_ENGINE_IS_RUNNING value.
TEST_F( UTFactory, makeNRC_EngineIsRunning_83 )
{
   EXPECT_EQ( DIA_E_U8_UDS_ENGINE_IS_RUNNING, m_TestObj->makeNRC( DIA_E_ENGINE_IS_RUNNING ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with vehicle speed too high.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_VEHICLE_SPEED_TOO_HIGH value.
TEST_F( UTFactory, makeNRC_VehicleSpeedTooHigh_88 )
{
   EXPECT_EQ( DIA_E_U8_UDS_VEHICLE_SPEED_TOO_HIGH, m_TestObj->makeNRC( DIA_E_VEHICLE_SPEED_TOO_HIGH ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with voltage too low.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_VOLTAGE_TOO_LOW value.
TEST_F( UTFactory, makeNRC_VoltageTooLow_93 )
{
   EXPECT_EQ( DIA_E_U8_UDS_VOLTAGE_TOO_LOW, m_TestObj->makeNRC( DIA_E_VOLTAGE_TOO_LOW ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call make NRC with voltage too high.
///
/// Expected result:
///    Functions return DIA_E_U8_UDS_VOLTAGE_TOO_HIGH value.
TEST_F( UTFactory, makeNRC_VoltageTooHigh_92 )
{
   EXPECT_EQ( DIA_E_U8_UDS_VOLTAGE_TOO_HIGH, m_TestObj->makeNRC( DIA_E_VOLTAGE_TOO_HIGH ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call adding and getting factory method.
///
/// Expected result:
///    Return pointer to function.
TEST_F( UTFactory, addAndGetFactoryMethod )
{
   auto func_pointer1 = std::bind( &UTFactory::customFactoryService, this, std::placeholders::_1 );

   m_TestObj->addFactoryMethod( "DiagTestFactoryMethod", func_pointer1 );

   auto sessionFactoryMethod = m_TestObj->getFactoryMethod( "DiagTestFactoryMethod" );

   EXPECT_NE( nullptr, sessionFactoryMethod );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call adding and calling factory method and afterwards we will remove this method from set.
///
/// Expected result:
///    Return DIA_SUCCESS.
TEST_F( UTFactory, addAndCallFactoryMethodGeneric )
{
   std::string const nameFactory { "DiagTestFactoryMethod" };

   m_TestObj->addFactoryMethodGeneric( nameFactory, UTFactory::customFactoryServiceStatic );

   EXPECT_FALSE( m_TestObj->hasFactoryMethodGeneric( "IUseWrongIdentifier" ) );
   EXPECT_TRUE( m_TestObj->hasFactoryMethodGeneric( nameFactory ) );

   std::vector<std::string> const tmpParameter { "A", "B" };
   auto const                     retCodeCallFactory { m_TestObj->callFactoryMethodGeneric<tDiaResult>( nameFactory, tmpParameter ) };

   EXPECT_EQ( DIA_SUCCESS, retCodeCallFactory.first );
   EXPECT_EQ( DIA_SUCCESS, retCodeCallFactory.second );

   EXPECT_TRUE( m_TestObj->deleteFactoryMethodGeneric( nameFactory ) );
   EXPECT_FALSE( m_TestObj->deleteFactoryMethodGeneric( nameFactory ) );

   EXPECT_FALSE( m_TestObj->hasFactoryMethodGeneric( nameFactory ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTFactory, addFactoryMethodGeneric_Failed )
{
   std::string const nameFactory { "DiagTestFactoryMethod" };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addFactoryMethodGeneric( nameFactory, UTFactory::customFactoryServiceStatic ) );
   EXPECT_EQ( DIA_FAILED, m_TestObj->addFactoryMethodGeneric( nameFactory, UTFactory::customFactoryServiceStatic ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTFactory, getFactoryMethodGeneric )
{
   std::string const nameFactory { "DiagTestFactoryMethod" };

   m_TestObj->addFactoryMethodGeneric( nameFactory, UTFactory::customFactoryServiceStatic );

   auto factoryMethod_fp = m_TestObj->getFactoryMethodGeneric<tDiaResult>( nameFactory );

   EXPECT_NE( nullptr, factoryMethod_fp );
}

// ----------------------------------------------------------------------------

TEST_F( UTFactory, getFactoryMethodGeneric_Failed )
{
   std::string const nameFactory { "DiagTestFactoryMethod" };

   auto factoryMethod_fp = m_TestObj->getFactoryMethodGeneric<tDiaResult>( nameFactory );

   EXPECT_EQ( nullptr, factoryMethod_fp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call adding and calling factory method with wrong return type.
///
/// Expected result:
///    Return DIA_FAILED.
TEST_F( UTFactory, addAndCallFactoryMethod_WrongReturnType )
{
   m_TestObj->addFactoryMethodGeneric( "DiagTestFactoryMethod", UTFactory::customFactoryServiceStatic );

   std::vector<std::string> const tmpParameter { "A", "B" };
   auto const                     retCodeCallFactory { m_TestObj->callFactoryMethodGeneric<std::string>( "DiagTestFactoryMethod", tmpParameter ) };

   EXPECT_EQ( DIA_FAILED, retCodeCallFactory.first );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call factory method which is not available.
///
/// Expected result:
///    Return DIA_FAILED.
TEST_F( UTFactory, callFactoryMethod_doesNotExist )
{
   std::vector<std::string> const tmpParameter { "A", "B" };
   auto const                     retCodeCallFactory { m_TestObj->callFactoryMethodGeneric<tDiaResult>( "DiagTestFactoryMethod", tmpParameter ) };

   EXPECT_EQ( DIA_FAILED, retCodeCallFactory.first );
}

// ----------------------------------------------------------------------------

/// Description:
///    Getting factory method which is not available.
///
/// Expected result:
///    Return nullptr.
TEST_F( UTFactory, getFactoryMethod_doesNotExist )
{
   auto sessionFactoryMethod = m_TestObj->getFactoryMethod( "DiagTestFactoryMethodDoesNotExist" );

   EXPECT_EQ( nullptr, sessionFactoryMethod );
}

// ----------------------------------------------------------------------------

/// Description:
///    Loading an array of NRCs.
///
/// Expected result:
///    Return DIA_SUCCESS.
TEST_F( UTFactory, loadNRCMappingArray )
{
   NRCConfig* aTestNRCMapping_TMP = &aTestNRCMapping[0];
   tDiaResult retCode             = m_TestObj->loadNRCMappings( aTestNRCMapping_TMP, static_cast<uint16_t>( aTestNRCMapping.size() ) );

   EXPECT_EQ( DIA_SUCCESS, retCode );
}

// ----------------------------------------------------------------------------

/// Description:
///    Loading an array of NRCs.
///
/// Expected result:
///    Return DIA_SUCCESS.
TEST_F( UTFactory, loadNRCMapping )
{
   NRCConfig  aTestNRCMapping_TMP = aTestNRCMapping[0];
   tDiaResult retCode             = m_TestObj->loadNRCMapping( aTestNRCMapping_TMP );

   EXPECT_EQ( DIA_SUCCESS, retCode );
}

// ----------------------------------------------------------------------------

/// Description:
///    Getting registered Adapters.
///
/// Expected result:
///    Return 0.
TEST_F( UTFactory, getAdapters )
{
   std::list<std::shared_ptr<Adapter>> result = m_TestObj->getAdapters();

   EXPECT_EQ( 0U, result.size() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Getting registered Plugins.
///
/// Expected result:
///    Return 0.
TEST_F( UTFactory, getPlugins )
{
   std::list<std::shared_ptr<Plugin>> result = m_TestObj->getPlugins();

   EXPECT_EQ( 0U, result.size() );
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
