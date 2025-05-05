.. include:: common_includes.txt

.. _swcdd-detailed-design:

Detailed Design
===============

GlobalTimeMgr in R core reads the configuration word to find out whether it is in functional or
non-functional mode,such as PMT/HIL&HOL. The advantage of distinguishing application scenarios 
by configuration words is that the version is unified.

**Functional mode**
    After powering on, GlobalTimeMgr reads the Signal on the CAN to obtain the UTC time, and calls the 
    StbM_SetGlobalTime to set StbM (RTC) as the initial time. At the same time, call the RTC interface 
    to set the time.

    StbM (RTC) binds the same hardware clock to the RTC, so it can ensure that the subsequent time 
    increment is synchronized, and it should be noted that interrupts need to be disabled during the 
    two initial values to ensure that the initial deviation is small enough. Upper-layer applications, 
    as well as CANTSYN, use StbM (RTC) time.

**PMT/HIL&HOL**
    - The PMT does not run the function on the vehicle, but it is necessary to ensure that all sensor 
      times are synchronized, including all sensors with real values.

      The inertial navigation will act as a clock source and synchronize the time to the StbM (HPC) via 
      the gptp protocol.
    
    - HIL &HOL uses dspace tools to replay the data and also synchronizes the time to StbM (HPC) via 
      the gptp protocol. When GlobalTimeMgr recognizes that it is currently running in non-functional mode, 
      in order to prevent the cumulative error from increasing, it is necessary to periodically synchronize 
      the StbM (HPC) to the StbM (RTC) and the RTC, and the period can be temporarily positioned.

      Note that reading StbM (HPC) and setting StbM (RTC) to RTC require disabling interrupts to prevent 
      introducing bias.

.. image:: ../img/timesync_mode.png
    
.. _swcdd-static-design-on-detail-level:

Static Design on Detail Level
-----------------------------

Class diagram in A core is as below.

.. image:: ../img/timesync_classdiagram.png


.. _swcdd-used-open-source-sw:

Used Open Source Software (OSS) components
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
For Timesync, we did not refer to OSS, so we did not have a PDF approval.

.. _swcdd-detail-analyzed-alternatives:

Analyzed Alternatives
---------------------

.. TIP::

    If different design alternatives or algorithms are evaluated on
    class level (static design) or thread level. Explain the problem,
    the different solutions and their consequences. One of the
    alternatives need to be selected and highlighted as decided.
    Optional section.

.. _swcdd-mechanisms-and-algorithms:

Mechanisms and Algorithms
-------------------------

.. TIP::

    Optional section to describe general mechanisms, algorithms or
    similar of the subsystem.

.. _swcdd-iso-26262-mechanisms-for-error-detection:


Dynamic Design on Detail Level
------------------------------

For UTC time flow chart in A core is shown below.

.. image:: ../img/timesync_utctime.drawio.png

.. _swcdd-concurrency-threading-model:

Concurrency / Threading Model
-----------------------------

.. TIP::

    A single threaded model also needs to be documented since there are
    specific techniques (e.g. message queues) that are typically
    implemented to achieve a pseudo-concurrency for single-threaded
    implementations. For multi-threaded scenarios, any concurrency
    issues must be identified and addressed – including any software or
    hardware interrupts that may have direct influence.

This section describes the threading model for the SW components. In
addition, a distinction is shown which threads are started within the
current process space and which processes are started separately (e.g.
via fork, spawn), if any.


======================= ======================= ======================= ==================================================
Thread                  Process space           Started by              Description incl. concurrency issues
======================= ======================= ======================= ==================================================
timesyncThread          sync time loop           main thread             Does not support concurrency
======================= ======================= ======================= ==================================================

.. _swcdd-data-model-view:

Data Model View
---------------

This section describes the used storage mechanism (e.g. SQLite DB,
datapool, …) as well as the concrete files incl. path used by the SW
components. It also describes how data integrity is secured and data can
be set back to factory defaults.

