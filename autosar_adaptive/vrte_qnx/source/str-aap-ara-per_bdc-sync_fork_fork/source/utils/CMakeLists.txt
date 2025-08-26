# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    ccrc.h
    ccrc_factory.h
    checked_arithmetic.h
    chrono_measurement.h
    environment.h
    file_system_helper.h
    global_constants.h
    icrc.h
    icrc_factory.h
    ifilehandler.h
    logging.h
    mocked.h
    persistency_elmnt_helper.h
    persistency_helper.h
    posix_filehandler.h
    pretty_function.h
    serializer.h
    string_helper.h
    work_transaction.h
    zstring_view.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    ccrc.cpp
    ccrc_factory.cpp
    chrono_measurement.cpp
    environment.cpp
    file_system_helper.cpp
    persistency_elmnt_helper.cpp
    persistency_helper.cpp
    posix_filehandler.cpp
    serializer.cpp
    string_helper.cpp
    work_transaction.cpp
)
