#######
How-Tos
#######

Use LOG DSLs To Generate FlatCfg Configuration
==============================================

log-cfg-adaptor package provides LOG DSLs, LOG_MACHINE.ecucfgdsl, and LOG_SWCL.ecucfgdsl.

#. LOG_MACHINE.ecucfgdsl

   * This file contains machine configuration consumed by DLT Daemon
   * Filename format: dltd__<machine_name>_flatcfg.json

#. LOG_SWCL.ecucfgdsl

   * This file contains software cluster-related configuration consumed by DLT Daemon & individual Adaptive Application
   * Filename format for DLT Daemon: log_dltd_<swcl_name>_flatcfg.json
   * Filename format for Adaptive Adaptive: log_<process_name>_<swcl_name>_flatcfg.json

Configuration for a Dummy Adaptive Application
----------------------------------------------
Consider a Dummy Application configured with logging that requires DLT Daemon to run in the background.
DLT Daemon & Adaptive Application shall be provided with sufficient configuration.

The below commands are used to generate the flatcfg bin files required to run DLT Daemon & Adaptive Application,

.. code-block:: bash
   :linenos:

   source activate.sh
   VRTE_FS="${VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs"

   : '
   - generates flatbuffers with machine DSL

    <path_to_root_arxml_folder> = arxml_root/
    <output_folder> = _gen/
    <machine_name> = FlexibleSafety

   - Outputs:
     * <path> : <filename>
     * _gen/ : dltd_flatcfg.fbs
     * _gen/flexiblesafety/ : dltd__FlexibleSafety_flatcfg.json

   Example: $VRTE_FS -v -b <path_to_root_arxml_folder> -fp "**.arxml" flatc -b -dsl <dsl_file> -o <output_folder>
   '
   $VRTE_FS -v -b arxml_root/ -fp "**.arxml" flatc -b -dsl ${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_MACHINE.ecucfgdsl -o _gen/

   : '
   - generates flatbuffers with cluster dsl,

   <swcl_name> = swcl
   <process_name> = DummyApplication

   - Outputs:
     * _gen/ : log_flatcfg.fbs
     * _gen/swcl/ : log_dltd__swcl_flatcfg.json
     * _gen/swcl/ : log_dummyapplication__swcl_flatcfg.json

   Example: $VRTE_FS -v -b <path_to_root_arxml_folder> -fp "**.arxml" flatc -b -dsl <dsl_file> -o <output_folder>
   '
   $VRTE_FS -v -b arxml_root/ -fp "**.arxml" flatc -b -dsl ${LOG_CFG_ADAPTOR_DSL_DIR}/LOG_SWCL.ecucfgdsl -o _gen/

After generating the flatcfg bin files, the below commands can be used to run DLT Daemon & Adaptive Application

.. warning::
    Due to ASIL related tool-qualification, usage of the OSS flatc compiler and by extension json files as input to
    generate the flatbuffers configuration is no longer permitted - only arxml files are intended to be the input

.. code-block:: bash
   :linenos:

   :'
   dltd_config
   ├── dltd__FlexibleSafety_flatcfg.bin
   └── log_dltd__swcl_flatcfg.bin

   app_config
   ├── log_dummyapplication__swcl_flatcfg.bin
   '
   # start DLT Daemon
   export ECUCFG_ENV_VAR_ROOTFOLDER=_gen/dltd_config
   <path_to_dltd>/rb-dltd 2> /tmp/dltd-err.log > /tmp/dltd.log

   # run DummyApplication
   export ECUCFG_ENV_VAR_ROOTFOLDER=_gen/app_config
   <path_to_dummy_app>/DummyApplication

.. note::

   The procedure to generate configuration & run DLT Daemon is same even if multiple software clusters are defined.
   For example, if three software clusters swclA, swclB & swclB are defined, the following files are consumed by DLT Daemon:

   - dltd__FlexibleSafety_flatcfg.bin
   - log_dltd__swcla_flatcfg.bin
   - log_dltd__swclb_flatcfg.bin
   - log_dltd__swclc_flatcfg.bin

   All these files should be available in the `${ECUCFG_ENV_VAR_ROOTFOLDER}` folder
