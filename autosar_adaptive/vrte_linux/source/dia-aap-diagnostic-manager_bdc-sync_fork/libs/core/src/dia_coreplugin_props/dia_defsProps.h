/*!
 * \file
 *
 * \brief      This file is used to define common properties
 *
 * \details    This file is used to define common properties
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_DEFS_PROPS_H_INCLUDED
#define DIA_PLUGIN_PROPS_DEFS_PROPS_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace props {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm

//constexpr IID DIA_C_IID_CONFMGR_ADC                                  = 0x1c16a25cU;
//constexpr IID DIA_C_IID_CONFMGR_UNKNOWN                              = 0x00000000U;
//constexpr IID DIA_C_IID_CONFMGR_DATAPOOL                             = 0xde6a6888U;
constexpr IID DIA_C_IID_CONFMGR_FILE_SWITCH = 0x3c3c7985U;
//constexpr IID DIA_C_IID_CONFMGR_GPIO                                 = 0x9eee6c43U;
//constexpr IID DIA_C_IID_CONFMGR_KDS                                  = 0x1c16ccf6U;
//constexpr IID DIA_C_IID_CONFMGR_KDS_VARLEN                           = 0xc27a8a3dU;
//constexpr IID DIA_C_IID_CONFMGR_MASTER                               = 0x212fa780U;
constexpr IID DIA_C_IID_CONFMGR_RAM = 0x1c16ea54U;
//constexpr IID DIA_C_IID_CONFMGR_REGISTRY                             = 0xe02c6e8dU;
//constexpr IID DIA_C_IID_CONFMGR_SCD                                  = 0x1c16eeceU;
//constexpr IID DIA_C_IID_CONFMGR_ENGINE_CLIENT                        = 0x0965c328U;    //    ./hasher -c "DIA_C_IID_CONFMGR_ENGINE_CLIENT"
//constexpr IID DIA_C_IID_CONFIG_ITEM                                  = 0x29f57c4bU;

// predefined system setting type names
//constexpr const char* DIA_C_STR_PROPBAG_ADC                                  = "dia_PropertyBagADC";
//constexpr const char* DIA_C_STR_PROPBAG_DATAPOOL                             = "dia_PropertyBagDatapool";
constexpr const char* DIA_C_STR_PROPBAG_FILE       = "dia_PropertyBagFile";
constexpr const char* DIA_C_STR_PROPBAG_FILESWITCH = "dia_PropertyBagFileSwitches";
//constexpr const char* DIA_C_STR_PROPBAG_GPIO                                 = "dia_PropertyBagGPIO";
//constexpr const char* DIA_C_STR_PROPBAG_KDS                                  = "dia_PropertyBagKDS";
//constexpr const char* DIA_C_STR_PROPBAG_KDS_VARLEN                           = "dia_PropertyBagKDSVarLen";
constexpr const char* DIA_C_STR_PROPBAG_RAM = "dia_PropertyBagRAM";
//constexpr const char* DIA_C_STR_PROPBAG_REGISTRY                             = "dia_PropertyBagRegistry";
//constexpr const char* DIA_C_STR_PROPBAG_SCD                                  = "dia_PropertyBagSCD";
//constexpr const char* DIA_C_STR_PROPBAG_CONFIGITEM                           = "dia_PropertyBagConfigItem";
//constexpr const char* DIA_C_STR_PROPBAG_ENGINE_CLIENT                        = "dia_PropertyBagEngineClient";

// hash codes for the predefined system setting type names defined above; to calculate your hash use tool fc_diagnosis/tools/Hasher
constexpr UID DIA_C_UID_PROPBAG_UNKNOWN = 0x00000000U;
//constexpr UID DIA_C_UID_PROPBAG_ADC                                  = 0xc9829449U;
//constexpr UID DIA_C_UID_PROPBAG_DATAPOOL                             = 0xe70d6b75U;
constexpr UID DIA_C_UID_PROPBAG_FILE       = 0xf9d87e61U;
constexpr UID DIA_C_UID_PROPBAG_FILESWITCH = 0x13a067ebU;
//constexpr UID DIA_C_UID_PROPBAG_GPIO                                 = 0xf9d89bd0U;
//constexpr UID DIA_C_UID_PROPBAG_KDS                                  = 0xc982bee3U;
//constexpr UID DIA_C_UID_PROPBAG_KDS_VARLEN                           = 0x2db3e00bU;
constexpr UID DIA_C_UID_PROPBAG_RAM = 0xc982dc41U;
//constexpr UID DIA_C_UID_PROPBAG_REGISTRY                             = 0xe8cf717aU;
//constexpr UID DIA_C_UID_PROPBAG_SCD                                  = 0xc982e0bbU;
//constexpr UID DIA_C_UID_PROPBAG_ENGINE_CLIENT                        = 0x63612416U;    // ./hasher -c "dia_PropertyBagEngineClient"

// deprecated list of property locations (please use the UIDs defined above)
//#define DIA_PROP_SRC_UNKNOWN                                   (DIA_C_UID_PROPBAG_UNKNOWN)
//#define DIA_PROP_SRC_ADC                                       (DIA_C_UID_PROPBAG_ADC)
//#define DIA_PROP_SRC_DP                                        (DIA_C_UID_PROPBAG_DATAPOOL)
//#define DIA_PROP_SRC_FILE                                      (DIA_C_UID_PROPBAG_FILE)
//#define DIA_PROP_SRC_FILESW                                    (DIA_C_UID_PROPBAG_FILESWITCH)
//#define DIA_PROP_SRC_GPIO                                      (DIA_C_UID_PROPBAG_GPIO)
//#define DIA_PROP_SRC_KDS                                       (DIA_C_UID_PROPBAG_KDS)
//#define DIA_PROP_SRC_KDS_VARLEN                                (DIA_C_UID_PROPBAG_KDS_VARLEN)
//#define DIA_PROP_SRC_RAM                                       (DIA_C_UID_PROPBAG_RAM)
//#define DIA_PROP_SRC_REGISTRY                                  (DIA_C_UID_PROPBAG_REGISTRY)
//#define DIA_PROP_SRC_SCD                                       (DIA_C_UID_PROPBAG_SCD)
//#define DIA_PROP_SRC_ENGINE_CLIENT                             (DIA_C_UID_PROPBAG_ENGINE_CLIENT)

constexpr uint16_t DIA_PROP_LENGTH_MAX = 2500U;
//constexpr uint16_t DIA_PROP_LENGTH_MAX_REG                                =        256U;
//constexpr uint16_t DIA_PROP_LENGTH_MAX_KDS                                =        256U;
//constexpr uint16_t DIA_PROP_LENGTH_MAX_DP                                 =      20000U;
//constexpr uint16_t DIA_PROP_LENGTH_MAX_KDS_INTERNAL                       =        240U;


constexpr uint16_t DIA_PROP_EXT_DATA_ELEM_MAX = 4U;


//#############################################################################
//#
//# A unique range for project specific property IDs is reserved
//#
//#############################################################################

// start addresses of known property ranges
constexpr uint32_t DIA_PROP_RANGE_START_COMMON = 0x00000000U;

//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_01                        = 0x00100000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_02                        = 0x00200000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_03                        = 0x00400000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_04                        = 0x00800000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_05                        = 0x01000000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_06                        = 0x01100000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_07                        = 0x01200000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_08                        = 0x01400000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_09                        = 0x01800000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_10                        = 0x02000000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_11                        = 0x02100000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_12                        = 0x02200000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_13                        = 0x02400000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_14                        = 0x02800000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_15                        = 0x04000000U;
//constexpr uint32_t DIA_PROP_RANGE_START_PROJECT_16                        = 0x04100000U;

} // namespace props

} // namespace dia

// the following macros might be used to assign property IDs to a certain range
#define DIA_PROP_COMMON( pid )   ( ( (uint32_t) ( pid ) ) | DIA_PROP_RANGE_START_COMMON )

namespace dia {

namespace props {

//#############################################################################
//#
//# Common Property Key Definitions
//#
//#############################################################################

constexpr uint32_t DIA_PROP_INVALID_IDENTIFIER = 0x0b2b283bU; // "DIA_PROP_INVALID_IDENTIFIER"

//constexpr uint32_t DIA_PROP_VERSION_APPLE_COPRO                           = 0x079390cbU;  // "DIA_PROP_VERSION_APPLE_COPRO"
//constexpr uint32_t DIA_PROP_VERSION_DATACARRIER_WORM_ID                   = 0x69345229U;  // "DIA_PROP_VERSION_DATACARRIER_WORM_ID"
//constexpr uint32_t DIA_PROP_VERSION_IPOD                                  = 0xb0134603U;  // "DIA_PROP_VERSION_IPOD"
//constexpr uint32_t DIA_PROP_VERSION_HW_ADR                                = 0xb9ff6b0cU;  // "DIA_PROP_VERSION_HW_ADR"
//constexpr uint32_t DIA_PROP_VERSION_HW_BLUETOOTH                          = 0x40f2482bU;  // "DIA_PROP_VERSION_HW_BLUETOOTH"
//constexpr uint32_t DIA_PROP_VERSION_HW_DAB_MODULE                         = 0x2bbd1f61U;  // "DIA_PROP_VERSION_HW_DAB_MODULE"
//constexpr uint32_t DIA_PROP_VERSION_HW_FGS                                = 0xaae3e4b5U;  // "DIA_PROP_VERSION_HW_FGS"
//constexpr uint32_t DIA_PROP_VERSION_HW_XM                                 = 0xede785daU;  // "DIA_PROP_VERSION_HW_XM"
//constexpr uint32_t DIA_PROP_VERSION_SW_ADR_PATCH                          = 0x2d3b6ce6U;  // "DIA_PROP_VERSION_SW_ADR_PATCH"
//constexpr uint32_t DIA_PROP_VERSION_SW_ADR                                = 0xa55115f7U;  // "DIA_PROP_VERSION_SW_ADR"
//constexpr uint32_t DIA_PROP_VERSION_SW_BOOT_LOADER_FGS                    = 0x0c479909U;  // "DIA_PROP_VERSION_SW_BOOT_LOADER_FGS"
//constexpr uint32_t DIA_PROP_VERSION_SW_BOOTMGNR                           = 0x11a7c5e8U;  // "DIA_PROP_VERSION_SW_BOOTMGNR"
//constexpr uint32_t DIA_PROP_VERSION_SW_BOOTMGNR_ADIT                      = 0xf1a18b89U;  // "DIA_PROP_VERSION_SW_BOOTMGNR_ADIT"
//constexpr uint32_t DIA_PROP_VERSION_SW_BLUETOOTH                          = 0x2c43f316U;  // "DIA_PROP_VERSION_SW_BLUETOOTH"
//constexpr uint32_t DIA_PROP_VERSION_SW_BLUETOOTH_BOOTLOADER               = 0xf74ccce0U;  // "DIA_PROP_VERSION_SW_BLUETOOTH_BOOTLOADER"
//constexpr uint32_t DIA_PROP_VERSION_SW_DAB_MODULE                         = 0x170eca4cU;  // "DIA_PROP_VERSION_SW_DAB_MODULE"
//constexpr uint32_t DIA_PROP_VERSION_SW_FGS                                = 0x96358fa0U;  // "DIA_PROP_VERSION_SW_FGS"
//constexpr uint32_t DIA_PROP_VERSION_SW_FGS_BOOTLOADER                     = 0x623118eaU;  // "DIA_PROP_VERSION_SW_FGS_BOOTLOADER"
//constexpr uint32_t DIA_PROP_VERSION_SW_FGS_DATA                           = 0x74c28899U;  // "DIA_PROP_VERSION_SW_FGS_DATA"
//constexpr uint32_t DIA_PROP_VERSION_SW_FGS_TESTMANAGER                    = 0x82c14c9aU;  // "DIA_PROP_VERSION_SW_FGS_TESTMANAGER"
//constexpr uint32_t DIA_PROP_VERSION_SW_HMI                                = 0xb79b10deU;  // "DIA_PROP_VERSION_SW_HMI"
//constexpr uint32_t DIA_PROP_VERSION_SW_HMI_APP_ID                         = 0xe4f4226aU;  // "DIA_PROP_VERSION_SW_HMI_APP_ID"
//constexpr uint32_t DIA_PROP_VERSION_SW_MAIN                               = 0x837bb305U;  // "DIA_PROP_VERSION_SW_MAIN"
//constexpr uint32_t DIA_PROP_VERSION_SW_MAIN_SEQ_NUM                       = 0xb678fd7cU;  // "DIA_PROP_VERSION_SW_MAIN_SEQ_NUM"
//constexpr uint32_t DIA_PROP_VERSION_SW_NAVI                               = 0xa6af87eeU;  // "DIA_PROP_VERSION_SW_NAVI"
//constexpr uint32_t DIA_PROP_VERSION_SW_PLATFORM                           = 0xddf214e5U;  // "DIA_PROP_VERSION_SW_PLATFORM"
//constexpr uint32_t DIA_PROP_VERSION_SW_PLATFORM_DSP                       = 0x5e3ed1ebU;  // "DIA_PROP_VERSION_SW_PLATFORM_DSP"
//constexpr uint32_t DIA_PROP_VERSION_SW_RADIO_LIB                          = 0x1c640945U;  // "DIA_PROP_VERSION_SW_RADIO_LIB"
//constexpr uint32_t DIA_PROP_VERSION_SW_RADIO_UNIT                         = 0x4bc7532eU;  // "DIA_PROP_VERSION_SW_RADIO_UNIT"
//constexpr uint32_t DIA_PROP_VERSION_SW_SPEECHDATA                         = 0x6769de32U;  // "DIA_PROP_VERSION_SW_SPEECHDATA"
//constexpr uint32_t DIA_PROP_VERSION_SW_SPEECHDATA_DATE_BUILD              = 0x44520a9eU;  // "DIA_PROP_VERSION_SW_SPEECHDATA_DATE_BUILD"
//constexpr uint32_t DIA_PROP_VERSION_SW_SPEECHDATA_DATE_MSM                = 0x3dc1c15bU;  // "DIA_PROP_VERSION_SW_SPEECHDATA_DATE_MSM"
//constexpr uint32_t DIA_PROP_VERSION_SW_SPEECHDATA_DATE_MNM                = 0x975316b6U;  // "DIA_PROP_VERSION_SW_SPEECHDATA_DATE_MNM"
//constexpr uint32_t DIA_PROP_VERSION_SW_SYSTEM_ARION                       = 0x89bef5fdU;  // "DIA_PROP_VERSION_SW_SYSTEM_ARION"
//constexpr uint32_t DIA_PROP_VERSION_SW_TESTMGNR                           = 0x84a24134U;  // "DIA_PROP_VERSION_SW_TESTMGNR"
//constexpr uint32_t DIA_PROP_VERSION_SW_TESTMGNR_ADIT                      = 0x649c06d5U;  // "DIA_PROP_VERSION_SW_TESTMGNR_ADIT"
//
constexpr uint32_t DIA_PROP_SERIAL_NUMBER = 0x3a67667aU; // "DIA_PROP_SERIAL_NUMBER"
//constexpr uint32_t DIA_PROP_SERIAL_NUMBER_PCB                             = 0xde2cafaeU;  // "DIA_PROP_SERIAL_NUMBER_PCB"
//constexpr uint32_t DIA_PROP_SYSTEM_INFO                                   = 0x81f126a2U;  // "DIA_PROP_SYSTEM_INFO"
//constexpr uint32_t DIA_PROP_TYPE_NUMBER                                   = 0xe03b06fcU;  // "DIA_PROP_TYPE_NUMBER"
//constexpr uint32_t DIA_PROP_TYPE_NUMBER_PCB                               = 0x8a776d30U;  // "DIA_PROP_TYPE_NUMBER_PCB"
//constexpr uint32_t DIA_PROP_SW_INDEX                                      = 0x02db8a13U;  // "DIA_PROP_SW_INDEX"
//constexpr uint32_t DIA_PROP_PROD_DAY_INDEX                                = 0x4201bd9bU;  // "DIA_PROP_PROD_DAY_INDEX"
//constexpr uint32_t DIA_PROP_SYSTEM_SECURITY_LEVEL                         = 0xe9faeee5U;  // "DIA_PROP_SYSTEM_SECURITY_LEVEL"
//constexpr uint32_t DIA_PROP_SYSTEM_SECURITY_LEVEL_INVERT                  = 0x1439b39cU;  // "DIA_PROP_SYSTEM_SECURITY_LEVEL_INVERT"
//
constexpr uint32_t DIA_PROP_DEFAULT_SESSION          = 0x9636df5aU; // "DIA_PROP_DEFAULT_SESSION"
constexpr uint32_t DIA_PROP_SESSION_CTRL_SUPPORT_SPR = 0x404e1d3aU; // "DIA_PROP_SESSION_CTRL_SUPPORT_SPR"
constexpr uint32_t DIA_PROP_CLEAR_DTC_LIMITATION     = 0x9e8abee3U; // "DIA_PROP_CLEAR_DTC_LIMITATION"
//constexpr uint32_t DIA_PROP_DEFAULT_SPEED_THRESHOLD                       = 0x1f876153U;  // "DIA_PROP_DEFAULT_SPEED_THRESHOLD"
//constexpr uint32_t DIA_PROP_UNDEFINED_SPEED_THRESHOLD                     = 0x095d7f20U;  // "DIA_PROP_UNDEFINED_SPEED_THRESHOLD"
//
//constexpr uint32_t DIA_PROP_DOWNLOAD_STATUS_BLUETOOTH                     = 0xd0a4a642U;  // "DIA_PROP_DOWNLOAD_STATUS_BLUETOOTH"
//constexpr uint32_t DIA_PROP_DOWNLOAD_STATUS_DAB                           = 0x905f92d3U;  // "DIA_PROP_DOWNLOAD_STATUS_DAB"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_EXT_DATA_CHECK_MODE                 = 0x4c4399c1U;  // "DIA_PROP_SUPPLIER_CONFIG_EXT_DATA_CHECK_MODE"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_DISPLAY_TYPE                        = 0x0c7769edU;  // "DIA_PROP_SUPPLIER_CONFIG_DISPLAY_TYPE"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_OEM_TYPE                            = 0xa3bf1338U;  // "DIA_PROP_SUPPLIER_CONFIG_OEM_TYPE"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_TUNER_MODE                          = 0xdb05ba28U;  // "DIA_PROP_SUPPLIER_CONFIG_TUNER_MODE"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_TUNER_SUPPORT_XM                    = 0x547f09a4U;  // "DIA_PROP_SUPPLIER_CONFIG_TUNER_SUPPORT_XM"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_TUNER_SUPPORT_DAB                   = 0xafa19fe6U;  // "DIA_PROP_SUPPLIER_CONFIG_TUNER_SUPPORT_DAB"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_SIZE_RAM                            = 0x3f46e950U;  // "DIA_PROP_SUPPLIER_CONFIG_SIZE_RAM"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_SIZE_ROM                            = 0xa5a9ec1eU;  // "DIA_PROP_SUPPLIER_CONFIG_SIZE_ROM"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK                      = 0x1ca1938fU;  // "DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK"

constexpr uint32_t DIA_PROP_MAX_RESPONSE_PENDING_NRC { 0xfa438743U };                        // "DIA_PROP_MAX_RESPONSE_PENDING_NRC"
constexpr uint32_t DIA_PROP_UDS_S3_SESSION_TIMEOUT { 0x5a98f34fU };                          // "DIA_PROP_UDS_S3_SESSION_TIMEOUT"

constexpr uint32_t DIA_PROP_MANUFACTURER_PERMISSION_CHECK { 0x2aec62c9U };                   //DIA_PROP_MANUFACTURER_PERMISSION_CHECK
constexpr uint32_t DIA_PROP_SUPPLIER_PERMISSION_CHECK { 0x1844d663U };                       //DIA_PROP_SUPPLIER_PERMISSION_CHECK

constexpr uint32_t DIA_PROP_ECU_RESET_ACTIVE { 0x5bffebf3U };

//// Bosch Car Multimedia - production diagnosis
//constexpr uint32_t DIA_PROP_SUPPLIER_TEST_SERVICE_0047                          = 0x07f99f7bU;  // "DIA_PROP_SUPPLIER_TEST_SERVICE_0047"
//constexpr uint32_t DIA_PROP_SUPPLIER_CUSTOMER_ECU_PART_NR                       = 0x656ba2e4U;  // "DIA_PROP_SUPPLIER_CUSTOMER_ECU_PART_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_CUSTOMER_SERIAL_NR                         = 0x7709a431U;  // "DIA_PROP_SUPPLIER_CUSTOMER_SERIAL_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_CUSTOMER_SPARE_PART_NR                     = 0x91eb13e2U;  // "DIA_PROP_SUPPLIER_CUSTOMER_SPARE_PART_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_CUSTOMER_SW_VERSION                        = 0x821a7701U;  // "DIA_PROP_SUPPLIER_CUSTOMER_SW_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_ECU_HW_VERSION                             = 0x402d14a1U;  // "DIA_PROP_SUPPLIER_ECU_HW_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_ECU_SERIAL_NR                              = 0x601f081cU;  // "DIA_PROP_SUPPLIER_ECU_SERIAL_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_ECU_SPARE_PART_NR                          = 0xf91eee6dU;  // "DIA_PROP_SUPPLIER_ECU_SPARE_PART_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_ECU_SW_VERSION                             = 0x95b41cecU;  // "DIA_PROP_SUPPLIER_ECU_SW_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_VARIANT_ID                                 = 0xa11474e2U;  // "DIA_PROP_SUPPLIER_VARIANT_ID"
//
//constexpr uint32_t DIA_PROP_SYSTEM_SECURITY_LEVEL_UID                     = 0x4b1de446U;  // "DIA_PROP_SYSTEM_SECURITY_LEVEL_UID"
//constexpr uint32_t DIA_PROP_SYSTEM_SECURITY_LEVEL_UID_INVERT              = 0xb5e0e57dU;  // "DIA_PROP_SYSTEM_SECURITY_LEVEL_UID_INVERT"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_BT_NAME                                    = 0x6f47b397U;  // "DIA_PROP_SUPPLIER_BT_NAME"
//constexpr uint32_t DIA_PROP_SUPPLIER_WIFI_NAME_1                                = 0xbafe3fe0U;  // "DIA_PROP_SUPPLIER_WIFI_NAME_1"
//constexpr uint32_t DIA_PROP_SUPPLIER_WIFI_NAME_2                                = 0xcc3603e1U;  // "DIA_PROP_SUPPLIER_WIFI_NAME_2"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_MAINBOARD_SERIAL_NR                        = 0x898f21acU;  // "DIA_PROP_SUPPLIER_MAINBOARD_SERIAL_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_MAINBOARD_SPARE_PART_NR                    = 0xef38df3dU;  // "DIA_PROP_SUPPLIER_MAINBOARD_SPARE_PART_NR"
//constexpr uint32_t DIA_PROP_SUPPLIER_ECU_SW_BUILD_VERSION                       = 0xe37b605bU;  // "DIA_PROP_SUPPLIER_ECU_SW_BUILD_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_ODX_FILE_IDENTIFIER                        = 0x9ae03e4dU;  // "DIA_PROP_SUPPLIER_ODX_FILE_IDENTIFIER"
//constexpr uint32_t DIA_PROP_SUPPLIER_ODX_FILE_VERSION                           = 0xa0fb69f0U;  // "DIA_PROP_SUPPLIER_ODX_FILE_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_NAVIGATION_DEFAULT_POSITION                = 0x7fe38ce9U;  // "DIA_PROP_SUPPLIER_NAVIGATION_DEFAULT_POSITION"
//constexpr uint32_t DIA_PROP_SUPPLIER_NAVIGATION_SW_VERSION                      = 0x69bc247fU;  // "DIA_PROP_SUPPLIER_NAVIGATION_SW_VERSION"
constexpr uint32_t DIA_PROP_SUPPLIER_SECLEV_BOSCH_INVALID_KEY_COUNTER = 0x0c7daa5eU; // "DIA_PROP_SUPPLIER_SECLEV_BOSCH_INVALID_KEY_COUNTER"
constexpr uint32_t DIA_PROP_SUPPLIER_SECLEV_BOSCH_REMAINING_LOCK_TIME = 0x5cab0f60U; // "DIA_PROP_SUPPLIER_SECLEV_BOSCH_REMAINING_LOCK_TIME"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_DRIVE                          = 0xd4159048U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_DRIVE"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_SYSTEM                         = 0xa7c7ef13U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_SYSTEM"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_DISPLAY                        = 0xa853c3a4U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_DISPLAY"
//constexpr uint32_t DIA_PROP_SUPPLIER_HW_CONFIG_STRING                           = 0x74f5116bU;  // "DIA_PROP_SUPPLIER_HW_CONFIG_STRING"
//constexpr uint32_t DIA_PROP_SUPPLIER_POI_ENCRYPTION_INFO                        = 0x6461563eU;  // "DIA_PROP_SUPPLIER_POI_ENCRYPTION_INFO"
//constexpr uint32_t DIA_PROP_SPEED_LOCK                                    = 0x9ffd718bU;  // "DIA_PROP_SPEED_LOCK"
//constexpr uint32_t DIA_PROP_SUPPLIER_IMMOBILIZER                                = 0x8663c444U;  // "DIA_PROP_SUPPLIER_IMMOBILIZER"
//constexpr uint32_t DIA_PROP_SUPPLIER_DIMMING_PARAMETER_SET                      = 0xe0c89811U;  // "DIA_PROP_SUPPLIER_DIMMING_PARAMETER_SET"
//constexpr uint32_t DIA_PROP_SUPPLIER_KEY_ILLUMINATION_ALIGNMENT_COEFF           = 0x11480efeU;  // "DIA_PROP_SUPPLIER_KEY_ILLUMINATION_ALIGNMENT_COEFF"
//constexpr uint32_t DIA_PROP_SUPPLIER_NAVI_DATA_SEC_KEY                          = 0x14a87bcaU;  // "DIA_PROP_SUPPLIER_NAVI_DATA_SEC_KEY"
//constexpr uint32_t DIA_PROP_SUPPLIER_SYSTEM_IDENTIFICATION                      = 0x7190282fU;  // "DIA_PROP_SUPPLIER_SYSTEM_IDENTIFICATION"
//constexpr uint32_t DIA_PROP_ENG_TEST_MODE                                 = 0xabe80b4fU;  // "DIA_PROP_ENG_TEST_MODE"
//constexpr uint32_t DIA_PROP_SUPPLIER_SXM_SERIALNO_VER                           = 0xec6d0c81U;  // "DIA_PROP_SUPPLIER_SXM_SERIALNO_VER"
//constexpr uint32_t DIA_PROP_SUPPLIER_SXM_SW_VER                                 = 0xc483e78eU;  // "DIA_PROP_SUPPLIER_SXM_SW_VER"
//constexpr uint32_t DIA_PROP_SUPPLIER_SXM_SXM_HW_VER                             = 0x484f25faU;  // "DIA_PROP_SUPPLIER_SXM_SXM_HW_VER"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONF_INFO                                  = 0x1bd78e12U;  // "DIA_PROP_SUPPLIER_CONF_INFO"
//constexpr uint32_t DIA_PROP_VERSION_CPLD_VERSION                          = 0x5324e5dfU;  // "DIA_PROP_VERSION_CPLD_VERSION"
//constexpr uint32_t DIA_PROP_CRIN_IDENTIFICATION                           = 0x7cf11747U;  // "DIA_PROP_CRIN_IDENTIFICATION"
//constexpr uint32_t DIA_PROP_VERSION_SW_CUSTOMER                           = 0x9207b4b2U;  // "DIA_PROP_VERSION_SW_CUSTOMER"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_GYRO                           = 0x91cc706fU;  // "DIA_PROP_SUPPLIER_TEMPERATURE_GYRO"
//constexpr uint32_t DIA_PROP_ADC_U_REF_REAL                                = 0xf06e59adU;  // "DIA_PROP_ADC_U_REF_REAL"
//constexpr uint32_t DIA_PROP_ADC_THRESHOLDS_EMMC                           = 0xf198499aU;  // "DIA_PROP_ADC_THRESHOLDS_EMMC"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_ID                                  = 0x3a891f23U;  // "DIA_PROP_SUPPLIER_CONFIG_ID"
//constexpr uint32_t DIA_PROP_SUPPLIER_SXM_SW_DOWNLOAD_STRING                     = 0xbba6100fU;  // "DIA_PROP_SUPPLIER_SXM_SW_DOWNLOAD_STRING"
//constexpr uint32_t DIA_PROP_SUPPLIER_SXM_SW_DOWNLOAD_VERSION                    = 0x84d2ba1eU;  // "DIA_PROP_SUPPLIER_SXM_SW_DOWNLOAD_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_01                 = 0xc6e0f92bU;  // "DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_01"
//constexpr uint32_t DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_02                 = 0xb4f71b4cU;  // "DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_02"
//constexpr uint32_t DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_03                 = 0xa30d3d6dU;  // "DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_03"
//constexpr uint32_t DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_04                 = 0x91235f8eU;  // "DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_04"
//constexpr uint32_t DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_05                 = 0x7f3981afU;  // "DIA_PROP_SUPPLIER_SPM_HISTORY_ERROR_STATE_05"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_AMP                            = 0xeb238c8cU;  // "DIA_PROP_SUPPLIER_TEMPERATURE_AMP"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_EMMC                           = 0x7736f350U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_EMMC"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_EXPBOARD                       = 0x6ccef063U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_EXPBOARD"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_CDDRIVE                        = 0x86ac4bcfU;  // "DIA_PROP_SUPPLIER_TEMPERATURE_CDDRIVE"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_HEATSINK                       = 0xcf0ba525U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_HEATSINK"
//constexpr uint32_t DIA_PROP_SUPPLIER_EVENT_LOGGER_MAX_ENTRIES                   = 0x81f52c40U;  // "DIA_PROP_SUPPLIER_EVENT_LOGGER_MAX_ENTRIES"
//constexpr uint32_t DIA_PROP_SUPPLIER_VERSION_SW_SCC                             = 0x2a92e748U;  // "DIA_PROP_SUPPLIER_VERSION_SW_SCC"
//constexpr uint32_t DIA_PROP_SUPPLIER_VERSION_BL_SCC                             = 0x9ebaad8cU;  // "DIA_PROP_SUPPLIER_VERSION_BL_SCC"
//constexpr uint32_t DIA_PROP_SUPPLIER_VERSION_BM_SCC                             = 0xd6eaf1adU;  // "DIA_PROP_SUPPLIER_VERSION_BM_SCC"
//constexpr uint32_t DIA_PROP_SUPPLIER_VARIANT_CODING                             = 0x6f928e29U;  // "DIA_PROP_SUPPLIER_VARIANT_CODING"
//constexpr uint32_t DIA_PROP_SUPPLIER_SENSOR_CONFIG_GNSS                         = 0xde00ad0aU;  // "DIA_PROP_SUPPLIER_SENSOR_CONFIG_GNSS"
//constexpr uint32_t DIA_PROP_SUPPLIER_SENSOR_CONFIG_GYRO                         = 0xaab0c270U;  // "DIA_PROP_SUPPLIER_SENSOR_CONFIG_GYRO"
//constexpr uint32_t DIA_PROP_SUPPLIER_SENSOR_CONFIG_ACC                          = 0xa12a0b36U;  // "DIA_PROP_SUPPLIER_SENSOR_CONFIG_ACC"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_GENERIC_TUNER_PARAM_SET                    = 0xd528f746U;  // "DIA_PROP_SUPPLIER_GENERIC_TUNER_PARAM_SET"
//constexpr uint32_t DIA_PROP_SUPPLIER_ANTENNA_PARAMETER_SET                      = 0x2c18dab1U;  // "DIA_PROP_SUPPLIER_ANTENNA_PARAMETER_SET"
//constexpr uint32_t DIA_PROP_SUPPLIER_FM_AM_TUNER_PARAMETER_SET                  = 0x5a9ffe19U;  // "DIA_PROP_SUPPLIER_FM_AM_TUNER_PARAMETER_SET"
//constexpr uint32_t DIA_PROP_SUPPLIER_AUDIO_PARAMETER_SET                        = 0xbff0e7feU;  // "DIA_PROP_SUPPLIER_AUDIO_PARAMETER_SET"
//constexpr uint32_t DIA_PROP_SUPPLIER_BLOCK_SIZE                                 = 0xf514f9c6U;  // "DIA_PROP_SUPPLIER_BLOCK_SIZE"
//constexpr uint32_t DIA_PROP_SW_UPD_VARIANT_INFO                           = 0x38a77de3U;  // "DIA_PROP_SW_UPD_VARIANT_INFO"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_AMPLIFIER                      = 0x0d9b3ce7U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_AMPLIFIER"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_V850                           = 0xb28232a1U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_V850"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_DVDDRIVER                      = 0xb6050178U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_DVDDRIVER"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_GPS                            = 0x06e04078U;  // "DIA_PROP_SUPPLIER_TEMPERATURE_GPS"
//constexpr uint32_t DIA_PROP_SUPPLIER_TEMPERATURE_IMX                            = 0x0229669cU;  // "DIA_PROP_SUPPLIER_TEMPERATURE_IMX"
constexpr uint32_t DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE = 0x27fb302bU; // "DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE"
//
//constexpr uint32_t DIA_PROP_AID_ADC_REF_PLUS_ACTUAL_VOLTAGE               = 0x36070310U;  // "DIA_PROP_AID_ADC_REF_PLUS_ACTUAL_VOLTAGE"
//constexpr uint32_t DIA_PROP_SUPPLIER_DAB_TUNER_PARAMETER_SET                    = 0xe9d94400U;  // "DIA_PROP_SUPPLIER_DAB_TUNER_PARAMETER_SET"
//constexpr uint32_t DIA_PROP_SUPPLIER_HD_TUNER_PARAMETER_SET                     = 0xbce3b545U;  // "DIA_PROP_SUPPLIER_HD_TUNER_PARAMETER_SET"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_RUN_IN_ACTIVATION                          = 0x6f9ae4ddU;  // "DIA_PROP_SUPPLIER_RUN_IN_ACTIVATION"
//constexpr uint32_t DIA_PROP_SUPPLIER_RUN_IN_START_DELAY                         = 0x9c8ec447U;  // "DIA_PROP_SUPPLIER_RUN_IN_START_DELAY"
//
//constexpr uint32_t DIA_PROP_ENGINE_UDS_THREAD_PRIO                        = 0x0f3bfe23U;  // "DIA_PROP_ENGINE_UDS_THREAD_PRIO"
//constexpr uint32_t DIA_PROP_ENGINE_UDS_THREAD_STACK_SIZE                  = 0xde09fd19U;  // "DIA_PROP_ENGINE_UDS_THREAD_STACK_SIZE"
//constexpr uint32_t DIA_PROP_ENGINE_RUNIN_THREAD_PRIO                      = 0xae591b43U;  // "DIA_PROP_ENGINE_RUNIN_THREAD_PRIO"
//constexpr uint32_t DIA_PROP_ENGINE_RUNIN_THREAD_STACK_SIZE                = 0x188ee4b9U;  // "DIA_PROP_ENGINE_RUNIN_THREAD_STACK_SIZE"
//constexpr uint32_t DIA_PROP_ENGINE_INTTESTER_THREAD_PRIO                  = 0xd9c9c2f9U;  // "DIA_PROP_ENGINE_INTTESTER_THREAD_PRIO"
//constexpr uint32_t DIA_PROP_ENGINE_INTTESTER_THREAD_STACK_SIZE            = 0xc419416fU;  // "DIA_PROP_ENGINE_INTTESTER_THREAD_STACK_SIZE"
//constexpr uint32_t DIA_PROP_ENGINE_PDX_FLASH_THREAD_PRIO                  = 0xcf282030U;  // "DIA_PROP_ENGINE_PDX_FLASH_THREAD_PRIO"
//constexpr uint32_t DIA_PROP_ENGINE_PDX_FLASH_THREAD_STACK_SIZE            = 0xb9779ea6U;  // "DIA_PROP_ENGINE_PDX_FLASH_THREAD_STACK_SIZE"
//constexpr uint32_t DIA_PROP_ENGINE_PDX_FLASH_FINISH                       = 0x7159a460U;  // "DIA_PROP_ENGINE_PDX_FLASH_FINISH"
//constexpr uint32_t DIA_PROP_EVENT_WAIT_THREAD_PRIO                        = 0xbc230c18U;  // "DIA_PROP_EVENT_WAIT_THREAD_PRIO"
//constexpr uint32_t DIA_PROP_EVENT_WAIT_THREAD_STACK_SIZE                  = 0x8af10b0eU;  // "DIA_PROP_EVENT_WAIT_THREAD_STACK_SIZE"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_HD_PARAMETER_SET                           = 0xd8bf2a18U;  // "DIA_PROP_SUPPLIER_HD_PARAMETER_SET"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_MIN_LEN_IOCONTROL_MESSAGE                  = 0x0c5cf01fU;  // "DIA_PROP_SUPPLIER_MIN_LEN_IOCONTROL_MESSAGE"
//constexpr uint32_t DIA_PROP_SUPPLIER_MIN_LEN_ROUTINECTRL_MESSAGE                = 0x6d1f28e1U;  // "DIA_PROP_SUPPLIER_MIN_LEN_ROUTINECTRL_MESSAGE"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_ONE                = 0x05a2ccacU;  // "DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_ONE"
//constexpr uint32_t DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_TWO                = 0x9530d324U;  // "DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_TWO"
//constexpr uint32_t DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_THREE              = 0xb773cfa2U;  // "DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_THREE"
//constexpr uint32_t DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_FOUR               = 0x4c0adc86U;  // "DIA_PROP_SUPPLIER_INPUT_KEY_MAPPING_TABLE_FOUR"
//
//constexpr uint32_t DIA_PROP_CUSTOMER_CONFIG_FINGERPRINT                   = 0xb1a623e0U;  // "DIA_PROP_CUSTOMER_CONFIG_FINGERPRINT"
//constexpr uint32_t DIA_PROP_THERMALMNGMT_TEMPERATURE_THRESHOLDS           = 0xd9a0a02eU;  // "DIA_PROP_THERMALMNGMT_TEMPERATURE_THRESHOLDS"
//constexpr uint32_t DIA_PROP_CUSTOMER_CONFIG_PART_NUMBER                   = 0xae897037U;  // "DIA_PROP_CUSTOMER_CONFIG_PART_NUMBER"
//constexpr uint32_t DIA_PROP_ECU_UID                                       = 0xbe897038U;  // "DIA_PROP_ECU_UID"
//
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_BT_PHONE_NB                  = 0x19d43ee9U;  // "DIA_PROP_AID_DATASET_ECNR_BT_PHONE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_BT_PHONE_WB                  = 0x4734e052U;  // "DIA_PROP_AID_DATASET_ECNR_BT_PHONE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_BT_VOICE_NB                  = 0x75881b25U;  // "DIA_PROP_AID_DATASET_ECNR_BT_VOICE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_BT_VOICE_WB                  = 0xa2e8bc8eU;  // "DIA_PROP_AID_DATASET_ECNR_BT_VOICE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_PHONE_NB                  = 0xe5802ce6U;  // "DIA_PROP_AID_DATASET_ECNR_CP_PHONE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_PHONE_WB                  = 0x12e0ce4fU;  // "DIA_PROP_AID_DATASET_ECNR_CP_PHONE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_PHONE_SWB                 = 0x031f0082U;  // "DIA_PROP_AID_DATASET_ECNR_CP_PHONE_SWB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_VOICE_NB                  = 0x41340922U;  // "DIA_PROP_AID_DATASET_ECNR_CP_VOICE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_VOICE_WB                  = 0x6e94aa8bU;  // "DIA_PROP_AID_DATASET_ECNR_CP_VOICE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_VOICE_SWB                 = 0x5ed2dcbeU;  // "DIA_PROP_AID_DATASET_ECNR_CP_VOICE_SWB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_CP_FACETIME_SWB              = 0xcbcbc146U;  // "DIA_PROP_AID_DATASET_ECNR_CP_FACETIME_SWB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_BT_SIRI_NB                   = 0x0bd026c6U;  // "DIA_PROP_AID_DATASET_ECNR_BT_SIRI_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_BT_SIRI_WB                   = 0xe544f54fU;  // "DIA_PROP_AID_DATASET_ECNR_BT_SIRI_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_AA_VOICE_NB                  = 0xedd83b71U;  // "DIA_PROP_AID_DATASET_ECNR_AA_VOICE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_AA_VOICE_WB                  = 0x1b38dcdaU;  // "DIA_PROP_AID_DATASET_ECNR_AA_VOICE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_AA_VOICE_SWB                 = 0x0b770f0dU;  // "DIA_PROP_AID_DATASET_ECNR_AA_VOICE_SWB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_AA_PHONE_NB                  = 0x92245f35U;  // "DIA_PROP_AID_DATASET_ECNR_AA_PHONE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_AA_PHONE_WB                  = 0xbf85009eU;  // "DIA_PROP_AID_DATASET_ECNR_AA_PHONE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_AA_PHONE_SWB                 = 0xafc332d1U;  // "DIA_PROP_AID_DATASET_ECNR_AA_PHONE_SWB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_INT_VOICE_NB                 = 0xa92a041aU;  // "DIA_PROP_AID_DATASET_ECNR_INT_VOICE_NB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_INT_VOICE_WB                 = 0xe0d79c63U;  // "DIA_PROP_AID_DATASET_ECNR_INT_VOICE_WB"
//constexpr uint32_t DIA_PROP_AID_DATASET_ECNR_VPA_VOICE_WB                 = 0x8cc75564U;  // "DIA_PROP_AID_DATASET_ECNR_VPA_VOICE_WB"     // to be generated with fc_diagnosis/tools/Hasher/hasher.cpp
//
//constexpr uint32_t DIA_PROP_SUPPLIER_VARIANT_CODING_SCC                         = 0x40d20ea1U;  // "DIA_PROP_SUPPLIER_VARIANT_CODING_SCC"
//constexpr uint32_t DIA_PROP_CUSTOMER_DEFAULT_CONFIG_ID                    = 0x88dcf529U;  // "DIA_PROP_CUSTOMER_DEFAULT_CONFIG_ID"
//constexpr uint32_t DIA_PROP_SUPPLIER_MIC_INVALID_CURRENT_VALUE                  = 0x9bbe195eU;  // "DIA_PROP_SUPPLIER_MIC_INVALID_CURRENT_VALUE"
//constexpr uint32_t DIA_PROP_SUPPLIER_VERSION_LABEL_SW_SCC                       = 0xdb198ea7U;  // "DIA_PROP_SUPPLIER_VERSION_LABEL_SW_SCC"
//constexpr uint32_t DIA_PROP_SUPPLIER_VERSION_LABEL_BL_SCC                       = 0x068af1ebU;  // "DIA_PROP_SUPPLIER_VERSION_LABEL_BL_SCC"
//constexpr uint32_t DIA_PROP_SUPPLIER_VERSION_LABEL_BM_SCC                       = 0x8926f14cU;  // "DIA_PROP_SUPPLIER_VERSION_LABEL_BM_SCC"
//constexpr uint32_t DIA_PROP_AID_AUDIO_SOURCE_OFFSET                       = 0x1a39a047U;  // "DIA_PROP_AID_AUDIO_SOURCE_OFFSET"
//constexpr uint32_t DIA_PROP_SUPPLIER_DEVICE_MANAGER                             = 0xb932246bU;  // "DIA_PROP_SUPPLIER_DEVICE_MANAGER"
//constexpr uint32_t DIA_PROP_SUPPLIER_MEDIA_PLAYER                               = 0x2c15a04dU;  // "DIA_PROP_SUPPLIER_MEDIA_PLAYER"
//constexpr uint32_t DIA_PROP_SUPPLIER_DISPLAY                                    = 0x13092237U;  // "DIA_PROP_SUPPLIER_DISPLAY"
//constexpr uint32_t DIA_PROP_SUPPLIER_SMARTPHONE_INTEGRATION_DISPLAY             = 0x4d63551aU;  // "DIA_PROP_SUPPLIER_SMARTPHONE_INTEGRATION_DISPLAY"
//constexpr uint32_t DIA_PROP_SUPPLIER_SMARTPHONE_INTEGRATION                     = 0x3bc40b45U;  // "DIA_PROP_SUPPLIER_SMARTPHONE_INTEGRATION"
//
//// ADC
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_R                          = 0xe0e11549U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_R"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_S                          = 0xf45a2c8aU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_S"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_T                          = 0x07d343cbU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_T"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_UANT                        = 0xb1586238U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_UANT"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_UTMP                        = 0x43d11ce6U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_UTMP"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_VOLTAGE_SENSE               = 0xa019d8afU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_VOLTAGE_SENSE"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_UBAT_DROP_DET                   = 0x1e654bd3U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_UBAT_DROP_DET"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_AMP_CLIP                        = 0x2932701cU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_AMP_CLIP"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_DAB_PHANTOM_ANT            = 0xa57dfb4aU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_DAB_PHANTOM_ANT"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM1_ANT               = 0x2eed1c15U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM1_ANT"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM2_ANT               = 0xfb144a76U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM2_ANT"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_CRADLE_KEY                      = 0x9a367e8aU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_CRADLE_KEY"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_CRADLE_DIAG                     = 0xd46a9176U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_CRADLE_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_MIC_DIAG                        = 0xac071e04U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_MIC_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_MIC_DIAG_2                      = 0xab4088f5U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_MIC_DIAG_2"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_SENSE                      = 0xd58ca7eaU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_SENSE"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_AUX_R                      = 0x22cd45aaU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_AUX_R"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_AUX_L                      = 0x718b8d24U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_AUX_L"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_SENSOR_1                   = 0x8e172916U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_SENSOR_1"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_SENSOR_2                   = 0x5a3e5777U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_SENSOR_2"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM_ANT                = 0x31cecbe4U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM_ANT"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_PWM_AMP_DIAG                    = 0x04dff95cU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_PWM_AMP_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_PWM_DISPLAY_DIAG                = 0x5e50cd74U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_PWM_DISPLAY_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_STEERING_WHEEL                  = 0x4e55188cU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_STEERING_WHEEL"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_U33S_CPU_SWC                    = 0x9f165518U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_U33S_CPU_SWC"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_FAN_DIAG                        = 0x19e018c0U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_FAN_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_GPS                        = 0x26944196U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_TEMP_GPS"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_HALFCLASS_1                     = 0xacc9d118U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_HALFCLASS_1"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_HALFCLASS_2                     = 0x1f761bb9U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_HALFCLASS_2"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM_FM_ANT             = 0xfa14ae76U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DIAG_PHANTOM_FM_ANT"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_DISP_TEMP_SENSE                 = 0x7f54c3b9U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_DISP_TEMP_SENSE"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GER_VAR                         = 0x958008fdU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GER_VAR"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_PHANTOM_DIAG                = 0x3b8ec70bU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GPS_PHANTOM_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_PHANTOM_2_DIAG                  = 0xca0d9353U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_PHANTOM_2_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_SWC_A                           = 0x4d9cb5e4U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_SWC_A"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_SWC_B                           = 0xd038b545U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_SWC_B"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_TOUCH_X_CO                      = 0xc0f76642U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_TOUCH_X_CO"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_TOUCH_Y_CO                      = 0xf01a1963U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_TOUCH_Y_CO"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_XM_DAB_ANT_I_SENSE              = 0x39186209U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_XM_DAB_ANT_I_SENSE"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_CAMERA_VCC_DIAG                 = 0xc0d7ee6fU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_CAMERA_VCC_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_MIC_VCC_DIAG                    = 0x3150a29fU;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_MIC_VCC_DIAG"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_VDD_REF                    = 0xa3d38a91U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_GYRO_VDD_REF"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_INPUT_ECALL_MUTE                = 0x3b9cf881U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_INPUT_ECALL_MUTE"
//constexpr uint32_t DIA_PROP_SUPPLIER_ADC_DEVICE_UBAT_SENSE                      = 0xf9dc6300U;  // "DIA_PROP_SUPPLIER_ADC_DEVICE_UBAT_SENSE"
//
//constexpr uint32_t DIA_PROP_PRODUCTION_TIME                               = 0xb96468e7U;  // "DIA_PROP_PRODUCTION_TIME"
//
//// GPIO
//constexpr uint32_t DIA_PROP_GPIO_IGNITION                                 = 0x5cc8ed01U;  // "DIA_PROP_GPIO_IGNITION"
//constexpr uint32_t DIA_PROP_GPIO_ACC                                      = 0x995f47c7U;  // "DIA_PROP_GPIO_ACC"
//constexpr uint32_t DIA_PROP_GPIO_REVERSE_GEAR                             = 0x62be773aU;  // "DIA_PROP_GPIO_REVERSE_GEAR"
//constexpr uint32_t DIA_PROP_GPIO_MR_OUNTPUT                               = 0xf0f0f91dU;  // "DIA_PROP_GPIO_MR_OUNTPUT"
//constexpr uint32_t DIA_PROP_GPIO_ILLUM                                    = 0x3c1b1683U;  // "DIA_PROP_GPIO_ILLUM"
//constexpr uint32_t DIA_PROP_GPIO_CD_WACKUP                                = 0x3afc9e31U;  // "DIA_PROP_GPIO_CD_WACKUP"
//constexpr uint32_t DIA_PROP_GPIO_CD_CDROM_RESET                           = 0xb6b7a41dU;  // "DIA_PROP_GPIO_CD_CDROM_RESET"
//constexpr uint32_t DIA_PROP_GPIO_MIC_VCC                                  = 0x67c77614U;  // "DIA_PROP_GPIO_MIC_VCC"
//constexpr uint32_t DIA_PROP_GPIO_AUDIO_EXT_AMPLI                          = 0x8fffb454U;  // "DIA_PROP_GPIO_AUDIO_EXT_AMPLI"
//constexpr uint32_t DIA_PROP_GPIO_CAN_COMM_ENABLE                          = 0xae2fa503U;  // "DIA_PROP_GPIO_CAN_COMM_ENABLE"
//constexpr uint32_t DIA_PROP_GPIO_MOST_ECL                                 = 0x7e1e8376U;  // "DIA_PROP_GPIO_MOST_ECL"
//constexpr uint32_t DIA_PROP_GPIO_PARKING_BRAKE                            = 0xbcd0cb30U;  // "DIA_PROP_GPIO_PARKING_BRAKE"
//constexpr uint32_t DIA_PROP_GPIO_INPUT_ECALL_MUTE                         = 0x22b99eeaU;  // "DIA_PROP_GPIO_INPUT_ECALL_MUTE"
//constexpr uint32_t DIA_PROP_GPIO_MICROPHONE_JACK_DETECT                   = 0xca8300a4U;  // "DIA_PROP_GPIO_MICROPHONE_JACK_DETECT"
//constexpr uint32_t DIA_PROP_GPIO_BT_MODULE_RESET                          = 0xdd8628fdU;  // "DIA_PROP_GPIO_BT_MODULE_RESET"
//constexpr uint32_t DIA_PROP_GPIO_WIFI_MODULE_RESET                        = 0x83dedd16U;  // "DIA_PROP_GPIO_WIFI_MODULE_RESET"
//
//// INC
//constexpr uint32_t DIA_PROP_INC_THREAD_PRIO                               = 0xc81d70fcU;  // "DIA_PROP_INC_THREAD_PRIO"
//constexpr uint32_t DIA_PROP_INC_THREAD_STACKSIZE                          = 0x59e5e9f3U;  // "DIA_PROP_INC_THREAD_STACKSIZE"
//constexpr uint32_t DIA_PROP_INC_UDD_CHANNEL                               = 0x2eb000a0U;  // "DIA_PROP_INC_UDD_CHANNEL"
//
//TCP
constexpr uint32_t DIA_PROP_TCP_THREAD_PRIO      = 0xcc683449U; // "DIA_PROP_TCP_THREAD_PRIO"
constexpr uint32_t DIA_PROP_TCP_THREAD_STACKSIZE = 0x5e30ad40U; // "DIA_PROP_TCP_THREAD_STACKSIZE"

////DTC
//constexpr uint32_t DIA_PROP_DTC_FORMAT_IDENTIFIER                         = 0xd57c7037U;  // "DIA_PROP_DTC_FORMAT_IDENTIFIER"
//
//// properties defined for unit testing
constexpr uint32_t DIA_PROP_UT_NOT_EXISTING = 0xa0f4f1f5U; // "DIA_PROP_UT_NOT_EXISTING"
constexpr uint32_t DIA_PROP_UT_RAM_U32      = 0x4b088013U; // "DIA_PROP_UT_RAM_U32"
constexpr uint32_t DIA_PROP_UT_RAM_U16      = 0xc72918d5U; // "DIA_PROP_UT_RAM_U16"
constexpr uint32_t DIA_PROP_UT_RAM_U8       = 0x18581e26U; // "DIA_PROP_UT_RAM_U8"
//constexpr uint32_t DIA_PROP_UT_RAM_BOOLEAN                                = 0xa4041079U;  // "DIA_PROP_UT_RAM_BOOLEAN"
//constexpr uint32_t DIA_PROP_UT_RAM_STR                                    = 0x7a8f0f72U;  // "DIA_PROP_UT_RAM_STR"
constexpr uint32_t DIA_PROP_UT_RAM_STR_10  = 0x6e7ae5b2U; // "DIA_PROP_UT_RAM_STR_10"
constexpr uint32_t DIA_PROP_UT_RAM_STR_100 = 0x81f725c2U; // "DIA_PROP_UT_RAM_STR_100"
constexpr uint32_t DIA_PROP_UT_RAM_STR_4   = 0x0dcb9c8dU; // "DIA_PROP_UT_RAM_STR_4"
//constexpr uint32_t DIA_PROP_UT_KDS_NO_SIZE                                = 0x4779e512U;  // "DIA_PROP_UT_KDS_NO_SIZE"
//constexpr uint32_t DIA_PROP_UT_KDS_SINGLE                                 = 0x049c61ddU;  // "DIA_PROP_UT_KDS_SINGLE"
//constexpr uint32_t DIA_PROP_UT_KDS_MULTIPLE                               = 0x36f87927U;  // "DIA_PROP_UT_KDS_MULTIPLE"
//constexpr uint32_t DIA_PROP_UT_KDS_MULTIPLE_SHORT                         = 0x04a87716U;  // "DIA_PROP_UT_KDS_MULTIPLE_SHORT"
//constexpr uint32_t DIA_PROP_UT_KDS_U32                                    = 0xde63ecb5U;  // "DIA_PROP_UT_KDS_U32"
//constexpr uint32_t DIA_PROP_UT_KDS_U32_NO_KDS_FLASH                       = 0x7319097fU;  // "DIA_PROP_UT_KDS_U32_NO_KDS_FLASH"
//constexpr uint32_t DIA_PROP_UT_KDS_U16                                    = 0x5a848577U;  // "DIA_PROP_UT_KDS_U16"
//constexpr uint32_t DIA_PROP_UT_KDS_U8                                     = 0xabb38ac8U;  // "DIA_PROP_UT_KDS_U8"
//constexpr uint32_t DIA_PROP_UT_DP_STR_1                                   = 0x3aa04cf1U;  // "DIA_PROP_UT_DP_STR_1"
//constexpr uint32_t DIA_PROP_UT_DP_STR_10                                  = 0x01cb2ee6U;  // "DIA_PROP_UT_DP_STR_10"
//constexpr uint32_t DIA_PROP_UT_DP_STR_100                                 = 0x84cf70f6U;  // "DIA_PROP_UT_DP_STR_100"
//constexpr uint32_t DIA_PROP_UT_DP_UNSUPPORTED_TYPE                        = 0x64585457U;  // "DIA_PROP_UT_DP_UNSUPPORTED_TYPE"
//constexpr uint32_t DIA_PROP_UT_SCD_U32                                    = 0x54a5c68dU;  // "DIA_PROP_UT_SCD_U32"
//constexpr uint32_t DIA_PROP_UT_SCD_UNSUPPORTED_TYPE                       = 0xdfede77dU;  // "DIA_PROP_UT_SCD_UNSUPPORTED_TYPE"
//constexpr uint32_t DIA_PROP_UT_KDS_U8_ZERO_PADDED                         = 0x43c4c9a8U;  // "DIA_PROP_UT_KDS_U8_ZERO_PADDED"
//constexpr uint32_t DIA_PROP_UT_KDS_U8_ZERO_PADDED_LARGE                   = 0x3d158d92U;  // "DIA_PROP_UT_KDS_U8_ZERO_PADDED_LARGE"
//constexpr uint32_t DIA_PROP_UT_KDS_U8_ZERO_TERMINATED                     = 0x9608f853U;  // "DIA_PROP_UT_KDS_U8_ZERO_TERMINATED"
//constexpr uint32_t DIA_PROP_UT_KDS_STR_ZERO_PADDED                        = 0x775f5ef4U;  // "DIA_PROP_UT_KDS_STR_ZERO_PADDED"
//constexpr uint32_t DIA_PROP_UT_KDS_U32_ZERO_PADDED                        = 0x47d8cf95U;  // "DIA_PROP_UT_KDS_U32_ZERO_PADDED"
//constexpr uint32_t DIA_PROP_UT_DP_VARIABLE_LENGTH                         = 0x6aeaafb4U;  // "DIA_PROP_UT_DP_VARIABLE_LENGTH"
//constexpr uint32_t DIA_PROP_UT_DP_NODEFAULTS                              = 0x1e018542U;  // "DIA_PROP_UT_DP_NODEFAULTS"
//constexpr uint32_t DIA_PROP_UT_DP_VARLEN_NODEF                            = 0x9b4ee600U;  // "DIA_PROP_UT_DP_VARLEN_NODEF"
//constexpr uint32_t DIA_PROP_UT_U32                                        = 0x432ad494U;  // "DIA_PROP_UT_U32"
//constexpr uint32_t DIA_PROP_UT_U16                                        = 0x9b8dfe56U;  // "DIA_PROP_UT_U16"
//constexpr uint32_t DIA_PROP_UT_U8                                         = 0x4c714427U;  // "DIA_PROP_UT_U8"
//constexpr uint32_t DIA_PROP_UT_BOOLEAN                                    = 0xd6a427faU;  // "DIA_PROP_UT_BOOLEAN"
//constexpr uint32_t DIA_PROP_UT_BOOL                                       = 0x81246c26U;  // "DIA_PROP_UT_BOOL"
//constexpr uint32_t DIA_PROP_UT_DP_VARLEN_NODEF_NOFLUSH                    = 0xf804709eU;  // "DIA_PROP_UT_DP_VARLEN_NODEF_NOFLUSH"
//constexpr uint32_t DIA_PROP_UT_FILE_FEATURE_SWITCH                        = 0x9bb71336U;  // "DIA_PROP_UT_FILE_FEATURE_SWITCH"
constexpr uint32_t DIA_PROP_UT_RAW_DATA = 0xf87c9bbdU; // "DIA_PROP_UT_RAW_DATA"
//constexpr uint32_t DIA_PROP_UT_KDS_STR_ZERO_TERMIN_FULL                   = 0x0e9e2e48U;  // "DIA_PROP_UT_KDS_STR_ZERO_TERMIN_FULL"
//constexpr uint32_t DIA_PROP_UT_KDS_STR_ZERO_TERMIN_SHORT                  = 0x0930aaffU;  // "DIA_PROP_UT_KDS_STR_ZERO_TERMIN_SHORT"
//
//constexpr uint32_t DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED              = 0xfa52fe27U;  // "DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED"
//constexpr uint32_t DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA                        = 0x8daf0e3aU;  // "DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA"
//constexpr uint32_t DIA_PROP_TOUCHCTRL_SELFTEST                            = 0x407b9d13U;  // "DIA_PROP_TOUCHCTRL_SELFTEST"
//
//constexpr uint32_t DIA_PROP_SUPPLIER_EARLY_CONFIG_DISPLAY                       = 0xcc638588U;  // "DIA_PROP_SUPPLIER_EARLY_CONFIG_DISPLAY"
//constexpr uint32_t DIA_PROP_SUPPLIER_EARLY_CONFIG_TOUCH_DRIVER                  = 0x84fa3ba0U;  // "DIA_PROP_SUPPLIER_EARLY_CONFIG_TOUCH_DRIVER"
//constexpr uint32_t DIA_PROP_SUPPLIER_EARLY_CONFIG_TOUCH_DRIVER2                 = 0xb463e992U;  // "DIA_PROP_SUPPLIER_EARLY_CONFIG_TOUCH_DRIVER2"
//constexpr uint32_t DIA_PROP_SUPPLIER_NAVI_UNIT                                  = 0x326b80aeU;  // "DIA_PROP_SUPPLIER_NAVI_UNIT"
//constexpr uint32_t DIA_PROP_MAP_VERSION                                   = 0xa69356b5U;  // "DIA_PROP_MAP_VERSION"
//constexpr uint32_t DIA_PROP_SUPPLIER_EARLY_CONFIG_TWO_DISPLAY                   = 0x6a6cebc1U;  // "DIA_PROP_SUPPLIER_EARLY_CONFIG_TWO_DISPLAY"
//constexpr uint32_t DIA_PROP_SUPPLIER_DRM_TUNER_PARAMETER_SET                    = 0xdb6fb23cU;  // "DIA_PROP_SUPPLIER_DRM_TUNER_PARAMETER_SET"
//
//constexpr uint32_t DIA_PROP_SWUPDATE_MOUNT_POINT                          = 0xfd4cc4faU;  // "DIA_PROP_SWUPDATE_MOUNT_POINT"
//constexpr uint32_t DIA_PROP_SWUPDATE_PATH                                 = 0x521ebacbU;  // "DIA_PROP_SWUPDATE_PATH"
//constexpr uint32_t DIA_PROP_SWUPDATE_FILE                                 = 0x52195ffeU;  // "DIA_PROP_SWUPDATE_FILE"
//constexpr uint32_t DIA_PROP_SUPPLIER_CONFIG_LAST_DIAG_ERROR                     = 0x857068c7U;  //"DIA_PROP_SUPPLIER_CONFIG_LAST_DIAG_ERROR"

//--- property types ----------------------------------------------------------

enum dia_enPropType : uint8_t
{
   DIA_PROP_TYPE_UNKNOWN = 0,
   DIA_PROP_TYPE_U8,
   DIA_PROP_TYPE_U16,
   DIA_PROP_TYPE_U32,
   DIA_PROP_TYPE_U64,
   DIA_PROP_TYPE_VECTOR,
   DIA_PROP_TYPE_STRING,
   DIA_PROP_TYPE_COUNT
};

//--- common registry path IDs for properties stored in the registry ----------

//enum dia_enPropRegPath
//{
//    DIA_PROP_SRC_REG_PATH_UNKNOWN = DIA_PROP_RANGE_START_COMMON,
//    DIA_PROP_SRC_REG_PATH_VERSIONS,
//    DIA_PROP_SRC_REG_PATH_BOARD_CONFIG,
//    DIA_PROP_SRC_REG_PATH_VERSIONS_BUILD,
//    DIA_PROP_SRC_REG_PATH_VERSIONS_NAV,
//    DIA_PROP_SRC_REG_PATH_VERSIONS_DNL,
//    DIA_PROP_SRC_REG_PATH_DNL_STATUS,
//    DIA_PROP_SRC_REG_PATH_VERSIONS_SXM,
//    DIA_PROP_SRC_REG_PATH_SWUP,
//    DIA_PROP_SRC_REG_PATH_COUNT
//};
//--- common ADC Device Names for getting the Value  ----------
//enum dia_enPropADCDevice
//{
//   DIA_PROP_SRC_ADC_DEVICE_UNKNOWN = DIA_PROP_RANGE_START_COMMON,
//   DIA_PROP_SRC_ADC_DEVICE_GYRO_R,
//   DIA_PROP_SRC_ADC_DEVICE_GYRO_S,
//   DIA_PROP_SRC_ADC_DEVICE_GYRO_T,
//   DIA_PROP_SRC_ADC_DEVICE_GPS_UANT,
//   DIA_PROP_SRC_ADC_DEVICE_GPS_UTMP,
//   DIA_PROP_SRC_ADC_DEVICE_GPS_VOLTAGE_SENSE,
//   DIA_PROP_SRC_ADC_DEVICE_UBAT_DROP_DET,
//   DIA_PROP_SRC_ADC_DEVICE_AMP_CLIP,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_DAB_PHANTOM_ANT,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM1_ANT,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM2_ANT,
//   DIA_PROP_SRC_ADC_DEVICE_CRADLE_KEY,
//   DIA_PROP_SRC_ADC_DEVICE_CRADLE_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_MIC_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_MIC_DIAG_2,
//   DIA_PROP_SRC_ADC_DEVICE_TEMP_SENSE,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_AUX_R,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_AUX_L,
//   DIA_PROP_SRC_ADC_DEVICE_TEMP_SENSOR_1,
//   DIA_PROP_SRC_ADC_DEVICE_TEMP_SENSOR_2,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM_ANT,
//   DIA_PROP_SRC_ADC_DEVICE_PWM_AMP_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_PWM_DISPLAY_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_STEERING_WHEEL,
//   DIA_PROP_SRC_ADC_DEVICE_U33S_CPU_SWC,
//   DIA_PROP_SRC_ADC_DEVICE_FAN_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_TEMP_GPS,
//   DIA_PROP_SRC_ADC_DEVICE_HALFCLASS_1,
//   DIA_PROP_SRC_ADC_DEVICE_HALFCLASS_2,
//   DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM_FM_ANT,
//   DIA_PROP_SRC_ADC_DEVICE_DISP_TEMP_SENSE,
//   DIA_PROP_SRC_ADC_DEVICE_GER_VAR,
//   DIA_PROP_SRC_ADC_DEVICE_GPS_PHANTOM_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_PHANTOM_2_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_SWC_A,
//   DIA_PROP_SRC_ADC_DEVICE_SWC_B,
//   DIA_PROP_SRC_ADC_DEVICE_TOUCH_X_CO,
//   DIA_PROP_SRC_ADC_DEVICE_TOUCH_Y_CO,
//   DIA_PROP_SRC_ADC_DEVICE_XM_DAB_ANT_I_SENSE,
//   DIA_PROP_SRC_ADC_DEVICE_CAMERA_VCC_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_MIC_VCC_DIAG,
//   DIA_PROP_SRC_ADC_DEVICE_GYRO_VDD_REF,
//   DIA_PROP_SRC_ADC_DEVICE_INPUT_ECALL_MUTE,
//   DIA_PROP_SRC_ADC_DEVICE_UBAT_SENSE,
//   DIA_PROP_SRC_ADC_PATH_COUNT
//};


//enum dia_enPropGPIOKey
//{
//    DIA_PROP_SRC_GPIO_KEY_UNKNOWN = DIA_PROP_RANGE_START_COMMON,
//    DIA_PROP_SRC_GPIO_KEY_IGNITION,
//    DIA_PROP_SRC_GPIO_KEY_ILLUMINATION,
//    DIA_PROP_SRC_GPIO_KEY_ACC,
//    DIA_PROP_SRC_GPIO_KEY_REVERSE,
//    DIA_PROP_SRC_GPIO_KEY_DAY_NIGHT_SWITCH,
//    DIA_PROP_SRC_GPIO_KEY_CD_WACKUP,
//    DIA_PROP_SRC_GPIO_MIC_VCC,
//    DIA_PROP_SRC_GPIO_KEY_PARKING_BRAKE,
//    DIA_PROP_SRC_GPIO_KEY_INPUT_ECALL_MUTE,
//    DIA_PROP_SRC_GPIO_KEY_COUNT
//};

//enum dia_enPropEngineClientKey
//{
//   DIA_PROP_SRC_ENGINE_CLIENT_KEY_UNKNOWN = 0,
//   DIA_PROP_SRC_ENGINE_CLIENT_KEY_SINGLE,       /* key shall be specified in property */
//   DIA_PROP_SRC_ENGINE_CLIENT_KEY_MULTIPLE,     /* pointer to beginning of array and number of elements shall be specified */
//   DIA_PROP_SRC_ENGINE_CLIENT_KEY_COUNT
//};

