..
    copyright (c) 2021 - 2022 Robert Bosch GmbH. All rights reserved.


Plugins_CT
==========

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckOverallFileForErrors
    :id: TS_CT_test_LogFiles_CheckOverallFileForErrors
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that the overall traces are free of fatals or errors.

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm2.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm start

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm shutdown

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckOrderOfPluginTraces
    :id: TS_CT_test_LogFiles_CheckOrderOfPluginTraces
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that the plugin traces are in the correct order.

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm2-Short.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        At least 15 plugins/applications are started. 
        All plugins are put into stages setup-installation-activation

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        Before deactivation, at least 15 plugins have been activated at the same time. 
        Now all plugins are put into stages deactivation - deinstallation and shutdown

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckFirstFileForErrors
    :id: TS_CT_test_LogFiles_CheckFirstFileForErrors
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that the first trace file is free of fatals or errors.

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm1.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.
    Note that some exceptions are currently allowed, because of ERR traces which will always come, even if there is no real error


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm start

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm shutdown

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckErrorFile
    :id: TS_CT_test_LogFiles_CheckErrorFile
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that the error file is free of problems, i.e. there are none of these entries found: 'SIGSEGV', 'assert', 'Assert', 'ASSERT'.

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm-err.log).
    Note that this file is only examined, if it exists. If it does not exist, there is nothing to be examined and no error.

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm start (none of the entries 'SIGSEGV', 'assert', 'Assert' or 'ASSERT' found)

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm shutdown (none of the entries 'SIGSEGV', 'assert', 'Assert' or 'ASSERT' found)

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckPluginTracesForWarnings
    :id: TS_CT_test_LogFiles_CheckPluginTracesForWarnings
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that the plugin traces are free of fatals, errors or warnings.
    Note that some exceptions are allowed which cannot be solved easily. Some time in future the exceptions should be removed.

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm2-Short.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm start

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm shutdown

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckErrorFilesForFatals
    :id: TS_CT_test_LogFiles_CheckErrorFilesForFatals
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that traces are free of fatals ('fatal', 'Fatal', 'FATAL').

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm-err.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        logAnalyzer found no fatal traces while rb-dm start

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        logAnalyzer found no fatal traces while rb-dm shutdown

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckPidinFile
    :id: TS_CT_test_LogFiles_CheckPidinFile
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    After calling 'slay rb-dm', call 'pidin | grep rb-dm > /tmp/pidin_rb_dm_after_slay.log'. Validate that the pidin file is existing and empty.' 

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (pidin_rb_dm_after_slay.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. run the test

        **Expected Result:**
        logAnalyzer found no errors while rb-dm shutdown

    2. slay rb-dm and test that rb-dm processes are deleted

        **Expected Result:**
        slay rb-dm has deleted all rb-dm processes

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckTraceFileExistence
    :id: TS_CT_test_LogFiles_CheckTraceFileExistence
    :status: accepted
    :tests: SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_doip, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_coreplugin_props, SC_dia_coreplugin_roe, SC_dia_coreplugin_routines, SC_dia_coreplugin_security, SC_dia_coreplugin_srvhdl_internal, SC_dia_coreplugin_udd, SC_dia_ukernel, SC_dia_vrte_aracom_service_interfaces, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_dcm, SC_dia_vrteadapter_app_state_management, SC_dia_vrteplugin_dem, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_dmconfig

    Test Design
    -----------

    Goal
    ~~~~

    Validate that the trace file is existing at given location.

    Procedure
    ~~~~~~~~~

    Start infrastructure (arapipcd)
    Start rb-dm (Tracelevel Debug)
    Wait for a specified time to let the rb-dm time for complete startup
    Shutdown rb-dm (slay)
    Wait for some seconds to let the rb-dm time for complete shutdown
    Analyze logfile from rb-dm (rb_dm2.log)

    Verification
    ~~~~~~~~~~~~

    Test runs successfully without any errors.


    Test Steps
    ----------

    1. rb-dm startup behavior  - Plugin installation and activation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm start

    2. rb-dm shutdown behavior  - Plugin de-activation and de-installation

        **Expected Result:**
        logAnalyzer found no errors while rb-dm shutdown

.. test_spec:: CT.DIA_LogFileAnalyzer.test_LogFiles::CheckLogForWarnings
    :id: TS_CT_test_LogFiles_CheckLogForWarnings
    :status: accepted
    :tests: SC_dia_vrte_flatcfg, SWS_AUTOSAR_DIAGNOSTICS_EXT_00031


    Test Design
    -----------

    Goal
    ~~~~

    Validate that DM issues warning when event memory has no DTC

    Procedure
    ~~~~~~~~~

    Configure event memory which has no DTC.
    Execute DM and check if the log contains the warning or not

    Verification
    ~~~~~~~~~~~~

    find the warning message in rb_dm2.log


    Test Steps
    ----------

    1. Execute DM with configuration contains event memory without any DTC

        **Expected Result:**
        DM starts with logging a warning for event memory without DTC

    2. Check if log contains the warning or not

        **Expected Result:**
        logAnalyzer found a warning related to event memory without DTC while rb-dm start
