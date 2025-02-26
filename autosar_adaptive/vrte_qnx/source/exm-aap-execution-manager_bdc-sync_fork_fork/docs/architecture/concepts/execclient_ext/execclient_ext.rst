.. _`execclient_ext`:

##################################
ExecutionClient Extension concept
##################################

***********
Background
***********

In the scope of the *xAAP* solution there are some cases, where additional information is needed to be passed to the spawned processes.

Parting from the fact, that *Adaptive AUTOSAR Applications* are expected to be *Reporting-Processes* as well, then the additional information
can be shared to the *Reporting-Process* within the *ExecutionClient* library by expanding the offered APIs.

Until December 2023 the following xAAP needs were identified:

- FCs like DATA, DIAG, SEC and COM have several use cases, where they need to get the *ProcessIdentifier* from the running process.
- FCs like DATA need to retrieve the *ExecutableVersion* configured in the process' *ExecutionManifest*.

The :cpp:class:`exm::excltext::IExecutionClientExt` class shall offer the APIs supporting the above needs. See :need:`SWS_EM_EXT_100172`.


******************
ProcessIdentifier
******************

- The ProcessIdentifier was firstly defined as the *ModelledProcess.ShortName*.
- The *ModelledProcess.ShortName* is not unique withing the *Adaptive Machine*.
- But the *ArPath* of the *ModelledProcess* including its *ShortName* most be unique.

The API *IExecutionClientExt::GetProcessIdentifierAsArPath()* is meant to deliver the ArPath of a *ModelledProcess*.
See :need:`SWS_EM_EXT_100173`.


******************
ExecutableVersion
******************

The Executable version is configured in the ExecutionManifest at design level, when modelling the Executable.

Based on :ref:`Executable table<Table__AR_MetaModel_Executable>` from the *Specification of Manifest*, this value
shall be retrieved and offered to the running process via the *IExecutionClientExt::GetExecutableVersion()*.
See :need:`SWS_EM_EXT_100174`.
