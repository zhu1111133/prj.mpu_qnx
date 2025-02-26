#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


link_directories (${CMAKE_BINARY_DIR})

setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                main.cpp 
                T_term.cpp
                T_ProcessDriver.cpp
                T_ProcessDriver_AppCrash.cpp
                testapp.cpp
                )

add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)

add_executable ( testapp_termNormal testapp_term.cpp )
add_executable ( testapp_termSIGTERM testapp_term.cpp )
add_executable ( testapp_termSIGKILL testapp_term.cpp )
add_executable ( testapp_killNormal testapp_term.cpp )
add_executable ( testapp_killSIGTERM testapp_term.cpp )
add_executable ( testapp_killSIGKILL testapp_term.cpp )

target_link_libraries(gtest_${THIS_TEST_NAME}
    EXM::PRD
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_SUPPORT
    )
   
if (${TARGET} STREQUAL "QNX")
    target_link_libraries( testapp_termNormal  test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT ${core-types_LIBRARIES})
    target_link_libraries( testapp_termSIGTERM test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT ${core-types_LIBRARIES})
    target_link_libraries( testapp_termSIGKILL test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT ${core-types_LIBRARIES})
    target_link_libraries( testapp_killNormal  test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT ${core-types_LIBRARIES})
    target_link_libraries( testapp_killSIGTERM test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT ${core-types_LIBRARIES})
    target_link_libraries( testapp_killSIGKILL test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT ${core-types_LIBRARIES})
else ()
    target_link_libraries( gtest_${THIS_TEST_NAME} pthread)
    target_link_libraries( testapp_termNormal  test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT pthread ${core-types_LIBRARIES})
    target_link_libraries( testapp_termSIGTERM test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT pthread ${core-types_LIBRARIES})
    target_link_libraries( testapp_termSIGKILL test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT pthread ${core-types_LIBRARIES})
    target_link_libraries( testapp_killNormal  test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT pthread ${core-types_LIBRARIES})
    target_link_libraries( testapp_killSIGTERM test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT pthread ${core-types_LIBRARIES})
    target_link_libraries( testapp_killSIGKILL test_support EXM::UTILS EXM::TEST_COMMON EXM::TEST_SUPPORT pthread ${core-types_LIBRARIES})
endif ()

add_dependencies(
  gtest_${THIS_TEST_NAME}_AUX testapp_termNormal testapp_termSIGTERM testapp_termSIGKILL testapp_killNormal testapp_killSIGTERM testapp_killSIGKILL
)

install (TARGETS testapp_termNormal DESTINATION tests/CT/prd_terminate COMPONENT VRTE_CT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS testapp_termSIGTERM DESTINATION tests/CT/prd_terminate COMPONENT VRTE_CT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS testapp_termSIGKILL DESTINATION tests/CT/prd_terminate COMPONENT VRTE_CT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS testapp_killNormal DESTINATION tests/CT/prd_terminate COMPONENT VRTE_CT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS testapp_killSIGTERM DESTINATION tests/CT/prd_terminate COMPONENT VRTE_CT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)
install (TARGETS testapp_killSIGKILL DESTINATION tests/CT/prd_terminate COMPONENT VRTE_CT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)

#The following commands will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS testapp_termNormal DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS testapp_termSIGTERM DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS testapp_termSIGKILL DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS testapp_killNormal DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS testapp_killSIGTERM DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS testapp_killSIGKILL DESTINATION tests/CT/prd_terminate COMPONENT tests PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
