..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

####################################
Delivery Notes Diagnostic Management
####################################

The below table shows an overview of the UDS services.

.. csv-table:: Table Showing Supported UDS Services and Sub-Functions
   :header: "SID", "UDS Service", "Subfunction", "Supported by AUTOSAR", "Supported by VRTE", "Interface", "Notes"
   :widths: 10, 10, 10, 10, 10, 10, 20

   0x10,Diagnostic Session Control,Session Type,R19-11 and ff,Yes,port interface Conversation,
   0x11,ECU Reset,Reset Type,R19-11 and ff,Yes,AR port interface EcuResetRequest,"positive response is provided before the reset.
   So far supported subfunctions: hardReset, keyOffOnReset and softReset"
   0x27,Security Access,Seed/Key,R19-11 and ff,Yes,"Conversation &
   SecurityAccess
   ",no support on securityAccessDataRecord
   0x28,Communication Control,controlType,R19-11 and ff,Yes,"GenericUDSService","The ControlTypes 0x00..0x03 are accepted"
   0x29,Authentication,0x00,R21-11 and ff,Yes ,-,
   ,,0x01,R21-11 and ff,Yes ,ara::diag::Authentication,
   ,,0x02,R21-11 and ff,Yes ,ara::diag::Authentication,
   ,,0x03,R21-11 and ff,Yes ,ara::diag::Authentication,
   ,,0x04,R21-11 and ff,Yes ,ara::diag::Authentication,
   ,,0x08,R21-11 and ff,Yes ,,
   0x3E,Tester Present,zeroSubFunction,R19-11 and ff,Yes,none,
   0x83,Access Timing Parameters,-,No,-,-,Excluded by AUTOSAR
   0x84,Secured Data Transmission,None,No,-,-,Excluded by AUTOSAR
   0x85,Control DTC Settings,On/Off,R19-11 and ff,Yes,not yet provided: port interface DTCInformation with ControlDtcStatusType type info,"The UDS Service is functional.
   DTCSettingControlOptionRecord is not supported. Application can't read the ControlDTCStatus information as the DTCInformation interface not yet provides the info on ControlDTCStatus."
   0x86,Response On Event,0x00,R19-11 and ff,Yes,-,Redesign according to the simplification of ROE in ISO 14229-1:2020 is given in AUTOSAR R21-11
   ,,0x03,R19-11 and ff,Yes,-,
   ,,0x05,R19-11 and ff,Yes,-,
   ,,0x06,R19-11 and ff,Yes,-,
   0x87,Link Control,-,No,-,-,Excluded by AUTOSAR
   Data Transmission,,,,,,
   0x22,Read Data By Identifier,None,R19-11 and ff,Yes,"GenericDataIdentifier &
   TypedDataIdentifier",
   0x23,Read Memory By Address,None,No,-,-,Excluded by AUTOSAR
   0x24,Read Scaling Data By Identifier,None,No,-,-,Excluded by AUTOSAR
   0x2A,Read Data By Identifier Periodic,None,R20-11 and ff,Not scheduled yet,-,
   0x2C,Dynamically Define Data Identifier,-,R20-11 and ff,Not scheduled yet,-,
   0x2E,Write Data By Identifier,None,R19-11 and ff,Yes,"GenericDataIdentifier &
   TypedDataIdentifier
   ",
   0x3D,Write Memory By Address,None,No,-,-,Excluded by AUTOSAR
   Stored Data Transmission,,,,,,
   0x14,Clear Diagnostic Information,None,R19-11 and ff,Yes,-,currently only support given for groupOfDTC = All Groups (all DTCs)
   0x19,Read DTC Information,0x1,R19-11 and ff,Yes,-,
   ,,0x2,R19-11 and ff,Yes,-,
   ,,0x3,R22-11 and ff,Yes,-,
   ,,0x4,R19-11 and ff,Yes,-,
   ,,0x5,No,-,-,OBD/WWH OBD is not supported by AUTOSAR
   ,,0x6,R19-11 and ff,Yes,-,
   ,,0x7,R19-11 and ff,Not scheduled yet,-,
   ,,0x8,No,-,-,Excluded by AUTOSAR
   ,,0x9,No,-,-,Excluded by AUTOSAR
   ,,0xA,R20-11 and ff,Yes,-,
   ,,0xB,No,-,-,Excluded by AUTOSAR
   ,,0xC,No,-,-,Excluded by AUTOSAR
   ,,0xD,No,-,-,Excluded by AUTOSAR
   ,,0xE,No,-,-,Excluded by AUTOSAR
   ,,0xF,No,-,-,UDS Mirror not supported by AUTOSAR
   ,,0x10,No,-,-,UDS Mirror not supported by AUTOSAR
   ,,0x11,No,-,-,UDS Mirror not supported by AUTOSAR
   ,,0x12,No,-,-,OBD/WWH OBD is not supported by AUTOSAR
   ,,0x13,No,-,-,Excluded by AUTOSAR
   ,,0x14,R19-11 and ff,Yes,-,
   ,,0x15,No,-,-,Excluded by AUTOSAR
   ,,0x16,No,-,-,Excluded by AUTOSAR
   ,,0x17,R19-11 and ff,Yes,-,
   ,,0x18,R19-11 and ff,Yes,-,
   ,,0x19,R19-11 and ff,scheduled for Release 25-01,-,
   ,,0x42,No,-,-,OBD/WWH OBD is not supported by AUTOSAR
   ,,0x55,No,-,-,OBD/WWH OBD is not supported by AUTOSAR
   Input / Output Control,,,,,,
   0x2F,Input Output Control By Identifier,None,No,-,-,Excluded by AUTOSAR
   Remote Activation of Routine,,,,,,
   0x31,Routine Control,Start,R19-11 and ff,Yes,"GenericRoutine &
   TypedRoutine
   ",
   ,,Stop,,,,
   ,,Results,,,,
   Upload / Download,,,,,,
   0x34,Request Download,None,R19-11 and ff,Yes,GenericUDSService,Request transfer from client to server. Implemented using GenericUDSService
   0x35,Request Upload,None,R19-11 and ff,No,GenericUDSService,Request transfer from server to client.
   0x36,Transfer Data,None,R19-11 and ff,Yes,GenericUDSService,"Data transmission (upload&download;  direction set by previous ""Request Download"" or ""Upload Request""). ."
   0x37,Request Transfer Exit,None,R19-11 and ff,Yes,GenericUDSService,Finalize data transmission.
   0x38,Request File Transfer,None,R22-11,Yes,GenericUDSService
   -, Custom Service,None,R21-11,Yes,GenericUDSService,Support for custom services according to AUTOSAR


***************
Release 13.1.2
***************

New features
------------

