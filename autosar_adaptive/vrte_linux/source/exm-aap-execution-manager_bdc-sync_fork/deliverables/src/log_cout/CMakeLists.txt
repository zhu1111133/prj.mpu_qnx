# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by DENSO Corporation. All rights reserved.
# 
#  This file is property of DENSO Corporation. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library ( log_cout
              src/CoutLog.cpp
            )

add_library (EXM::LOG_STD_OUT_STREAM ALIAS log_cout)

target_link_libraries(log_cout
                        EXM::LOG)

# Make it position independent, because it is used in shared libraries.
set_target_properties(log_cout PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log_cout PUBLIC  ./inc/)
target_include_directories(log_cout PRIVATE ./src/)
