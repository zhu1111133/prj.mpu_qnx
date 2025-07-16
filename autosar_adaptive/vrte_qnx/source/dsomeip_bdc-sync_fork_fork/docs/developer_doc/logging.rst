*******
Logging
*******

Here you can find useful informations, tips and facts about ara::log API, 
conforming to the official AUTOSAR specifications and to our VRTE ara::log
API implementation.

How to start using the logger from the API
==========================================

According to the AUTOSAR specifications, it is a must that the Logging
Framework is initialised before used. This can be done using
the following function (part of the API):

.. code:: C++

    ara::core::Initialize();

After this, you can go to the next step, that is create and initialize the 
logger object.

The initialisation concept of a logger
======================================

In general, it is considered that every notification can be
produced from different sources (e.g. ECU, whole vehicle, sensor and so on).
Since this is happening, there appears the need of using a logging context.

The logging context consists of the following:

    * context ID (that is assigned to every Application process)
    * context name
    * default log level

For example, let us create a logger for a binary test, that simulates the
radar part.

.. code:: C++

    ara::log::Logger* m_pLogger = &(ara::log::CreateLogger("RADARIMP", "radar's radarImp class",
     ara::log::LogLevel::kVerbose));

In this example:
    * contextID is "RADARIMP"
    * context name is "radar's radarImp class"
    * default log level is verbose

**Note**. This pointer is automatically deallocated when application process terminates, by the ara::log API.

**Performance remark**. If no object is used to store the logger, then the creation cost of the current logger object is paid when only using a different log level than the previous one.

    .. code:: C++

        Logger::getInstance().LogError() << "Message 1"; // object is created here
        Logger::getInstance().LogError() << "Message 2"; // object already created, no need to create it again on this level
        Logger::getInstance().LogDebug() << "Message 3"; // object is created here: log level was changed

**Note**. DO NOT use loggers as global variables in concurrency scenarios, unless you know what you are doing. API does not protect logger from anything that can happen in this kind of scenarios.

Log message model: DLT (Diagnostic Log And Trace Protocol)
==========================================================

Future work [TBC!]

Log levels
==========

There are some standard log levels, that are used based on the
severity level. Severity level is reffering to the nature of the
problem or information that is reported.

+-------------------------------+-------+-------------------------------------------------------------+
| Log level (enum class member) | Value |                 Description and when to use                 |
+===============================+=======+=============================================================+
|        LogLevel::kOff         | 0x00  |                    Disabled (no logging)                    |
+-------------------------------+-------+-------------------------------------------------------------+
|       LogLevel::kFatal        | 0x01  |                Fatal error, not recoverable.                |
+-------------------------------+-------+-------------------------------------------------------------+
|       LogLevel::kError        | 0x02  |         Error with impact to correct functionality.         |
+-------------------------------+-------+-------------------------------------------------------------+
|        LogLevel::kWarn        | 0x03  |       Warning if correct behavior cannot be ensured.        |
+-------------------------------+-------+-------------------------------------------------------------+
|        LogLevel::kInfo        | 0x04  |    Informational, providing high level of understanding.    |
+-------------------------------+-------+-------------------------------------------------------------+
|       LogLevel::kDebug        | 0x05  |            Detailed information for programmers.            |
+-------------------------------+-------+-------------------------------------------------------------+
|      LogLevel::kVerbose       | 0x06  | Extra-verbose debug messages (highest grade of information) |
+-------------------------------+-------+-------------------------------------------------------------+


