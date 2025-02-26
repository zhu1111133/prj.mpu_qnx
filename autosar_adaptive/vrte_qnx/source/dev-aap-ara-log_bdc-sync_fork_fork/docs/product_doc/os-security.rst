.. _os-sec_considerations:

***********
OS Security
***********

Developer Hints
===============

List of Binaries
----------------

.. list-table::
   :widths: 50 50
   :header-rows: 1

   * - Component
     - List of binaries
   * - ara-log
     - :need:`SB_LOG-FRAMEWORK-CORE`, :need:`SB_LOG-FRAMEWORK-IF`
   * - DLT
     - :need:`SB_LOG-DLT-DAEMON`, :need:`SB_LOG-DLT-QNXSYSTEM`, :need:`SB_LOG-DLT-LIB`

Resources accessed by Applications
----------------------------------

.. list-table::
   :widths: 30 40 20
   :header-rows: 1

   * - Resource
     - Location
     - Permission
   * - librb-aralog-if.so
     - /opt/vrte/lib/
     - read
   * - log message FIFO (dlt)
     - /tmp/dlt
     - write
   * - app control FIFO (dlt<pid>)
     - /tmp/dlt<app_id>
     - read
   * - flatcfg bin file (log_<proc_name>_<swcl_name>_flatcfg.bin)
     - set by the user in their execution manifest (ECUCFG_ENV_VAR_ROOTFOLDER)
     - read

Resources accessed by Daemon
----------------------------

.. list-table::
   :widths: 30 30 40
   :header-rows: 1

   * - Resource
     - Location
     - Permission
   * - log message FIFO (dlt)
     - /tmp/dlt
     - create, read
   * - app control FIFO (dlt<pid>)
     - /tmp/dlt<pid>
     - write
   * - flatcfg bin file (log_<proc_name>_<swcl_name>_flatcfg.bin)
     - set by the execution manifest (ECUCFG_ENV_VAR_ROOTFOLDER)
     - read
   * - conf files
     - /opt/vrte/dev-aap-dlt/etc
     - read
   * - control socket (unix domain socket)
     - /tmp/dlt-ctrl.sock
     - create, read (DISABLED BY DEFAULT VIA BUILD SWITCH)
   * - file logging
     - path configurable using platform deployment manifest arxml, LogAndTraceInstantiation::DltSink::path
     - write
   * - dlt viewer network socket
     - Host Port = 3490, Guest port (via forwarding) = 3500
     - write

Permission Model
----------------

    .. uml:: images/diagrams/log.plantuml

FHS Permissions
---------------

- ``/tmp`` shall have global permissions i.e. "0777".
- Log Message FIFO (``/tmp/dlt``)

  - This permission is defined as "0620".
  - The Log Message FIFO is created by :need:`SB_LOG-DLT-DAEMON`, and user applications of the LOG service write their
    messages into it.

- Application Control FIFO (``/tmp/dlt<PID-of-UserProcess>``)

  - This permission is defined as "0420".
  - The Application Control FIFO is created by the :need:`SB_LOG-FRAMEWORK-CORE` library inside the user application
    context, from which it reads user messages written by :need:`SB_LOG-DLT-DAEMON`.

- Application Control FIFO (``/tmp/dlt<PID-of-UserProcess>``) created inside :need:`SB_LOG-DLT-QNXSYSTEM`

  - This permission is defined as "0600".
  - The Application Control FIFO is created by the :need:`SB_LOG-DLT-LIB` library inside the :need:`SB_LOG-DLT-QNXSYSTEM`
    process context, from which it reads control messages written by :need:`SB_LOG-DLT-DAEMON`.

Generated Security Policy
-------------------------

The way to obtain the security policy is to run the daemon or application using the ``on`` command on the QNX BSP image with secpolgenerate enabled.

An example command is shown below.
Argument with ``-T`` is the type specified to the process. ``on`` command starts the daemon with the type. The process is described with the type in security policy.

