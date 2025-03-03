/*
 * Copyright (C) 2015   Jeremy Chen jeremyczhen@163.com
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef _COMMON_DEFS_H_
#define _COMMON_DEFS_H_

#include <stdint.h>

#define FDB_VERSION_MAJOR 6
#define FDB_VERSION_MINOR 0
#define FDB_VERSION_BUILD 0

#define FDB_INVALID_ID (~0)
typedef uint32_t FdbEndpointId_t;
typedef int32_t FdbConnectionId_t;
typedef int16_t FdbSocketId_t;
typedef int16_t FdbInterfaceId_t;
typedef int32_t FdbMsgCode_t;
typedef uint32_t FdbMsgSn_t;
typedef FdbMsgCode_t FdbEventCode_t;
typedef uint32_t FdbObjectId_t;
typedef uint16_t FdbEventGroup_t;
typedef uint16_t FdbContextId_t;
typedef uint32_t FdbInstanceId_t;
typedef FdbEventGroup_t FdbDomainId_t;
typedef uint8_t FdbProtocol_t;
typedef uint32_t FdbControlFlag_t;
typedef uint8_t FdbQOS_t;
typedef uint8_t FdbCrypto_t;
typedef uint8_t FdbQueuingWeight_t;

#define FDB_NAME_SERVER_NAME            "org.fdbus.name-server"
#define FDB_HOST_SERVER_NAME            "org.fdbus.host-server"
#define FDB_LOG_SERVER_NAME             "org.fdbus.log-server"
#define FDB_NOTIFICATION_CENTER_NAME    "org.fdbus.notification-center"
#define FDB_XTEST_NAME                  "org.fdbus.xtest-server"
#define FDB_DATAPOOL_SERVER_NAME        "org.fdbus.datapool"

#define FDB_URL_TCP_IND "tcp"
#define FDB_URL_IPC_IND "ipc"
#define FDB_URL_SVC_IND "svc"
#define FDB_URL_UDP_IND "udp"

#define FDB_URL_TCPS_IND "tcps"
#define FDB_URL_UDPS_IND "udps"

#define FDB_URL_TCP FDB_URL_TCP_IND "://"
#define FDB_URL_IPC FDB_URL_IPC_IND "://"
#define FDB_URL_SVC FDB_URL_SVC_IND "://"
#define FDB_URL_UDP FDB_URL_UDP_IND "://"
#define FDB_URL_TCPS FDB_URL_TCPS_IND "://"
#define FDB_URL_UDPS FDB_URL_UDPS_IND "://"

#define FDB_OBJECT_MAIN 0
#define FDB_OBJECT_SN_SHIFT 16
#define FDB_OBJECT_CLASS_MASK 0xFFFF
#define FDB_OBJECT_MAKE_ID(_sn, _class) (((_sn) << FDB_OBJECT_SN_SHIFT) | \
                                        ((_class) & FDB_OBJECT_CLASS_MASK))
#define FDB_OBJECT_GET_CLASS(_id) ((_id) & FDB_OBJECT_CLASS_MASK)
#define FDB_CUSTOM_OBJECT_BEGIN (FDB_OBJECT_MAIN + 1)

#define FDB_SECURITY_LEVEL_NONE     -1
#define FDB_SECURITY_LEVEL_UNKNOWN  -2

#define FDB_UDP_PORT            60000

#define FDB_INVALID_SN          0

#define FDB_MAX_UDP_SIZE        65535

#ifdef __cplusplus
namespace ipc {
namespace fdbus {
class CGenericData
{
public:
    virtual ~CGenericData()
    {}
};

template <typename T>
bool fdbValidFdbId(T id)
{
    return id != (T)FDB_INVALID_ID;
}
template<typename To, typename From>
inline To fdb_dynamic_cast_if_available(From from) {
#if defined(CONFIG_FDB_NO_RTTI)
    return static_cast<To>(from);
#else
    #if defined (__WIN32__)
        return dynamic_cast<To>(from);
    #else
        #if defined(__cpp_rtti)
            return dynamic_cast<To>(from);
        #else
            return static_cast<To>(from);
        #endif
    #endif
#endif

#define fdb_remove_value_from_container(_container, _value) do { \
    auto it = std::find((_container).begin(), (_container).end(), _value); \
    if (it != (_container).end()) \
    { \
        (_container).erase(it); \
    } \
} while (0)
}
}
}
#endif

#ifndef Fdb_Num_Elems
#define Fdb_Num_Elems(_arr_) ((int32_t) (sizeof(_arr_) / sizeof((_arr_)[0])))
#endif

#if !defined(FDB_CFG_CONFIG_PATH)
#define FDB_CFG_CONFIG_PATH "/etc/fdbus"
#endif

#define FDB_CFG_CONFIG_FILE_SUFFIX ".fdb"

#if !defined(FDB_CFG_NR_SECURE_LEVEL)
#define FDB_CFG_NR_SECURE_LEVEL 4
#endif

#if !defined(FDB_CFG_TOKEN_LENGTH)
#define FDB_CFG_TOKEN_LENGTH 32
#endif

enum EFdbLogLevel
{
    FDB_LL_VERBOSE = 0,
    FDB_LL_DEBUG = 1,
    FDB_LL_INFO = 2,
    FDB_LL_WARNING = 3,
    FDB_LL_ERROR = 4,
    FDB_LL_FATAL = 5,
    FDB_LL_SILENT = 6,
    FDB_LL_MAX = 7
};

#define FDB_EVENT_GROUP_SHIFT 16
#define FDB_EVENT_GROUP_BITS 0xFFFF
#define FDB_EVENT_ALL_GROUPS FDB_EVENT_GROUP_BITS
#define FDB_DEFAULT_GROUP 0
#define FDB_EVENT_GROUP_MASK (FDB_EVENT_GROUP_BITS << FDB_EVENT_GROUP_SHIFT)
#define FDB_EVENT_ID_MASK (~FDB_EVENT_GROUP_MASK)
#define fdbMakeGroup(_event) ((FdbMsgCode_t)((_event) | FDB_EVENT_ID_MASK))

#define fdbMakeEventCode(_group, _event) ((FdbMsgCode_t)(((((uint32_t)(_group) & FDB_EVENT_GROUP_BITS) << FDB_EVENT_GROUP_SHIFT) | \
                                         ((uint32_t)(_event) & FDB_EVENT_ID_MASK))))
#define fdbMakeGroupEvent(_group) fdbMakeEventCode(_group, FDB_EVENT_ID_MASK)
#define fdbMergeEventCode(_group, _event) (((uint32_t)(_group) & FDB_EVENT_GROUP_MASK) | (uint32_t)(_event))

#define fdbIsGroup(_event) (((_event) & FDB_EVENT_ID_MASK) == FDB_EVENT_ID_MASK)
#define fdbEventGroup(_event) ((FdbEventGroup_t)((((uint32_t)(_event)) >> FDB_EVENT_GROUP_SHIFT) & FDB_EVENT_GROUP_BITS))
#define fdbEventCode(_event) ((FdbMsgCode_t)((_event) & FDB_EVENT_ID_MASK))
#define fdbEventInGroup(_event, _group) (((uint32_t)(_event) & FDB_EVENT_GROUP_MASK) == \
                                         (((uint32_t)(_group) & FDB_EVENT_GROUP_BITS) << FDB_EVENT_GROUP_SHIFT))
#define fdbSameGroup(_event1, _event2) (((uint32_t)(_event1) & FDB_EVENT_GROUP_MASK) == ((uint32_t)(_event2) & FDB_EVENT_GROUP_MASK))

#define FDB_DEFAULT_INSTANCE    0
#define FDB_AUTO_INSTANCE_BEGIN (0xF << (FDB_EVENT_GROUP_SHIFT - 4))
#define FDB_AUTO_INSTANCE_END   (FDB_EVENT_ID_MASK - 1)
#define FDB_ANY_INSTANCE        "x"
#define FDB_ANY_INSTANCE_CHAR   'x'

#define FDB_WATCHDOG_INTERVAL   2000
#define FDB_WATCHDOG_RETRIES    5

#define FDB_ADDRESS_CONNECT_RETRY_NR    0
#define FDB_ADDRESS_CONNECT_RETRY_INTERVAL 20

#define FDB_ADDRESS_BIND_RETRY_NR    0
#define FDB_ADDRESS_BIND_RETRY_INTERVAL 50

#define FDB_HOUSEKEEPING_INTRVAL    10
#define FDB_MAX_MSG_LIFETIME        20000
#define FDB_MAX_PENDING_MSG         500

/* For C that doesn't define 'boolean' type */
#define fdb_false 0
#define fdb_true (!fdb_false)

