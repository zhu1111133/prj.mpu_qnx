/*!
 * \file
 *
 * \brief      common Profiler types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef LIBS_CORE_SRC_DIA_UKERNEL_DIA_PROFILER_TYPES_H_
#define LIBS_CORE_SRC_DIA_UKERNEL_DIA_PROFILER_TYPES_H_
// project headers
#include <dia_types.h>

// 3rd library headers

// C++ standard library headers
#include <string>
#include <map>



using ProfilerTimestamp = std::string;

namespace dia {

namespace ukernel {

constexpr UID MEASUREMENT_TYPE_TEST_DUMMY { 0x10000001U };

constexpr UID MEASUREMENT_TYPE_TIMES { 0x20000001U };
constexpr UID MEASUREMENT_TYPE_CCR { 0x20000002U };

constexpr UID METERPT_FITNESS_FUNC_STARTUP { 0x30000001U };
constexpr UID METERPT_FITNESS_FUNC_SHUTDOWN { 0x30000002U };
constexpr UID METERPT_FITNESS_FUNC_UDS_REQUEST { 0x30000003U };

constexpr UID METERPT_CLASSTYPE_BASE { 0x40000001U };
constexpr UID METERPT_CLASSTYPE_GENERIC { 0x40000002U };

// baseUIDs for generic approach

constexpr UID METERPT_GRP_MASK { 0xFF000000U };

constexpr UID METERPT_GRP_APP { 0x05000000U };
constexpr UID METERPT_GRP_PLUGIN { 0x06000000U };
constexpr UID METERPT_GRP_PARSER { 0x07000000U };
constexpr UID METERPT_GRP_UDSREQUEST { 0x08000000U };
constexpr UID METERPT_GRP_DOIP { 0x09000000U };

constexpr UID METERPT_APP_ENTER { METERPT_GRP_APP | 0x1U };
constexpr UID METERPT_APP_RUNNING { METERPT_GRP_APP | 0x2U };
constexpr UID METERPT_APP_SHUTDOWN { METERPT_GRP_APP | 0x3U };
constexpr UID METERPT_APP_EXIT { METERPT_GRP_APP | 0x4U };

constexpr UID METERPT_PLUGIN_SETUP_ENTER { METERPT_GRP_PLUGIN | 0x1U };
constexpr UID METERPT_PLUGIN_SETUP_EXIT { METERPT_GRP_PLUGIN | 0x2U };
constexpr UID METERPT_PLUGIN_INSTALL_ENTER { METERPT_GRP_PLUGIN | 0x3U };
constexpr UID METERPT_PLUGIN_INSTALL_EXIT { METERPT_GRP_PLUGIN | 0x4U };
constexpr UID METERPT_PLUGIN_ACTIVATE_ENTER { METERPT_GRP_PLUGIN | 0x5U };
constexpr UID METERPT_PLUGIN_ACTIVATE_EXIT { METERPT_GRP_PLUGIN | 0x6U };
constexpr UID METERPT_PLUGIN_DEACTIVATE_ENTER { METERPT_GRP_PLUGIN | 0x7U };
constexpr UID METERPT_PLUGIN_DEACTIVATE_EXIT { METERPT_GRP_PLUGIN | 0x8U };
constexpr UID METERPT_PLUGIN_DEINSTALL_ENTER { METERPT_GRP_PLUGIN | 0x9U };
constexpr UID METERPT_PLUGIN_DEINSTALL_EXIT { METERPT_GRP_PLUGIN | 0xAU };
constexpr UID METERPT_PLUGIN_SHUTDOWN_ENTER { METERPT_GRP_PLUGIN | 0xBU };
constexpr UID METERPT_PLUGIN_SHUTDOWN_EXIT { METERPT_GRP_PLUGIN | 0xCU };

constexpr UID METERPT_LOAD_CONFIG_ENTER { METERPT_GRP_PARSER | 0x1U };
constexpr UID METERPT_LOAD_CONFIG_EXIT { METERPT_GRP_PARSER | 0x2U };

constexpr UID METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE { METERPT_GRP_UDSREQUEST | 0x1U };
constexpr UID METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF { METERPT_GRP_UDSREQUEST | 0x2U };
constexpr UID METERPT_HANDLE_UDS_REQUEST_SENDMSG { METERPT_GRP_UDSREQUEST | 0x3U };
constexpr UID METERPT_HANDLE_UDS_REQUEST_RXINDICATION { METERPT_GRP_UDSREQUEST | 0x4U };
constexpr UID METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST { METERPT_GRP_UDSREQUEST | 0x8U };
constexpr UID METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE { METERPT_GRP_UDSREQUEST | 0x9U };

constexpr UID METERPT_HANDLE_DOIP_MSG_RECEIVED { METERPT_GRP_DOIP | 0x1U };
constexpr UID METERPT_HANDLE_DOIP_MSG_SENT { METERPT_GRP_DOIP | 0x2U };

#define METERPT_APP_NAME_DIAGNOSTIC_MANAGER   "DiagnosticManager"

#define METERPT_UDS_REQUEST_NAME_DSC          "DiagnosticSessionControl"

struct UidSetStartEnd
{
   UID startId { 0U };
   UID endId { 0U };
};

struct UidSetMeteringPointBase
{
   UID meteringPointUID { 0U };
   UID baseUid { 0U };
};

struct ProfilerElapsedTime
{
   double wallTime { 0. };
   double cpuTime { 0. };

   ProfilerElapsedTime & operator+=( ProfilerElapsedTime const& rValue )
   {
      this->wallTime += rValue.wallTime;
      this->cpuTime  += rValue.cpuTime;

      return *this;
   }
};

struct ProfilerCcrDiff
{
   double vmUsageInKB { 0.0 };
   double residentSetInKB { 0.0 };

   ProfilerCcrDiff & operator+=( ProfilerCcrDiff const& rValue )
   {
      this->vmUsageInKB     += rValue.vmUsageInKB;
      this->residentSetInKB += rValue.residentSetInKB;

      return *this;
   }
};

} // namespace ukernel

} // namespace dia


#endif /* LIBS_CORE_SRC_DIA_UKERNEL_DIA_PROFILER_TYPES_H_ */