//extern const char* strDpNameEcnr;
//extern const char* strDpElemNameEcnrBtPhoneNbData;
//extern const char* strDpElemNameEcnrBtPhoneWbData;
//extern const char* strDpElemNameEcnrBtVoiceNbData;
//extern const char* strDpElemNameEcnrBtVoiceWbData;
//extern const char* strDpElemNameEcnrBtSiriNbData;
//extern const char* strDpElemNameEcnrBtSiriWbData;
//extern const char* strDpElemNameEcnrCpVoiceNbData;
//extern const char* strDpElemNameEcnrCpVoiceWbData;
//extern const char* strDpElemNameEcnrCpVoiceSwbData;
//extern const char* strDpElemNameEcnrCpPhoneNbData;
//extern const char* strDpElemNameEcnrCpPhoneWbData;
//extern const char* strDpElemNameEcnrCpPhoneSwbData;
//extern const char* strDpElemNameEcnrCpFaceTimeSwbData;
//extern const char* strDpElemNameEcnrAaVoiceNbData;
//extern const char* strDpElemNameEcnrAaVoiceWbData;
//extern const char* strDpElemNameEcnrAaVoiceSwbData;
//extern const char* strDpElemNameEcnrAaPhoneNbData;
//extern const char* strDpElemNameEcnrAaPhoneWbData;
//extern const char* strDpElemNameEcnrAaPhoneSwbData;
//extern const char* strDpElemNameEcnrIntVoiceNbData;
//extern const char* strDpElemNameEcnrIntVoiceWbData;
//extern const char* strDpElemNameEcnrVpaVoiceWbData;
//
//extern const char* strDpNameAlignmentData;
//extern const char* strDpNameADCRefPlusActualElemData;
//extern const char* strDpNameCMVariantCoding;
//extern const char* strDpNameCMVariantCodingValue;
//
//extern const char* strScdKeyNameAppThread;
//extern const char* strScdKeyValueThreadPrioEngineUDS;
//extern const char* strScdKeyValueThreadStackSizeEngineUDS;
//
//extern const char* strFilePathALDFeatureCMDiagnosisEnabled;
//
//extern const char* strDpNameAudioSourceOffset;
//extern const char* strDatasetNameAudioSrcOffset;
//
//extern const char* strTouchCtrlSelfTestFilePath;
//
//extern const char* strSwUpdateMountPoint;
//extern const char* strSwUpdatePath;
//extern const char* strSwUpdateFile;