Simple UT (unit test) that emphasizes the idea of log levels
============================================================

    .. code:: C++

        #include <gtest/gtest.h>
        #include <initializer_list>
        #include "ara/log/logger.h"

        namespace ara
        {
            namespace log
            {
                // Test that ALL log levels are DISABLED, with log level set to kOff. 
                TEST(LoggerTest, LogLevelOff)
                {
                    const std::string cCtxId{"CTX01"};
                    const std::string cCtxDescription{"Default Test Context"};
                    const LogLevel cLogLevel{LogLevel::kOff}; // Log level is 0x00. DISABLED! 

                    Logger _logger =
                        Logger::CreateLogger(cCtxId, cCtxDescription, cLogLevel);

                    std::initializer_list<LogLevel>
                        _logLevels{
                            LogLevel::kFatal, // 0x01 
                            LogLevel::kError, // 0x02 
                            LogLevel::kWarn,  // 0x03 
                            LogLevel::kInfo,  // 0x04 
                            LogLevel::kDebug, // 0x05 
                            LogLevel::kVerbose}; // 0x06 

                    for (auto logLevel : _logLevels)
                    {
                        bool _isEnabled = _logger.IsEnabled(logLevel);
                        ASSERT_FALSE(_isEnabled);
                    }
                }
                // Test that ALL log levels are ENABLED, with log level set to kVerbose. 
                TEST(LoggerTest, LogLevelVerbose)
                {
                    const std::string cCtxId{"CTX01"};
                    const std::string cCtxDescription{"Default Test Context"};
                    const LogLevel cLogLevel{LogLevel::kVerbose};

                    Logger _logger =
                        Logger::CreateLogger(cCtxId, cCtxDescription, cLogLevel);

                    std::initializer_list<LogLevel>
                        _logLevels{
                            LogLevel::kFatal,
                            LogLevel::kError,
                            LogLevel::kWarn,
                            LogLevel::kInfo,
                            LogLevel::kDebug};

                    for (auto logLevel : _logLevels)
                    {
                        bool _isEnabled = _logger.IsEnabled(logLevel);
                        ASSERT_TRUE(_isEnabled);
                    }
                }
            }
        }
        

Log streams
===========

There are some standard log streams. Logger allows programmers to write
data to various output sources, that are:
* Remotely
* File
* Console

The ara::log logger allows us to write only to the console at the moment.

Allowed values
==============

Values that can be used within the logger are the following:
    * ara::core::stringview -- a custom type of std::string in our API
    * std::string -- the standard string type from STL C++ library
    * char * -- the standard string type from C language (further used also in C++)
    * various integer type values -- unsigned integer numbers on 8, 16, 32 and 64 bytes

Creating the logger. Allocation and deallocation
================================================

A logger can be created by using the following lines of code.

    .. code:: C++

        ara::core::Initialize(); // initialize the API before doing anything else. 
        CreateLogger(ara::core::StringView("radar"), ara::core::StringView("radar imp's class"),
         LogLevel::kWarn); // create the logger for radar side BT. 

Note that the default log level, if not mentioned, is kWarn (warning). This can be set
as the third parameter when creating the logger, after logger context ID and context description.

Custom data types for logger
============================

You can also define custom data types to be used for your logger!
Just define the custom class, overload the output stream operator and that's it.
Works with any type of custom defined user data (i.e. struct, class, enum, union and so on).
See example below.

    .. code:: C++

        struct MyCustomType 
        {
         int8_t foo;
         ara::core::StringView bar;
        };

        class Calculator
        {
        private:
            int16_t x;
            ara::core::StringView y;
            MyCustomType mc;
        public:
            Calculator(int16_t _x, ara::core::StringView _y,
             MyCustomType _mc) : x{_x}, y{_y}, mc{_mc}
             {

             }
            friend ara::log::LogStream& operator <<(ara::log::LogStream&, const Calculator&) ;
        };

        // overload output stream operator for MyCustomType 
        
        ara::log::LogStream& operator<<(ara::log::LogStream& out,
         const MyCustomType& value) 
        {
            return (out << value.foo << value.bar);
        }

        // overload output stream operator for calculator (use FRIEND FUNCTION HERE!) 

        ara::log::LogStream& operator<<(ara::log::LogStream& out,
         const Calculator& calc)
        {
            return (out << calc.x << calc.y << calc.mc);
        }


        int main(int argc, char * const argv[])
        {

        // Fix unused params warnings 
        (void)argc ;
        (void)argv ;

        // FIRST STEP! Initialize the API! 
        ara::core::Initialize() ; 

         // Create the logger. 
        ara::log::Logger& ctx0 = ara::log::CreateLogger("CTX_MCType",
         "My Context Type's logger");

        // Producing the output "42 the answer is." 
        ctx0.LogDebug() << MyCustomType{42, "The answer is."} ;

        ara::log::Logger& ctx1 = ara::log::CreateLogger("CTX_Calc",
         "Computations logger");

        // Producing the output "2 + 2 = 4". 

        Calculator * calc = new Calculator (2, " + 2 = ",
         MyCustomType{4, "."}) ;

        ctx1.LogInfo() << * calc ;

        delete calc ;
        }

