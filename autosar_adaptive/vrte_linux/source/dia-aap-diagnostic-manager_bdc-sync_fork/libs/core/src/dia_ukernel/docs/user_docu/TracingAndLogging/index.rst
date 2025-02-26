.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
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

-----------
Tracing
-----------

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


-------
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
