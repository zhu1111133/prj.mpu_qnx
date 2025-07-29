.. ####### PUBLIC INTERFACES #######

Provided Public Interfaces
==========================

================
ExecutionClient
================

.. pub_if:: ExecutionClient
    :id: PUB_ARA_EXM_EXECUTIONCLIENT
    :status: accepted
    :realized_by: SC_EXM_EXCLT
    :safety_level: ASIL-B

    Has to be used by all reporting processes within an Adaptive Machine in order to report their *Running* execution state.

    ********
    Overview
    ********

    .. needflow:: Realization of ExecutionClient
        :filter: ('PUB_ARA_EXM_EXECUTIONCLIENT' == id) or ('PUB_ARA_EXM_EXECUTIONCLIENT' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *******
    Classes
    *******

    .. doxygenclass:: exm::exclt::ExecutionClientImpl
        :project: exm_aap_execution_manager

    .. doxygenclass:: bosch::vrte::exm::ExecutionClientExtImpl
        :project: exm_aap_execution_manager

================
StateClient
================

.. pub_if:: StateClient
    :id: PUB_ARA_EXM_STATECLIENT
    :status: accepted
    :realized_by: SC_EXM_STATE_CLIENT
    :safety_level: ASIL-B

    *StateClient* class has to be instantiated by *StateManagement* for each *FunctionGroup* to be handled.

    The *SetState* Method has to be called when *StateManagement* wants to change the state of the *FunctionGroup*
    Parameters: state : FunctionGroupState

    The *GetExecutionError* method of *StateClient* has to be called in case that *SetState* method has returned with an error.
    This method will provide the *FunctionGroup* and the *errorcode* of the *Process* which caused the problem.

    The *StateClient* class has to be instantiated by *StateManagement* for *MachineFG*.
    The Method *GetInitialMachineStateTransitionResult* has to be called once *StateManagement* (after reporting kRunning via *ExecutionClient*), thus
    *StateManagement* is informed by *ExecutionManagement* when startup state of *MachineFG* has been processed.
    Parameters: state : FunctionGroupState

    ********
    Overview
    ********

    .. needflow:: Realization of StateClient
        :filter: ('PUB_ARA_EXM_SETSTATE' == id) or ('PUB_ARA_EXM_SETSTATE' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *******
    Classes
    *******

    .. doxygenclass:: ara::exec::StateClientImpl
        :project: exm_aap_execution_manager

    .. doxygenclass:: ara::exec::StateClientNotificator
        :project: exm_aap_execution_manager

    .. doxygenclass:: exm::FuncGroupClient
        :project: exm_aap_execution_manager


===================
ProcessStateClient
===================

.. pub_if:: ProcessStateClient
    :id: PUB_ARA_EXM_PROCESSSTATECLIENT
    :status: accepted
    :realized_by: SC_EXM_PSC
    :safety_level: ASIL-B

    The *ProcessStateClient* has to be used by the *Platform Health Manager* (PHM) in order to retrieve the *ProcessState* from processes
    relevant to PHM.

    This API offers the mapping between *Modelled Process* and internally assigned ID, as well as *FunctionGroupState* and its internally
    assigned ID.

    For detailed information see :ref:`link<process_state_client_concept>`

    ********
    Overview
    ********

    .. needflow:: Realization of ProcessStateClient
        :filter: ('PUB_ARA_EXM_PROCESSSTATECLIENT' == id) or ('PUB_ARA_EXM_PROCESSSTATECLIENT' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *******
    Classes
    *******

    .. doxygenclass:: exm::psc::IProcessDataBaseClient
        :project: exm_aap_execution_manager

    .. doxygenclass:: exm::psc::IProcessStateClient
        :project: exm_aap_execution_manager

    .. doxygenstruct:: exm::psc::PosixProcess
        :project: exm_aap_execution_manager


Required Public Interfaces
==========================

=============
UcmTrigger
=============

.. pub_if:: UcmTrigger
    :id: PUB_ARA_EXM_UCMTRIGGER
    :status: accepted
    :realized_by: SC_EXM_EM_FULL
    :safety_level: QM

    The *UcmTrigger* notifies during an *Update Session* whenever the *Update and Control Manager* (UCM) requires, that the
    *Execution Manager* loads the new deployed project configuration.

    ********
    Overview
    ********

    .. needflow:: Realization of UcmTrigger
        :filter: ('PUB_ARA_EXM_UCMTRIGGER' == id) or ('PUB_ARA_EXM_UCMTRIGGER' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *******
    Classes
    *******

    .. doxygenclass:: em::UcmTriggerReceiver
        :project: exm_aap_execution_manager


====================
Phm ReportCheckpoint
====================

.. pub_if:: ReportCheckpoint
    :id: PUB_ARA_PHM_REPORT_CHECKPOINT_EXM
    :status: accepted
    :realized_by: SC_EXM_SES_REPORTER
    :safety_level: ASIL-B

    Execution Management has to instantiate this interface in order to report CheckPoints towards PHM in the scope of supervision of process.
    Parameters:
     checkpointId

    ********
    Overview
    ********

    .. needflow:: Realization of ReportCheckpoint
        :filter: ('PUB_ARA_PHM_REPORT_CHECKPOINT_EXM' == id) or ('PUB_ARA_PHM_REPORT_CHECKPOINT_EXM' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *******
    Classes
    *******

    .. doxygenclass:: exm::ses::SesReporter
        :project: exm_aap_execution_manager
