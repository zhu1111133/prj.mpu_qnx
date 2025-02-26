..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

===================
Tracing and Logging
===================

Here we will introduce our Tracing and Logging approach. Furthermore, we will show how to use it inside of
your code, decide where the traces will be forwarded to and how to enable or disable traces via compiling
and :term:`UDS` message call.


Enabling and Setting of Log Level
---------------------------------

Via Command-Line
~~~~~~~~~~~~~~~~

During startup of the application it is possible to enable/disable the Logging via command line parameter.
All provided parameters are interpreted by our µCore. Some examples and all parameters are listed below:

Parameters:

.. table:: Command Line Parameters for Logging/Tracing

  +---------------+---------------------------------------------------------+
  | Parameter     | Options                                                 |
  +===============+=========================================================+
  +---------------+---------------------------------------------------------+
  | -logmode      | on/off                                                  |
  +---------------+---------------------------------------------------------+
  | -loglevel     | see string in `LogLevelMapping`_                        |
  +---------------+---------------------------------------------------------+
  | -logcontext   | Namespace/Context defined in code e.g. "dem", "engine"  |
  +---------------+---------------------------------------------------------+
  | -log2file     | File name e.g. "/tmp/rb_dm2.log"                        |
  +---------------+---------------------------------------------------------+
  | -log2stdout   | Optional: true / false        [without parameter: true] |
  +---------------+---------------------------------------------------------+
  | -logtimestamp | add time stamp                                          |
  +---------------+---------------------------------------------------------+


.. table:: Log Level Identifier
   :name: LogLevelMapping

   +---------------+-------------------+
   | String        | LogLevel          |
   +===============+===================+
   +---------------+-------------------+
   | "fatal"       | LogLevel::Fatal   |
   +---------------+-------------------+
   | "fat"         | LogLevel::Fatal   |
   +---------------+-------------------+
   | "error"       | LogLevel::Error   |
   +---------------+-------------------+
   | "err"         | LogLevel::Error   |
   +---------------+-------------------+
   | "warning"     | LogLevel::Warning |
   +---------------+-------------------+
   | "wrn"         | LogLevel::Warning |
   +---------------+-------------------+
   | "minimal"     | LogLevel::Minimal |
   +---------------+-------------------+
   | "min"         | LogLevel::Minimal |
   +---------------+-------------------+
   | "info1"       | LogLevel::Info1   |
   +---------------+-------------------+
   | "inf1"        | LogLevel::Info1   |
   +---------------+-------------------+
   | "info2"       | LogLevel::Info2   |
   +---------------+-------------------+
   | "inf2"        | LogLevel::Info2   |
   +---------------+-------------------+
   | "info3"       | LogLevel::Info3   |
   +---------------+-------------------+
   | "inf3"        | LogLevel::Info3   |
   +---------------+-------------------+
   | "info4"       | LogLevel::Info4   |
   +---------------+-------------------+
   | "inf4"        | LogLevel::Info4   |
   +---------------+-------------------+
   | "info5"       | LogLevel::Info    |
   +---------------+-------------------+
   | "inf5"        | LogLevel::Info    |
   +---------------+-------------------+
   | "info"        | LogLevel::Info    |
   +---------------+-------------------+
   | "inf"         | LogLevel::Info    |
   +---------------+-------------------+
   | "debug1"      | LogLevel::Debug1  |
   +---------------+-------------------+
   | "dbg1"        | LogLevel::Debug1  |
   +---------------+-------------------+
   | "debug2"      | LogLevel::Debug2  |
   +---------------+-------------------+
   | "dbg2"        | LogLevel::Debug2  |
   +---------------+-------------------+
   | "debug3"      | LogLevel::Debug3  |
   +---------------+-------------------+
   | "dbg3"        | LogLevel::Debug3  |
   +---------------+-------------------+
   | "debug4"      | LogLevel::Debug4  |
   +---------------+-------------------+
   | "dbg4"        | LogLevel::Debug4  |
   +---------------+-------------------+
   | "debug5"      | LogLevel::Debug   |
   +---------------+-------------------+
   | "dbg5"        | LogLevel::Debug   |
   +---------------+-------------------+
   | "debug"       | LogLevel::Debug   |
   +---------------+-------------------+
   | "dbg"         | LogLevel::Debug   |
   +---------------+-------------------+
   | "verbose1"    | LogLevel::Debug1  |
   +---------------+-------------------+
   | "vrb1"        | LogLevel::Debug1  |
   +---------------+-------------------+
   | "verbose2"    | LogLevel::Debug2  |
   +---------------+-------------------+
   | "vrb2"        | LogLevel::Debug2  |
   +---------------+-------------------+
   | "verbose3"    | LogLevel::Debug3  |
   +---------------+-------------------+
   | "vrb3"        | LogLevel::Debug3  |
   +---------------+-------------------+
   | "verbose4"    | LogLevel::Debug4  |
   +---------------+-------------------+
   | "vrb4"        | LogLevel::Debug4  |
   +---------------+-------------------+
   | "verbose5"    | LogLevel::Debug   |
   +---------------+-------------------+
   | "vrb5"        | LogLevel::Debug   |
   +---------------+-------------------+
   | "verbose"     | LogLevel::Debug   |
   +---------------+-------------------+
   | "vrb"         | LogLevel::Debug   |
   +---------------+-------------------+


