add_library(stm_fake_pretty_log STATIC logging.cpp)

target_include_directories(stm_fake_pretty_log PUBLIC
    ./)

add_library(STM::PRETTY_LOG ALIAS stm_fake_pretty_log)
