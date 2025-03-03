# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    mock_ccrc_factory.h
    mock_chrono_measurement.h
    mock_crc_funcs.h
    mock_crc.h
    mock_crcfactory.h
    mock_deserializer.h
    mock_environment.h
    mock_file_system_helper.h
    mock_persistency_elmnt_helper.h
    mock_posix_filehandler.h
    mock_serializer.h
    mock_work_transaction.h
)
