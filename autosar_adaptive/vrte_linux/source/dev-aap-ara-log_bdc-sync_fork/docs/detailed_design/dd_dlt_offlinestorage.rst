DLT Daemon Offline LogStorage Configuration
===========================================

Setup LogStorage Configuration for DLT Daemon
---------------------------------------------

DLT Daemon reads configuration values from the flatcfg bin file to set up DLT Offline LogStorage parameters.

1. DLT Daemon reads the `DLT_OFFLINE_LOGSTORAGE_CONFIG_FILE_NAME` (`dlt_logstorage.conf`) file to reads the
   filter keys/values and stores them in the hash map.
    - on failure: flatcfg config values are read
    - on success: flatcfg config values will override the initial config values
2. DLT Daemon uses config-adaptor to load the flatcfg bin file
    - on failure: FileLogging will not be supported
3. With flatcfg, each application can have multiple LogSink elements where each element has a separate log_category,
   vrte_sync_behavior, vrte_max_no_files, dls_default_log_threshold etc.
    - DLT Daemon groups LogSink per Apid-Ctid. It uses internal `DltLogCfgLogSinkFile` to group all the LogSink parameters for each Apid-Ctid pair.
    - DLT Daemon maintains the list of LogSinks which are configured with the `FILE` category.
    - For each LogSink, the DLT Daemon checks if an Apid-Ctid pair exists already. If the LogSink doesn't exist.
      It adds LogSink (if the category is set to `FILE`) to the list if it is not added
    - If the LogSink exists for an Apid-Ctid pair and the category is `CONSOLE`/`NETWORK`, DLT Daemon performs a logical `OR` operation on `log_category`.

    .. note:: When multiple LogSinks are defined for an Apid-Ctid, DLT Daemon only reads the LogSink parameters category set to `FILE`.
    - If the LogSink exists for an Apid-Ctid pair and the category is FILE (i.e, when there are multiple LogSinks exist in which each sink is configured
      with FILE category) DLT Daemon takes the largest value of `vrte_sync_behavior`, `vrte_max_no_files`, `dls_default_log_threshold` and performs
      logical `OR` operation for `log_category`, and `vrte_sync_behavior`.
4. For each `DltLogCfgLogSinkFile` created per Apid-Ctid pair, DLT Daemon updates the DLT Offline LogStorage parameters.


Architecture View
-----------------

.. image:: images/offline_logstorage.png
   :width: 1200
