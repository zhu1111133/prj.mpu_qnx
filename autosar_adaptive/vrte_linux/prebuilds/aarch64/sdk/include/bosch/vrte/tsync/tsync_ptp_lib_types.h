// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef TSYNC_PTP_LIB_TYPES_H_INCLUDED
#define TSYNC_PTP_LIB_TYPES_H_INCLUDED

#include <stdint.h>

/** @brief The return type for the public API */
typedef uint8_t TSync_ReturnType;

/** @brief return value indicating success */
#define E_OK 0x00

/** @brief return value indicating failure */
#define E_NOT_OK 0x01

/** @brief Timebase identifier */
typedef uint16_t TSync_SynchronizedTimeBaseType;

/** @brief Callback type for TransmitGlobalTime */
typedef TSync_ReturnType (*TSync_TransmitGlobalTimeCallback)(TSync_SynchronizedTimeBaseType);

/** @brief Reflects the state of a timebase */
typedef uint8_t TSync_TimeBaseStatusType;

/** @brief Reflects an invalid handle */
#ifdef __cplusplus
#define TSYNC_INVALID_HANDLE (static_cast<TSync_TimeBaseHandleType*>(0))
#else
#define TSYNC_INVALID_HANDLE ((TSync_TimeBaseHandleType*)0)
#endif

/** @brief Reflects an invalid time base id */
#define TSYNC_INVALID_TIME_BASE_ID 0

/** @brief Timebase handle type as returned by TSync_OpenTimebase() */
typedef void* TSync_TimeBaseHandleType;

/** @brief Indicates a timeout has happened on receiving a synchronization
 * message */
#define TIMEBASE_STATUS_BIT_TIMEOUT (1 << 0)

/** @brief Indicates that the local timebase is synced to a gateway and not
 * the global time master */
#define TIMEBASE_STATUS_BIT_SYNC_TO_GATEWAY (1 << 2)

/** @brief Indicates that the local timebase was synced at least once with
 * the global timebase */
#define TIMEBASE_STATUS_BIT_GLOBAL_SYNC (1 << 3)

/** @brief Indicates that a leap into the future of a received timebase
 * exceeded a configured threshold */
#define TIMEBASE_STATUS_BIT_TIMELEAP_FUTURE (1 << 4)

/** @brief Indicates that a leap into the past of a received timebase
 * exceeded a configured threshold */
#define TIMEBASE_STATUS_BIT_TIMELEAP_PAST (1 << 5)

/** @brief The size of the string holding the zero terminated instance
 * specifier name */
#define TSYNC_INSTANCE_SPECIFIER_MAX_SIZE 256

/* TODO: investigate possible packing/alignment issues.
   TODO:  #pragma pack(push, 8) might be a better choice here. */
#pragma pack(push, 1)

/** @brief Type for expressing timestamps in relative in absolute time */
typedef struct {
    /** @brief Status indicator bitfield of the timestamp */
    TSync_TimeBaseStatusType timeBaseStatus;
    /** @brief nanoseconds part of the time */
    uint32_t nanoseconds;
    /** @brief 32 bit LSB of the 48 bits Seconds part of the time */
    uint32_t seconds;
    /** @brief 16 bit MSB of the 48 bits Seconds part of the time */
    uint16_t secondsHi;
} TSync_TimeStampType;

/** @brief Current user data of the Time Base */
typedef struct {
    /** @brief User Data Length in bytes, value range: 0..3 */
    uint8_t userDataLength;
    /** @brief User Byte 0 */
    uint8_t userByte0;
    /** @brief User Byte 1 */
    uint8_t userByte1;
    /** @brief User Byte 2 */
    uint8_t userByte2;
} TSync_UserDataType;

/** @brief Structure which contains additional measurement data */
typedef struct {
    /** @brief Propagation delay in nanoseconds */
    uint32_t pathDelay;
} TSync_MeasurementType;

/** @brief Time stamps of the Virtual Local Time. The unit is nanoseconds */
typedef struct {
    /** @brief Least significant 32 bits of the 64 bit Virtual Local Time */
    uint32_t nanosecondsLo;
    /** @brief Most significant 32 bits of the 64 bit Virtual Local Time */
    uint32_t nanosecondsHi;
} TSync_VirtualLocalTimeType;

/** @brief This structure provides a mapping of timebase identifiers to
 * instance specifiers. */
typedef struct {
    /** @brief A timebase identifier */
    TSync_SynchronizedTimeBaseType timeBaseId;
    /** @brief The corresponding instance specifier */
    char instanceSpecifier[TSYNC_INSTANCE_SPECIFIER_MAX_SIZE + 1];

} TSync_TimeBaseIdentifierMappingType;

/** @brief This structure describes the basic layout of the memory block
 * holding the identifier mappings.
 */
typedef struct {
    /** @brief The number of mappings will be the first 16Bit value in shared
     * memmory */
    uint16_t numMappings;
    /** @brief The data following right after the numMappings entry will be
     * interpreted as the beginning of the mappings array.
     */
    TSync_TimeBaseIdentifierMappingType mappings[1];
} TSync_TimeBaseIdentifierMappingLayoutType;
#pragma pack(pop)

/* Name of the shared memory file that holds the timebase identifier
 * mappings */
#define TSYNC_ID_MAPPING_SHMEM_FILENAME "/tsync_id_mappings"

/* Size of the shared memory file that holds the timebase identifier
 * mappings */
#define TSYNC_ID_MAPPING_SHMEM_SIZE 8192
#define TSYNC_TIMEBASE_SHMEM_SIZE 4096

#endif  // TSYNC_PTP_LIB_TYPES_H_INCLUDED