#define FDB_QUERY_MAX_TIMEOUT       12000

typedef uint8_t fdb_bool_t;

#define FDB_EXPORTABLE_NODE_INTERNAL    0 // visible inside node (not exportable)
#define FDB_EXPORTABLE_DOMAIN           1 // visible inside the same domain
#define FDB_EXPORTABLE_SITE             9 // visible insied a site
#define FDB_EXPORTABLE_CUSTOM_BEGIN     10 // from here exportable level can be customized
#define FDB_EXPORTABLE_ANY              INT32_MAX

#define FDB_DEFAULT_DOMAIN              0

enum EFdbSecureType
{
    FDB_SEC_INSECURE,
    FDB_SEC_SECURE,
    FDB_SEC_TRY_SECURE,
    FDB_SEC_NO_CHECK
};

enum EDiscoveryType
{
    FDB_DISC_MANUAL,
    FDB_DISC_FDBUS,
    FDB_DISC_SOMEIP,
    FDB_DISC_MAX
};

/*
 * definition of bitfields in flag:
 * +--------------------------------------------------------+
 * |  24-31    |      18-23    |17| 9-16 | 7-8 |5-6|   0-4  |
 * +--------------------------------------------------------+
 *                        |     |    |     |     |      \-------> QOS ID
 *                        |     |    |     |     \--------------> crypto: 0-none; 1-cryption; 2-try cryption
 *                        |     |    |     \--------------------> protocol
 *                        |     |    \--------------------------> interface ID: 0-auto
 *                        |     \-------------------------------> 0: bits 9-16 are interface id;
 *                        |                                       1: bits 9-16 are channel id;
 *                        \-------------------------------------> queuing priority
 */
