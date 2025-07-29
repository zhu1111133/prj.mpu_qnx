# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_subdirectory(daemon)
add_subdirectory(factory/flatcfg)
add_subdirectory(ifappl)
add_subdirectory(ifexm)
add_subdirectory(ipc)
add_subdirectory(logging)
add_subdirectory(supervision)
add_subdirectory(phmlib)
add_subdirectory(recoverynotification)
add_subdirectory(recovery)
add_subdirectory(timer)
# mock lib
add_subdirectory(mocks/exm-mock-lib-sct)