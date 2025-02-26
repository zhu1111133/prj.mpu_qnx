//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include <dia_CommChannelDoIP.h>
#include <dia_CorePluginEngines.h>
#include <dia_CorePluginProperties.h>
#include <dia_defsProps.h>
#include <dia_defsUds.h>
#include <dia_EngineUds.h>
#include <dia_EngineBodyUDS.h>
#include <dia_EngineConfig.h>
#include <dia_EngineDefs.h>
#include <dia_EngineManager.h>
#include <dia_EngineUds.h>
#include <dia_Event.h>
#include <dia_EventHandler.h>
#include <dia_InterfaceManager.h>
#include <dia_MessageBufferUDS.h>
#include <dia_MicroCore.h>
#include <dia_PropertyManager.h>
#include <dia_ProtoFactory.h>
#include <dia_utilities.h>

#include <dia_DemEventMemory.h>
#include <dia_DemEventMemoryConfiguration.h>
#include <dia_DemEventMemoryManager.h>
#include <dia_DemEventRecordData.h>
#include <dia_DemEventRecordDebounceStrategy.h>
#include <dia_DemEventRecordDebounceStrategy_CounterBased_Default.h>
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#include <dia_ServiceHandlerGenericIdentRead.h>
#include <dia_ServiceHandlerGenericIdentWrite.h>
#include <dia_ServiceHandlerGenericSecurityAccess.h>
#include <dia_ServiceHandlerGenericSessionControl.h>
#include <dia_ServiceHandlerGetActiveDiagnosticSession.h>

#include <dia_ServiceHandlerGenericClearDiagnosticInformation.h>
#include <dia_ServiceHandlerGenericControlFaultMemory.h>
#include <dia_ServiceHandlerGenericECUReset.h>
#include <dia_ServiceHandlerGenericReadFaultMemory.h>
#include <dia_ServiceHandlerGenericRoutineCtrl.h>
#include <dia_ServiceHandlerInternalSetTraceContext.h>
#include <dia_ServiceHandlerInternalUtilities.h>
#include <dia_ServiceHandlerInternalContextUpdateTrigger.h>
#include <dia_ServiceHandlerResponseOnEvent.h>
#include <dia_ServiceHandlerTesterPresent.h>
#include <dia_VRTEPluginDcm.h>
#include <dia_VRTEPluginDem.h>


#include <dia_EngineUds.h>

#include <iomanip>      // std::cout
#include <sstream>      // std::stringstream, std::stringbuf
#include <string>       // std::string

#include <dia_Adapter.h>
#include <dia_vrte_logger/dia_VrteTraceAdapter.h>

#include <dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.h> // Flatbuffers config
#include <dia_ConfigParserTP.h>                           // Transport Layer
#include <dia_ConfigParserVrteJson.h>                     // DoIP Config
#include <dia_ConfigurationManager.h>

using namespace std;

