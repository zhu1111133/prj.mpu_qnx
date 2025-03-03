# Copy over some original logging configuration and replace the log level with the wanted log level
configure_file(${log_config_input} ${log_config_out} COPYONLY)
file(READ ${log_config_out} FILE_CONTENTS)
string(REGEX REPLACE "\"defaultLogLevel\" : .," "\"defaultLogLevel\" : ${TEST_GEN_LOG_LEVEL}," FILE_CONTENTS ${FILE_CONTENTS})
file(WRITE ${log_config_out} ${FILE_CONTENTS})
