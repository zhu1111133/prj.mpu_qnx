//! @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "AuthenticationAppl.h"
#include "CancellationHandlerTest.h"
#include "ClientAuthenticationAppl.h"
#include "DiagnosticConversationTest.h"
#include "EcuResetRequestAppl.h"
#include "GenericDataElementServiceAppl.h"
#include "GenericDataIdentifierServiceAppl.h"
#include "GenericRoutineControlServiceAppl.h"
#include "GenericUdsServiceAppl.h"
#include "routine_typed_interface/routine_typed_interface_array_int16_app.h"
#include "routine_typed_interface/routine_typed_interface_boolean_app.h"
#include "routine_typed_interface/routine_typed_interface_float_app.h"
#include "routine_typed_interface/routine_typed_interface_int16_app.h"
#include "routine_typed_interface/routine_typed_interface_int32_app.h"
#include "routine_typed_interface/routine_typed_interface_int8_app.h"
#include "routine_typed_interface/routine_typed_interface_uint16_app.h"
#include "routine_typed_interface/routine_typed_interface_uint32_app.h"
#include "routine_typed_interface/routine_typed_interface_uint8_app.h"
#include "routine_typed_interface/routine_typed_interface_uint8_uint16_app.h"
#include "routine_typed_interface/routine_typed_interface_vector_uint16_app.h"
#include "routine_typed_interface/System_Supplier_Specific_Typed_Interface_Appl.h"
#include "SecurityAccessAppl.h"
#include "TestApps_fileParser.hpp"
#include <ara/core/string.h>
#include <ara/exec/execution_client.h>
#include <ara/runtime.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <chrono>
#include <csignal>
#include <thread>

#include "dataidentifier_typed_interface/dataidentifier_typed_interface_array_int16_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_boolean_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_float_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_int16_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_int32_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_int8_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_uint16_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_uint32_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_uint8_app.h"
#include "dataidentifier_typed_interface/dataidentifier_typed_interface_vector_uint16_app.h"

#include "dataelement_typed_interface/dataelement_typed_interface_array_int16_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_array_uint8_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_boolean_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_float_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_int16_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_int32_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_int8_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_uint16_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_uint32_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_uint8_app.h"
#include "dataelement_typed_interface/dataelement_typed_interface_vector_uint16_app.h"


#include <ara/core/initialization.h>
#include <ara/log/log_stream.h>
#include <ara/log/logger.h>

#define SID_READ_DATA_BY_IDENTIFIER                    0x22U
#define SID_WRITE_DATA_BY_IDENTIFIER                   0x2EU
#define SID_READ_DATA_BY_ELEMENT                       0x2FU
#define SID_ROUTINE_CONTROL                            0x31U
#define SID_REQUEST_DOWNLOAD                           0x34U
#define SID_TRANSFER_DATA                              0x36U
#define SID_REQUEST_EXIT                               0x37U
#define SID_REQUEST_FILE_TRANSFER                      0x38U
#define SID_SECURITY_ACCESS                            0x27U
#define SID_COMMUNICATION_CONTROL                      0x28U
#define SID_AUTHENTICATION                             0x29U
#define SYSTEM_SUPPLIER_SPECIFIC_TYPED_INTERFACE       0x88U
#define ROUTINE_TYPED_INTERFACE_INT32                  0x89U
#define ROUTINE_TYPED_INTERFACE_FLOAT                  0x91U
#define ROUTINE_TYPED_INTERFACE_INT16                  0x92U
#define ROUTINE_TYPED_INTERFACE_VECTOR_UINT16          0x93U
#define ROUTINE_TYPED_INTERFACE_INT8                   0x94U
#define ROUTINE_TYPED_INTERFACE_UINT16                 0x95U
#define ROUTINE_TYPED_INTERFACE_UINT32                 0x96U
#define ROUTINE_TYPED_INTERFACE_UINT8                  0x98U
#define ROUTINE_TYPED_INTERFACE_BOOLEAN                0x99U
#define ROUTINE_TYPED_INTERFACE_ARRAY_INT16            0x9AU
#define ECU_RESET_SERVICE                              0x11U