namespace dia {

using namespace engine::defsUds;

constexpr uint8_t DIA_C_DFT_PROTOCOL_ID        = 0x01U;
constexpr uint8_t DIA_C_DFT_STATUS_AVLBLTY_MSK = 0x7FU;

const std::vector<ukernel::NRCConfig> aCommonNRCMapping =
{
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
   { DIA_E_RESPONSE_TOO_LONG,                              DIA_E_U8_UDS_RESPONSE_TOO_LONG                              },
   { DIA_E_BRAKE_SWITCH_NOT_CLOSED,                        DIA_E_U8_UDS_BRAKE_SWITCH_NOT_CLOSED                        },
   { DIA_E_ENGINE_IS_NOT_RUNNING,                          DIA_E_U8_UDS_ENGINE_IS_NOT_RUNNING                          },
   { DIA_E_ENGINE_RUN_TIME_TOO_LOW,                        DIA_E_U8_UDS_ENGINE_RUN_TIME_TOO_LOW                        },
   { DIA_E_NO_PROCESSING_NO_RESPONSE,                      DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE                      },
   { DIA_E_NO_RESPONSE_FROM_SUBNET_COMPONENT,              DIA_E_U8_UDS_NO_RESPONSE_FROM_SUBNET_COMPONENT              },
   { DIA_E_RPM_TOO_HIGH,                                   DIA_E_U8_UDS_RPM_TOO_HIGH                                   },
   { DIA_E_RPM_TOO_LOW,                                    DIA_E_U8_UDS_RPM_TOO_LOW                                    },
   { DIA_E_SHIFTER_LEVER_NOT_IN_PARK,                      DIA_E_U8_UDS_SHIFTER_LEVER_NOT_IN_PARK                      },
   { DIA_E_TEMPERATURE_TOO_HIGH,                           DIA_E_U8_UDS_TEMPERATURE_TOO_HIGH                           },
   { DIA_E_TEMPERATURE_TOO_LOW,                            DIA_E_U8_UDS_TEMPERATURE_TOO_LOW                            },
   { DIA_E_THROTTLE_PEDAL_TOO_HIGH,                        DIA_E_U8_UDS_THROTTLE_PEDAL_TOO_HIGH                        },
   { DIA_E_THROTTLE_PEDAL_TOO_LOW,                         DIA_E_U8_UDS_THROTTLE_PEDAL_TOO_LOW                         },
   { DIA_E_TORQUE_CONVERTER_CLUTCH_LOCKED,                 DIA_E_U8_UDS_TORQUE_CONVERTER_CLUTCH_LOCKED                 },
   { DIA_E_TRANSMISSION_RANGE_NOT_IN_GEAR,                 DIA_E_U8_UDS_TRANSMISSION_RANGE_NOT_IN_GEAR                 },
   { DIA_E_TRANSMISSION_RANGE_NOT_IN_NEUTRAL,              DIA_E_U8_UDS_TRANSMISSION_RANGE_NOT_IN_NEUTRAL              },
   { DIA_E_VEHICLE_SPEED_TOO_LOW,                          DIA_E_U8_UDS_VEHICLE_SPEED_TOO_LOW                          },
   { DIA_E_STORING_FAILED,                                 DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                    }
};

static std::string strSerialNumber { "0123456" };
const char*        strSerialNumberFile = "serialNumber.txt";
const char*        strSerialNumberPath = "~";
uint32_t           s3Timeout { 5000U };

static props::tPropParam defaultSession { 0x01 };
static uint8_t           zeroValue8 { 0x00U };
static uint16_t          zeroValue16 { 0x00U };
static uint32_t          zeroValue32 { 0x00U };

const props::PropertyInfo aProjectPropData[] = {
//    key                                           type                         statMask                  size  location                      extended data
   { props::DIA_PROP_DEFAULT_SESSION,               props::DIA_PROP_TYPE_U8,     props::SM_NO_STATUS_MASK, 1, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &defaultSession  } },
   { props::DIA_PROP_SERIAL_NUMBER,                 props::DIA_PROP_TYPE_STRING, props::SM_NO_STATUS_MASK, 7, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &strSerialNumber } },
   { props::DIA_PROP_CLEAR_DTC_LIMITATION,          props::DIA_PROP_TYPE_U8,     props::SM_NO_STATUS_MASK, 1, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &zeroValue8      } },
   { props::DIA_PROP_MAX_RESPONSE_PENDING_NRC,      props::DIA_PROP_TYPE_U16,    props::SM_NO_STATUS_MASK, 2, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &zeroValue16     } },
   { props::DIA_PROP_MANUFACTURER_PERMISSION_CHECK, props::DIA_PROP_TYPE_U32,    props::SM_NO_STATUS_MASK, 4, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &zeroValue32     } },
   { props::DIA_PROP_SUPPLIER_PERMISSION_CHECK,     props::DIA_PROP_TYPE_U32,    props::SM_NO_STATUS_MASK, 4, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &zeroValue32     } },
   { props::DIA_PROP_ECU_RESET_ACTIVE,              props::DIA_PROP_TYPE_U32,    props::SM_NO_STATUS_MASK, 4, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &zeroValue32     } },
   { props::DIA_PROP_UDS_S3_SESSION_TIMEOUT,        props::DIA_PROP_TYPE_U32,    props::SM_NO_STATUS_MASK, 4, props::DIA_C_UID_PROPBAG_RAM, { (props::tPropParam) &s3Timeout       } }
};