constexpr uint32_t DIA_C_U32_ENGINE_UDS_DEFAULT_THREAD_PRIO       = 0x5fU;    //(OSAL_C_U32_THREAD_PRIORITY_NORMAL-1)
constexpr uint32_t DIA_C_U32_ENGINE_UDS_DEFAULT_THREAD_STACK_SIZE = 30000U;

constexpr uint32_t DIA_C_U32_EVENT_WAIT_THREAD_DEFAULT_PRIO      = 133U;
constexpr uint32_t DIA_C_U32_EVENT_WAIT_THREAD_DEFAULT_STACKSIZE = 50000U;
constexpr uint32_t DIA_C_U32_TCP_THREAD_DEFAULT_PRIO             = 35U;
constexpr uint32_t DIA_C_U32_TCP_THREAD_DEFAULT_STACKSIZE        = 5000U;
//--- common registry key IDs for properties stored in the registry -----------

//#############################################################################
//#
//# Detailed Property Definition
//#
//#############################################################################

//struct dia_RegKeyInfo
//{
//    uint32_t mRegKeyID;
//    const char* mRegKeyValue;
//};
//
//struct dia_RegPathInfo
//{
//    uint32_t mRegPathID;
//    const char* mRegPathValue;
//};
//struct dia_RegADCPathInfo
//{
//    uint32_t mRegADCID;
//    const char* mRegADCPathValue;
//};

