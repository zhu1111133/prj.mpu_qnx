..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


Build Configuration
===================

To customize the configuration process of the **µCore**, a configuration file :code:`TargetCompileDefinitions.cmake` can be provided with options to cmake.


Overview of Configuration Parameters
------------------------------------

We use compile time options, which can be changed before building. Since we have compile options per plugin,
we use cmake :code:`target_compile_definitions` feature for each building target.


.. code-block:: none

   target_compile_definitions (dia_ukernel PUBLIC DEFINE_FEATURE_LOGGER_START_ENABLED=1)
   target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_QNX_THREAD_PRIORITY=10)
   target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_QNX_THREAD_SCHEDULER=2)
   target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_LINUX_THREAD_PRIORITY=0)
   target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_LINUX_THREAD_SCHEDULER=0)
   target_compile_definitions (dia_ukernel PUBLIC DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT=1)
   target_compile_definitions (dia_ukernel PUBLIC DEFINE_FEATURE_LOGGER_START_LOG_LEVEL=LogLevel::Minimal)

   target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_READ_MULTIPLE_DID=1)
   target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_P2COUNTERMAX_FROM_CONFIG=1)
   target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF=1)
   target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT=0)
   target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION=0)
   target_compile_definitions (dia_coreplugin_engine PUBLIC DEFINE_DUMMY_VALIDATOR_AUTHENTICATION=0)

   target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK=1)
   target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG=1)
   target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1=0)
   target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA=0)
   target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA=1)
   target_compile_definitions (dia_coreplugin_dem_base PUBLIC DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD=0)

   target_compile_definitions (dia_coreplugin_doip PUBLIC DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE=eth0)

   target_compile_definitions (dia_coreplugin_security PUBLIC DEFINE_FEATURE_SECURITY_STORE_FAILED_ATTEMPTS=0)


CMake options
=============

.. table:: General information file output stream

  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | CMake Option                     | Description                                                                  | Example Option    |
  +==================================+==============================================================================+===================+
  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | USE_FLAT_LIB_INSTALL             | Install shared objects under /lib instead of /lib/<projectname>/             | ON / OFF          |
  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | SDK_INSTALL                      | Install headers as well as the binaries                                      | ON / OFF          |
  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | BUILD_COVERAGE                   | Which coverage instrumentation to use (none, ctc or gcov) [default: none]    | NONE / CTC / GCOV |
  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | VERBOSE_OUTPUT                   | Setting the built output to be verbose                                       | ON / OFF          |
  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | CUSTOM_UNITTEST_EXEC_POSTFIX     | Postfix added to UnitTest executable                                         | _UT / _TEST       |
  +----------------------------------+------------------------------------------------------------------------------+-------------------+
  | BUILD_UT_CREATE_SCRIPT_PER_CLASS | Shall we create script files to have a single UT per class. [default: OFF]   | ON / OFF          |
  +----------------------------------+------------------------------------------------------------------------------+-------------------+


Building via Makefile
=====================

We provide a Makefile for easy building of the :code:`uCore`. Within this
Makefile you can find all `cmake` related steps to build :code:`uCore`.

.. code-block:: bash

   # Make targets
   make debugCleanBuild
   make debug
   make releaseCleanBuild
   make release
   make unittestCleanBuild
   make unittest
   make codeCoverage
   make documentation
