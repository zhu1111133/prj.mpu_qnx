# =================================================================================
#  C O P Y R I G H T
# ---------------------------------------------------------------------------------
#  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =================================================================================

if(WITH_TSYNC_LIB OR WITH_TSYNC_DAEMON OR WITH_TSYNC_PTP_LIB)
    add_subdirectory(tsync-utility-lib)
endif()

# Build scope "all" handled as the composition of both
# ara-tsync lib and daemon builds enabled.

if(WITH_TSYNC_LIB)
    add_subdirectory(lib)
endif()

if(WITH_TSYNC_DAEMON)
    add_subdirectory(daemon)
endif()
