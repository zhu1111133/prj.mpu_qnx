# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    blk2io.h
    blockdriver.h
    idriver.h
    ifilehandler.h
    ioctl.h
    ipipe_mediator.h
    pipe.h
    pipe_factory.h
    posix_filehandler.h
    redundancy.h
    stream_buffer.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    blk2io.cpp
    blockdriver.cpp
    pipe_factory.cpp
    posix_filehandler.cpp
    redundancy.cpp
    stream_buffer.cpp
)