.. _swcdd-storage-mechanism:

Storage Mechanism
~~~~~~~~~~~~~~~~~

This section describes the persistence mechanisms used by the subsystem
incl. the error handling (e.g. incompatible data found).

.. TIP::

    If an already available framework is used (e.g. SQLite DB, datapool,
    …), add a reference and short description to prevent redundant
    documentations. The following table is sufficient if standard
    mechanisms are used. If proprietary mechanisms are implemented, the
    table needs to be replaced by a detailed description. Proprietary
    mechanisms shall only be used, if standard mechanisms cannot be
    used, in which case, the background reason has to be described here.

============================= =================================================
SW Component                  Used Storage Mechanism
============================= =================================================
\                              \
\                              \
============================= =================================================

.. _swcdd-migration-of-data-structures-error-handling:

Migration of Data Structures / Error Handling
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. Tip::

    If a std. storage mechanism is used, add reference to prevent
    redundancy.

When a system is started data structures may be incompatible due to a
file system corruption (bit flips) or structure change (SW update). How
this expected behavior is handled by the storage mechanism is described
here.

.. _swcdd-set-to-delivery-state:

Set to Delivery State
^^^^^^^^^^^^^^^^^^^^^

.. TIP::

    If a standard mechanism is used (e.g. diagLib), add a reference and
    short description to prevent redundant documentations.

While production test several amounts of data will be written. At the
end of production, a “Set to delivery” function is called. This section
describes how the subsystem, or SW component get the trigger of “set to
delivery” and which data will be reset.

.. _swcdd-data-list:

Data List
~~~~~~~~~

Persistent data that is in ownership of the subsystem is listed here.
Some hints how the table below can be filled:

-  **Short description** contains a brief description.
-  **Used persistence mechanism** is a reference to the respective entry
   in section :ref:`swcdd-storage-mechanism`.
-  **Max size** could be a static value or a formula if it is dependent
   on other values defined in the requirements. The **Max size** is a
   prediction at design time and shall be measured after implementation
   to check the correctness (see section
   :ref:`swcdd-computer-resources-critical-and-non-critical`).
-  **When read and written** defines if the data is written on every
   change or e.g. only while shut down, etc.
-  **Default value** explains which values are written during creation
   or Set to Delivery state.
-  **File system rights** are the minimum needed access rights (e.g. for
   concurrent usage).
-  **Deletion while SW update** describes the behavior, when a SW Update
   is executed (e.g. file is deleted during update or not; if not, data
   needs to be converted by owner at next startup if needed).

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Location in flash
     - Short description
     - Used persistence mechanism
       |br| (see :ref:`swcdd-storage-mechanism`)
     - Max Size
     - When read and written?
     - Default value
     - File system rights
     - Deletion while SW update?
       |br| [yes/no]
   * - /opt/app/timesync/bin/Exe_Timesync
     - Bin of TimeSync
     - file
     - 
     - 
     - 
     - -rwxr-xr-x
     - no


.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.13b)

    For safety-related parts, the upper estimation of storage space is mandatory and shall be documented in this
    section. Examples of storage space estimations are the measurement of the subsystem program size and
    non-volatile data.

.. _swcdd-configuration:

Configuration
~~~~~~~~~~~~~

.. TIP::

    If an external documentation is available then add a reference to it
    here. “Configuration Mechanism” describes the used mechanism like
    KDS, runtime detection, registry, build configuration, etc…). If no
    central mechanism like KDS is used, also the location of the
    configuration file shall be mentioned.

This section describes

-  the **configurable features/functions** of the SW components
-  and explains the standard **configuration mechanism** used
-  and the concrete values for configuring the variant.
-  In column **Key/Value range** the key (e.g. address of KDS value) and the possible values are documented.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Configurable feature/functions
     - Configuration mechanism
     - Key / Value range
     - Concrete location
       |br| (Flash, KDS, <file>, …)
   * -
     -
     -
     -

