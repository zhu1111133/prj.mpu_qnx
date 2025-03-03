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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

constexpr IID DIA_C_IID_CONFMGR_FILE_SWITCH { 0x3c3c7985U };
constexpr IID DIA_C_IID_CONFMGR_RAM { 0x1c16ea54U };

// predefined system setting type names
constexpr const char* DIA_C_STR_PROPBAG_FILE { "dia_PropertyBagFile" };
constexpr const char* DIA_C_STR_PROPBAG_FILESWITCH { "dia_PropertyBagFileSwitches" };
constexpr const char* DIA_C_STR_PROPBAG_RAM { "dia_PropertyBagRAM" };

// hash codes for the predefined system setting type names defined above; to calculate your hash use tool fc_diagnosis/tools/Hasher
constexpr UID DIA_C_UID_PROPBAG_UNKNOWN { 0x00000000U };
constexpr UID DIA_C_UID_PROPBAG_FILE { 0xf9d87e61U };
constexpr UID DIA_C_UID_PROPBAG_FILESWITCH { 0x13a067ebU };
constexpr UID DIA_C_UID_PROPBAG_RAM { 0xc982dc41U };

constexpr uint16_t DIA_PROP_LENGTH_MAX { 2500U };

constexpr uint16_t DIA_PROP_EXT_DATA_ELEM_MAX { 4U };


//#############################################################################
//#
//# A unique range for project specific property IDs is reserved
//#
//#############################################################################

// start addresses of known property ranges
constexpr uint32_t DIA_PROP_RANGE_START_COMMON { 0x00000000U };

} // namespace props

} // namespace dia

// the following macros might be used to assign property IDs to a certain range
#define DIA_PROP_COMMON( pid )   ( ( static_cast<uint32_t>( pid ) ) | DIA_PROP_RANGE_START_COMMON )