- DSL adapted to support 19,14,85 configured with DiagnosticServiceGenericMapping to application.
- rb-dm should give notification to app layer when receive functional address request UDS service 3e80
- DoIP Stack Priority Control

Feature extensions
------------------

- 

Quality improvements
--------------------

-

Defect fix
----------

- Fixed DoIP uses invalid IP Address for Vehicle Announcement Messages.
- Fixed not sending RST message to socket closure for Alive Checkout Timeout response.
- Fixed rbdm size increased to 2MB.
- Fixed conversation remains busy after maximum number of busy responses (NRC 0x78).
- Fixed rb-dm responds 30 NRCs for a 500ms sleep in Appln and then doesnt respond to any new requests.

***************
Release 13.1.1
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

-  add safety option to conan recipe

Defect fix
----------

-

Documentation Status
--------------------

-

***************
Release 13.1.0
***************

New features
------------

- GetFaultDetectionCounter and GetDebouncingStatus APIs are enabled in non safety-critical context.

Feature extensions
------------------

- Provide Fault Detection Counter as internal data element for ExtendedDataRecord.
- Service ReadDTCInformation (0x19): Added support for subfunction reportDTCFaultDetectionCounter (0x14).

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Removed usage of nanosleep and usleep function.

Defect fix
----------

-

Documentation Status
--------------------

- Configuration and Integration: Remove "Configuration with Json file" chapter, add "Migration of configuration with Json file" chapter.
- Configuration of ara::com connection thread pool size for safety relevant applications chaper added to Application Usage documentation.


***************
Release 13.0.3
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Fix issue in CommunicationDeployment.java script for generation of operation cycle ports.

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 13.0.2
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Fix UTs for Yocto Kirkstone.

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 13.0.1
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- The identification of the request type (physical or functional) has to be configured.
  The configured address range for functional addressing must be set to a range inside 0xE000 - 0xEFFF, the allowed physical address must be outside this range.
  Only one physical address must be considered. These ranges correspond to ISO 13400-2:2012. No other configuration is possible so far.
  It is foreseen to allow the customer to choose physical and functional requests independently of this ISO definition in one of the next SW releases.
  Additionally to REQUEST-TYPE also END-ADDRESS has to be configured in the DO-IP-REQUEST-CONFIGURATION.
  Currently, it is required that END-ADDRESS equals START-ADDRESS, because our DoIP-SW is not yet capable of handling address ranges.
  It is foreseen to allow ranges in one of the next SW releases.
- Moved M2M script "CommunicationDeployment.java" to "share/CommunicationDeployment/src/xAAP/diag".

Quality improvements
--------------------

-

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 13.0.0
**************

New features
------------

- Migration of configuration in dm_config.json to ARXML. Diagnostic manager is now completely configured via ARXML.

Feature extensions
------------------

-

End User Impact
---------------

- Configuration previously done in dm_config.json must now be done via ARXML.
- Multiple client handling previously configured via networkInterfaces.maxTesterConnections is now cofigured with the SDG SoftwareClusterDiagnosticProps.maxConversations.
- The identification of the request type (physical or functional) has to be configured. The configured address range for functional addressing must be set to a range inside 0xE000 - 0xEFFF. No other configuration is possible so far.

Quality improvements
--------------------

-

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 12.0.4
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Update to new swe template version (10.2.0).

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 12.0.3
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Update to new variant config version (2.19.0).

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 12.0.2
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Provided dia-diagnostic-manager-rb_diag-interfaces-deployment.arxml file as cmake variable.
- Fixed invalid instantiation of Authentication skeleton.

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 12.0.1
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Removed workaround for split SDG.

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 12.0.0
**************

New features
------------

- Switched for UDS services from ara::com Implicit IPC to Explicit IPC.
- A request from a diagnostic client is refused with NACK 0x08 in case a previous request of the same diagnostic client is still in operation.

Feature extensions
------------------

-

End User Impact
---------------

- The Java script "CommunicationDeployment.java" provided in the Conan package must be run prior to the creation of the flatbuffers configuration, see section :ref:`sect:config_gen`.
- EcuCfg flatbuffers files generation using vrte_fs cli tool has been simplified, see "EcuCfg flatbuffers files generation" section from :ref:`sect:diag_adaptiveeditor_integration`.

Quality improvements
--------------------

- Removed race condition for asynchronous routines on session change.

Defect fix
----------

- Fixed DiagnosticSession update on wrong Conversation object when multiple testers are used.
- Fixed Monitor re-enabled on operation cycle restart.

Documentation Status
--------------------

- Documentation has been updated to reflect the changes in the configuration generation process, see "End User Impact" above.


***************
Release 11.10.3
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Update to core-types 4.1.1

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 11.10.2
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Update to core-types 4.0.0

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 11.10.1
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Disabled Configuration_CT temporarily to fix CT issue.

Defect fix
----------

-

Documentation Status
--------------------

-


***************
Release 11.10.0
***************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Updated to new versions of dependencies.
- Test stability improvements.
- Product documentation structure aligned with process work instructions.

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 11.9.2
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Update DmConfig.fbs ServerTable to fix incompatibility.

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 11.9.1
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Infrastructure: Update to variant data package version 2.18.0 (no software change).

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 11.9.0
**************

New features
------------

-

Feature extensions
------------------

- Provide VIN handling with dynamic VIN (besides static VIN configured in dm_config.json), which allows application to modify the value of the VIN.

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Removed linker flags which are not qualified for safety critical applications on QNX from the :need:`SB_rb_diag`.

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 11.8.0
**************

New features
------------

-

Feature extensions
------------------

- Provide Occurrence Counter as internal data element for ExtendedDataRecord.
- Provide Counter Based Debouncing as Diagnostic Event Debouncing.
- Support usage of dynamic access list for authentication checks.

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

-

Defect fix
----------

- Fix provision of internal data element for ExtendedData in case the ExtendedData consist only of internal data elements.

Documentation Status
--------------------

- HowTo Document: Added example of setting dynamic access list on a diagnostic client.


**************
Release 11.7.1
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Updated to major versions of dependencies (exm-executionclient-lib).

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 11.7.0
**************

New features
------------

-

Feature extensions
------------------

- The start of the DoIP server plugin is delayed to the moment, when the DM notifies kRunning to EXM. The benefit of this change is, that after a diagnostic client established connection to the DM, that then the UDS requests are processed without waiting time.
  As the start of the DoIP server plugin is delayed, sending of the Vehicle Announcement message is also delayed.

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Improve error message when DiagnosticEvent not assigned to a DiagnosticOperationCycle.

Defect fix
----------

- Fix UDS requests not blocked completely after positive response of a ecu reset request.

Documentation Status
--------------------

-


**************
Release 11.6.0
**************

New features
------------

- Support for NRC 0x94 added, which can now be returned from an application.

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

-

Defect fix
----------

-