#define FDB_FLAG_QOS_BITS               5
#define FDB_FLAG_QOS_SHIFT              0
#define FDB_FLAG_QOS_MASK               (0x1F << FDB_FLAG_QOS_SHIFT)

#define FDB_FLAG_SECURE_BITS            2
#define FDB_FLAG_SECURE_SHIFT           (FDB_FLAG_QOS_SHIFT + FDB_FLAG_QOS_BITS)
#define FDB_FLAG_SECURE_MASK           (0x3 << FDB_FLAG_SECURE_SHIFT)

#define FDB_FLAG_PROTO_BITS             2
#define FDB_FLAG_PROTO_SHIFT            (FDB_FLAG_SECURE_SHIFT +               \
                                         FDB_FLAG_SECURE_BITS)
#define FDB_FLAG_PROTO_MASK             (0x3 << FDB_FLAG_PROTO_SHIFT)

#define FDB_FLAG_IFID_BITS              8
#define FDB_FLAG_IFID_SHIFT             (FDB_FLAG_PROTO_SHIFT +                \
                                         FDB_FLAG_PROTO_BITS)
#define FDB_FLAG_IFID_MASK              (0xFF << FDB_FLAG_IFID_SHIFT)

#define FDB_FLAG_CHANID_BITS            FDB_FLAG_IFID_BITS
#define FDB_FLAG_CHANID_SHIFT           FDB_FLAG_IFID_SHIFT
#define FDB_FLAG_CHANID_MASK            FDB_FLAG_IFID_MASK

#define FDB_FLAG_IS_CHANID_BITS         1
#define FDB_FLAG_IS_CHANID_SHIFT        (FDB_FLAG_IFID_SHIFT +                 \
                                         FDB_FLAG_IFID_BITS)
#define FDB_FLAG_IS_CHANID_MASK         (0x1 << FDB_FLAG_IS_CHANID_SHIFT)

#define FDB_FLAG_WEIGHT_BITS            6
#define FDB_FLAG_WEIGHT_SHIFT           (FDB_FLAG_IS_CHANID_BITS +             \
                                            FDB_FLAG_IS_CHANID_SHIFT)
#define FDB_FLAG_WEIGHT_MASK            (0x3F << FDB_FLAG_WEIGHT_SHIFT)

//================================ SECURITY ===================================
#define FDB_SECURE_NONE                 0
#define FDB_SECURE_ENABLE               1
#define FDB_SECURE_AUTO                 2
#define FDB_FLAG_SECURE_NONE            (FDB_SECURE_NONE << FDB_FLAG_SECURE_SHIFT)
#define FDB_FLAG_SECURE_ENABLE          (FDB_SECURE_ENABLE << FDB_FLAG_SECURE_SHIFT)
#define FDB_FLAG_SECURE_AUTO            (FDB_SECURE_AUTO << FDB_FLAG_SECURE_SHIFT)

//================================== QOS =====================================
// local connection like UDS; reliable; secure
// but cannot go across system boundary
#define FDB_QOS_LOCAL                   0

// reliable connection like TCP, UDS; insecure
#define FDB_QOS_RELIABLE                1

// unreliable connection like UDP; insecure
#define FDB_QOS_BEST_EFFORTS            2