#define DATAIDENTIFIER_TYPED_INTERFACE_UINT8           0x9BU
#define DATAIDENTIFIER_TYPED_INTERFACE_INT8            0x9CU
#define DATAIDENTIFIER_TYPED_INTERFACE_UINT16          0x9DU
#define DATAIDENTIFIER_TYPED_INTERFACE_INT16           0x9EU
#define DATAIDENTIFIER_TYPED_INTERFACE_UINT32          0x9FU
#define DATAIDENTIFIER_TYPED_INTERFACE_INT32           0xA0U
#define DATAIDENTIFIER_TYPED_INTERFACE_FLOAT           0xA1U
#define DATAIDENTIFIER_TYPED_INTERFACE_BOOLEAN         0xA2U
#define DATAIDENTIFIER_TYPED_INTERFACE_ARRAY_INT16     0xA3U
#define DATAIDENTIFIER_TYPED_INTERFACE_VECTOR_UINT16   0xA4U

#define DATAELEMENT_TYPED_INTERFACE_UINT8              0xA5U
#define DATAELEMENT_TYPED_INTERFACE_INT8               0xA6U
#define DATAELEMENT_TYPED_INTERFACE_UINT16             0xA7U
#define DATAELEMENT_TYPED_INTERFACE_INT16              0xA8U
#define DATAELEMENT_TYPED_INTERFACE_UINT32             0xA9U
#define DATAELEMENT_TYPED_INTERFACE_INT32              0xAAU
#define DATAELEMENT_TYPED_INTERFACE_FLOAT              0xABU
#define DATAELEMENT_TYPED_INTERFACE_BOOLEAN            0xACU
#define DATAELEMENT_TYPED_INTERFACE_ARRAY_INT16        0xADU
#define DATAELEMENT_TYPED_INTERFACE_VECTOR_UINT16      0xAEU
#define ROUTINE_TYPED_INTERFACE_UINT8_UINT16           0xAFU
#define DATAELEMENT_TYPED_INTERFACE_ARRAY_UINT8        0xB0U
#define CUSTOM_SERVICE_0xBE                            0xBEU

std::shared_ptr<ara::diag::test::TestAppHelper> ara::diag::test::TestAppHelper::mpInstance = nullptr;
std::promise<void>                              m_TerminateProcessPromise;
// if this bit is set to true the file DataTransferred.txt will be written into folder '/tmp'.
// In case of huge data transfer ('Garagetest') this file could grow too huge and leads to out of memory errors.
// the default value of this boolean is 'false'
bool g_LoggingEnabled = false;

void sigHandler( int /*f_sig*/ )
{
   std::cout << "Caught SIGTERM!" << std::endl;

   m_TerminateProcessPromise.set_value();
}