Documentation Status
--------------------

- HowTo Document: Added example for RequestFileTransfer (0x38) and TransferData(0x36) service.


**************
Release 11.5.1
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Updated to new minor versions of com-communication-manager (fixed ara::com::InstanceIdentifier usage)

Defect fix
----------

-

Documentation Status
--------------------

-


**************
Release 11.5.0
**************

New features
------------

-

Feature extensions
------------------

-

End User Impact
---------------

- No impact on end user, i.e. no migration steps needed for the update to this version.

Quality improvements
--------------------

- Configuration is validated while generating the daemon configuration.

Defect fix
----------

- Fix Error messages logged when using ara::diag::Monitor or ara::diag::Condition interface

Documentation Status
--------------------

-


**************
Release 11.4.2
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Infrastructure: Update to variant data package version 2.17.0 (no software change).


Defect fix
----------

-


**************
Release 11.4.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-


Defect fix
----------

- Fix unexpected termination of rb-dm.
  Invalid instance identifier was used leading to an ara::com exception.


**************
Release 11.4.0
**************

New features
------------

- Immediate storage of event-related data at first occurrence (enabled by DEXT parameter DiagnosticExtract::Dem::DiagnosticTroubleCode::immediateNvDataStorage).

Feature extensions
------------------
- Provide Aging Counter as internal data element for ExtendedDataRecord.
- Allow parallel processing of multiple clients in default session.

- Stop active asynchronous routines automatically on session change.
  In case of diagnostic session change, asynchronous routines which are currently active will be stopped automatically
  when the routine is not supported in the new session or a security access permission is configured.

- Automatically re-enable ControlDTCSetting on session change.
  In case of diagnostic session change to default session, ControlDTCSetting will be re-enabled again, when it was
  disabled in the previous session.
  In case of diagnostic session change to non-default session, ControlDTCSetting will be re-enabled again, when it was disabled in
  the previous session and the following condition is fulfilled:
  The new session does not support the service ControlDTCSetting or security access permission is configured.

Quality improvements
--------------------

-

Defect fix
----------

- Fix validator for SubFunctionNotSupported for RoutineControl.
  Some combinations in the configuration were not detected correctly and the NRC 0x12 was not sent in case that the requested RoutineType was not supported.


**************
Release 11.3.0
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Updated to major versions of dependencies (com-communication-manager).

Defect fix
----------

-


**************
Release 11.2.0
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Replaced ExtendedData and SnapShotData collection strategies (this removes previous limitations)

Defect fix
----------

-


**************
Release 11.1.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Update to azure-template version 8.0.4.
- Fixed doc build.

Defect fix
----------

-


**************
Release 11.1.0
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Fixing session switch to default session in case tester performs a hard disconnect.


**************
Release 11.0.2
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Update to core-types 3.0

Defect fix
----------

-


**************
Release 11.0.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Test stability improvements.

Defect fix
----------

-


**************
Release 11.0.0
**************

New features
------------

-

Feature extensions
------------------

- Configuration of Access Permission Levels for Routines Identifiers on subfunction level (not on RID any more).

Quality improvements
--------------------

- Rename `TcpMaxRequestSize` to `TcpMaxMessageSize` in DoIpConfig to configure maximum buffer size for both request and response messages.

Defect fix
----------

- Usage of default value for VIN in case it is not configured in DM config json file.


**************
Release 10.5.3
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- SCA error fixes

Defect fix
----------

-


**************
Release 10.5.2
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Fix NRC handling for TesterPresent Service according to ISO 14229-1 specification


**************
Release 10.5.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Check for memory ID when notifying initMonitor


**************
Release 10.5.0
**************

New features
------------

- Support of UDS Service Authentication (0x29)
   - Support of Authentication subfunctions (0x00, 0x01, 0x02, 0x03, 0x04 and 0x08)
   - Support of ara::diag APIs to set authentication roles on a client
   - Support of authentication configuration (roles) and access permission levels with authentication roles
   - User documentation of authentication with example application

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Fix Oem Specific Bytes not received from DM when they are enabled in Routing Activation request.


**************
Release 10.4.2
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Rollback to azure-template version 7.1.1.

Defect fix
----------

-


**************
Release 10.4.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Updated to major versions of dependencies.

Defect fix
----------

-


**************
Release 10.4.0
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Various quality improvements.

Defect fix
----------

-


**************
Release 10.3.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Downgrade dependency to per-lib to 6.x.


**************
Release 10.3.0
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Removed test software from productive code.

Defect fix
----------

- Removed hard coded configuration of Read DTC service.
- Fix UDS response not received from DM when new connection is accepted after no Alive Check response from first connection.


**************
Release 10.2.0
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Fix UDS requests not being processed in case rb-dm is restarted without restarting applications.
- Service 0x19 with subfubction 0x18 to return NRC13 when Req with wrong length is send and suppressPosRspMsgIndicationBit is set.
- Fix the returned Max Data Size (MDS) parameter in DoIP entity status response.
- Fix issue in Routine Control(0x31) request with wrong length doesnt return NRC13 when SPR bit is set.
- Fix issue: Return 0x00 as routing activation response code, if the source address is unknown.


**************
Release 10.1.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Infrastructure: Update to pipeline template bugfix version (no software change).

Defect fix
----------

-


**************
Release 10.1.0
**************

New features
------------

-

Feature extensions
------------------

- Support trigger value TestFailedThisOperationCycle for the configuration element DiagnosticFreezeFrame.trigger. In this case the SnapShotData is collected, when the testFailedThisOperationCycle bit of the DTC status is set.

Quality improvements
--------------------

- Extend the timeout for ara::diag::DTCInformation::Clear() to 60 seconds.
- Documentation on usage of ara::diag API in safety critical applications added.
- Properly handle configured P2 server timing parameters if set to 0.

Defect fix
----------

-


**************
Release 10.0.1
**************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Scale to number of available cores in bt_setup for more stability.

Defect fix
----------

-


**************
Release 10.0.0
**************

New features
------------

-

Feature extensions
------------------

- Service 0x27 - Security Access
   - store the failed attempts counter in the non-volatile memory
   - start the blocking timer for a security level on Power Up whenever the failed attempts counter is greater than the threshold value or the configured delay time on boot is valid.

Quality improvements
--------------------

- Temporarily removed ara::diag::Event::GetFaultDetectionCounter and ara::diag::Event::GetDebouncingStatus interfaces until these methods are ASIL-B ready.

Defect fix
----------

