# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(psc SHARED src/ProcessDataBaseClient.cpp
    src/ProcessStateClient.cpp)
add_library(EXM::PSC ALIAS psc)
set_target_properties(psc PROPERTIES OUTPUT_NAME "xaap-processstate-client")

target_link_libraries(psc PUBLIC
    EXM_PHM::PIPC)

target_include_directories(psc PRIVATE inc ../utils/inc ../app_launcher/inc ${CMAKE_SOURCE_DIR}/deliverables/inc/R2111)

install(DIRECTORY inc/exm DESTINATION include/)
install(FILES ../utils/inc/utils/PrimaryConfig.hpp DESTINATION include/utils/)
install(FILES ../utils/inc/utils/Types.hpp DESTINATION include/utils/)
install(FILES ../../inc/R2111/ara/exec/exec_error_domain.h DESTINATION include/ara/exec)

install(TARGETS psc LIBRARY DESTINATION lib COMPONENT VRTE_UT)
install(TARGETS psc LIBRARY DESTINATION "${CMAKE_SOURCE_DIR}/_ut_libs" COMPONENT VRTE_UT)