// ----------------------------------------------------------------------------

size_t getProjectPropDataSize()
{
   return sizeof( aProjectPropData ) / sizeof( props::PropertyInfo );
}

// ----------------------------------------------------------------------------

ProtoFactory::ProtoFactory()
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::Factory(),
     EventHandler( "CUSTOM_EV_HANDLER" ),
     IDemListenerImpl()
{
   loadNRCMappings( aCommonNRCMapping );
   addFactoryMethods();
}

// ----------------------------------------------------------------------------

ProtoFactory::ProtoFactory( std::string const& f_DMConfigPath )
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::Factory(),
     EventHandler( "CUSTOM_EV_HANDLER" ),
     IDemListenerImpl(),
     m_DMConfigPath( f_DMConfigPath )
{
   loadNRCMappings( aCommonNRCMapping );
   addFactoryMethods();
}

// ----------------------------------------------------------------------------

ProtoFactory::~ProtoFactory()
{
}

// ----------------------------------------------------------------------------

// TODO: implement contributionLoad
std::shared_ptr<ukernel::Configuration> ProtoFactory::s_contributionLoad()
{
   DIA_TR_SCOPE();

   return nullptr;
}

// ----------------------------------------------------------------------------

// TODO: implement contributionRemove
tDiaResult ProtoFactory::s_contributionRemove()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