- Return value of ara::diag::MetaInfo::GetValue() points to freed memory
- Fix handling sending vehicle announcement responses (for value smaller than 2)
- Fix to rectify the issue of Validation interface being invoked when DM switches internally to default session after S3 timeout
- Fix to rectify the issue of Validation interface being invoked twice for Routine Control 0x31 request.
- Only forward startOfReception to the conversation, if it has the same TesterAddress as the received message
- Fix default session id handling for DiagnosticSessionControl (0x10) service. As specified in the ISO 14229 we use 0x01 as sub-function parameter for default session.
- Only set the ``ara::diag::EcuResetRequest::RequestReset()`` parameter ``id`` if the ``resetType`` is ``kCustomReset``.
- Register for operation cycle state changes after monitor is fully offered to receive the initMonitor callback.


*************
Release 9.1.2
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Fixed binary test test_OperationCycle_Callbacks.

Defect fix
----------

-


*************
Release 9.1.1
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Fixed endianess issue in DoIP stack and updated DoIP binary test results.

- Added sleeps to certain binary tests for more stability.

- Fixed vrte_fs constraint VRTE_AS_161 issue with persistency.

Defect fix
----------

-


*************
Release 9.1.0
*************

New features
------------

- Provide the functionality of Enable Conditions.

- Provide the functionality of Aging.

Feature extensions
------------------

- Diagnostic DTCInformation interface

   - application is now enabled to use ara::diag:DTCInformation::Clear() for clearing the fault memory.

Quality improvements
--------------------

-

Defect fix
----------

- Timer changed from `CLOCK_REALTIME` to `CLOCK_MONOTONIC` -> independent of system time changes (ntp or changing timezone)


*************
Release 9.0.1
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Fix build and test issues due to new version of vrte_fs and ara::per.

   - Remove ProcessToMachineMappings. The new vrte_fs was raising an error because the machine is not defined.

   - Link ara::per the modern way.

Defect fix
----------

-


*************
Release 9.0.0
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Example application provided as part of conan package.
- In DoIpConfig remove entries: `AuthenticationRequired` and `Confirmation_Required`.
- In DoIpConfig renaming of the remaining variable names (CamelCase style): `UDS` -> `Uds`
- In DoIpConfig fix wrong usage of `TargetSa`

   - In section `TesterSaToRouteNumber`

      - `TargetSa` -> `TesterSa`

   - In section `TesterSaToTesterCfg`

      - `TargetSa` -> `TesterSa`

Defect fix
----------

- fix sticking DM in non-default session after max number of busy responses was reached before

- fix segmentation fault during rb-dm starting up in case Aging element is not configured in DTC_props


*************
Release 8.0.0
*************

New features
------------

- Updated to major versions of dependencies with migration to FlatCfg version 4.

   - Integration hint:

      - DSL file names changed to ARADIAGD.ecucfgdsl for the daemon and LIBARADIAG.ecucfgdsl for the applications.

Feature extensions
------------------

-

Quality improvements
--------------------

- Diagnostic daemon configuration via dm_config.json schema changes.

   - In DoIpConfig there is now only a Port field instead of TcpPort and UdpPort fields to configure the port.
   - In DoIpConfig Authentication_Required changed to AuthenticationRequired.

Defect fix
----------

-


*************
Release 7.2.1
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Fixed unstable UT dia_DoIP_Factory_UT.createChannel

Defect fix
----------

-


*************
Release 7.2.0
*************

New features
------------

-

Feature extensions
------------------

- Service validation: Timeout value for validation and confirmation is configurable in dm_config.json file.

Quality improvements
--------------------

-

Defect fix
----------

- Fix for invalid generation of ServiceInstance container for service 0x36
- Do not setup the ResponseOnEvent plugin if the service is not configured


*************
Release 7.1.1
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Set conversation to non-busy after maximum number of busy responses (NRC 0x78) in default session reached


*************
Release 7.1.0
*************

New features
------------

-

Feature extensions
------------------

- Service ReadDTCInformation (0x19): Added support for subfunction reportSupportedDTC (0x0A).
- Gaps in between DataElements partly supported, see known limitations.

Quality improvements
--------------------

-

Defect fix
----------

- Use configured timeout value for RoutineControl


*************
Release 7.0.1
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Fixed conan install issue of DIA conan package in conan recipe file.

Defect fix
----------

-


*************
Release 7.0.0
*************

New features
------------

- Allow InParameters for subfunction RequestRoutineResults (along ISO 14229-1:2020)
- Service 0x86 - ResponseOnEvent
   - The functionality is given as business solution

Feature extensions
------------------

DoIP - Configurable protocol version
   - DoIP protocol version is configurable for different projects
   - Currently two protocol versions are supported: 0x02 for ISO 13400-2:2012 and 0x03 for ISO 13400-2:2019
   - In case the protocol version parameter is not configured or a wrong value (neither 0x02 nor 0x03) is provided, then the default protocol version value 0x03 is used

Quality improvements
--------------------

-

Defect fix
----------

- Fix cancellation handling in the multiple tester situation
- Correct the data type of keySize and seedSize in DIA_DAEMON ecucfgdsl
- Set ROE scheduler state flag to false when it is stopped by clear


*************
Release 6.1.0
*************

New features
------------

- rb-dm daemon can start without DEM configuration.

Feature extensions
------------------

-

Quality improvements
--------------------

- Fix use of legacy CMake name of core-types
- DoIP test report provided in junit xml format in documentation

Defect fix
----------

- A functional TP in parallel to a tester requested UDS service processing is restarting the S3Timer
- S3 Timer is not stopped at Doip Message Rx Start
- rxStartOfReception in DoIP-Stack is called too late


*************
Release 6.0.0
*************

New features
------------

- Apps and rb-dm can be started in any order.
- Updated to major versions of dependencies.

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Fix issue of duplicated calls for service cancellation in case of service timeout.
- Parameters for typed diagnostic port interfaces may have random values on big-endian processor architectures


*************
Release 5.0.0
*************

New features
------------

-

Feature extensions
------------------

- Added stub for EcuResetRequest::EnableRapidShutdown() (prototype).

Quality improvements
--------------------

- Changed metaInfo parameter type to "const MetaInfo&" in all UDS API classes to resolve SCA alarms.
- Added an example to demonstrate configuration and development of Diagnostic Adaptive Applications.

Defect fix
----------

- Fix 'zeroSeed' behavior of SecurityAccess when requesting a seed on an already unlocked SecurityLevel
- Fix NRC response for DiagnosticSessionControl Service according with ISO specification
- Notify session change also on default session to default session transition (Iso conform)


*************
Release 4.1.1
*************

No functional changes only reference to fixed pipeline template.


*************
Release 4.1.0
*************

New features
------------

- Added support for Custom Diagnostic Service (system supplier services) according to AR21-11.

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

- Implement check for ResponseTooLong for MultipleDIDHandler
- Hotfix for race condition occurring with com-communication-manager >= 4.2.0


*************
Release 4.0.0
*************

New features
------------

- Update to new major version of com-communication-manager.

Feature extensions
------------------