// unreliable connection like UDP multicast; insecure
#define FDB_QOS_MCAST                   3

// reliable connection like TCP, UDS;
// security (authentication, crypto...) is enabled
#define FDB_QOS_SECURE_RELIABLE         (FDB_QOS_RELIABLE | \
                                        (FDB_SECURE_ENABLE << FDB_FLAG_QOS_BITS))

// unreliable connection like UDP;
// security (authentication, crypto...) is enabled
// (Not supported yet)
#define FDB_QOS_SECURE_BEST_EFFORTS     (FDB_QOS_BEST_EFFORTS | \
                                        (FDB_SECURE_ENABLE << FDB_FLAG_QOS_BITS))

// reliable connection like TCP, UDS;
// try security (authentication, crypto...) first;
// if not available, fallback to insecure
#define FDB_QOS_TRY_SECURE_RELIABLE     (FDB_QOS_RELIABLE | \
                                        (FDB_SECURE_AUTO << FDB_FLAG_QOS_BITS))

// unreliable connection like UDP;
// try security (authentication, crypto...) first;
// if not available, fallback to insecure
#define FDB_QOS_TRY_SECURE_BEST_EFFORTS (FDB_QOS_BEST_EFFORTS | \
                                        (FDB_SECURE_AUTO << FDB_FLAG_QOS_BITS))

// default QOS
#define FDB_QOS_DEFAULT                 FDB_QOS_TRY_SECURE_RELIABLE
#define FDB_QOS_INVALID                 0xFF

struct fdb_qos_map_pair
{
    uint32_t qos_id;
    const char *qos_name;
};

#define FDB_QOS_ID                      \
    FDB_QOS_LOCAL,                      \
    FDB_QOS_RELIABLE,                   \
    FDB_QOS_BEST_EFFORTS,               \
    FDB_QOS_MCAST,                      \
    FDB_QOS_SECURE_RELIABLE,            \
    FDB_QOS_SECURE_BEST_EFFORTS,        \
    FDB_QOS_TRY_SECURE_RELIABLE,        \
    FDB_QOS_TRY_SECURE_BEST_EFFORTS

#define FDB_QOS_NAME                                                    \
    {FDB_QOS_LOCAL,                     "local"},                       \
    {FDB_QOS_RELIABLE,                  "reliable"},                    \
    {FDB_QOS_BEST_EFFORTS,              "best efforts"},                \
    {FDB_QOS_MCAST,                     "multi-cast"},                  \
    {FDB_QOS_SECURE_RELIABLE,           "secure reliable"},             \
    {FDB_QOS_SECURE_BEST_EFFORTS,       "secure best efforts"},         \
    {FDB_QOS_TRY_SECURE_RELIABLE,       "try secure reliable"},         \
    {FDB_QOS_TRY_SECURE_BEST_EFFORTS,   "try secure best efforts"}

//================================== IFID =====================================
#define FDB_IFID_AUTO                   0
#define FDB_FLAG_IFID_AUTO              (FDB_IFID_AUTO << FDB_FLAG_IFID_SHIFT)

//================================== PROTO =====================================
#define FDB_PROTO_SOMEIP                0
#define FDB_PROTO_FDBUS                 1
#define FDB_PROTO_MAX_SUPPORTED         2
#define FDB_PROTO_SHM                   3
#define FDB_PROTO_MAX                   4
#define FDB_PROTO_INVALID               FDB_PROTO_MAX
#define FDB_FLAG_PROTO_FDBUS            (FDB_PROTO_FDBUS << FDB_FLAG_PROTO_SHIFT)
#define FDB_FLAG_PROTO_SOMEIP           (FDB_PROTO_SOMEIP << FDB_FLAG_PROTO_SHIFT)

#define FDB_POTO_ID                     \
    FDB_PROTO_SOMEIP,                   \
    FDB_PROTO_FDBUS,                    \
    FDB_PROTO_SHM

#define FDB_PROTO_NAME                  \
                        "SOMEIP"        \
                      , "FDBus"         \
                      , "SHM"           \
                      , "Unsupported"

//================================= WEIGHT =====================================
#define FDB_WEIGHT_DEFAULT              0
#define FDB_FLAG_WEIGHT_DEFAULT         (FDB_WEIGHT_DEFAULT << FDB_FLAG_WEIGHT_SHIFT)

#define FDB_DEFAULT_FLAG                    ((FdbControlFlag_t)(FDB_FLAG_WEIGHT_DEFAULT | \
                                                               FDB_FLAG_IFID_AUTO | \
                                                               (FDB_QOS_DEFAULT << FDB_FLAG_QOS_SHIFT) | \
                                                               FDB_FLAG_PROTO_FDBUS))