Starting the application with Logging enabled:

.. code::

   ./MicrokernelPrototype -logmode on


Starting the application with Logging enabled and LogLevel :code:`error`:

.. code::

   ./MicrokernelPrototype -logmode on -loglevel error


Starting the application with Logging enabled, LogLevel :code:`error` and set for context :code:`dem` the LogLevel :code:`info`:

.. code::

   ./MicrokernelPrototype -logmode on -loglevel error -logcontext dem:info


Starting the application with Logging enabled, LogLevel :code:`warning` and stream output into file `/tmp/rb_dm2.log`.

.. code::

   ./MicrokernelPrototype -logmode on -loglevel warning -log2file /tmp/rb_dm2.log


Architecture Tracing
--------------------

.. uml:: ../../model/LogAndTrace/cd_log_and_trace.plantuml
   :caption: Class Diagram µCore Logger

Currently, our Diagnostic supports **6** different :code:`LogLevel`.

.. code-block:: c++
   :caption: Diagnostic LogLevel
   :linenos:

   enum class LogLevel : std::uint8_t 
   {
      Fatal   = 0, //!<
      Error   = 1, //!<
      Warning = 2, //!<
      Minimal = 3, //!<
      Info    = 4, //!<
      Debug   = 5  //!<
   };


Logging
-------

To handle the Diagnostic System Traces you have to replace our default Logger (print out everything to stdout)
with your new Logger Adapter.

First of all you have to create a new Adapter (with self-registration feature). 
Afterwards you shall create an new Objet with :code:`AdapterLogger` as base class. The Figure :ref:`code-Logging-Example` 
shows an example code which can be used as starting point. You have to handle the given string for the different 
:code:`LogLevel` now by your Adapter.

.. code-block:: c++
   :caption: Example of a new Logger.
   :name: code-Logging-Example
   :linenos:

   /*!
   * \file
   *
   * \brief      Adapter to replace µCore Trace Logger
   *
   * \details    Adapter overrides µCore Trace Logger implementation.
   *             Can be used to customize the trace/logger output to fit your needs.
   *
   * \component  Diagnostics
   *
   * \ingroup    dia_coreadapter_trace
   *
   * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
   */
   #ifndef DIA_ADAPTER_TRACE_DIA_ADAPTER_LOGGER_CUSTOM_H_INCLUDED
   #define DIA_ADAPTER_TRACE_DIA_ADAPTER_LOGGER_CUSTOM_H_INCLUDED

   #include <dia_Logger.h>
   #include <dia_AdapterLogger.h>

   namespace dia {

   namespace adapter_trace {

   /*! Example Trace Adapter Class
   *  (If this adapter is loaded it will replace µCore Trace Implementation)
   */
   class AdapterLoggerCustom
      : public ukernel::AdapterLogger
   {
   public:
      AdapterLoggerCustom() = delete;

      AdapterLoggerCustom( std::string const& f_Name )
         : AdapterLogger( f_Name )
      {
      }

      virtual ~AdapterLoggerCustom() noexcept
      {
      }

      // @override
      void logFatal( std::string const& f_Str ) const noexcept override;

      // @override
      void logError( std::string const& f_Str ) const noexcept override;

      // @override
      void logWarning( std::string const& f_Str ) const noexcept override;

      // @override
      void logMinimal( std::string const& f_Str ) const noexcept override;

      // @override
      void logInfo( std::string const& f_Str ) const noexcept override;

      // @override
      void logDebug( std::string const& f_Str ) const noexcept override;
   };

   } // namespace adapter_trace

   } // namespace dia

   #endif // DIA_ADAPTER_TRACE_DIA_ADAPTER_LOGGER_CUSTOM_H_INCLUDED