//--- common registry keys ----------------------------------------------------

//enum dia_enPropRegKey
//{
//    DIA_PROP_SRC_REG_KEY_UNKNOWN = DIA_PROP_RANGE_START_COMMON,
//    DIA_PROP_SRC_REG_KEY_VERSION_IPOD,
//    DIA_PROP_SRC_REG_KEY_VERSION_HW_ADR,
//    DIA_PROP_SRC_REG_KEY_VERSION_HW_BLUETOOTH,
//    DIA_PROP_SRC_REG_KEY_VERSION_HW_DAB_MODULE,
//    DIA_PROP_SRC_REG_KEY_VERSION_HW_FGS,
//    DIA_PROP_SRC_REG_KEY_VERSION_HW_XM,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_ADR_PATCH,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_ADR,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_BLUETOOTH,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_BLUETOOTH_BOOTLOADER,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_BOOTMANAGER,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_DAB_MODULE,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS_BOOTLOADER,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS_DATA,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS_TESTMANAGER,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_HMI,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_HMI_APP_ID,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_MAIN,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_MAIN_SEQ_NUM,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_NAVI,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_PLATFORM,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_PLATFORM_DSP,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_RADIO_LIB,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_RADIO_UNIT,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA_DATE_BUILD,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA_DATE_MSM,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA_DATE_MNM,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_SYSTEM_ARION,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_TESTMANAGER,
//    DIA_PROP_SRC_REG_KEY_VERSION_DATA_CARRIER_WORM_ID,
//    DIA_PROP_SRC_REG_KEY_VERSION_APPLE_COPRO,
//    DIA_PROP_SRC_REG_KEY_VERSION_CPLD_VERSION,
//    DIA_PROP_SRC_REG_KEY_DOWNLOAD_STATUS_BT,
//    DIA_PROP_SRC_REG_KEY_DOWNLOAD_STATUS_DAB,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_RBCM_ECU,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_RBCM_ECU_BUILD,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_CUSTOMER,
//    DIA_PROP_SRC_REG_KEY_SXM_SERIALNO_VER,
//    DIA_PROP_SRC_REG_KEY_SXM_SW_VER,
//    DIA_PROP_SRC_REG_KEY_SXM_SXM_HW_VER,
//    DIA_PROP_SRC_REG_KEY_SXM_DOWNL_STRING,
//    DIA_PROP_SRC_REG_KEY_SXM_DOWNL_VERSION,
//    DIA_PROP_SRC_REG_KEY_SUPPLIER_CONFIG_ID,
//    DIA_PROP_SRC_REG_KEY_CUSTOMER_DEFAULT_CONFIG_ID,
//    DIA_PROP_SRC_REG_KEY_CUSTOMER_CONFIG_FINGERPRINT,
//    DIA_PROP_SRC_REG_KEY_CUSTOMER_CONFIG_PART_NUMBER,
//    DIA_PROP_SRC_REG_KEY_ECU_UID,
//    DIA_PROP_SRC_REG_KEY_VERSION_SW_SCC,
//    DIA_PROP_SRC_REG_KEY_VERSION_BL_SCC,
//    DIA_PROP_SRC_REG_KEY_VERSION_BM_SCC,
//    DIA_PROP_SRC_REG_KEY_VERSION_LABEL_SW_SCC,
//    DIA_PROP_SRC_REG_KEY_VERSION_LABEL_BL_SCC,
//    DIA_PROP_SRC_REG_KEY_VERSION_LABEL_BM_SCC,
//    DIA_PROP_SRC_REG_KEY_PDX_FOLDER,
//    //...
//    DIA_PROP_SRC_REG_KEY_COUNT /* Last element */
//};
//
//const dia_RegKeyInfo
//aCommonRegKeyData[] =
//{
//    { DIA_PROP_SRC_REG_KEY_UNKNOWN,                         "Unknown"                       },
//    { DIA_PROP_SRC_REG_KEY_VERSION_IPOD,                    "IPOD_SW_VERSION"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_HW_ADR,                  "ADR_HW_Version"                },
//    { DIA_PROP_SRC_REG_KEY_VERSION_HW_BLUETOOTH,            "Bluetooth_HW_Version"          },
//    { DIA_PROP_SRC_REG_KEY_VERSION_HW_DAB_MODULE,           "DABMODULE_HW_VERSION"          },
//    { DIA_PROP_SRC_REG_KEY_VERSION_HW_FGS,                  "FGSVersion_HW"                 },
//    { DIA_PROP_SRC_REG_KEY_VERSION_HW_XM,                   "XM_TUNER_HW_VER"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_ADR_PATCH,            "ADR_PATCH_Version"             },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_ADR,                  "ADR_SW_Version"                },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_BLUETOOTH,            "Bluetooth_SW_Version"          },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_BLUETOOTH_BOOTLOADER, "Bluetooth_HW_LoaderVersion"    },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_BOOTMANAGER,          "BOOTMANAGER_VERSION_SW"        },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_DAB_MODULE,           "DABMODULE_SW_VERSION"          },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS,                  "FGSVersion_SW"                 },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS_BOOTLOADER,       "FGSVersion_Downloader"         },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS_DATA,             "XML_VERSION_FGS"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_FGS_TESTMANAGER,      "FGSVersion_Testmanager"        },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_HMI,                  "XML_VERSION_ARION"             },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_HMI_APP_ID,           "SW_APP_ID"                     },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_MAIN,                 "MAIN_VERSION_SW"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_MAIN_SEQ_NUM,         "ECU_SW_NUMBER_SEQUENCE_NUMBER" },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_NAVI,                 "REGISTRY_VERSION"              },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_PLATFORM,             "PLATFORM_SW_VERSION"           },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_PLATFORM_DSP,         "DSP_VERSION"                   },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_RADIO_LIB,            "Radio_Lib_Version"             },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_RADIO_UNIT,           "RU_SW_VERSION"                 },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA,           "SDS_VERSION"                   },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA_DATE_BUILD,"SDS_BUILD_DATE"                },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA_DATE_MSM,  "SDS_CREATE_DATE_MSM"           },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_SPEECHDATA_DATE_MNM,  "SDS_CREATE_DATE_MNM"           },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_SYSTEM_ARION,         "BASE_SW_VERSION"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_TESTMANAGER,          "TESTMANAGER_VERSION_SW"        },
//    { DIA_PROP_SRC_REG_KEY_VERSION_DATA_CARRIER_WORM_ID,    "NAVI_MEDIA_DESCRIPTION0"       },
//    { DIA_PROP_SRC_REG_KEY_VERSION_APPLE_COPRO,             "APPLECP_VERSION"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_CPLD_VERSION,            "CPLD_VERSION"                  },
//    { DIA_PROP_SRC_REG_KEY_DOWNLOAD_STATUS_BT,              "STATE_BT"                      },
//    { DIA_PROP_SRC_REG_KEY_DOWNLOAD_STATUS_DAB,             "STATE_DAB"                     },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_RBCM_ECU,             "BUILDVERSION_CUSTVERSTRING"    },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_RBCM_ECU_BUILD,       "BUILDVERSION_LABEL"            },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_CUSTOMER,             "CUSTOMERVERSION"               },
//    { DIA_PROP_SRC_REG_KEY_SXM_SERIALNO_VER,                "SXM_SERIALNO_VER"              },
//    { DIA_PROP_SRC_REG_KEY_SXM_SW_VER,                      "SXM_SW_VER"                    },
//    { DIA_PROP_SRC_REG_KEY_SXM_SXM_HW_VER,                  "SXM_HW_VER"                    },
//    { DIA_PROP_SRC_REG_KEY_SXM_DOWNL_STRING,                "SXM_DOWNL_STRING"              },
//    { DIA_PROP_SRC_REG_KEY_SXM_DOWNL_VERSION,               "SXM_DOWNL_VERSION"             },
//    { DIA_PROP_SRC_REG_KEY_SUPPLIER_CONFIG_ID,                    "BOSCH_CONFIGURATION_ID"        },
//    { DIA_PROP_SRC_REG_KEY_CUSTOMER_DEFAULT_CONFIG_ID,      "CUSTOMER_DEFAULT_CONFIG_ID"    },
//    { DIA_PROP_SRC_REG_KEY_CUSTOMER_CONFIG_FINGERPRINT,     "CUSTOMER_CONFIG_FINGERPRINT"   },
//    { DIA_PROP_SRC_REG_KEY_CUSTOMER_CONFIG_PART_NUMBER,     "CUSTOMER_CONFIG_PART_NUMBER"   },
//    { DIA_PROP_SRC_REG_KEY_ECU_UID,                         "ECU_UID"                       },
//    { DIA_PROP_SRC_REG_KEY_VERSION_SW_SCC,                  "SCC_APP_VERSION"               },
//    { DIA_PROP_SRC_REG_KEY_VERSION_BL_SCC,                  "SCC_BL_VERSION"                },
//    { DIA_PROP_SRC_REG_KEY_VERSION_BM_SCC,                  "SCC_BM_VERSION"                },
//    { DIA_PROP_SRC_REG_KEY_VERSION_LABEL_SW_SCC,            "SCC_APP_LABEL"                 },
//    { DIA_PROP_SRC_REG_KEY_VERSION_LABEL_BL_SCC,            "SCC_BL_LABEL"                  },
//    { DIA_PROP_SRC_REG_KEY_VERSION_LABEL_BM_SCC,            "SCC_BM_LABEL"                  } //,
////    { DIA_PROP_SRC_REG_KEY_PDX_FOLDER,                      "PDX_FOLDER"                    }
//};

