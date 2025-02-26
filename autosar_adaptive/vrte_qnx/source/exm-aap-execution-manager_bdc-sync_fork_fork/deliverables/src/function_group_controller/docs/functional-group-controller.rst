.. _function_group_controller:

#############################
Function Group Controller
#############################

.. sw_comp:: Functional Group Controller
    :id: SC_EXM_FGCTRL
    :status: accepted

Handle the ExM-external request to change or get Function Group States and forward those requests to the Function Group Manager.
Decouples the business logic from extern details.
The class FuncGroupController is the counterpart of FuncGroupClient within ExM.

.. uml:: diagrams/sw_comp_fgcontroller.puml    


**Required Interface:**
    * :cpp:class:`exm::IFuncGroupNotificator` implementation in: :ref:`Function Group Manager<function_group_manager>`
    * :cpp:class:`exm::IFuncGroup` implementation in: :ref:`Function Group Manager<function_group_manager>`
    * :cpp:class:`exm::fga::IFuncGroupUniqueIdTranslator` implementation in: :ref:`Function Group Accessor<function_group_accessor>`
    * :cpp:class:`exm::msm::ISpecialStateTransitionCheck` implementation in: :ref:`Machine State Manager<machine_state_manager>`
    * :cpp:class:`exm::rep::ICriticalError` implementation in: :ref:`Reporter<reporter>`
    * :cpp:class:`exm::apl::IAppInstPropertiesAccessor` implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`

**Detailed Design**: 
    * :cpp:class:`exm::FuncGroupController`
    * :cpp:class:`exm::FuncGroupController::NotificationHelper`
    * :cpp:class:`exm::FuncGroupRequestContainer`
    * :cpp:class:`exm::FuncGroupManager`
    * :cpp:class:`exm::mfe::ManifestFrontEnd`
    * :cpp:class:`exm::msm::MachineStateManager`

.. uml:: ./diagrams/FGCTRL_SequenceDiagram.puml

The following sequence diagram illustrates how the class FuncGroupController participates in the function group state transition:

.. uml:: ../../../../docs/software_analysis/diagrams/EM_FG_state_transition_Sequence.puml
        :scale: 45%


**State Transition diagram for FuncGroupRequest State**

.. uml:: diagrams/ClassStateTransitionDiagram-FuncGroupRequestState.puml

**State Transition table for IOperation Type**

   +----------------------------------------------------------+----------------------+---------------------------+-----------------------+
   |                                                          | **Unused**           | **WaitForProcessing**     | **WaitForResult**     |
   +==========================================================+======================+===========================+=======================+
   || A1:                                                     ||                     ||                          ||                      |
   || SetState request received from stateClient              || WaitForProcessing   || No action (1)            || No action (2)        |
   +----------------------------------------------------------+----------------------+---------------------------+-----------------------+
   || B1:                                                     ||                     ||                          ||                      |
   || Successful SetState request to FuncGroupManager         || N.P                 || WaitForResult            || N.P.                 |
   +----------------------------------------------------------+----------------------+---------------------------+-----------------------+
   || B2:                                                     ||                     ||                          ||                      |
   || SetState request to FuncGroupManager failed             || N.P.                || Unused                   || N.P.                 |
   +----------------------------------------------------------+----------------------+---------------------------+-----------------------+
   || BC:                                                     ||                     ||                          ||                      |
   || State transition notification from FuncGroupManager     || N.P.                || N.P.                     || Unused               |
   +----------------------------------------------------------+----------------------+---------------------------+-----------------------+

   | The following are numbered (in parentheses) annotations.
   | 1. The state is maintained, but the following actions occur:
   |    If it was the same state transition request in the same FunctionGroup, it returns an IN_TRANSITION response to a later request and continues to prepare for the previous request.
   |    If it is another state transition request in the same FunctionGroup, it returns a cancel response to the previous request and replaces it with a preparation for the later request.
   | 2. Keep the status quo because later requests are managed as different state machines

***************************
Design Decisions
***************************
.. des_dec:: Functional Group Client
    :id: DD_EXM_FGCTRL
    :status: accepted
    :relates_to: SC_EXM_FGCTRL
    
    Locking of internal states is not used.
    Instead, requests and notifications are processed consecutively by queuing incoming notifications in a dedicated pipc channel.
    It uses the Function Group Channel (:need:`SC_PIPCMSGSTM`) to read and write the request and response onto the PIPC channel.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGCTRL" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGCTRL" in tests
    :style: table
    :columns: id;status
   