.. _runtime_control-reference-label:

***************
Runtime control
***************

The runtime control considers functionalities via which the behavior of the STM executable can be controlled while it is running.

---------------------
Environment Variables
---------------------

There are several environment variables that can or have to be set :

* `LOAD_STM_PLUGINS_PATH` (optional)
  Absolute path to the directory in which the STM plugins are located. If not set "/opt/vrte/stm-aap-state-manager/lib" will be used.
* `STM_LOG_TO_STDOUT` (optional)
  STM will redirect trace messages to stdout.
* `ECUCFG_ENV_VAR_ROOTFOLDER` (mandatory)
  This variable must be set in the ExecutionManifest from the STM daemon in order to define where is located the STM project specific configuration (Flatbuffers).
* `QNX_HOST` (optional)
  If given, then the path <QNX_HOST>/usr/bin/x86_64-pc-nto-qnx7.1.0-addr2line is used; otherwise ~/qnx710/host/linux/x86_64/usr/bin/x86_64-pc-nto-qnx7.1.0-addr2line

----

Click :ref:`here<build-reference-label>` to continue with the next chapter **Build**.
