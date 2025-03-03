*****************
Known Limitations
*****************

(Delivery r23-06)

**This section provides information on known limitations describing non intuitive behavior transparent to the Users of STM.**

- no new limitation introduced
- one limitation removed because its fixed now. *During "Unrecoverable State" of EXM, STM and EXM would still do FG state changes. E.g. NetworkManager could trigger FG state changes*

**Incomplete Functionality**

*Error Reaction based on ExM Error Result only supported in a context of changed FG states*

- ID 36846 [STM] Implementation of Error-reactions based on ExM ErrorResult callback at any point in time
- Status: known
- Detailed Description: current implementation of STM does not support triggering Error Reactions based on ExM Error Result via StateClient callback. This is mainly caused by the missing functionality on ExM side.
- Impact: users of STM cannot expect reactions on Errors during runtime e.g. when a process is terminated without a FG state change context.
- Possible Workarounds: no workaround possible
- Fix planned for: Release-23-08

*Network handle only supports exactly 1 function group. Second function group will not be notified!*

- ID: 41561 [STM]improve functionality of NetworkManagement Interaction 
- Status: known
- Detailed Description: current implementation of STM Networkmanager does not support FunctiongroupState changes for more than one FG per NetworkHandle. 
- Impact: one NetworkHandle state change affects a FG state change for only one FG. This is no issue as long as one NetworkHandle is mapped to only one FG.
- Possible Workarounds: processing NetworkHandle State changes in a loop over mapped FGs.
- Fix planned for: Release-23-11

*Network handle Transition to FullCom leads to Function Group state change, NoCom is not supported (!)*

- ID: 41561 [STM]improve functionality of NetworkManagement Interaction 
- Status: known
- Detailed Description: with AR21-11 the transition to NoCom was not defined. Gap in the standard. 
- Impact: a NetworkHandle state change to NoCom has no affect w.r.t. a FG state change. Only a trace messgae is sent.
- Possible Workarounds: with proper definition in AR22-11 we can assume NoCom will lead to a state OFF of a mapped FG.
- Fix planned for: Release-23-11


*EcuResetRequest RapidShutdown implemented but will not be called from Diag side*

- ID 18275 [STM][DiagInteraction] Enabling/Disabling of Rapid Shutdown
- Status: known
- Detailed Description: current implementation of STM supports EcuResetRequest RapidShutdown functionality - but this functionality is not suported from Diag side yet.
- Problem Context: missing implementation on Diag side
- Impact: users of STM cannot expect RapidShutdown functionality to be called by Diag ECUResetRequest Interface.
- Possible Workarounds: no workaround possible
- Fix planned for: Release-23-08 on Diag side

**Permanent Limitations**

*OSM States DiagReset and Update are mutual exclusive*

- Status: known
- Detailed Description: current implementation of STM prevents OSM state "Update" when in "DiagReset" state and vice versa when in OSM state "Update" a transition in to OSM state DiagReset is prevented.
- Problem Context: internal design decision was taken that both OSM states are mutual exclusive.
- Impact: no serious impact expected because it is assumed that an Update works without DiagReset and vice versa a DiagReset use case will not require an running Update session 
- Possible Workarounds: no workaround necessary
- Fix planned for: no




*only one instance ot EcuResetRequest Interface for one SoftwareCluster can be instantiated at the moment*

- ID 18986 [STM][DiagInteraction] Provide EcuResetRequest functionality
- Status: known
- Detailed Description: current implementation of STM supports only one EcuResetRequest Interface instance.
- Problem Context: as per agreement with Diag-Team current EcuResetRequest Interface implementation considers only one instance.
- Impact: no serious impact expected because only one Software Cluster is defined in current system. SoftwareCluster information is exchanged via ECURequestReset Meta Information.
- Possible Workarounds: no workaround necessary
- Fix planned for: no

*undefined behavior in few UpdateRequest/DynamicSota use cases*

- ID 22111 [STM] Close gaps in Component Tests for SOTA
- Status: known
- Detailed Description: few use cases in UpdateREquest have been identified where the behavior of STM is not well defined. These are the following cases:
   - PrepareUpdate with a non-existing function group
   - PrepareRollback with a non-existing function group
   - VerifyUpdate fails due to missing plugin file
- for further details please have a look into the mentioned workitem

- Problem Context: the mentioned use cases occur when the Update step includes unknown Function Groups or Function Groups without an external interface. For these FGs the unloading of Interface plugins will fail. Nevertheless this should not lead to a failed Update at all.
- Impact: no serious impact expected because as long as it is checked that the plugin to be unloaded does not exists no memory leak or something else will happen.
- Possible Workarounds: no
- Fix planned for: no

*Communication groups not supported*

- ID 1611 [STM][ApplicationInteraction] Implement usage of Communication Groups supporting PowerModes and DiagReset
- Status: known
- Detailed Description: current implementation of STM does not support Communication Groups and as a consequence applications cannot be informed about an ongoing DiagReset
- Impact: with current implementation a DiagnosticReset cannot consider application level. Only on Function Group level.
- Possible Workarounds: no workaround possible as long as it is not known in STM which application belongs to which SWCL/FG.
- Fix planned for: Release-24-01


Configuration
--------------

| - Startup order of FGs - currently hard coded in StartupManager
| - InitialMode_name + InitialMode_value for function groups are not configured, therefore hardcoded to "Startup" for MachineFG and "Off" for all other FG's
| - availabiity of TriggerInOut-Interface-Flag for configured FG's


Interfaces
----------

| Instance Identifiers of all provided service instances of all interfaces are hard coded.
| The hard-coded values are documented here: https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-StateManagement/stm-project-daemon/readmes/eh/README.html
