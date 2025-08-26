/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_defsProps.h"

// 3rd library headers

// C++ standard library headers
#include <cstring>


#define DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES   ( (uint16_t) 0x0400 )

//const char* strDpNameEcnr                                        = "DPAID_DatasetEcnr";
//const char* strDpElemNameEcnrBtPhoneNbData                       = "DataEcnrBtPhoneNB";
//const char* strDpElemNameEcnrBtPhoneWbData                       = "DataEcnrBtPhoneWB";
//const char* strDpElemNameEcnrBtVoiceNbData                       = "DataEcnrBtVoiceNB";
//const char* strDpElemNameEcnrBtVoiceWbData                       = "DataEcnrBtVoiceWB";
//const char* strDpElemNameEcnrBtSiriNbData                        = "DataEcnrBtSiriNB";
//const char* strDpElemNameEcnrBtSiriWbData                        = "DataEcnrBtSiriWB";
//const char* strDpElemNameEcnrCpVoiceNbData                       = "DataEcnrCpVoiceNB";
//const char* strDpElemNameEcnrCpVoiceWbData                       = "DataEcnrCpVoiceWB";
//const char* strDpElemNameEcnrCpVoiceSwbData                      = "DataEcnrCpVoiceSWB";
//const char* strDpElemNameEcnrCpPhoneNbData                       = "DataEcnrCpPhoneNB";
//const char* strDpElemNameEcnrCpPhoneWbData                       = "DataEcnrCpPhoneWB";
//const char* strDpElemNameEcnrCpPhoneSwbData                      = "DataEcnrCpPhoneSWB";
//const char* strDpElemNameEcnrCpFaceTimeSwbData                   = "DataEcnrCpFacetimeSWB";
//const char* strDpElemNameEcnrAaVoiceNbData                       = "DataEcnrAaVoiceNB";
//const char* strDpElemNameEcnrAaVoiceWbData                       = "DataEcnrAaVoiceWB";
//const char* strDpElemNameEcnrAaVoiceSwbData                      = "DataEcnrAaVoiceSWB";
//const char* strDpElemNameEcnrAaPhoneNbData                       = "DataEcnrAaPhoneNB";
//const char* strDpElemNameEcnrAaPhoneWbData                       = "DataEcnrAaPhoneWB";
//const char* strDpElemNameEcnrAaPhoneSwbData                      = "DataEcnrAaPhoneSWB";
//const char* strDpElemNameEcnrIntVoiceNbData                      = "DataEcnrIntVoiceNB";
//const char* strDpElemNameEcnrIntVoiceWbData                      = "DataEcnrIntVoiceWB";
//const char* strDpElemNameEcnrVpaVoiceWbData                      = "DataEcnrVpaVoiceWB";
//
//const char* strDpNameAlignmentData                               = "DPCMD_AlignmentData";
//const char* strDpNameADCRefPlusActualElemData                    = "ADCRefPlusActualVoltageValues";
//const char* strDpNameCMVariantCoding                             = "DPCMD_CMVariantCoding";
//const char* strDpNameCMVariantCodingValue                        = "CMVariantCodingValue";
//
//const char* strScdKeyNameAppThread                               = "APP_THREAD";
//const char* strScdKeyValueThreadPrioEngineUDS                    = "DIA_UDS_PRIO";
//const char* strScdKeyValueThreadStackSizeEngineUDS               = "DIA_UDS_STCK";
//
//const char* strFilePathALDFeatureCMDiagnosisEnabled              = "/var/opt/bosch/persistent/diagnosis/.security/ald_feature_cm_diagnosis_enabled";
//
//const char* strDpNameAudioSourceOffset                           = "aidDpDatasetAudioSourceOffsetIn";    // Name as in "aidDpDatasetAudioSourceOffsetIn.xml"
//const char* strDatasetNameAudioSrcOffset                         = "DataAudioSourceOffset";              // Name as in "aidDpDatasetAudioSourceOffsetIn.xml"
//
//const char* strTouchCtrlSelfTestFilePath                         = "/sys/devices/soc0/soc.0/2100000.aips-bus/21a0000.i2c/i2c-0/0-004a/t25";	// path can be different for other projects
//
//const char* strSwUpdateMountPoint                                = "/var/opt/bosch/persistent";
//const char* strSwUpdatePath                                      = "fcswupdate";
//const char* strSwUpdateFile                                      = "bosch.xml";
//const char* lastdiagerror                                      = " No_error_information_set ";

//#############################################################################
//#
//# Detailed descriptions of common properties
//#
//#############################################################################

namespace dia {

namespace props {

PropertyBagInfoHolder::PropertyBagInfoHolder( PropertyBagInfo const& PropertyBagInfo )
{
   std::memcpy( mInfo, PropertyBagInfo, DIA_PROP_EXT_DATA_ELEM_MAX * sizeof( uint64_t ) );
}

// ------------------------------------------------------------------------------------------------

// static uint64_t varDIA_PROP_DEFAULT_SESSION { 0x01U };
static uint64_t varDIA_PROP_MAX_RESPONSE_PENDING_NRC { 0x00U };
static uint64_t varDIA_PROP_MAX_TESTER_CONNECTIONS { 0x01U };
static uint64_t varDIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE { DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES };
static uint64_t varDIA_PROP_TCP_THREAD_PRIO { DIA_C_U32_TCP_THREAD_DEFAULT_PRIO };
static uint64_t varDIA_PROP_TCP_THREAD_STACKSIZE { DIA_C_U32_TCP_THREAD_DEFAULT_STACKSIZE };

std::vector<PropertyInfo> const aCommonPropData =
// const PropertyInfo aCommonPropData[] =
{
   // { DIA_PROP_DEFAULT_SESSION,             DIA_PROP_TYPE_U8,  SM_NO_STATUS_MASK, 1, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &varDIA_PROP_DEFAULT_SESSION             } },
   { DIA_PROP_MAX_RESPONSE_PENDING_NRC,    DIA_PROP_TYPE_U16, SM_NO_STATUS_MASK, 2, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &varDIA_PROP_MAX_RESPONSE_PENDING_NRC    } },
   { DIA_PROP_MAX_TESTER_CONNECTIONS,      DIA_PROP_TYPE_U16, SM_NO_STATUS_MASK, 2, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &varDIA_PROP_MAX_TESTER_CONNECTIONS      } },
   { DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE, DIA_PROP_TYPE_U32, SM_NO_STATUS_MASK, 4, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &varDIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE } },                          // block size to be use
   { DIA_PROP_TCP_THREAD_PRIO,             DIA_PROP_TYPE_U32, SM_NO_STATUS_MASK, 4, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &varDIA_PROP_TCP_THREAD_PRIO             } },
   { DIA_PROP_TCP_THREAD_STACKSIZE,        DIA_PROP_TYPE_U32, SM_NO_STATUS_MASK, 4, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &varDIA_PROP_TCP_THREAD_STACKSIZE        } }
};

} // namespace props

} // namespace dia