- [DIA] Service 0x19 ReadDTCInformation: Use NRC 0x14 (ResponseTooLong) in case the response is longer than the available response buffer size

Quality improvements
--------------------

-

Defect fix
----------

- Typed Interfaces FTL files should be provided in "studioartifacts/ftls" in the conan package
- Tester Present request is processed successfully (with positive response) for all sessions that are configured in DEXT
- Service validation: correct timeout function should be called on a validation timeout
- Missing design decisions for dia_coreplugin_routines is provided


*************
Release 3.0.0
*************

New features
------------

- Update to new major versions of log-framework-if, exm-executionclient-lib, per-lib and com-communication-manager.
- RequestFileTransfer service 0x38 via DiagnosticGenericUdsInterface available.

Feature extensions
------------------

-

Quality improvements
--------------------

- Remove hard-coded path of rb_dm Executable from the exported ARXML description. Path should be added by the integrator.

Defect fix
----------

- Check Supplier Validation if Manufacturer Validation passed


*************
Release 2.3.0
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Resolved tracebility issues in the Software Test Reports (part of Standard Reports).

Defect fix
----------

- [DIA] [rb-diag] Use correct cmake variable to link with Exm library


*************
Release 2.2.0
*************

New features
------------

- Ecucfgdsl files to generate the configuration for the dia-diagnostic-manager are now delivered as part of the package.

Feature extensions
------------------

-

Quality improvements
--------------------

- Improvements for generated typed interfaces documentation.

Defect fix
----------

- [DIA] Operation Cycle Manager shall add Operation Cycle change into DEM queue
- [DIA] Missing logging of the reason if socket bind is failing


*************
Release 2.1.1
*************

New features
------------

-

Feature extensions
------------------

-

Quality improvements
--------------------

- Removed per-lib workaround in test scripts.

Defect fix
----------

-


*************
Release 2.1.0
*************

New features
------------

- Update to new major versions of exm-executionclient-lib and flatcfg-lib.

Feature extensions
------------------

- Support DTCInformation for UserDefinedMemories.
- DID length checking for prototype implementation of ResponseOnEvent UDS service.

Quality improvements
--------------------

- Improved product documentation, especially regarding integration.

Defect fix
----------

- [DIA] Improve error handling in case of dcm-configuration cannot be loaded
- [DIA] SWS_DM_00874 is wrong for monitor internal debouncing


*************
Release 2.0.0
*************

New features
------------

- Daemon (rb-dm) configuration uses now the FlatCfg file format instead of the old EcuCfg.
- Prototype implementation for ResponseOnEvent UDS service.
- Prototype for NRC 0x14 (responseTooLong) in case the response does not fit into the transmission buffer.

Feature extensions
------------------

- SecurityAccess state machine changed according to new ISO 14229-1:2020-02.
- Support more than two operation cycles.
- Make service validation configurable.

Quality improvements
--------------------

- Add standard quality reports to documentation

Defect fix
----------

- [DIA] Create ITC value based on DTC Event name
- [DIA] Introduce NRC response on timeout for VRTE service handlers and increase the service timeout to infinite
- [DIA] Service handler now returning DIA_E_TIMEOUT in case of a timeout. Within protofactory we can configure the UDS code for this error.
- [DIA] DoIP entity status response sends NodeType as 0
- [DIA] Exception occur when the UDS processing timeout is happened


*************
Release 1.1.1
*************

New features
------------

- Updated conan dependency version range to include minor and bugfixes releases

Feature extensions
------------------

-

Quality improvements
--------------------

-

Defect fix
----------

-


*************
Release 1.1.0
*************

New features
------------

-

Feature extensions
------------------

- SecurityAccess state machine changed according to new ISO 14229-1:2020-02 (partly).

Quality improvements
--------------------

- CancellationHandler does not use dynamic memory allocation any more.

Defect fix
----------

- [DIA] Enable monitor reporting after Control DTC set to ON
- [DIA] IDemOperationCycleListener is no more called twice on operation cycle restart


*************
Release 1.0.0
*************

New features
------------

- Switched to semantic versioning.
- Provide application manifest for rb-dm Executable via DIA_DIAGNOSTIC_MANAGER_DAEMON_MANIFEST_ARXMLS CMake variable, so that it can be referenced.

Feature extensions
------------------

-

Quality improvements
--------------------

- Product documentation structure aligned with process work instructions.
- Performing now async service discovery of operation cycle in ara::diag library.

Defect fix
----------

- [DIA] Timeout response of UDS service handlers fixed.
- [DIA] Lost answer message when sending multiple messages (positive response / NRC 0x78) fixed.
- [DIA] Extended data collection strategy fixed.

***************************
Release r22-08
***************************

New features
------------

AUTOSAR R21-11 compatibility
   - The configuration is migrated to AUTOSAR R21-11 methodology
   - In diag::OperationCycle the AR20-11 functions are removed
   - In diag::Monitor interface the InitMonitorReason enumeration value "kDisabled" is functional


ExtendedData
   - ExtendedData is collected on a monitor report, stored persistently and cleared on UDS Service ClearDiagnosticInformation
   - DataElement interface is used for the data collection
   - Error handling is introduced: padding in case of failed data capturing


Feature extensions
------------------

Service 0x19 - ReadDiagnosticInformation
   - Following subfunction is added:
       - 0x06 - reportDTCExtDataRecordByDTCNumber


Multiple client operation
   - Cancellation of running diagnostic request of lower prio
      In case another diagnostic client with higher priority send a diagnostic request, an already running diagnostic request has to be cancelled. This diagnostic request, which is either processed internally or externally, has to be cancelled to proceed with the new diagnostic request
   - DiagnosticCommonProps.responseOnSecondDeclinedRequest is taken from the configuration


UDS request Validation/Verification
   - Refactor service request validators in accordance to ISO 14229-1:2020
   - Supplier and Manufacturer checks are separated and the calls are according to the sequence of ISO 14229-1.
   - Authentication checks are provided at the places as specified in ISO 14229-1:2020


Configuration of ara::diag library
   - All the configuration elements are received using ECU CFG 2.0 (DSL, FlatCfg)
   - The ECU Cfg Server on rb-dm side is removed


IPC communication
   - The IPC communication is migrated from  Iceoryx-based IPC to COM P-IPC


Quality improvements
--------------------

   - The thread priorities (independent of the OS) are configurable
   - BT test coverage is increased to 99,5 %
   - Preparation for ASIL B "Freedom from interference"
       - rb-diag lib compiled with vrteb safety profile
       - ara::core types used in ara::diag library


Defect fix
----------

[DIA]: ReadDTCInformation-reportDTCExtDataRecordByDTCNumber returns NRC 0x31 instead of positive response with empty data
   Tester gets the negative response NRC 0x31, when a valid record number requested, but no ExtendedData exists. Correct behaviour is here to provide a postive response with empty data

