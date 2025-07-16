#ifndef ECUCFG_TSYNC_1_0_METADATA_VARIANT
// =========================================================================================================================
// generated for TSYNC at 1970-01-01 00:00:00 
//
// begin generated constexpr:
// =========================================================================================================================
#define ECUCFG_TSYNC_1_0_METADATA_VARIANT "THIS IS THE INCLUDE-GUARD"
#ifndef ECUCFG_TSYNC_METADATA_NAME 
#define ECUCFG_TSYNC_METADATA_NAME "TSYNC"
#endif
//
class TSYNC_constexpr {
public:
static constexpr int majorVersion = 1; // draft
static constexpr int minorVersion = 0;
//
static constexpr int N_ENUMS                                  = 2;
static constexpr int C_ENUMS_ENUM                             = 0; // childNode[ENUM]
// 
static constexpr int N_ENUM                                   = 3;
static constexpr int C_ENUM_LITERAL                           = 0; // childNode[LITERAL]
// 
static constexpr int N_EthernetCommunicationConnector         = 25;
static constexpr int A_EthernetCommunicationConnector_createEcuWakeupSource  = 1;
static constexpr int A_EthernetCommunicationConnector_dynamicPncToChannelMappingEnabled  = 3;
static constexpr int A_EthernetCommunicationConnector_ipV6PathMtuEnabled  = 4;
static constexpr int A_EthernetCommunicationConnector_ipV6PathMtuTimeout  = 5;
static constexpr int A_EthernetCommunicationConnector_maximumTransmissionUnit  = 6;
static constexpr int A_EthernetCommunicationConnector_neighborCacheSize  = 7;
static constexpr int A_EthernetCommunicationConnector_pathMtuEnabled  = 8;
static constexpr int A_EthernetCommunicationConnector_pathMtuTimeout  = 9;
static constexpr int A_EthernetCommunicationConnector_pncFilterArrayMask  = 2;
static constexpr int A_EthernetCommunicationConnector_pncFilterDataMask  = 10;
static constexpr int A_EthernetCommunicationConnector_pncGatewayType  = 11;
static constexpr int A_EthernetCommunicationConnector_shortName  = 0;
// 
static constexpr int N_GlobalTimeEthMaster                    = 18;
static constexpr int A_GlobalTimeEthMaster_crcSecured         = 5;
static constexpr int A_GlobalTimeEthMaster_immediateResumeTime  = 2;
static constexpr int A_GlobalTimeEthMaster_isSystemWideGlobalTimeMaster  = 3;
static constexpr int A_GlobalTimeEthMaster_shortName          = 0;
static constexpr int A_GlobalTimeEthMaster_syncPeriod         = 4;
static constexpr int R_GlobalTimeEthMaster_communicationConnector  = 1;
// 
static constexpr int N_GlobalTimeEthSlave                     = 19;
static constexpr int A_GlobalTimeEthSlave_crcValidated        = 7;
static constexpr int A_GlobalTimeEthSlave_followUpTimeoutValue  = 2;
static constexpr int A_GlobalTimeEthSlave_shortName           = 0;
static constexpr int A_GlobalTimeEthSlave_timeHardwareCorrectionThreshold  = 3;
static constexpr int A_GlobalTimeEthSlave_timeLeapFutureThreshold  = 4;
static constexpr int A_GlobalTimeEthSlave_timeLeapHealingCounter  = 5;
static constexpr int A_GlobalTimeEthSlave_timeLeapPastThreshold  = 6;
static constexpr int R_GlobalTimeEthSlave_communicationConnector  = 1;
// 
static constexpr int N_LITERAL                                = 4;
static constexpr int A_LITERAL_mappedValue                    = 1;
static constexpr int A_LITERAL_value                          = 0;
// 
static constexpr int N_ROOT                                   = 0;
static constexpr int C_ROOT_ENUMS                             = 0; // childNode[ENUMS]
static constexpr int C_ROOT_TimeSyncModuleInstantiation       = 1; // childNode[TimeSyncModuleInstantiation]
static constexpr int C_ROOT_ethernetCommunicationConnector    = 6; // childNode[EthernetCommunicationConnector]
static constexpr int C_ROOT_globalTimeEthMaster               = 5; // childNode[GlobalTimeEthMaster]
static constexpr int C_ROOT_globalTimeEthSlave                = 7; // childNode[GlobalTimeEthSlave]
// 
static constexpr int N_SynchronizedTimeBaseConsumer           = 15;
static constexpr int A_SynchronizedTimeBaseConsumer_shortName  = 0;
static constexpr int R_SynchronizedTimeBaseConsumer_networkTimeConsumer  = 1;
// 
static constexpr int N_SynchronizedTimeBaseProvider           = 14;
static constexpr int A_SynchronizedTimeBaseProvider_shortName  = 0;
static constexpr int R_SynchronizedTimeBaseProvider_networkTimeProvider  = 1;
static constexpr int C_SynchronizedTimeBaseProvider_timeSyncCorrection  = 2; // childNode[TimeSyncCorrection]
// 
static constexpr int N_TimeSyncCorrection                     = 26;
static constexpr int A_TimeSyncCorrection_allowProviderRateCorrection  = 0;
static constexpr int A_TimeSyncCorrection_offsetCorrectionAdaptionInterval  = 1;
static constexpr int A_TimeSyncCorrection_offsetCorrectionJumpThreshold  = 2;
static constexpr int A_TimeSyncCorrection_rateCorrectionsPerMeasurementDuration  = 3;
static constexpr int A_TimeSyncCorrection_rateDeviationMeasurementDuration  = 4;
// 
static constexpr int N_TimeSyncModuleInstantiation            = 10;
static constexpr int A_TimeSyncModuleInstantiation_shortName  = 0;
static constexpr int C_TimeSyncModuleInstantiation_synchronizedTimeBaseConsumer  = 2; // childNode[SynchronizedTimeBaseConsumer]
static constexpr int C_TimeSyncModuleInstantiation_synchronizedTimeBaseProvider  = 1; // childNode[SynchronizedTimeBaseProvider]
// 
};
// =========================================================================================================================
// end generated constexpr
// =========================================================================================================================
#endif // ECUCFG_TSYNC_1_0_METADATA_VARIANT