Setting the default log level
=============================

Especially for the logs that are placed into SOMEIP library, a default log level can
be set. This is because the same logger from the current BT is not shared with the one
from the library.
This can be configured in the `arxml file <tests/common/arxmls/ar_20_11/arxmlForLogCfg/Machine_FS1.arxml>`_, and the following can be modified:

.. code:: shell

    <DLT-LOG-CHANNEL>
    <SHORT-NAME>DltLogChannel</SHORT-NAME>
    <APPLICATION-DESCRIPTION>generic process</APPLICATION-DESCRIPTION>
    <APPLICATION-ID>GENE</APPLICATION-ID>
    <LOG-TRACE-DEFAULT-LOG-LEVEL>WARN</LOG-TRACE-DEFAULT-LOG-LEVEL> # modify default log level here

Flushing the logger and synchronizing the ring buffer
=====================================================

Note that flush is only necessary when the same logger is reused in the same scope.
Otherwise, if the logger is used only in it's scope, it will go out of scope in the
end and the destructor will handle the flush internally.

*IMPORTANT*. Flushing process does NOT reffer to the operation that makes the buffer
become empty, but it forwards the responsibility to the logger API to do this.

It is highly important, in a scope that is accessed multiple times, to flush every log
level you are using. This is happening because the ring buffer should stay free when
not used (i.e. performance reasons).

*Synchronizing the ring buffer*. You can use the ara::log::Sync() call which blocks 
pending until the message is transfered from the ring buffer to the target file descriptor
(could be the console, a file, or even a socket) through the operating system.

.. code:: C++

    // Set the MAXIMUM log level to INFO, otherwise it won't work! 
    Logger * logger = CreateLogger("fetchAndExec", "Fetch and execute provided command", logLevel::kInfo) ;
    // other global variables that you need... 


    void flushLogger()
    {
        (logger->LogInfo()).Flush() ;
        (logger->LogWarn()).Flush() ;
        (logger->LogError()).Flush() ;
        (logger->LogFatal()).Flush() ;
    }

    void fetch_and_execute()
    {
        TestCommand command;
        // do some SMART STUFF, i.e. receive the desired command... 
        switch(command)
        {
            case TestCommand::START_OFFER_SERVICE:
            {
                logger->LogInfo() << "Offering service..." ;
                // do what you have to do! 
                break ;
            }
            case TestCommand::BRAKE_EVENT:
            {
                logger->LogWarn() << "Attempting to provide BRAKE EVENT..." ;
                // ... 
                break ;
            }
            case TestCommand::PARKING_BRAKE_EVENT:
            {
                // allocate sample 
                auto allocation_result = m_skeleton->brakeEvent.Allocate();
                if (!allocation_result)
                {
                    logger->LogError() << "It FAILED!" ;
                    return ;
                }
                // ... 
                break ;
            }
            case TestCommand::UPDATE_RATE:
            {

                if ( m_updateRate < 0 ) // Dummy condition... 
                {
                    logger->LogFatal() << "FATAL! Negative value for updateRATE received!" ;
                    return ;
                }
                // ... 
                break ;
            }
        }
        // Flush the logger on used levels! 
        flushLogger() ;
    }

    int main(int argc, char * argv[])
    {
        (void)argc ;
        (void)argv ;
        // Before all, initialize the API. 
        ara::core::Initialize() ;
        while(true) // multiple SCOPES for the logger here! 
        {
            // Perform desired operation(s) 
            fetch_and_execute() ;
            // Block pending until ring buffer becomes available. 
            ara::log::Sync() ;
            if (quit) // "Smart" condition for exit 
                break ;
        }
        return EXIT_SUCCESS ;
    }