[DIA] No Response Length Checks for UDS Services Implemented
   If the diag application return a response (in case of UDS Services ReadDataByIdentifier, RoutineControl, SecurityAccess) which is longer than the size configured in DEXT then a positive response including all data from the application is returned to the tester. Correct behaviour is here to provide a negative response

[DIA]: Snapshot data padding always single 0xFF for the DID which has only read properties
   Snapshot padding not working as expected for the DID which has only read properties

[DIA]: Read Extended Data Internal Service: missing padding when application returns NRC or in case of data length mismatch
   Padding not considering all cases of error handling
   Necessary to do padding in case of NRC from application or in case of wrong data lenght (here also considering fixed size or varible size configuration)

[DIA] MessageValidation with Validators in DM is not completely conform with ISO Spec
   UDS message request validation checks not considering completely the conformity to ISO 14229-1 (chapter "Server response implementation rules")

[DIA] Crash in ara::diag library during service discovery for ara::diag::Conversation interface
   Check if the delivered vector of handles of vector is empty or not before initializing the proxy instance was not done


***************************
Release r22-06
***************************

New features
------------

Configuration of ara::diag library
   - Access to configuration elements using ECU CFG 2.0 (DSL, FlatCfg) is established
   - Application is now enabled to use the following methods:
       - ara::diag::Conversation::GetDiagnosticSessionShortName()
       - diag::Conversation::GetDiagnosticSecurityLevel()

Diagnostic Event interface
   - The interface diag::Event is provided
   - This enables the application to read the status of the diagnostic events

Multiple client operation
   - Multiple diagnostic clients (= testers) are enabled to request diagnostic service from the same server
   - The multiple client operation is realized using a priority mechanism
       - The diagnostic client with the higher priority gets processed
       - The diagnostic client with the lower priority gets cancelled / rejected
       - The priority can be configured in the Diagnostic Manager JSON configuration file (dm_config.json).
   - DiagnosticCommonProps.responseOnSecondDeclinedRequest is hard coded to "True"
   - The number of parallel diagnostic conversations stays with 1


Feature extensions
------------------

Service 0x28 - CommunicationControl
   - Application is now enabled to take the control of the communication / the UDS service
   - This is achived in passing the request data via port interface GenericUDSService to the application
   - The type of response (positive / negative) is controlled by the application

OperationCycle management
   - The OperationCycle management is updated to the understanding of AR R21-11
       - An OperationCycle is always active
       - The configured OperationCycles and the trip counter are stored persistently and re-stored at start-up


Quality improvements
--------------------

   - All Binary (BTs) and Component (CTs) tests run in Azure Pipeline for QEMU Linux
   - BT test coverage is increased to 98,6 %
   - The SWS Diagnostic requirements are updated to the version AR 21-11


Defect fix
----------

[DIA][lib] Static initialization order violated when initializing logger class in ara:diag lib
   The logger class in librb-diag is statically initialized which might in some cases lead to the error that the static API object created by the application is initialized before the logger class

[DIA] ReadDTCInformation - reportUserDefMemoryDTCSnapshotRecordByDTCNumber does not retrieve data
   In case a SnapShotData contains only one DID, the data is not collected properly

[DIA] BT for ReadDataByDataElement fails during regression test
   Response for ReadDataByDataElement is incorrect and corrected in clearing the internal response buffer of ReadDataByElement Service Handler

[DIA] Potential Deadlock in handling of ara::com request-response in AraComUdsServiceHandlerWrapper
   Solved in using std::recursive_mutex instead of std::mutex in AraComUdsServiceHandlerWrapper

[DIA] ERROR logs are issued even though normal thread terminate sequence
   Solved in changing the trace level from error to minimal in Engine::ThreadEntryPoint and MicroCore::vThreadEntrypointObject

[DIA] VRTEDEMDTCInformationSkeletonWrapper::GetCurrentStatus() crashes sporadically
   Solved in protecting the promise ptr with a mutex in VRTEDEMDTCInformationSkeletonWrapper

[DIA] Destructors of ara::diag API objects defined in headers which leads to error
   A declaration in the header file is corrected by using default definition in cpp files for all API classes which use the forward declaration of impl class

[DIA][DENSO] BT fails sporadically due to ocuuring Validation Timeout
   The ServiceValidation Validate/Confirmation sequence handling is refactored


***************************
Release r22-04
***************************

New features
------------

AUTOSAR R21-11 compatibility
   - All implemented interfaces are migrated to AUTOSAR R21-11
       - new APIs diag::Monitor::Offer() & StopOffer()
       - return type of diag::Monitor::ReportMonitorAction() changed to void
       - new API diag::OperationCycle::RestartOperationCycle()

Adaptive Studio new configuration concept (ECU CFG 2.0) compatibility
   - Migration done to use Adaptive Studio with DSL mapping for generation of DIA configuration


Feature extensions
------------------

SnapShotData
   - SnapShotData is collected on a monitor report, stored persistently and cleared on UDS Service ClearDiagnosticInformation
   - DID interface is used for the data collection
   - Error handling is introduced: padding in case of failed data capturing
   - Both configuration variants are supported: "configured" and "calculated"
   - Configuration "configured" is proven using PrimaryMemory configuration
   - Configuration "calculated" is proven using UserDefinedMemory configuration

UserDefinedMemory
   - Beside the Primary event memory, the ISO 14229-1 allows up to 256 user-defined event memories
   - Persistent storage of DTC status is added
   - The functionality is given as business solution

Service 0x14 - ClearDiagnosticInformation
   - The MemorySelection Byte in the request selects the according user-defined event memory
   - The functionality is given as business solution

Service 0x19 - ReadDiagnosticInformation
   - Following subfunctions are added as business solution:
       - 0x17 - reportUserDefMemoryDTCByStatusMask
       - 0x18 - reportUserDefMemoryDTCSnapshotRecordByDTCNumber


Removed features
----------------

Manufacturer Validation
   - Manufacturer validation is disabled by default due to problem #17553

AR R18-10 service interface for EcuReset removed
   - Instead the port interface diag::EcuResetRequest is used


Quality improvements
--------------------

   - All compiler errors are removed
   - All SCA level 9 errors and alarms are removed
   - Code coverage increased to C0: 81% / C1: 77% (rb-diag lib: C0: 96% / C1: 96%)
   - UT report for QEMU-Linux is available in Azure
   - All implemented / verified requirements link to the architecture
   - The test documentation in Azure (artifacts) holds the test results (UT, CT, BT) of the pipeline
   - User docu provided for the following parts:
      - Flat-Configuration(Flatcfg): Currently available as prototype for ara::diag lib


Defect fix
----------

