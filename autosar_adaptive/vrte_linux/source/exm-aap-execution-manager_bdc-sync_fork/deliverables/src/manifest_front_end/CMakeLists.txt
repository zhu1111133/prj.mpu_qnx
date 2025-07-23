#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if (${AR_VERSION} STREQUAL "R1810")
add_library (mfe
               src/ManifestFrontEndStandalone.cpp
               src/Database.cpp
               src/InstancePriv.cpp
               src/FuncGroupDefinition.cpp
               src/FuncGroupStateDefinition.cpp
               src/FuncGroupData.cpp
               src/ResourceGroupData.cpp
               src/LoaderRegistrar.cpp
               src/DependencyVerifier.cpp
            )

target_link_libraries ( mfe
                        EXM::EM_BASE
                        EXM::UTILS
                        EXM::PRD_BASE
                        EXM::APL
                        EXM::PRD
                        EXM::LDR
                        EXM::FGA
                        EXM::PSN
                      )

elseif ((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))

add_library (mfe
               src/ManifestFrontEndPlatform.cpp
               src/Database.cpp
               src/InstancePriv.cpp
               src/FuncGroupDefinition.cpp
               src/FuncGroupStateDefinition.cpp
               src/FuncGroupData.cpp
               src/ResourceGroupData.cpp
               src/LoaderRegistrar.cpp
               src/DependencyVerifier.cpp
            )

target_link_libraries ( mfe
                        EXM::EM_BASE
                        EXM::UTILS
                        EXM::PRD_BASE
                        EXM::APL
                        EXM::PRD
                        EXM::LDR
                        EXM::FGA
                        EXM::CFGLDR
                        EXM::PSN
                      )

target_compile_definitions(mfe PUBLIC EXM_AR_VERSION_${AR_VERSION}=1)

endif()

add_library (EXM::MFE ALIAS mfe)

target_include_directories(mfe PUBLIC ./inc/)
target_include_directories(mfe PRIVATE .)

