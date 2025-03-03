add_library(stm_fake_log STATIC logging.cpp)

target_include_directories(stm_fake_log PUBLIC
    ./)

add_library(STM::LOG ALIAS stm_fake_log)
