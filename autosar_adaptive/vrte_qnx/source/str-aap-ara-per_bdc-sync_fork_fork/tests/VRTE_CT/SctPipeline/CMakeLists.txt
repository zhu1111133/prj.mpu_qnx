# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ct(
    NAME
        SctPipeline
    SRC
        SctPipeline.cpp
        ${PROJECT_SOURCE_DIR}/source/pipeline/blk2io.cpp
        ${PROJECT_SOURCE_DIR}/source/pipeline/pipe_factory.cpp
        ${PROJECT_SOURCE_DIR}/source/pipeline/redundancy.cpp
        ${PROJECT_SOURCE_DIR}/source/pipeline/stream_buffer.cpp
    )