//--- common registry pathes --------------------------------------------------

//const dia_RegPathInfo
//aCommonRegPathData[] =
//{
//    { DIA_PROP_SRC_REG_PATH_UNKNOWN,         "" }, // not used
//    { DIA_PROP_SRC_REG_PATH_VERSIONS,        "/dev/registry/LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/VERSIONS" },
//    { DIA_PROP_SRC_REG_PATH_BOARD_CONFIG,    "/dev/registry/LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/VERSIONS/BOARDCFG" },
//    { DIA_PROP_SRC_REG_PATH_VERSIONS_NAV,    "/dev/registry/LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/PROCESS/NAVAPP" },
//    { DIA_PROP_SRC_REG_PATH_VERSIONS_DNL,    "/dev/registry/LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/VERSIONS/DOWNLOAD" },
//    { DIA_PROP_SRC_REG_PATH_DNL_STATUS,      "/dev/registry/LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/PROCESS/BASE/DOWNLOAD" },
//    { DIA_PROP_SRC_REG_PATH_VERSIONS_BUILD,  "HKEY_LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/VERSIONS" },
//    { DIA_PROP_SRC_REG_PATH_VERSIONS_SXM,    "/dev/registry/LOCAL_MACHINE/SOFTWARE/BLAUPUNKT/PROCESS/PROCSXM/FC_SXM" }
//};
//
////--- common ADC pathes --------------------------------------------------
//
//const dia_RegADCPathInfo
//aCommonRegADCPathData[] =
//{
//   { DIA_PROP_SRC_ADC_DEVICE_UNKNOWN,                 ""                                             }, // not used
//   { DIA_PROP_SRC_ADC_DEVICE_GYRO_R,                  OSAL_C_STRING_DEVICE_ADC_GYRO_R                }, //1100
//   { DIA_PROP_SRC_ADC_DEVICE_GYRO_S,                  OSAL_C_STRING_DEVICE_ADC_GYRO_S                }, //1101...
//   { DIA_PROP_SRC_ADC_DEVICE_GYRO_T,                  OSAL_C_STRING_DEVICE_ADC_GYRO_T                },
//   { DIA_PROP_SRC_ADC_DEVICE_GPS_UANT,                OSAL_C_STRING_DEVICE_ADC_GPS_UANT              },
//   { DIA_PROP_SRC_ADC_DEVICE_GPS_UTMP,                OSAL_C_STRING_DEVICE_ADC_GPS_UTMP              },
//   { DIA_PROP_SRC_ADC_DEVICE_GPS_VOLTAGE_SENSE,       OSAL_C_STRING_DEVICE_ADC_GPS_VOLTAGE_SENSE     },
//   { DIA_PROP_SRC_ADC_DEVICE_UBAT_DROP_DET,           OSAL_C_STRING_DEVICE_ADC_10                    },               //OSAL_C_STRING_DEVICE_ADC_UBAT_DROP_DET         },
//   { DIA_PROP_SRC_ADC_DEVICE_AMP_CLIP,                OSAL_C_STRING_DEVICE_ADC_AMP_CLIP              },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_DAB_PHANTOM_ANT,    OSAL_C_STRING_DEVICE_ADC_DIAG_DAB_PHANTOM_ANT  },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM1_ANT,       OSAL_C_STRING_DEVICE_ADC_DIAG_PHANTOM1_ANT     },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM2_ANT,       OSAL_C_STRING_DEVICE_ADC_DIAG_PHANTOM2_ANT     },
//   { DIA_PROP_SRC_ADC_DEVICE_CRADLE_KEY,              OSAL_C_STRING_DEVICE_ADC_CRADLE_KEY            },
//   { DIA_PROP_SRC_ADC_DEVICE_CRADLE_DIAG,             OSAL_C_STRING_DEVICE_ADC_CRADLE_DIAG           },
//   { DIA_PROP_SRC_ADC_DEVICE_MIC_DIAG,                OSAL_C_STRING_DEVICE_ADC_MIC_DIAG              },
//   { DIA_PROP_SRC_ADC_DEVICE_MIC_DIAG_2,              OSAL_C_STRING_DEVICE_ADC_MIC_DIAG_2            },
//   { DIA_PROP_SRC_ADC_DEVICE_TEMP_SENSE,              OSAL_C_STRING_DEVICE_ADC_TEMP_SENSE            },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_AUX_R,              OSAL_C_STRING_DEVICE_ADC_DIAG_AUX_R            },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_AUX_L,              OSAL_C_STRING_DEVICE_ADC_DIAG_AUX_L            },
//   { DIA_PROP_SRC_ADC_DEVICE_TEMP_SENSOR_1,           OSAL_C_STRING_DEVICE_ADC_TEMP_SENSOR_1         },
//   { DIA_PROP_SRC_ADC_DEVICE_TEMP_SENSOR_2,           OSAL_C_STRING_DEVICE_ADC_TEMP_SENSOR_2         },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM_ANT,        OSAL_C_STRING_DEVICE_ADC_DIAG_PHANTOM_ANT      },
//   { DIA_PROP_SRC_ADC_DEVICE_PWM_AMP_DIAG,            OSAL_C_STRING_DEVICE_ADC_PWM_AMP_DIAG          },
//   { DIA_PROP_SRC_ADC_DEVICE_PWM_DISPLAY_DIAG,        OSAL_C_STRING_DEVICE_ADC_PWM_DISPLAY_DIAG      },
//   { DIA_PROP_SRC_ADC_DEVICE_STEERING_WHEEL,          OSAL_C_STRING_DEVICE_ADC_STEERING_WHEEL        },
//   { DIA_PROP_SRC_ADC_DEVICE_U33S_CPU_SWC,            OSAL_C_STRING_DEVICE_ADC_U33S_CPU_SWC          },
//   { DIA_PROP_SRC_ADC_DEVICE_FAN_DIAG,                OSAL_C_STRING_DEVICE_ADC_FAN_DIAG              },
//   { DIA_PROP_SRC_ADC_DEVICE_TEMP_GPS,                OSAL_C_STRING_DEVICE_ADC_TEMP_GPS              },
//   { DIA_PROP_SRC_ADC_DEVICE_HALFCLASS_1,             OSAL_C_STRING_DEVICE_ADC_HALFCLASS_1           },
//   { DIA_PROP_SRC_ADC_DEVICE_HALFCLASS_2,             OSAL_C_STRING_DEVICE_ADC_HALFCLASS_2           },
//   { DIA_PROP_SRC_ADC_DEVICE_DIAG_PHANTOM_FM_ANT,     OSAL_C_STRING_DEVICE_ADC_DIAG_PHANTOM_FM_ANT   },
//   { DIA_PROP_SRC_ADC_DEVICE_DISP_TEMP_SENSE,         OSAL_C_STRING_DEVICE_ADC_DISP_TEMP_SENSE       },
//   { DIA_PROP_SRC_ADC_DEVICE_GER_VAR,                 OSAL_C_STRING_DEVICE_ADC_7                     },//               OSAL_C_STRING_DEVICE_ADC_GER_VAR               },
//   { DIA_PROP_SRC_ADC_DEVICE_GPS_PHANTOM_DIAG,        OSAL_C_STRING_DEVICE_ADC_GPS_PHANTOM_DIAG      },
//   { DIA_PROP_SRC_ADC_DEVICE_PHANTOM_2_DIAG,          OSAL_C_STRING_DEVICE_ADC_PHANTOM_2_DIAG        },
//   { DIA_PROP_SRC_ADC_DEVICE_SWC_A,                   OSAL_C_STRING_DEVICE_ADC_SWC_A                 },
//   { DIA_PROP_SRC_ADC_DEVICE_SWC_B,                   OSAL_C_STRING_DEVICE_ADC_SWC_B                 },
//   { DIA_PROP_SRC_ADC_DEVICE_TOUCH_X_CO,              OSAL_C_STRING_DEVICE_ADC_TOUCH_X_CO            },
//   { DIA_PROP_SRC_ADC_DEVICE_TOUCH_Y_CO,              OSAL_C_STRING_DEVICE_ADC_TOUCH_Y_CO            },
//   { DIA_PROP_SRC_ADC_DEVICE_XM_DAB_ANT_I_SENSE,      OSAL_C_STRING_DEVICE_ADC_XM_DAB_ANT_I_SENSE    },
//   { DIA_PROP_SRC_ADC_DEVICE_CAMERA_VCC_DIAG,         OSAL_C_STRING_DEVICE_ADC_CAMERA_VCC_DIAG       },
//   { DIA_PROP_SRC_ADC_DEVICE_MIC_VCC_DIAG,            OSAL_C_STRING_DEVICE_ADC_MIC_VCC_DIAG          },
//   { DIA_PROP_SRC_ADC_DEVICE_GYRO_VDD_REF,            OSAL_C_STRING_DEVICE_ADC_GYRO_VDD_REF          },   //1040
//   { DIA_PROP_SRC_ADC_DEVICE_INPUT_ECALL_MUTE,        OSAL_C_STRING_DEVICE_ADC_JACK_DETECT           },
//   { DIA_PROP_SRC_ADC_DEVICE_UBAT_SENSE,              OSAL_C_STRING_DEVICE_ADC_UBAT_SENSE            }
//};
//

