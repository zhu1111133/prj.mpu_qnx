#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        AppErrorSerializers_UT.cpp
        ArgumentDeserializerCarrier_UT.cpp
        DeserializeBasicTypes_UT.cpp
        DeserializerRefPack_UT.cpp
        SerializeBasicTypes_UT.cpp
        SerializerComputeSize_UT.cpp
        SerializerRefPack_UT.cpp
        SerializerUtils_UT.cpp
)

target_include_directories (${THIS_TEST_NAME} BEFORE PRIVATE 
    ${CMAKE_SOURCE_DIR}/source/serializer/include/serializer
)



