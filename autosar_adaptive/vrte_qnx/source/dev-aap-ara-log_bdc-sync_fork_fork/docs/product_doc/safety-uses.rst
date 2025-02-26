.. _iso26262_considerations:

##############################
ISO26262 Safety Considerations
##############################

*****************
LOG Safety Rating
*****************

- The LOG function-cluster is rated **QM** overall, since logging is:

  - mostly relevant during the development phase of software
  - not a critical feature for production environments

- However, since they can be included inside a safety-relevant application context, the following binaries are expected
  to guarantee **Freedom-From-Interference (FFI)**:

  - :need:`SB_LOG-FRAMEWORK-CORE`
  - :need:`SB_LOG-FRAMEWORK-IF`

- The LOG function-cluster is comprised of the following SW packages -

.. list-table::
   :widths: 5 5
   :header-rows: 1

  * - Package Name
    - Safety Rating
  * - log-framework-core
    - ASIL-B (process)
  * - log-framework-if
    - ASIL-B (process)
  * - log-ecucfg-adaptor
    - QM
  * - log-dlt-lib
    - QM (OSS)
  * - log-dlt-daemon
    - QM (OSS)
  * - log-dlt-qnxsystem
    - QM (OSS)
  * - log-dlt-system
    - QM (OSS)


***********************
Usage of Safe Allocator
***********************

- In order to prevent heap allocations after the initialization phase within the LOG libraries, the Safe Allocator
  provided by core-types is integrated to pre-allocate the maximum required heap memory during initialization.
- The size of this memory-pool is currently hard-coded within the ara-log library to the value ``100 KB``.
- This size value was based on internal calculations after factoring in the maximum number of Logger objects that can be
  created by any user of the LOG service (``20``, please refer to :ref:`known_lim_cxts_num`).
- In future we aim to make this size configurable using an ``SDG`` parameter, so that users can adjust it based on their
  application requirements via ``flatbuffers``.


*************
Safety Manual
*************

- The overall xAAP product Safety Manual describes the generic and function-cluster specific safety requirements.
- The LOG function-cluster currently does not have any functional-safety requirements, since it is rated **QM**.


******************
Assumptions of Use
******************

- The following Assumptions of Use from the Safety Manual are in scope for LOG:

  - AOU_LOG_001
  - AOU_LOG_002
  - AOU_LOG_003
  - AOU_LOG_004


Blocking APIs
=============

- The ara-log library offers 1 API which is inherently blocking in nature: :cpp:func:`ara::log::Sync`.
- Consumers of the LOG service must use this API with care, especially within the context of a safety-relevant application.
- :cpp:func:`ara::log::Sync` blocks all other threads apart from the one it is invoked on, until all log messages have
  been flushed out. 
- Please refer to the dedicated section on :ref:`Usage of the Sync() API<app-sync-example>` for a more detailed overview
  on its rationale and usage. 

DLT Injection functionality
===========================

- The DLT command injection functionality is a broad term associated with the reverse channel communication of the
  Logging Framework i.e data can be "injected" from a Logging Client back into the Logging library (inside the user
  application context), via the DLT Daemon Logging Backend module.

.. image:: images/DLT-injection.png
   :width: 1200

- The DLT injection feature:

    - Allows for the definition of callbacks to handle a set of reserved DLT control services
    - Allows registering custom callback functions by users for user-defined service IDs

- This is described in more detail as part of the `AUTOSAR DLT Protocol Specification <https://www.autosar.org/fileadmin/standards/R21-11/FO/AUTOSAR_PRS_LogAndTraceProtocol.pdf?page=57>`_.

.. note::
    Since :need:`SB_LOG-DLT-LIB` is an OSS module, it cannot be used in safety-relevant applications. Hence, it is deemed
    out-of-scope as it is relevant for only non-Adaptive use-cases.

xAAP support for injection
--------------------------

- The ara-log library (:need:`SB_LOG-FRAMEWORK-CORE`) does **NOT** support the DLT functionality of allowing users to
  register any custom callback function for user-defined service IDs.
- It does, however, implement support internally for **ONLY** 2 DLT control services:

  - Changing loglevel at runtime (DLT Service ID: ``DLT_USER_MESSAGE_LOG_LEVEL``)
  - Identifying logstate changes at runtime ((DLT Service ID: ``DLT_USER_MESSAGE_LOG_STATE``))

- Each of these data-paths has been analyzed as an extension to the Software Safety Analysis activity, to determine if
  it presents a safety concern.

- The conclusion was No, there is inherently no safety risk posed to safety relevant applications. However, **please**
  adhere to ``AOU_LOG_004`` from the Safety Manual - changing the loglevel at runtime using the DLT command injection
  can affect execution times due to a change in logging frequency, and must be avoided.
