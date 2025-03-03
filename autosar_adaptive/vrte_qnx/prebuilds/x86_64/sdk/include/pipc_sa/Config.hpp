//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_CONFIG_HPP
#define PIPC_SA_CONFIG_HPP

#include <cstddef>

namespace pipc_sa
{
/**
 * @brief Central location for defines and typedefs
 *
 * @todo
 * Needs to be revisited & cleaned up later.
 *
 * @todo
 * Discuss about 3 possibilities for memory allocation:
 * - dynamic memory allocation vs.
 * - one allocator for the lib vs.
 * - one allocator per variable
 *
 * Dynamic memory allocation is not possible for safety-critical software,
 * while using one allocator per variable (as it is done currently)
 * quickly leads to memory bloat and makes it difficult to change settings.
 * Instead we can think about option 2:
 * Reserve a chunk of memory statically and allocate memory chunks from that
 * place. Such an allocator would be reasonably fast due to missing kernel calls,
 * while the configuration to increase or reduce memory consumption would be a lot
 * more straightforward.
 */

/** @brief The max. no. of nodes (= processes) managed by PIPC daemon. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_DAEMON_NODES = 255U;
// clang-format on

/** @brief The max. no. of processes connections managed by a process */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_PROC_CONNECTIONS = 64U;
// clang-format on

/** @brief The max. no. of proc permutation allowed by PIPC. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_PROC_SOCKETS = 1024U;
// clang-format on

/** @brief The max. no. of file descriptors the PIPC daemon can open. */
// RULECHECKER_comment(4, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// clang-format off
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
// coverity[autosar_cpp14_m3_4_1_violation] This is a config variable, should be kept here for better readability and maintenance.
constexpr size_t PIPC_SA_MAX_DAEMON_FILE_RLIMIT = 2048U;
// clang-format on

/** @brief The max. length of a process identifier string. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr size_t PIPC_SA_MAX_PROCID_STRING_LENGTH = 128U;
// clang-format on

/** @brief The max. no. of concurrent messages of a publisher. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_CONCURRENT_PUBLISHER_MSGS = 20U;
// clang-format on

/** @brief The max. no. of concurrent messages of a subscriber. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_CONCURRENT_SUBSCRIBER_MSGS = 10U;
// clang-format on

/** @brief The max. no. of users that can connect to a provider. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_USERS_PER_PROVIDER = 64U;
// clang-format on

/** @brief The max. no. of RPC server users. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_SRVR_USERS = 64U;
// clang-format on

/** @brief The max. no. of RPC request, which can be in flight. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_CONCURRENT_CLIENT_REQUESTS = 20U;
// clang-format on

/** @brief The max. pending rpc requests. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_PENDING_RPC_REQUESTS = 64U;
// clang-format on

/** @brief The max. no. of ports that can be assigned statically. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_STATIC_PORTS = 16U;
// clang-format on

/** @brief The max. no. of ports that can be assigned dynamically. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_MAX_DYNAMIC_PORTS = 2048U;
// clang-format on

/** @brief The max. no. of service components, which can be handled by the daemon. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_DAEMON_MAX_SERVICE_COMPONENTS = 2048U;
// clang-format on

/** @brief The max. no. of permission entries. */
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] The value is used in AccessControlList and it is easier to maintain here all config variables
constexpr size_t PIPC_SA_MAX_PERMISSION_ENTRIES = 68U;
// clang-format on

/** @brief The default option for preallocation of listener threads  */
// clang-format off
// RULECHECKER_comment(3, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
// coverity[autosar_cpp14_m3_4_1_violation] The declaration of the variable needs to be at block scope.
constexpr bool PIPC_SA_PREALLOCATE_LISTENER_THREADS = false;
// clang-format on

/**
 * @brief Max payload size.
 *
 * @remark
 * Ideally would be a message size spanning at max. one cache line, which is 64 Byte.
 * The slot's sequence counter and size info is 8 Byte (with E2E protection),
 * which leaves 56 Byte for the payload.
 * Due to inverse storage protection this would currently leave
 * max. 56/2 = 28 Byte for the max payload size.
 *
 * This is currently not sufficient due to the ProviderId format workaround.
 * For future reductions we have the following options:
 * - Try to decrease once ProviderId can become 8 Byte in total
 * - Use a CRC check instead of inverse storage for the payload
 * - Deactivate E2E protection (only payload or fully)
 */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_NETWORK_MAX_PAYLOAD_SIZE = 56U;
// clang-format on
/**
 * @brief Max no. of messages, that can be buffered in a channel's queue.
 *
 * @remark
 * Must be a power of 2.
 */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
constexpr size_t PIPC_SA_NETWORK_QUEUE_SIZE = 2048U;
// clang-format on

/** @brief PIPC Daemon path. */
#if defined(__QNX__)
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr char PIPC_SA_DAEMON_PATH[] = "pipc_sd_daemon";
// clang-format on
#else
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr char PIPC_SA_DAEMON_PATH[] = "/tmp/pipc_sd_daemon";
// clang-format on
#endif

/**
 * @brief Base directory for PIPC files.
 *
 * @todo
 * Separate read-only folder or not?
 */
#ifdef __QNX__
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr char PIPC_SA_BASE_DIR[] = "/dev/shmem/";
// clang-format on
#else
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr char PIPC_SA_BASE_DIR[]    = "/dev/shm/";
// clang-format on
#endif

/** @brief Prefix for daemon sockets. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr char PIPC_SA_PREFIX_SD_SOCKETS[] = "pipc_sd_";
// clang-format on

/** @brief Prefix for proc sockets. */
// clang-format off
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "Because of the global Config values used throughout the project.", true);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to the variable is used.
constexpr char PIPC_SA_PREFIX_PROC_SOCKETS[] = "pipc_proc_";
// clang-format on

} // namespace pipc_sa

#endif // PIPC_SA_CONFIG_HPP