.. _swcdd-computer-resources-critical-and-non-critical:

Computer Resources (critical and non-critical)
----------------------------------------------

.. TIP::

    In this section is a summary of computer resources needs, e.g. Flash (size, data
    throughput and write frequency) and RAM of the subsystem listed.
    It shall refer to the target values and budgeting specified by the SWAD chapter 5 "Computer resources target values"
    and show that the resources are in boundary to the requirements specified in the SWAD.
    If relevant also performance needs and non-critical resources can be mentioned.
    Note:

    -  RAM estimation shall include beside heap and stack also files
       stored in TMP-FS (RAM-Disc).

    For complex subsystems with significant CCR needs, details shall be
    analyzed and documented with help of the separate CCR analysis
    template and referenced here. The CCR template shall be reviewed by
    the SW-PArc. A template can be found here (optional):
    `Ref_CCR_template`_.

This section describes the prediction of the computer resources needs, Flash and RAM of
the Subsystem (table content to be adapted to the resources specified in SWAD chapter 5 "Computer resources target values").

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - SW component
     - CPU
       |br| [% of one ARM 9 core]
     - Flash
       |br| (see Data List)
     - Max RAM
       |br| [MB]
     - GPU Memory
       |br| [MB]
   * - Exe_Timesync
     - 0.0
     - 620064 Bytes
     - 5.125
     - 0

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.13c)

    For safety-related parts, in addition, the upper estimation of communication
    resources is mandatory, e.g. bandwidth of communication channels.

.. _swcdd-iso-26262-time-consideration-for-reaching-safe-states:

[ISO 26262] Time Consideration for Reaching Safe States
-------------------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.13a)

    For safety-related parts, the upper estimation (worst case timing) of the execution times shall be
    documented in this section to decide if safe states are reached by the subsystem in case of failures
    within the fault-tolerant time. Especially execution times concerning critical use cases /
    safety mechanisms must be captured to estimate if e.g. error detection and handling are sufficiently
    performant.

.. _swcdd-install-view:

Install View
------------

.. TIP::

    Files which are created during runtime shall not be mentioned in
    this chapter.

This section describes where the files (executables, libraries, data) of
the SW component are stored in the flash file system or at other
locations.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - File
     - Directory
     - Description
   * - Exe_Timesync
     - /opt/app/timesync/bin
     - A service that provides timesync function

.. _swcdd-security-user-and-groups:

Security User and Groups
------------------------

All needed users and groups to implement the Multi-User-Security-Concept
are listed here.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Process
     - User
     - Needed groups
   * -
     -
     -

.. _swcdd-abnormal-abort-handling:

Abnormal abort handling
-----------------------

.. TIP::

    Describe the use cases and conditions for which calling an abort is
    intended and the last resort. Aborts shall not be used in ‘normal’
    cases where a proper exception handling can be implemented. Do not
    call an abort in case an unexpected value is received and e.g. not
    caught in any switch case path (but default path). Such exits are
    often used during development, but shall never get released and
    shall be limited to debug mode. In release mode a proper error
    handling shall be implemented to react according to the use case in
    progress. Only in case no proper error handling is possible like
    missing resources, communication channels etc. an explicit abort is
    allowed, but an descriptive entry to the error memory is mandatory
    in such cases. Developer shall not make use of an abort mechanism
    except for the conditions described here. Further guidelines can be
    found at `Ref_wiki_abnormal_abort_handling`_.

Required conditions to terminate the process/program abnormally. Usually
caused by std::abort (or std::terminate) in case of an unexpected system
behavior which can’t be handled properly. Also throwing exceptions that
are never caught by intention causes an abnormal abort and shall be
described in this paragraph.

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    In case of functional safety related functionality, it has to be ensured that an abnormal abort always
    brings the system to a safe state. Please provide a link to the safety concept here.
