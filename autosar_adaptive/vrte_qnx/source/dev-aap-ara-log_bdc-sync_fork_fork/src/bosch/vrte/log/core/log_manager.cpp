//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================
//
/// @file     log_manager.cpp
/// @brief    log_manager
//=============================================================================

#include "core/log_manager.h"

namespace bosch {
namespace vrte {
namespace log {

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION This function is called by multiple unit-tests but shown in the report as uncovered due to a tool issue.
#    pragma CTC SKIP
#endif
LogManager& GetLogManager() {
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "A static declaration is required since the Scott-Meyers singleton design pattern is implemented.", true)
    static LogManager instance;
    return instance;
}
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

}  // namespace log
}  // namespace vrte
}  // namespace bosch