//------------------------------------------------------------------------------

struct dia_FingerprintInfo
{
   uint32_t mProperty;
   uint8_t  mCrcLen;
};

using tPropBackendU8   = uint64_t;
using tPropBackendU16  = uint64_t;
using tPropBackendU32  = uint64_t;
using tPropBackendU64  = uint64_t;
using tPropBackendBool = uint64_t;

using tPropSize = size_t;

using tPropParam = uint64_t;
typedef  tPropParam PropertyBagInfo[DIA_PROP_EXT_DATA_ELEM_MAX];

struct PropertyBagInfoHolder
{
   PropertyBagInfoHolder()
   {
   }

   PropertyBagInfoHolder( PropertyBagInfo const& PropertyBagInfo );

   PropertyBagInfo mInfo {};
};

struct PropertyInfo
{
   UID             mPropKey;
   dia_enPropType  mPropType;
   uint16_t        mStatusMask;
   size_t          mPropSize;
   UID             mPropLoc;
   PropertyBagInfo mPropExtData; // data needed by property-bag
};


enum dia_PropertyInfo_statusMask_enum : uint16_t
{
   SM_NO_STATUS_MASK = 0x0000,
   SM_ZERO_PADDED    = 0x0001,      // fill remaining bytes in data buffer with zeros
   SM_NO_ZERO_TERM   = 0x0002,      // string shall have no zero-termination in vector-representation
   SM_DISABLE_FLUSH  = 0x0004,      // skip flush operation at writing
   SM_VAR_LEN        = 0x0008,      // size value defines the maximum value, in concrete use case less bytes might be stored, but not more
   SM_NO_DEFAULT     = 0x0010,      // no default data is available
   SM_LEADING_ZERO   = 0x0020,      // fill leading bytes in the data buffer with ASCII '0'
   SM_READ_ONLY      = 0x0040       // property could be read only (e.g. in case of communication with another ECU WDBI with multiple DIDs is not possible, used by dixa_PropertyBagEngineClient)
};

constexpr uint16_t DIA_C_U16_PROP_SM_NONE            = 0x0000U;
constexpr uint16_t DIA_C_U16_PROP_SM_ZERO_PADDED     = 0x0001U;
constexpr uint16_t DIA_C_U16_PROP_SM_ZERO_TERMINATED = 0x0002U;
constexpr uint16_t DIA_C_U16_PROP_SM_FLUSH_DISABLED  = 0x0004U;
constexpr uint16_t DIA_C_U16_PROP_SM_VARIABLE_LENGTH = 0x0008U;
constexpr uint16_t DIA_C_U16_PROP_SM_NO_DEFAULTS     = 0x0010U;

extern std::vector<PropertyInfo> const aCommonPropData;
size_t getCommonPropDataSize();

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_DEFS_PROPS_H_INCLUDED