void ProtoFactory::addFactoryMethods()
{
   auto factoryMethodMakeProperties_fp = [this](std::vector<std::string> const&) -> tDiaResult
                                         {
                                            return this->makeProperties();
                                         };

   addFactoryMethod( "makeProperties", factoryMethodMakeProperties_fp );

   auto factoryMethodMakeEngines_fp = [this](std::vector<std::string> const&) -> tDiaResult
                                      {
                                         return this->makeEngines();
                                      };

   addFactoryMethod( "makeEngines", factoryMethodMakeEngines_fp );

   // method for loading the contribution (must be global or static because it is stored as generic function pointer in Factory)
   addFactoryMethodGeneric( "contributionLoad", &s_contributionLoad );

   // method for removing the contribution (must be global or static because it is stored as generic function pointer in Factory)
   addFactoryMethodGeneric( "contributionRemove", &s_contributionRemove );
}

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::makeAdapters()
{
   DIA_TR_SCOPE();

   // trace adapter
   shared_ptr<ukernel::Adapter> adapterTrace { make_shared<dia_VrteTraceAdapter>() };

   DIA_TR_INF( "CREATED ADAPTER %s", adapterTrace->getName().c_str() );
   m_adapterRep.push_back( adapterTrace );
   DIA_TR_INF( "NUM OF ADAPTERs = %d", m_adapterRep.size() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::makeConfigurations()
{
   DIA_TR_SCOPE();
   tDiaResult returnValue { DIA_SUCCESS };

   // adding parser for DoIP
   auto spConfigParserVrteJson = std::make_shared<ConfigParserVrteJson>( "JsonParser", m_DMConfigPath );

   if( ukernel::ConfigurationManager::addConfigurationParser( spConfigParserVrteJson ) )
   {
      DIA_TR_INF( "Added Parser for DoIP" );
   }
   else
   {
      DIA_TR_ERR( "DoIP parser not added" );
      returnValue = DIA_FAILED;
   }

   // configuration for the transport layer
   auto spConfigParserTP = std::make_shared<ConfigParserTP>( "TPLayerConfigParser" );

   if( ukernel::ConfigurationManager::addConfigurationParser( spConfigParserTP ) )
   {
      DIA_TR_INF( "Added Parser for TransportLayer" );
   }
   else
   {
      DIA_TR_ERR( "TransportLayer parser not added" );
      returnValue = DIA_FAILED;
   }

   // adding parser for flatbuffers configuration
   auto configParserVrteFlatCfg = std::make_shared<dia::vrte::flatcfg::ConfigParserVrteFlatCfg>( "FlatCfgParser" );

   if( ukernel::ConfigurationManager::addConfigurationParser( configParserVrteFlatCfg ) )
   {
      DIA_TR_INF( "Added parser for flatCfg" );
   }
   else
   {
      DIA_TR_ERR( "Parser for flatCfg not added" );
      returnValue = DIA_FAILED;
   }

   return returnValue;
}

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::makePlugins()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ProtoFactory::makeEngines()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   dia::ukernel::getInstanceOfMicroCore()->setExternalEventHandler( this );
   //
   // UDS engine for production diagnosis
   //

   dia_EngineConfig* pEngineConfig { new dia_EngineConfig };

   if( nullptr != pEngineConfig )
   {
      // add engine configurations to repository for proper shutdown
      mEngineConfigRep.push_back( pEngineConfig );

      engine::EngineServer* pEngineUds { new engine::EngineUds( engine::DIA_NAME_ENGINE_CUSTOMER_UDS, *pEngineConfig ) }; // the UDS Engine

      if( nullptr != pEngineUds )
      {
         // add engine instance to the engine repository for proper shutdown
         mEngineRep.push_back( pEngineUds );

         // instantiate the protocol state machine
         engine::EngineBodyUDS* pEngineBodyUds { engine::EngineBodyUDS::getInstance() };

         if( nullptr != pEngineBodyUds )
         {
            pEngineBodyUds->setEngine( pEngineUds );

            // compose concrete engine
            pEngineUds->setBody( *pEngineBodyUds );

            engine::EngineManager* pEngineManager { engine::getInstanceOfEngineManager() };

            if( nullptr != pEngineManager )
            {
               // register created engines at the engine controller and call setup
               if( DIA_SUCCESS == pEngineManager->addEngine( *pEngineUds ) )
               {
                  tDiaResult setupResult { pEngineUds->setup() };

                  if( DIA_SUCCESS != setupResult )
                  {
                     DIA_TR_FAT( "Setup of Engine :%s failed (retCode = 0x%08x)", pEngineUds->getName(), pEngineUds );
                     pEngineManager->removeEngine( *pEngineUds );
                  }
                  else
                  {
                     retCode = DIA_SUCCESS;
                  }
               }
               else
               {
                  DIA_TR_FAT( "Adding of Engine: %s to EngineManager repo failed!", pEngineUds->getName() );
               }
            }
            else
            {
               DIA_TR_FAT( "pEngineManager is nullptr" );
            }
         }
         else
         {
            DIA_TR_INF( "pEngineBodyUds is nullptr" );
         }

         // make lint happy
         pEngineBodyUds = nullptr; //lint !e423 Warning: Creation of memory leak in assignment to 'pBodyUDS'. --> lifetime is controlled by instance of this class
      } //lint !e438 Warning: last value assigned to variable 'pBodyUDS' not used
      else
      {
         DIA_TR_INF( "### FAILED TO CREATE ENGINE OBJECT !!! ###" );
      }

      // make lint happy
      pEngineUds = nullptr; //lint !e423 Warning: Creation of memory leak in assignment to 'pEngine'. --> lifetime is controlled by instance of this class
   } //lint !e438 Warning: last value assigned to variable 'pEngine' not used
   else
   {
      DIA_TR_INF( "### FAILED TO CREATE ENGINE CONFIGURATION OBJECT !!! ###" );
   }

   // make lint happy
   pEngineConfig = nullptr; //lint !e423 Warning: Creation of memory leak in assignment to 'pConfig'. --> lifetime is controlled by instance of this class

   return retCode;          //lint !e438 Warning: last value assigned to variable 'pConfig' not used
}

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::makeProperties()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   props::PropertyManager* pPropMgr { props::getInstanceOfPropertyManager() };

   if( nullptr != pPropMgr )
   {
      retCode = pPropMgr->loadProperties( aProjectPropData, (uint16_t) dia::getProjectPropDataSize() );
   }

   return retCode;
}

