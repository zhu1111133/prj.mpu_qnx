function(print_variable)
    message(STATUS "${ARGV0}=${${ARGV0}}")
endfunction()

set(GENERIC_LOG generic_log)

add_library(${GENERIC_LOG} STATIC 
    common/typesdefine.hpp
    log_channels/log_channel/include/logchannel.hpp
    log_channels/log_channel/src/logchannel.cpp
    log_context/include/logcontextcapturer.hpp
    log_context/include/logcontext.hpp
    log_context/src/logcontextcapturer.cpp
    log_context/src/logcontext.cpp
    logger/include/logger.hpp
    logger/src/logger.cpp
    utils/fileUtility.cpp
    utils/fileUtility.hpp

    utils/threadhelper.hpp
    utils/threadhelper.cpp)

print_variable(CMAKE_CURRENT_SOURCE_DIR)
# append log channels by requirement
if (USE_LOG_ARALOG_CHANNEL)
    target_sources(${GENERIC_LOG}
        PUBLIC
            log_channels/aralog_channel/include/aralogchannel.hpp
        PRIVATE
            log_channels/aralog_channel/src/aralogchannel.cpp)
    # import ara::log
    find_package(log-framework-if CONFIG REQUIRED)
    target_include_directories(${GENERIC_LOG} PRIVATE ${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
    target_link_libraries(${GENERIC_LOG} PRIVATE ${LOG_FRAMEWORK_IF_LIBRARIES})
    print_variable(LOG_FRAMEWORK_IF_INCLUDE_DIRS)
    print_variable(LOG_FRAMEWORK_IF_LIBRARIES)
endif()

if (USE_LOG_FILE_CHANNEL)
    target_sources(${GENERIC_LOG}
        PUBLIC
            log_channels/file_channel/include/filechannelbase.hpp
            log_channels/file_channel/include/filechannel.hpp
        PRIVATE
            log_channels/file_channel/src/filechannelbase.cpp
            log_channels/file_channel/src/filechannel.cpp)
endif()

if (USE_LOG_CONSOLE_CHANNEL)
    target_sources(${GENERIC_LOG}
        PUBLIC
            log_channels/console_channel/include/consolechannel.hpp
        PRIVATE
            log_channels/console_channel/src/consolechannel.cpp)
endif()

if (USE_LOG_SLOG2_CHANNEL)
    target_sources(${GENERIC_LOG}
        PUBLIC
            log_channels/slog2_channel/include/slog2channel.hpp
        PRIVATE
            log_channels/slog2_channel/src/slog2channel.cpp)
    target_link_libraries(${GENERIC_LOG} PRIVATE logapi slog2)
endif()

if (USE_VXLOG)
    target_link_libraries(${GENERIC_LOG} PRIVATE vxlog)
endif()

target_include_directories(${GENERIC_LOG} PUBLIC
    ./
    ./common
    ./log_channels/log_channel/include
    ./log_channels/aralog_channel/include
    ./log_channels/console_channel/include
    ./log_channels/file_channel/include
    ./log_channels/slog2_channel/include
    ./log_context/include
    ./logger/include
    ./utils)

add_library(PRD::GENERIC_LOG ALIAS ${GENERIC_LOG})