[DIA][develop-vrte] Changing counter bases to monitor internal for Debouncing Configuration
   Reference configuration (DEXT) changed to use only monitor internal debouncing

[DIA][develop-vrte] Remove "/" from constructor argument of ara::com::InstanceIdentifier()
   "/" is removed from instance identifier to avoid error in linux

[DIA][develop-vrte] Make sure that operation cycle service is offered before serving EcuCfgServer requests
   Dependency from dia_vrteplugin_rbdiag_ecucfgserver to VRTEPluginDem is added so that the operation cycle service is offered before a response is provided to the lib rb-diag

[DIA][develop-vrte]: Use NRC 0x10 (GeneralReject) in case of serialize problems for Typed DID, Typed Data Element and Typed Routine
   In case of serialize issues during the construction of the response of Typed DID, Typed DataElement or Typed Routine, then the NRC  is changed to kGeneralReject

[DIA][develop-vrte] SID19 SF04: set DTCSnapshotRecordNumberOfIdentifiers to 0x00 when the number of DIDSets is over 255
   In case a DTCSnapshotRecord contains more than  255 dataIdentifiers the DTCSnapshotRecordNumberOfIdentifier is set to 0x00 within the response of 0x19 0x04

[DIA][CORE][develop-vrte] DoIP: Req DoIP-051 DoIP entity A_DoIP_Announce_Wait Implementation
   The DoIP entity sends a delayed vehicle identification response message after reception of a vehicle identification request message
   The parameter A_DoIP_Announce_Wait time (InitialVehicleAnnouncementTime) is configurable and used before sending Vehicle Announcement Message

[DIA] Provide thread attributes for the timer at creation
   Thread attributes are set for the DoIP_Timer and dia_Timer thread when creating the timer object
   The ThreadPriority is set to 30, scheduler SCHED_FIFO is used and the StackSize is set to 49152 Bytes for dia_Thread and to 16384 Bytes for DoIP_Thread.


***************************
Release r22-01
***************************

Abstract of Changes
-------------------

AUTOSAR 18-10 : Removal
   - Service interfaces no more used by diagnostic event management are removed
   - These are the service interfaces DiagnosticMonitor and DiagnosticEvent
   - Use the corresponding port interfaces ara::diag::Monitor (already available) and ara::diag::Event (implementation planned for r22-04)

Typed DataElement Interface : Feature Extension
   - Now possible to configure multiple DataElements per DID
   - Functionality proven with service ReadDataByIdentifier

Monitor : New Port Interface
   - This allows application to report an event
   - Limited to monitor internal debouncing (= application has to debounce)

