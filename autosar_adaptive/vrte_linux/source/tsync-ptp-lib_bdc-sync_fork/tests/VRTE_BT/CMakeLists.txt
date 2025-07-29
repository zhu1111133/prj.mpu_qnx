#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

macro(Add_BT BT_NAME)
    add_subdirectory("${BT_NAME}")

    install(TARGETS ${BT_NAME}
	        RUNTIME DESTINATION share/tests/VRTE_BT/${PROJECT_NAME}
	        COMPONENT BT
    )

    # Add test as a dependency to the BT build target
    add_dependencies(build_BT ${BT_NAME})
endmacro()

Add_BT(tsync-ptp-lib_BT)