namespace dia {

namespace props {

//#############################################################################
//#
//# Common Property Key Definitions
//#
//#############################################################################

constexpr uint32_t DIA_PROP_INVALID_IDENTIFIER { 0x0b2b283bU }; // "DIA_PROP_INVALID_IDENTIFIER"

//
constexpr uint32_t DIA_PROP_SERIAL_NUMBER { 0x3a67667aU };                 // "DIA_PROP_SERIAL_NUMBER"
//
constexpr uint32_t DIA_PROP_DEFAULT_SESSION { 0x9636df5aU };               // "DIA_PROP_DEFAULT_SESSION"
constexpr uint32_t DIA_PROP_SESSION_CTRL_SUPPORT_SPR { 0x404e1d3aU };      // "DIA_PROP_SESSION_CTRL_SUPPORT_SPR"
constexpr uint32_t DIA_PROP_CLEAR_DTC_LIMITATION { 0x9e8abee3U };          // "DIA_PROP_CLEAR_DTC_LIMITATION"

constexpr uint32_t DIA_PROP_MAX_RESPONSE_PENDING_NRC { 0xfa438743U };      // "DIA_PROP_MAX_RESPONSE_PENDING_NRC"
constexpr uint32_t DIA_PROP_UDS_S3_SESSION_TIMEOUT { 0x5a98f34fU };        // "DIA_PROP_UDS_S3_SESSION_TIMEOUT"

constexpr uint32_t DIA_PROP_MAX_TESTER_CONNECTIONS { 0xb53d15d0U };        // "DIA_PROP_MAX_TESTER_CONNECTIONS"

constexpr uint32_t DIA_PROP_MANUFACTURER_PERMISSION_CHECK { 0x2aec62c9U }; //DIA_PROP_MANUFACTURER_PERMISSION_CHECK
constexpr uint32_t DIA_PROP_SUPPLIER_PERMISSION_CHECK { 0x1844d663U };     //DIA_PROP_SUPPLIER_PERMISSION_CHECK

constexpr uint32_t DIA_PROP_ECU_RESET_ACTIVE { 0x5bffebf3U };

constexpr uint32_t DIA_PROP_SUPPLIER_SECLEV_BOSCH_INVALID_KEY_COUNTER { 0x0c7daa5eU }; // "DIA_PROP_SUPPLIER_SECLEV_BOSCH_INVALID_KEY_COUNTER"
constexpr uint32_t DIA_PROP_SUPPLIER_SECLEV_BOSCH_REMAINING_LOCK_TIME { 0x5cab0f60U }; // "DIA_PROP_SUPPLIER_SECLEV_BOSCH_REMAINING_LOCK_TIME"
//
constexpr uint32_t DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE { 0x27fb302bU };               // "DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE"
//TCP
constexpr uint32_t DIA_PROP_TCP_THREAD_PRIO { 0xcc683449U };                           // "DIA_PROP_TCP_THREAD_PRIO"
constexpr uint32_t DIA_PROP_TCP_THREAD_STACKSIZE { 0x5e30ad40U };                      // "DIA_PROP_TCP_THREAD_STACKSIZE"

////DTC
//constexpr uint32_t DIA_PROP_DTC_FORMAT_IDENTIFIER                         = 0xd57c7037U;  // "DIA_PROP_DTC_FORMAT_IDENTIFIER"
//
//// properties defined for unit testing
constexpr uint32_t DIA_PROP_UT_NOT_EXISTING { 0xa0f4f1f5U }; // "DIA_PROP_UT_NOT_EXISTING"
constexpr uint32_t DIA_PROP_UT_RAM_U32 { 0x4b088013U };      // "DIA_PROP_UT_RAM_U32"
constexpr uint32_t DIA_PROP_UT_RAM_U16 { 0xc72918d5U };      // "DIA_PROP_UT_RAM_U16"
constexpr uint32_t DIA_PROP_UT_RAM_U8 { 0x18581e26U };       // "DIA_PROP_UT_RAM_U8"
constexpr uint32_t DIA_PROP_UT_RAM_STR_10 { 0x6e7ae5b2U };   // "DIA_PROP_UT_RAM_STR_10"
constexpr uint32_t DIA_PROP_UT_RAM_STR_100 { 0x81f725c2U };  // "DIA_PROP_UT_RAM_STR_100"
constexpr uint32_t DIA_PROP_UT_RAM_STR_4 { 0x0dcb9c8dU };    // "DIA_PROP_UT_RAM_STR_4"
constexpr uint32_t DIA_PROP_UT_RAW_DATA { 0xf87c9bbdU };     // "DIA_PROP_UT_RAW_DATA"

//--- property types ----------------------------------------------------------

enum dia_enPropType : uint8_t
{
   DIA_PROP_TYPE_UNKNOWN = 0U,
   DIA_PROP_TYPE_U8,
   DIA_PROP_TYPE_U16,
   DIA_PROP_TYPE_U32,
   DIA_PROP_TYPE_U64,
   DIA_PROP_TYPE_VECTOR,
   DIA_PROP_TYPE_STRING,
   DIA_PROP_TYPE_COUNT
};

//--- common registry path IDs for properties stored in the registry ----------

constexpr uint32_t DIA_C_U32_TCP_THREAD_DEFAULT_PRIO { 35U };
constexpr uint32_t DIA_C_U32_TCP_THREAD_DEFAULT_STACKSIZE { 5000U };
//--- common registry key IDs for properties stored in the registry -----------

//#############################################################################
//#
//# Detailed Property Definition
//#
//#############################################################################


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
   SM_NO_STATUS_MASK = 0x0000U,
   SM_ZERO_PADDED    = 0x0001U,      // fill remaining bytes in data buffer with zeros
   SM_NO_ZERO_TERM   = 0x0002U,      // string shall have no zero-termination in vector-representation
   SM_DISABLE_FLUSH  = 0x0004U,      // skip flush operation at writing
   SM_VAR_LEN        = 0x0008U,      // size value defines the maximum value, in concrete use case less bytes might be stored, but not more
   SM_NO_DEFAULT     = 0x0010U,      // no default data is available
   SM_LEADING_ZERO   = 0x0020U,      // fill leading bytes in the data buffer with ASCII '0'
   SM_READ_ONLY      = 0x0040U       // property could be read only (e.g. in case of communication with another ECU WDBI with multiple DIDs is not possible, used by dixa_PropertyBagEngineClient)
};

constexpr uint16_t DIA_C_U16_PROP_SM_NONE { 0x0000U };
constexpr uint16_t DIA_C_U16_PROP_SM_ZERO_PADDED { 0x0001U };
constexpr uint16_t DIA_C_U16_PROP_SM_ZERO_TERMINATED { 0x0002U };
constexpr uint16_t DIA_C_U16_PROP_SM_FLUSH_DISABLED { 0x0004U };
constexpr uint16_t DIA_C_U16_PROP_SM_VARIABLE_LENGTH { 0x0008U };
constexpr uint16_t DIA_C_U16_PROP_SM_NO_DEFAULTS { 0x0010U };

extern std::vector<PropertyInfo> const aCommonPropData;
size_t getCommonPropDataSize();

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_DEFS_PROPS_H_INCLUDED