int main( int argc, char* argv[] )
{
   ara::core::Result<void> rt;

   rt = ara::core::Initialize();

   if( rt.HasValue() == false )
   {
      ara::core::ErrorCode ec = rt.Error();
      std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
      exit( EXIT_FAILURE );
   }

   struct sigaction act;

   sigemptyset( &act.sa_mask );
   act.sa_handler = sigHandler;
   act.sa_flags   = 0;

   if( -1 == sigaction( SIGINT, &act, NULL ) )
   {
      std::cout << "Calling sigaction() failed" << std::endl;
      exit( EXIT_FAILURE );
   }

   if( -1 == sigaction( SIGTERM, &act, NULL ) )
   {
      std::cout << "Calling sigaction() failed" << std::endl;
      exit( EXIT_FAILURE );
   }

   uint16_t port = 14000;        // default

   for( int i = 1; i < argc; i++ )
   {
      std::string arg = argv[i];

      if( arg == "-p" )
      {
         if( isdigit( *argv[i + 1] ) )
         {
            port = static_cast<uint16_t>( atoi( argv[i + 1] ) );
            std::cout << "Port number set to " << port << " through command line" << std::endl;
            i++;
         }
      }
      else if( arg == "-l" )
      {
         g_LoggingEnabled = true;
         std::cout << "Logging is enabled (DataTransferred.txt)" << std::endl;
      }
      else if( arg == "-c" )
      {
         std::cout << "Conversation TestApp Enabled" << std::endl;
      }
      else
      {
         std::cout << "Command not supported. Exit" << std::endl;
         exit( EXIT_FAILURE );
      }
   }
   bosch::vrte::exm::ExecutionClientExt exm;
   std::string                          process_identifier( exm.GetProcessIdentifier() );

   (void) ara::Runtime::GetInstance( "/" + process_identifier );

   auto testerHelper = ara::diag::test::TestAppHelper::getInstanceOfTesterHelper();

   DiagnosticConversationTest* diagConversationTest = nullptr;

   diagConversationTest = new DiagnosticConversationTest( testerHelper );
   diagConversationTest->setDiagnosticConversationNotifiers();

   testerHelper->setSubject( diagConversationTest );

   CancellationHandlerTest* cancellationHandlerTest = nullptr;

   cancellationHandlerTest = new CancellationHandlerTest( testerHelper );

   testerHelper->setSubject( cancellationHandlerTest );

   // Load JSON file
   testerHelper->startTCPServer( port );
   testerHelper->getTestAppData( ara::diag::test::CommandTypes::enUpdateFromJson );

   std::vector<std::shared_ptr<ara::diag::GenericDataIdentifier>>       GenericDataIdentifier_list;
   std::vector<std::shared_ptr<bosch::vrte::dia::GenericDataElement>>   GenericDataElement_list;
   std::vector<std::shared_ptr<ara::diag::swc1::AuthenticationAppl>>    AuthenticationAppl_list;
   std::vector<std::shared_ptr<ara::diag::swc1::GenericUdsServiceAppl>> GenericUdsServiceAppl_list;
   std::vector<std::shared_ptr<ara::diag::swc1::SecurityAccessAppl>>    SecurityAccessAppl_list;
   std::vector<std::shared_ptr<ara::diag::GenericRoutine>>              GenericRoutine_list;
   std::vector<std::shared_ptr<ara::diag::swc1::EcuResetRequestAppl>>   EcuResetRequest_list;

   // create a map of (InstanceSpecifier, SID)
   std::map<ara::core::String, uint8_t> sidInstanceSpecifierMap = {
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/Port_systemSupplierIdentifierDataIdentifier",                SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_RecordMeasuredStoredValue",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_FirmwareSoftwareIdentification",              SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_CalibrationSoftwareIdentification",           SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_BootSoftwareIdentification",                  SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_ApplicationSoftwareIdentification",           SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_ApplicationDataFingerprint",                  SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_ActiveDiagnosticSession",                     SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_PartSerialNumber",                            SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_VINDataIdentifier",                           SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_10KB_Data",                    SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Config_Update_DataIdentifier",                SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_VehicleManufacturerECUHardwareNumber",        SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_TesterSerialNumberDataIdentifier",            SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_ProgrammingDateDataIdentifier",               SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_0",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_1",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_2",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_3",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_4",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_5",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_6",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_8KB_Data_7",                   SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DID_F1AD_GenericDataIdentifier_WithGaps",     SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_uint8",                      DATAIDENTIFIER_TYPED_INTERFACE_UINT8         },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_int8",                       DATAIDENTIFIER_TYPED_INTERFACE_INT8          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_uint16",                     DATAIDENTIFIER_TYPED_INTERFACE_UINT16        },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_int16",                      DATAIDENTIFIER_TYPED_INTERFACE_INT16         },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_uint32",                     DATAIDENTIFIER_TYPED_INTERFACE_UINT32        },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_int32",                      DATAIDENTIFIER_TYPED_INTERFACE_INT32         },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_float",                      DATAIDENTIFIER_TYPED_INTERFACE_FLOAT         },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_bool",                       DATAIDENTIFIER_TYPED_INTERFACE_BOOLEAN       },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_array_int16",                DATAIDENTIFIER_TYPED_INTERFACE_ARRAY_INT16   },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataIdentifier_Typed_Interface_vector_uint16",              DATAIDENTIFIER_TYPED_INTERFACE_VECTOR_UINT16 },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_uint8",                         DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_int8",                          DATAELEMENT_TYPED_INTERFACE_INT8             },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_uint16",                        DATAELEMENT_TYPED_INTERFACE_UINT16           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_int16",                         DATAELEMENT_TYPED_INTERFACE_INT16            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_uint32",                        DATAELEMENT_TYPED_INTERFACE_UINT32           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_int32_gap1",                    DATAELEMENT_TYPED_INTERFACE_INT32            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_int32_gap2",                    DATAELEMENT_TYPED_INTERFACE_INT32            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_float",                         DATAELEMENT_TYPED_INTERFACE_FLOAT            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_bool",                          DATAELEMENT_TYPED_INTERFACE_BOOLEAN          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_array_int16",                   DATAELEMENT_TYPED_INTERFACE_ARRAY_INT16      },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_Typed_Interface_vector_uint16",                 DATAELEMENT_TYPED_INTERFACE_VECTOR_UINT16    },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_EcuReset_Hard",                               ECU_RESET_SERVICE                            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_EcuReset_KeyOnOff",                           ECU_RESET_SERVICE                            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_EcuReset_Soft",                               ECU_RESET_SERVICE                            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/"
        "Port_systemSupplierECUHardwareNumberDataIdentifier",
        SID_READ_DATA_BY_IDENTIFIER },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/"
        "Port_systemSupplierECUHardwareVersionNumberDataIdentifier",
        SID_READ_DATA_BY_IDENTIFIER },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/Port_qualificationTestSession0DataIdentifier",               SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/Port_qualificationTestSession1DataIdentifier",               SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/Port_qualificationTestSession2DataIdentifier",               SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_requestDownload",                             SID_REQUEST_DOWNLOAD                         },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_transferData",                                SID_TRANSFER_DATA                            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_requestFileTransfer",                         SID_REQUEST_FILE_TRANSFER                    },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pCommunicationControl",                                      SID_COMMUNICATION_CONTROL                    },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_systemSupplierSpecificRoutine",               SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_systemSupplierSpecificRoutine_typed",         SYSTEM_SUPPLIER_SPECIFIC_TYPED_INTERFACE     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_int32",                             ROUTINE_TYPED_INTERFACE_INT32                },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_uint8",                             ROUTINE_TYPED_INTERFACE_UINT8                },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_int8",                              ROUTINE_TYPED_INTERFACE_INT8                 },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_uint16",                            ROUTINE_TYPED_INTERFACE_UINT16               },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_vector_uint16",                     ROUTINE_TYPED_INTERFACE_VECTOR_UINT16        },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_array_int16",                       ROUTINE_TYPED_INTERFACE_ARRAY_INT16          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_int16",                             ROUTINE_TYPED_INTERFACE_INT16                },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_uint32",                            ROUTINE_TYPED_INTERFACE_UINT32               },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_float",                             ROUTINE_TYPED_INTERFACE_FLOAT                },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_boolean",                           ROUTINE_TYPED_INTERFACE_BOOLEAN              },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pRoutine_Typed_Interface_uint8_uint16",                      ROUTINE_TYPED_INTERFACE_UINT8_UINT16         },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_requestTransferExit",                         SID_REQUEST_EXIT                             },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_SecaLvl1",                                    SID_SECURITY_ACCESS                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_SecaLvl2",                                    SID_SECURITY_ACCESS                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_SecaLvl3",                                    SID_SECURITY_ACCESS                          },
      // It is intended that SecaLv4 is not supported here. This is needed for test purposes e.g. binary tests.
      //{ "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_SecaLvl4",                                    SID_SECURITY_ACCESS                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Activate_Selftest",                           SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Check_memory",                                SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Erase_Memory",                                SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_CheckProgrammingDependencies",                SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Routine_Start_Activation",                    SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Routine_Finish_Activation",                   SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Routine_Variable_Length",                     SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Routine_Request_Results_Inparams",            SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AA_RbdiagUdsservicesTestApp1_uint8_t",        SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AA_RbdiagUdsservicesTestApp1_uint16_t",       SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AA_RbdiagUdsservicesTestApp1_uint32_t",       SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AA_RbdiagUdsservicesTestApp1_int8_t",         SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AB_RbdiagUdsservicesTestApp1_uint8_t",        SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AB_RbdiagUdsservicesTestApp1_uint16_t",       SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AB_ucmAapPkgmanager_uint32_t",                SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AB_ucmAapPkgmanager_int8_t",                  SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_F1AC_RbdiagUdsservicesTestApp1_uint16_t",       SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_uint16_t", DATAELEMENT_TYPED_INTERFACE_UINT16           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_uint32_t", SID_READ_DATA_BY_ELEMENT                     },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN1_F1AA_RbdiagUdsservicesTestApp1_sint8_t",  DATAELEMENT_TYPED_INTERFACE_INT8             },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN2_F1AB_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN2_Typed_Interface_array_uint8",             DATAELEMENT_TYPED_INTERFACE_ARRAY_UINT8      },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN2_F1AB_ucmAapPkgmanager_uint32_t",          DATAELEMENT_TYPED_INTERFACE_UINT32           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN2_F1AB_ucmAapPkgmanager_int8_t",            DATAELEMENT_TYPED_INTERFACE_INT8             },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN3_F1AB_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN3_F1AB_RbdiagUdsservicesTestApp1_uint16_t", DATAELEMENT_TYPED_INTERFACE_UINT16           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN3_F1AB_ucmAapPkgmanager_uint32_t",          DATAELEMENT_TYPED_INTERFACE_UINT32           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN4_F1AB_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN5_F1AA_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN5_F1AA_RbdiagUdsservicesTestApp1_uint16_t", DATAELEMENT_TYPED_INTERFACE_UINT16           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN6_F1AA_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN7_F1AA_RbdiagUdsservicesTestApp1_uint8_t",  DATAELEMENT_TYPED_INTERFACE_UINT8            },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pDataElement_EDRN7_F1AA_RbdiagUdsservicesTestApp1_uint16_t", DATAELEMENT_TYPED_INTERFACE_UINT16           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_CustomService_0xBE",                          CUSTOM_SERVICE_0xBE                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/pPortPrototype_Authentication",                              SID_AUTHENTICATION                           },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/Port_DataIdentifier_SA",                                     SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_F1AF_Auth",                    SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_DataIdentifier_F1B0_Auth",                    SID_READ_DATA_BY_IDENTIFIER                  },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Routine_FF02_Auth",                           SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Routine_FF03_Auth_Subfunc_Level",             SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_Specific_Timeout_Check",                      SID_ROUTINE_CONTROL                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_CustomService_0x14",                          CUSTOM_SERVICE_0xBE                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_CustomService_0x19",                          CUSTOM_SERVICE_0xBE                          },
      { "RbdiagUdsservicesTestApp/RootSwComponentPrototype_0/SwComponentPrototype_DIA/PPortPrototype_CustomService_0x85",                          CUSTOM_SERVICE_0xBE                          } };

   for( auto const& sidInstanceSpecifierMap_element : sidInstanceSpecifierMap )
   {
      switch( sidInstanceSpecifierMap_element.second )
      {
         case SID_READ_DATA_BY_IDENTIFIER:
         case SID_WRITE_DATA_BY_IDENTIFIER:
         {
            std::cout << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto GenericDataIdentifierServiceAppl_obj = std::make_shared<ara::diag::swc1::GenericDataIdentifierServiceAppl>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifierServiceAppl_obj->setDiagnosticConversationTest( diagConversationTest );
            GenericDataIdentifierServiceAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
            GenericDataIdentifier_list.push_back( GenericDataIdentifierServiceAppl_obj );
            GenericDataIdentifierServiceAppl_obj->Offer();
            std::cout << "GenericDataIdentifierServiceAppl offered" << std::endl;
         }
         break;

         case ECU_RESET_SERVICE:
         {
            if( process_identifier != "ucm_aap_pkgmanager" ) // ucm_aap_pkgmanager process does not support ECU_RESET_SERVICE
            {
               std::cout << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
               auto EcuResetRequestAppl_obj = std::make_shared<ara::diag::swc1::EcuResetRequestAppl>( sidInstanceSpecifierMap_element.first );
               EcuResetRequestAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
               EcuResetRequest_list.push_back( EcuResetRequestAppl_obj );
               EcuResetRequestAppl_obj->Offer();
            }
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_UINT8:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_uint8 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_uint8_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_uint8 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_uint8->offer() called " << std::endl;
            dataidentifier_typed_interface_uint8->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_INT8:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_int8 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_int8_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_int8 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_int8->offer() called " << std::endl;
            dataidentifier_typed_interface_int8->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_uint16 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_uint16 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_uint16->offer() called " << std::endl;
            dataidentifier_typed_interface_uint16->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_INT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_int16 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_int16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_int16 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_int16->offer() called " << std::endl;
            dataidentifier_typed_interface_int16->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_UINT32:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_uint32 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_uint32_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_uint32 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_uint32->offer() called " << std::endl;
            dataidentifier_typed_interface_uint32->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_INT32:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_int32 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_int32_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_int32 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_int32->offer() called " << std::endl;
            dataidentifier_typed_interface_int32->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_FLOAT:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_float = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_float_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_float );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_float->offer() called " << std::endl;
            dataidentifier_typed_interface_float->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_BOOLEAN:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_bool = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_boolean_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_bool );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_bool->offer() called " << std::endl;
            dataidentifier_typed_interface_bool->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_ARRAY_INT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_array_int16 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_array_int16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_array_int16 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_array_int16->offer() called " << std::endl;
            dataidentifier_typed_interface_array_int16->Offer();
         }
         break;

         case DATAIDENTIFIER_TYPED_INTERFACE_VECTOR_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataidentifier_typed_interface_vector_uint16 = std::make_shared<ara::diag::dataidentifier_typed_interface::dataidentifier_typed_interface_vector_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataIdentifier_list.push_back( dataidentifier_typed_interface_vector_uint16 );
            std::cout << std::endl << "test main:  dataidentifier_typed_interface_vector_uint16->offer() called " << std::endl;
            dataidentifier_typed_interface_vector_uint16->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_UINT8:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_uint8 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_uint8_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_uint8 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_uint8->offer() called " << std::endl;
            dataelement_typed_interface_uint8->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_INT8:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_int8 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_int8_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_int8 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_int8->offer() called " << std::endl;
            dataelement_typed_interface_int8->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_uint16 = std::make_shared<ara::diag::dataelement_typed_interface::dataelemenmt_typed_interface_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_uint16 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_uint16->offer() called " << std::endl;
            dataelement_typed_interface_uint16->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_INT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_int16 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_int16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_int16 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_int16->offer() called " << std::endl;
            dataelement_typed_interface_int16->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_UINT32:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_uint32 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_uint32_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_uint32 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_uint32->offer() called " << std::endl;
            dataelement_typed_interface_uint32->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_INT32:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_int32 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_int32_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_int32 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_int32->offer() called " << std::endl;
            dataelement_typed_interface_int32->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_FLOAT:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_float = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_float_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_float );
            std::cout << std::endl << "test main:  dataelement_typed_interface_float->offer() called " << std::endl;
            dataelement_typed_interface_float->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_BOOLEAN:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_bool = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_boolean_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_bool );
            std::cout << std::endl << "test main:  dataelement_typed_interface_bool->offer() called " << std::endl;
            dataelement_typed_interface_bool->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_ARRAY_INT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_array_int16 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_array_int16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_array_int16 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_array_int16->offer() called " << std::endl;
            dataelement_typed_interface_array_int16->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_VECTOR_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_vector_uint16 = std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_vector_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericDataElement_list.push_back( dataelement_typed_interface_vector_uint16 );
            std::cout << std::endl << "test main:  dataelement_typed_interface_vector_uint16->offer() called " << std::endl;
            dataelement_typed_interface_vector_uint16->Offer();
         }
         break;

         case DATAELEMENT_TYPED_INTERFACE_ARRAY_UINT8:
         {
            std::cout << std::endl << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto dataelement_typed_interface_array_uint8 { std::make_shared<ara::diag::dataelement_typed_interface::dataelement_typed_interface_array_uint8_app>( sidInstanceSpecifierMap_element.first ) };

            if( nullptr != dataelement_typed_interface_array_uint8 )
            {
               GenericDataElement_list.push_back( dataelement_typed_interface_array_uint8 );
               std::cout << std::endl << "test main:  dataelement_typed_interface_array_uint8->offer() called " << std::endl;
               dataelement_typed_interface_array_uint8->Offer();
            }
         }
         break;

         case SID_REQUEST_DOWNLOAD:
         case SID_TRANSFER_DATA:
         case SID_REQUEST_EXIT:
         case SID_COMMUNICATION_CONTROL:
         case SID_REQUEST_FILE_TRANSFER:
         case CUSTOM_SERVICE_0xBE:
         {
            std::cout << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto GenericUdsServiceAppl_obj = std::make_shared<ara::diag::swc1::GenericUdsServiceAppl>( sidInstanceSpecifierMap_element.first );
            GenericUdsServiceAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
            GenericUdsServiceAppl_list.push_back( GenericUdsServiceAppl_obj );
            GenericUdsServiceAppl_obj->Offer();
            std::cout << "GenericUdsServiceAppl offered" << std::endl;
         }
         break;

         case SID_ROUTINE_CONTROL:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto GenericRoutineServiceAppl_obj = std::make_shared<ara::diag::swc1::GenericRoutineServiceAppl>( sidInstanceSpecifierMap_element.first );
            GenericRoutineServiceAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
            GenericRoutine_list.push_back( GenericRoutineServiceAppl_obj );
            std::cout << std::endl << "test main:  GenericRoutineServiceAppl_obj->offer() called " << std::endl;
            GenericRoutineServiceAppl_obj->Offer();
         }
         break;

         case SID_SECURITY_ACCESS:
         {
            std::cout << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto SecurityAccessAppl_obj = std::make_shared<ara::diag::swc1::SecurityAccessAppl>( sidInstanceSpecifierMap_element.first );
            SecurityAccessAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
            SecurityAccessAppl_list.push_back( SecurityAccessAppl_obj );
            SecurityAccessAppl_obj->Offer();
            std::cout << "SecurityAccessAppl offered" << std::endl;
         }
         break;

         case SYSTEM_SUPPLIER_SPECIFIC_TYPED_INTERFACE:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto system_supplier_specific_typed_iterface = std::make_shared<ara::diag::routine_typed_interface::System_Supplier_Specific_Typed_Interface_Appl>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( system_supplier_specific_typed_iterface );
            std::cout << std::endl << "test main:  system_supplier_specific_typed_iterface->offer() called " << std::endl;
            system_supplier_specific_typed_iterface->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_INT32:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_int32 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_int32_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_int32 );
            std::cout << std::endl << "test main:  routine_typed_interface_int32->offer() called " << std::endl;
            routine_typed_interface_int32->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_FLOAT:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_float = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_float_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_float );
            std::cout << std::endl << "test main:  routine_typed_interface_float_app->offer() called " << std::endl;
            routine_typed_interface_float->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_INT16:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_int16 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_int16_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_int16 );
            std::cout << std::endl << "test main:  routine_typed_interface_int16_app->offer() called " << std::endl;
            routine_typed_interface_int16->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_INT8:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_int8 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_int8_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_int8 );
            std::cout << std::endl << "test main:  routine_typed_interface_int8_app->offer() called " << std::endl;
            routine_typed_interface_int8->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_uint16 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_uint16 );
            std::cout << std::endl << "test main:  routine_typed_interface_uint16_app->offer() called " << std::endl;
            routine_typed_interface_uint16->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_VECTOR_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_vector_uint16 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_vector_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_vector_uint16 );
            std::cout << std::endl << "test main:  routine_typed_interface_vector_uint16_app->offer() called " << std::endl;
            routine_typed_interface_vector_uint16->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_UINT32:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_uint32 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_uint32_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_uint32 );
            std::cout << std::endl << "test main:  routine_typed_interface_uint32_app->offer() called " << std::endl;
            routine_typed_interface_uint32->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_UINT8:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_uint8 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_uint8_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_uint8 );
            std::cout << std::endl << "test main:  routine_typed_interface_uint8_app->offer() called " << std::endl;
            routine_typed_interface_uint8->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_BOOLEAN:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_uint8 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_boolean_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_uint8 );
            std::cout << std::endl << "test main:  routine_typed_interface_boolean_app->offer() called " << std::endl;
            routine_typed_interface_uint8->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_ARRAY_INT16:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_array_int8 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_array_int16_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_array_int8 );
            std::cout << std::endl << "test main:  routine_typed_interface_array_int16_app->offer() called " << std::endl;
            routine_typed_interface_array_int8->Offer();
         }
         break;

         case ROUTINE_TYPED_INTERFACE_UINT8_UINT16:
         {
            std::cout << std::endl << "InstanceSpecifier of RoutineControl : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto routine_typed_interface_uint8_uint16 = std::make_shared<ara::diag::routine_typed_interface::routine_typed_interface_uint8_uint16_app>( sidInstanceSpecifierMap_element.first );
            GenericRoutine_list.push_back( routine_typed_interface_uint8_uint16 );
            std::cout << std::endl << "test main:  routine_typed_interface_uint8_uint16->offer() called " << std::endl;
            routine_typed_interface_uint8_uint16->Offer();
         }
         break;

         case SID_READ_DATA_BY_ELEMENT:
         {
            std::cout << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto GenericDataElementServiceAppl_obj = std::make_shared<ara::diag::swc1::GenericDataElementServiceAppl>( sidInstanceSpecifierMap_element.first );
            //ara::diag::swc1::GenericDataElementServiceAppl GenericDataElementServiceAppl_obj(sidInstanceSpecifierMap_element.first);
            GenericDataElementServiceAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
            GenericDataElement_list.push_back( GenericDataElementServiceAppl_obj );
            GenericDataElementServiceAppl_obj->Offer();
            std::cout << "GenericDataElementServiceAppl offered" << std::endl;
         }
         break;

         case SID_AUTHENTICATION:
         {
            std::cout << "InstanceSpecifier : " << sidInstanceSpecifierMap_element.first << std::endl;
            auto authenticationServiceAppl_obj = std::make_shared<ara::diag::swc1::AuthenticationAppl>( sidInstanceSpecifierMap_element.first );
            authenticationServiceAppl_obj->setCancellationHandlerTest( cancellationHandlerTest );
            AuthenticationAppl_list.push_back( authenticationServiceAppl_obj );
            authenticationServiceAppl_obj->Offer();
            printf( "AuthenticationAppl offered\n" );
         }
         break;

         default:
            break;
      }
   }

   ara::exec::ExecutionClient exe_client;
   auto                       exec_status = exe_client.ReportExecutionState( ara::exec::ExecutionState::kRunning );

   if( !exec_status )
   {
      std::cout << "Could not report CombinationApplication as Running to ExM" << std::endl;
   }
   else
   {
      std::cout << "Reported CombinationApplication as Running to ExM" << std::endl;
   }

   auto waitForTerminateProcessFuture { m_TerminateProcessPromise.get_future() };

   waitForTerminateProcessFuture.get();
   testerHelper->unsetSubjects();
   testerHelper->stopTCPServerProtcol();

   for( auto const& GenericDataIdentifierServiceAppl_obj : GenericDataIdentifier_list )
   {
      GenericDataIdentifierServiceAppl_obj->StopOffer();
   }

   for( auto const& GenericDataElementServiceAppl_obj : GenericDataElement_list )
   {
      GenericDataElementServiceAppl_obj->StopOffer();
   }

   for( auto const& GenericUdsServiceAppl_obj : GenericUdsServiceAppl_list )
   {
      GenericUdsServiceAppl_obj->StopOffer();
   }

   for( auto const& SecurityAccessAppl_obj : SecurityAccessAppl_list )
   {
      SecurityAccessAppl_obj->StopOffer();
   }

   for( auto const& GenericRoutine_obj : GenericRoutine_list )
   {
      GenericRoutine_obj->StopOffer();
   }

   for( auto const& EcuResetRequestAppl_obj : EcuResetRequest_list )
   {
      EcuResetRequestAppl_obj->StopOffer();
   }

   for( auto const& AuthenticationAppl_obj : AuthenticationAppl_list )
   {
      AuthenticationAppl_obj->StopOffer();
   }
   ara::diag::swcl::ClientAuthenticationAppl::deleteInstanceOfClientAuthenticationTestApp();

   delete diagConversationTest;
   delete cancellationHandlerTest;

   rt = ara::core::Deinitialize();

   if( rt.HasValue() == false )
   {
      ara::core::ErrorCode ec = rt.Error();
      std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
      exit( EXIT_FAILURE );
   }

   return 0;
}