// macro 'macro_name' not referenced, but we are defining utility macros in this file to be used now or in future
#define ADD_NEW_SRVHDL( className ) \
   (void) engineCustomer_p->bAddServiceHandler( new className() );

#define ADD_NEW_SRVHDL_DID( className, did ) \
   (void) engineCustomer_p->bAddServiceHandler( new className( (uint8_t) did ) );
#define ADD_NEW_SRVHDL_DID_16( className, did ) \
   (void) engineCustomer_p->bAddServiceHandler( new className( (uint16_t) did ) );

#define ADD_NEW_SRVHDL_NAME_SID_DID_ARGLIST( className, name, sid, did, ... )                                                                                           \
   {                                                                                                                                                                    \
      static const intptr_t args[] = __VA_ARGS__;                                                                                                                       \
      (void) engineCustomer_p->bAddServiceHandler( new className( name, sid, (uint16_t) did ), (uint16_t) ( sizeof( args ) / sizeof( intptr_t ) ), (tArgsType*) args ); \
   }

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::makeServiceHandlers()
{
   DIA_TR_SCOPE();

   engine::EngineServer* engineCustomer_p { nullptr };

   if( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineCustomer_p ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "##### UNABLE TO RETRIEVE POINTER TO CUSTOMER DIAGNOSIS ENGINE #####" );

      return DIA_FAILED;
   }

   ADD_NEW_SRVHDL( engine::ServiceHandlerTesterPresent )                    // TesterPresent

   // Hint: ServiceHandlerInternalSetTraceContext must not be available in the production code. It can be activated and used for development purposes.
   // ADD_NEW_SRVHDL( srvhdl_internal::ServiceHandlerInternalSetTraceContext ) // Trace Context

   // Hint: ServiceHandlerInternalUtilities must not be available in the production code. It can be activated and used for development purposes.
   // Currently it is needed for some BTs until correction of the mapping ITC/DTC in the config files and until an official way
   // is implemented to persist the error memory immediately
   ADD_NEW_SRVHDL( srvhdl_internal::ServiceHandlerInternalUtilities )       // time measurement etc.

   // Hint: ServiceHandlerInternalContextUpdateTrigger must not be available in the production code. But it can be activated and used for development purposes.
   // ADD_NEW_SRVHDL( srvhdl_internal::ServiceHandlerInternalContextUpdateTrigger )

   DIA_TR_INF( "Adding service handlers from ecucfg" );
   ukernel::ConfigurationManager* pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };
   std::vector<std::string>       serviceTablePath { "DCM", "ServiceTable" };
   auto                           servicetableCfgItems = pConfigurationManager->queryConfigurationItem( serviceTablePath );
   uint16_t                       subFuncId {};

   if( nullptr != servicetableCfgItems )
   {
      for(unsigned int idx = 0U; idx < servicetableCfgItems->getNumberOfChildren(); idx++)
      {
         auto    serviceInfoCfg = servicetableCfgItems->getChildren( idx );
         uint8_t sid {};
         serviceInfoCfg->getAttributeByID( "ServiceId", sid );// Add a service handler based on the sid
         switch( sid )
         {
            case DIA_C_U8_UDS_SID_SESSION_CONTROL:
               (void) engineCustomer_p->bAddServiceHandler( new engine::ServiceHandlerGenericSessionControl() );
               break;

            case DIA_C_U8_UDS_SID_ECU_RESET:
               (void) engineCustomer_p->bAddServiceHandler( new ecureset::ServiceHandlerGenericECUReset() );
               break;
			//Disabling on DEM pluugins since the DEM functionality is not used. Its used via Custom Service
            // case DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO:
            //    (void) engineCustomer_p->bAddServiceHandler( new dem_srvhdl::ServiceHandlerGenericClearDiagnosticInformation() );
            //    break;

            // case DIA_C_U8_UDS_SID_READ_DTC_INFO:

            //    for(unsigned int idx1 = 0U; idx1 < serviceInfoCfg->getNumberOfChildren(); idx1++)
            //    {
            //       auto serviceDataCfg = serviceInfoCfg->getChildren( idx1 );
            //       serviceDataCfg->getAttributeByID( "SubFuncId", subFuncId );
            //       (void) engineCustomer_p->bAddServiceHandler( new dem_srvhdl::ServiceHandlerGenericReadFaultMemory( static_cast<uint8_t>( subFuncId ) ) );
            //    }
            //    break;

            case DIA_C_U8_UDS_SID_SECURITY_ACCESS:
               (void) engineCustomer_p->bAddServiceHandler( new security::ServiceHandlerGenericSecurityAccess() );
               break;

            case DIA_C_U8_UDS_SID_ROUTINE_CONTROL:
               (void) engineCustomer_p->bAddServiceHandler( new routines::ServiceHandlerGenericRoutineCtrl() );
               break;
			//Disabling on DEM pluugins since the DEM functionality is not used. Its used via Custom Service
            // case DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING:

            //    for(unsigned int idx1 = 0U; idx1 < serviceInfoCfg->getNumberOfChildren(); idx1++)
            //    {
            //       auto serviceDataCfg = serviceInfoCfg->getChildren( idx1 );
            //       serviceDataCfg->getAttributeByID( "SubFuncId", subFuncId );
            //       tArgsType args[] { (intptr_t) 0xffffff };
            //       (void) engineCustomer_p->bAddServiceHandler( new dem_srvhdl::ServiceHandlerGenericControlFaultMemory( "SrvHandler_DTCSetting", DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING, static_cast<uint8_t>( subFuncId ) ), 0x01, (tArgsType*) ( args ) );
            //    }
            //    break;

            case DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT:
            {
               for(unsigned int idx1 = 0U; idx1 < serviceInfoCfg->getNumberOfChildren(); idx1++)
               {
                  auto serviceDataCfg = serviceInfoCfg->getChildren( idx1 );
                  serviceDataCfg->getAttributeByID( "SubFuncId", subFuncId );
                  DIA_TR_INF( "Created the ResponseOnEvent service handler subFunction:%hu!", subFuncId );
                  (void) engineCustomer_p->bAddServiceHandler( new roe::ServiceHandlerResponseOnEvent( static_cast<uint8_t>( subFuncId ) ) );
               }
            } break;

            default:
               break;
         }
      }
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::makeEvents()
{
   DIA_TR_SCOPE();

   ukernel::ConfigurationManager* pConfigurationManager = ukernel::getInstanceOfConfigurationManager();

   if( nullptr == pConfigurationManager )
   {
      return DIA_E_INVALID_POINTER;
   }
   else
   {
      std::vector<std::string> searchPathMemoryConfig { "DEM" };
      auto                     eventMemoryfgItems = pConfigurationManager->queryConfigurationItem( searchPathMemoryConfig );

      if( nullptr != eventMemoryfgItems )
      {
         dem::EventMemoryManager* pMemoryManager = dem::getInstanceOfEventMemoryManager();
         pMemoryManager->readConfig( searchPathMemoryConfig );
      }
      else
      {
         DIA_TR_INF( "Could not find Config Item: DEM." );
      }
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult ProtoFactory::handleEvent( std::shared_ptr<ukernel::Event> )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

void ProtoFactory::vOnEventReportProcessed( tDiaResult f_RetCode )
{
   DIA_TR_SCOPE();

   if( DIA_SUCCESS == f_RetCode )
   {
      DIA_TR_INF( "TEST REPORT PROCESSED SUCCESSFULLY ..." );
   }
   else
   {
      DIA_TR_INF( "PROCESSING OF TEST REPORT FAILED ..." );
   }

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   ukernel::MicroCore*             pUCore { ukernel::getInstanceOfMicroCore() };
   std::shared_ptr<ukernel::Event> spEvent { std::make_shared<ukernel::Event>( std::string( "EV_READ_DTC" ), pUCore ) };

   (void) pUCore->postEvent( spEvent );
}

// ----------------------------------------------------------------------------

} // namespace dia
