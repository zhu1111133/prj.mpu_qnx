/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

// Workaround for CodeGuide: files must not be empty
#include <dia_core.h>
#include "dia_DataDownloadConfig.h"

//#ifndef __INCLUDED_DIA_DATA_DOWNLOAD_CONFIG__
//#include "common/framework/datadownload/dia_DataDownloadConfig.h"
//#endif
//
//const char* strDatasetNameEcnrBtPhoneNb = "DPAID_ECNR_BT_PHONE_NB";
//const char* strDatasetNameEcnrBtPhoneWb = "DPAID_ECNR_BT_PHONE_WB";
//const char* strDatasetNameEcnrBtVoiceNb = "DPAID_ECNR_BT_VOICE_NB";
//const char* strDatasetNameEcnrBtVoiceWb = "DPAID_ECNR_BT_VOICE_WB";
//const char* strDatasetNameEcnrCpPhoneNb = "DPAID_ECNR_CP_PHONE_NB";
//const char* strDatasetNameEcnrCpPhoneWb = "DPAID_ECNR_CP_PHONE_WB";
//const char* strDatasetNameEcnrCpVoiceWB = "DPAID_ECNR_CP_VOICE_WB";
//
//const dia_DatasetConfig aDiaDatasetConfig[] = {
////                    name of data set,             start addr,      end addr,        length, settings,                                                                            propID,                                     , ITC
//  dia_DatasetConfig ( strDatasetNameEcnrBtPhoneNb, (uint32_t) 0x000200, (uint32_t) 0x0009E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_BT_PHONE_NB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameEcnrBtPhoneWb, (uint32_t) 0x000A00, (uint32_t) 0x0011E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_BT_PHONE_WB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameEcnrBtVoiceNb, (uint32_t) 0x001200, (uint32_t) 0x0019E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_BT_VOICE_NB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameEcnrBtVoiceWb, (uint32_t) 0x001A00, (uint32_t) 0x0021E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_BT_VOICE_WB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameEcnrCpVoiceWB, (uint32_t) 0x002200, (uint32_t) 0x0029E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_CP_VOICE_WB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameEcnrCpPhoneNb, (uint32_t) 0x002A00, (uint32_t) 0x0031E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_CP_PHONE_NB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameEcnrCpPhoneWb, (uint32_t) 0x003200, (uint32_t) 0x0039E3,  2020,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_DATASET_ECNR_CP_PHONE_WB, (uint32_t) 0x00000000 ),
//  dia_DatasetConfig ( strDatasetNameAudioSrcOffset,(uint32_t) 0x0299F6, (uint32_t) 0x029B22,  2048,  (DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE | DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN), (uint32_t) DIA_PROP_AID_AUDIO_SOURCE_OFFSET,      (uint32_t) 0x00000000 )
//};
//
//namespace dia
//{
//
//size_t getDiaDatasetPropDataSize()
//{
//   return sizeof(aDiaDatasetConfig)/sizeof(dia_DatasetConfig);
//}
//
//} // namespace dia
