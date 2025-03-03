# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_blk2io.h
    mock_cblockdriver.h
    mock_driver.h
    mock_ipipe_mediator.h
    mock_pipe_factory.h
    mock_pipe.h
    mock_redundancy.h
    mock_streambuffer.h
)
