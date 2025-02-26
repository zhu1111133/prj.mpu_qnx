Runtime Behavior of LOG With Multiple LogSinks
==============================================

Initialization
--------------

1. The loglevel configuration is read from multiple sinks for a given context and stored in a multi-dimensional map `std::unordered_map<CtxId, Map<LogMode, LogChannel>>`.
2. Each log channel for a given context-id and log mode can be identified easily to stream the log messages to appropriate sinks.

Logger Creation
---------------

1. When the `ara::log::CreateLogger()` API is called without log level being specified, log level for console, remote, file will be read from flatcfg configuration.
   These levels are stored in a structure `ara::log::LogChannelLevel {console, remote, file}` to create LogChannel.
2. If the configuration reading fails, default levels for sinks are used `(console=ara::log::LogLevel::kWarn, remote=ara::log::LogLevel::kOff, file=ara::log::LogLevel::kOff)`.
3. If the log level is specified when calling the `ara::log::CreateLogger()` API, then the levels for each sink will be set to the specified level.

Logging
-------

1. Each log message when streamed for a particular context is constructed only if the message is active i.e, `ara::log::IsEnabled()`` is `true`.
2. The log level of the message is compared with the log levels of all the sinks for that context-id to determine if the message should be sent to that sink.

Consumer thread
---------------

1. When a log message is sent to the remote sink, the log level of the message is verified with the remote and file levels before sending/writing it to the FIFO.
2. When a log message is sent to the console/stream sink, the log level of the message is verified with the console level before streaming it to console.

Thus, log messages which are disabled/not active will be filtered out.