- DLT Daemon

  ``/bin/on -T dltd_t /opt/vrte/dev-aap-dlt/bin/rb-dltd <argument>``

- dlt-qnx-system

  ``/bin/on -T dltsystem_t /opt/vrte/dev-aap-dlt/bin/dlt-qnx-system``

- Application

  ``/bin/on -T <app_t> <Application path> <argument of application>``

Security policy is created at ``/dev/secpolgenerate/``.

.. warning::
  These commands doesn't specify the UID/GID to boot the process. If you want to get the generated security policy for non-root. Please specify the UID/GID with `-u` option.


Integrator Hints
================

- Users of the LOG service shall be put under the groups of DLT Daemon (:need:`SB_LOG-DLT-DAEMON` process)
- ``/tmp`` shall have global permissions i.e. "0777".
- Filesystem permissions required for Remote Logging:

    - DLT Daemon stores log files on the filesystem to the path configured via execution manifest arxml/flatcfg files.
    - That directory path must be created with the proper write permissions before DLT Daemon is started.

- For example, if DLT Daemon boots with the following settings: ``on -u 2002:2002,500 /opt/vrte/dev-aap-dlt/bin/rb-dltd``,
  the directory where DLT Daemon puts the log file should be set with RW permission as following:

.. code-block:: console

    # ls -ld /tmp/FileLogging_BT/
    drwxrwxrwx   2 root      root           4096 Sep 26 05:24 /tmp/FileLogging_BT/
    # ls -ld /tmp/FileLogging_BT/
    drwxr-sr-x   2 2002      root           4096 Sep 26 05:25 /tmp/FileLogging_BT/

An example test configuration is provided below, for reference:

.. list-table::
   :widths: 20 10 10 10 10 10 20
   :header-rows: 1

   * - Process Name
     - UID
     - GID
     - EUID
     - EGID
     - SUID
     - SGID, GroupList
   * - :need:`SB_LOG-DLT-DAEMON` process
     - 2002
     - 2002
     - 2002
     - 2002
     - 2002
     - 2002, 500, 2006
   * - :need:`SB_LOG-DLT-QNXSYSTEM` process
     - 2002
     - 2002
     - 2002
     - 2002
     - 2002
     - 2002, 500, 2006, 1000
   * - Test Application
     - 5010
     - 5010
     - 5010
     - 5010
     - 5010
     - 5010, 2002, 500

Security Governance
-------------------

.. warning::
  This is just a sample security governance snippet, does not contain actual UID/GID numbers as they are subject to change,
  do not copy and paste!

.. code-block:: yaml

    components:
      - name: log-dlt-daemon      # Name of the system item aka the folder in install/aka the component conan package name
        entities:
          - path: dev-aap-dlt
            type: dir
            security-attributes:
                uid: "rb-dltd UID"
                gid: "rb-dltd GID"
                mode: 500       # No group permissions, this is private to the package
            child-security-attributes-default:
                uid: "rb-dltd UID"
                gid: "rb-dltd GID"
                mode-file: 400  # all files within should have minimal read access by default
                mode-dir: 500
                mode-exec: 500

Security Policy
---------------

- :need:`SB_LOG-DLT-DAEMON` process shall have abilities: ``prot_exec``, ``map_fixed``, ``pgrp``, ``channel_connect``.

    - ``prot_exec`` and ``map_fixed`` abilities are needed to load shared libraries.
    - ``pgrp`` and ``channel_connect:<type for ExM>`` abilities are needed to communicate with EXM.

- :need:`SB_LOG-DLT-QNXSYSTEM` process shall have abilities: ``prot_exec``, ``map_fixed``.

    - ``prot_exec`` and ``map_fixed`` abilities are needed to load shared libraries.
    - ``pgrp`` ability is needed for process management.

- xAAP middleware or any ARA application that use LT library process shall have abilities: ``prot_exec``, ``map_fixed``.

    - ``prot_exec`` and ``map_fixed`` abilities are needed to load shared libraries.