#define fdb_mk_ctrl(_priority, _interface, _proto, _qos) ((FdbControlFlag_t) \
                                                   (((_priority) << FDB_FLAG_WEIGHT_SHIFT)    |     \
                                                    ((_interface) << FDB_FLAG_IFID_SHIFT)       | \
                                                    ((_proto) << FDB_FLAG_PROTO_SHIFT)          | \
                                                    ((_qos) << FDB_FLAG_QOS_SHIFT)))
#define fdb_mk_ctrl_proto_qos(_proto, _qos)         fdb_mk_ctrl(FDB_WEIGHT_DEFAULT,     \
                                                                FDB_IFID_AUTO,          \
                                                                _proto,                 \
                                                                _qos)
#define fdb_mk_ctrl_proto(_proto)           fdb_mk_ctrl(FDB_WEIGHT_DEFAULT,     \
                                                        FDB_IFID_AUTO,          \
                                                        _proto,                 \
                                                        FDB_QOS_DEFAULT)

#define fdb_ctrl_is_chanid(_flag)           (!!((_flag) & (1 << FDB_FLAG_IS_CHANID_SHIFT)))

#define fdb_ctrl_get_chanid(_flag)          ((FdbSocketId_t)(((_flag) & FDB_FLAG_CHANID_MASK) >> FDB_FLAG_CHANID_SHIFT))
#define fdb_ctrl_set_chanid(_flag, _chanid) (((_flag) & ~FDB_FLAG_CHANID_MASK) | \
                                                (((_chanid) << FDB_FLAG_CHANID_SHIFT) & FDB_FLAG_CHANID_MASK) | \
                                                (1 << FDB_FLAG_IS_CHANID_SHIFT))

#define fdb_ctrl_get_qos(_flag)             ((FdbQOS_t)(((_flag) & (FDB_FLAG_QOS_MASK | FDB_FLAG_SECURE_MASK)) >> FDB_FLAG_QOS_SHIFT))
#define fdb_ctrl_set_qos(_flag, _qos)       (((_flag) & ~(FDB_FLAG_QOS_MASK | FDB_FLAG_SECURE_MASK)) | \
                                                (((_qos) << FDB_FLAG_QOS_SHIFT) & (FDB_FLAG_QOS_MASK | FDB_FLAG_SECURE_MASK)))

#define fdb_ctrl_get_ifid(_flag)            ((FdbInterfaceId_t)(((_flag) & FDB_FLAG_IFID_MASK) >> FDB_FLAG_IFID_SHIFT))
#define fdb_ctrl_set_ifid(_flag, _ifid)     (((_flag) & ~FDB_FLAG_IFID_MASK) | \
                                                (((_ifid) << FDB_FLAG_IFID_SHIFT) & FDB_FLAG_IFID_MASK))

#define fdb_ctrl_get_proto(_flag)           ((FdbProtocol_t)(((_flag) & FDB_FLAG_PROTO_MASK) >> FDB_FLAG_PROTO_SHIFT))
#define fdb_ctrl_set_proto(_flag, _proto)   (((_flag) & ~FDB_FLAG_PROTO_MASK) | \
                                                (((_proto) << FDB_FLAG_PROTO_SHIFT) & FDB_FLAG_PROTO_MASK))

#define fdb_ctrl_get_weight(_flag)          ((FdbQueuingWeight_t)(((_flag) & FDB_FLAG_WEIGHT_MASK) >> FDB_FLAG_WEIGHT_SHIFT))
#define fdb_ctrl_set_weight(_flag, _priority) (((_flag) & ~FDB_FLAG_WEIGHT_MASK) | \
                                                (((_priority) << FDB_FLAG_WEIGHT_SHIFT) & FDB_FLAG_WEIGHT_MASK))

struct fdb_control_flag {
    FdbQOS_t qos;
    FdbProtocol_t protocol;
    uint8_t is_channel_id;
    union {
        FdbInstanceId_t interface_id;
        FdbConnectionId_t connection_id;
    };
    FdbQueuingWeight_t queuing_weight;
};

void fdb_parse_ctrl_flag(FdbControlFlag_t from, struct fdb_control_flag *to);
const char *fdb_get_qos_name(FdbQOS_t qos);
fdb_bool_t fdb_get_qos_id(const char *name, FdbQOS_t *id);

const char *fdb_get_protocol_name(FdbProtocol_t protocol);
fdb_bool_t fdb_get_protocol_id(const char *name, FdbProtocol_t *id);

#endif