SnapShotData : Feature Extension
   - SnapShotData is collected on a monitor report, stored persistently and cleared on UDS Service ClearDiagnosticInformation
   - DID interface is used for the data collection
   - Error handling is introduced: padding in case of failed data capturing
   - Both configuration variants are supported: "configured" and "calculated"
   - Configuration "configured" is proven using PrimaryMemory configuration
   - following limitations:
           - issues, when DidSet contains only one DID (#14682)
           - issues, when trigger conditions become true simultaneously (#16246)

Service 0x19 - ReadDiagnosticInformation : Feature Extension
   - Following subfunctions are added as business solution:
       - 0x01 - reportNumberOfDTCByStatusMask
       - 0x02 - reportDTCByStatusMask
       - 0x03 - reportDTCSnapshotIdentification
       - 0x04 - reportDTCSnapshotRecordByDTCNumber
           - following limitation: in case DTCSnapshotRecordNumber is set to 0xFF, the records in the response are not in ascending order (#17130)
   - Following subfunctions are added as prototype solution:
       - 0x17 - reportUserDefMemoryDTCByStatusMask
       - 0x18 - reportUserDefMemoryDTCSnapshotRecordByDTCNumber

UserDefinedMemory : Feature Extension
   - Beside the Primary event memory, the ISO 14229-1 allows up to 256 user-defined event memories
   - The functionality is given as prototype solution

Service 0x14 - ClearDiagnosticInformation : Feature Extension
   - The MemorySelection Byte in the request selects the according user-defined event memory
   - The functionality is given as prototype solution

User Documentation : Extension
   - User docu provided for the following parts:
       - OperationCycle port interface
       - DTCInformation port interface
       - ServiceValidation port interface
       - Interface DoIP / UDS Server

Qualification Test : Closing technical debts
   - CANoe TestSuite included for testing DoIP transport layer according ISO 13400-2
   - TestCases are given to test requirements which are set to implemented / verified


Defects fixed
-------------

[DIA] Clear event memory contents before restoring persisted state
   The contents of the event memory were not properly restored to the contents of the persistent file

[DIA] Persisting the data on shutdown correctly
   On shutdown of the EventMemoryManager it is foreseen that the error memory data will be persisted.
   This was not working, as the method EventMemoryManager::close() was not called.

[DIA] SID19 SF01/SF02/SF04/SF06 statusOfDTC is not masked with DTCStatusAvailabiltyMask
   SID19 SF01/SF02/SF04/SF06 return the number of DTCs or statusOfDTC.
   The number of DTCs or statusOfDTC has to be masked with DTCStatusAvailabilityMask.
   The DemStatusBase<T>::statusAvailabilityMask was set to 0xFF(FIXED VALUE) and it is now corrected to be initialized using the DEXT configuration value of DTCStatusAvailabilityMask.

[DIA] No active seed state (State A as per ISO 14229 Annex1 security access state chart) after diag Session change from state C
   Once a secrity level is unlocked (state C as per ISO 14229 annex I) and it obtains a session change, the state reverts now back to Security level locked (state A).

[DIA] Avoid S3ServerTimeout on change DefaultSession to DefaultSession
   No S3 timeout in default session according to ISO 14229-2. Also not in case of change from DefaultSession to DefaultSession

[DIA] Fix the InstanceID length to be within the limit as workaround to solve issue with intitMonitor method call
   The instanceID length is adapted to be within the limit length of instanceID of COM side, which is 64.


***************************
Release r21-10
***************************

Abstract of Changes
-------------------

AUTOSAR R20-11 compatibility : Feature Extension
   - Configuration updated to AUTOSAR R20-11
   - SW Requirements (AUTOSAR SWS Diagnostics) of version AR R20-11 analyzed

AUTOSAR 18-10 : Removal
   - Service interfaces used by diagnostic communication management are removed

Service 0x14 - ClearDiagnosticInformation : Feature Extension
   - The positive response is send only after non-volatile memory is erased
   - If there is encountered an error in the non-volatile memory during clearing the DTCs, a negative response NRC 0x72 (generalProgrammingFailure) is returned

Service 0x11 - EcuReset : Feature Extension
   - All UDS requests, which are received after the positive response is sent and before the Reset is processed, are ignored

Service 0x11 - EcuReset : New Port Interface
   - The AUTOSAR R21-11 EcuReset interface is provided
   - StM (responsible for the Reset functionality) will migrate to this interface in next release

Service 0x22 - ReadDataByIdentifier : Feature Extension
   - Support of multiple DIDs in one single request along to ISO 14229-1 is given
   - The maximum number of multiple DID in one request is configurable

Service 0x22 - ReadDataByIdentifier : New Port Interface
   - The typed DataElement interface is provided
   - The functionality is given as prototype solution

Service Validation interface : Feature Extension
   - It might be possible, that an application not responds to the Validate() call
      Therefore a Timeout handling is introduced, which will send a negative response GeneralReject (NRC 0x10) when the application not responds in time
   - The service validation is disabled by default.

DTCInformation / OperationCycle interface : Redesign
   - No blocking of application in case waiting for connection between DM and ara::diag library

SnapShotData : Prototype
   - DID interface is used for the data collection
   - The functionality is given as prototype solution

ExtendedData : Prototype
   - First prototype solution to collect extended data and provide the results with the UDS Service ReadDTCInformation Subfunction 0x06


Defects fixed
-------------

[DIA] RoutineControl: correct suppression for positive response message
   In case suppressBit is set, fix was done to suppress the positive response

[DIA] ECUReset: Trigger the Reset in using SendResponseBeforeProcessing
   Fix was done to activate a postprocessing which then serves the Reset functionality

[DIA] Change the ConversationStatus in case processing a TesterPresent (which is not a keep alive TP) message
   Only keep-alive TesterPresent messages (= functional addressed, suppressBit set) are filtered out. The others are forwarded to the TesterPresent service handler

[DIA] Use the P2 configuration parameters (P2 / P2*, threshold values) for the P2 timeout handling
   The configured parameters for P2 are used for the P2 timeout operation

[DIA] SecurityAccess: Give NRC 0x24 in case of sendKey with wrong length / without previous requestSeed
   In case a SecurityAccess is given with a sendKey of wrong length and without previous requestSeed, then a negative response NRC 0x24 is returned

[DIA] Correction in SecurityAccessImpl::onCompareKeyOutputFutureReady() for proper handling of value KeyCompareResultType::kKeyInvalid
   The value KeyCompareResultType::kKeyInvalid is now linked to NRC 0x35 (InvalidKey)

[DIA] [R21-10] Fix InitMonitor Status Notification as kReenable instead of kRestart.
   When OperationCycle is restarted the InitMonitor Status Notification is fixed to kRestart.

[DIA] Call TxACK callback also for suppressed responses
   Also in case of suppressed responses the Tx callback (and with this the confirmation to application) is called.


***************************
Release r21-08
***************************

Abstract of Changes
-------------------

AUTOSAR R20-11 compatibility : New Feature
   - Existing interfaces are migrated to AUTOSAR R20-11.
   - Configuration changes as of AUTOSAR R20-11 are prepared and will be given in next release (PI 2021-IV).

Typed DataIdentifer : New Interface
   - Generation of interface in header file.
   - Code generation for De-Serialization and Serialization part using Freemarker Templates for Primitive Types, Array Types and Vector Types in the interface.

Monitor : New Interface
   - Given as prototype solution.
   - Interface is along to AUTOSAR R20-11.

ServiceValidation : New Interface
   - Interface is along to AUTOSAR R20-11.

OperationCycle : New Interface
   - Interface is along to AUTOSAR R20-11.

DTCInformation : New Interface
   - Interface is along to AUTOSAR R20-11.

QNX V7.1 : Target Platform Update
   - Support of V7.1 of QNX is given.

Linux : New Target Platform
   - Support of LINUX as additional OS beside QNX is given.

User Documentation : Major rework
   New User documentation considering following aspects:

   - Integration of a diagnostic adaptive application.
   - Interfaces of a diagnostic adaptive application.
   - Configuration of diagnostics in Adaptive Studio.

Removed dependency of the DoIP plugin to the engine plugin : Technical Debt Reduction
   - Benefit: The doip plugin can be started in a minimal system for an incremental startup before the UDS server parts are loaded.

PRP reference configuration update : Environment
   - PRP reference configuration changed to use AUTOSAR R19-11 port interface.

BoschDensoCommon Org Azure Pipeline : Environment
   - TestTarget with the elements DM, ara::diag lib, TestApp deployed in a docker base image with QEMU.
   - Existing QTs are all executed.
   - Report of QT results are available in pipeline dashboard.

Docs-as-code : Environment
   - Requirements (AUTOSAR 19-11 SWS Diagnostics, ISO 13400-2:2019, SWS Diagnostics extended).
   - Detailed design (for the new features).
   - QT test specification for all existing QTs with the links to the requirements.
   - User documentation.
   - Release documentation.


Defects fixed
-------------
[DIA] rb-dm does not respond with Routing Activation response for alive check usecase  (Req DoIP-150)
   Routing activation handler for Alive Check usecase was fixed for positive and negative scenario as per Requirement DoIP-150.

[DIA] DoIP: rb-dm to ignore DoIP Generic Header NACK according requirement DoIP-039
   As per DoIP-039, If DoIP Header Negative Acknowledge (NACK) message is received then DoIP server shall ignore that message.

[DIA] UT Report for Core-Parts
   Show UTs on Jenkins for Core-Parts.

[DIA] Solve the warning in case of activation for Plugin VrtePluginDcm (due to empty mmapSeclevel)
   Solve activation for plugin VrtePluginDcm returned error-code 1.

[DIA] RoutineControl: In case of not supported subfunction and wrong total length to return with NRC 0x12 (wrong subfunction)
   NRC 0x12 is returned for a RC request having both not supported subfunction and wrong total length.

[DIA] Correct the behaviour in case Validate() is triggered with return kNoProcessingNoResponse
   Resolved by setting the response to tester to a Null response and blocking the NRC to the tester. The correct confirmation status type should also be updated to kNoProcessingNoResponse.

[DIA] WriteDataByIdentifier: In case of locked security and wrong total length NRC 0x33 is given instead of NRC 0x13
   NRC 13 is returned for WDBI having both locked security and wrong total length.

[DIA] WDBI with AR 19-11: process total length check of the request data
   Total length check for the WDBI request data handled by sending correct NRC.

[DIA] resolve the crash on GetSeed() call
   Resolved sporadic crashing of rb-dm at GetSeed() call.

[DIA] UT coverage of DoIP server is very reduced - Fix generateUTSubscripts.py
   Reduced UT coverage of DoIP Server is fixed.

[DIA] Validation timeout function not called in case that Validate() not respond
   Fixed Timeout during the validation phase.

[DIA] Enable reading the VIN via Proxhandler in ConfigParserVrteJson::LoadDoIPConfiguration()
   Resolved by using Deafult VIN.
