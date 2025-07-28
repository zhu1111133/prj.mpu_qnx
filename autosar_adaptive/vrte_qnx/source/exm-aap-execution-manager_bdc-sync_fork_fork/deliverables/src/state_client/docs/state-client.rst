.. _xaap_stateclt:

##########################
 xAAP State Client
##########################

.. sw_comp::  State Client
    :id: SC_EXM_STATE_CLIENT
    :status: accepted

Provides the xAAP flavour of the state client. 

This component refers to the global implementation in the FuncGroupClient class :need:`SC_EXM_FGCLT`, 
so that the customer doesn’t see the implementation in State Client Component  (pseudo-PIMPL design pattern).

.. uml:: diagrams/sw_comp_state_client.puml

**Provided Interface:**
    * :cpp:class:`bosch::vrte::exm::IStateClient`

**Required Interface:**
    * :cpp:class:`bosch::vrte::exm::IStateClientNotificator`

**Detailed Design:**
    * :cpp:class:`bosch::vrte::exm::StateClient`
    * :cpp:class:`exm::FuncGroupClient`

***************************
Design Decisions
***************************

.. des_dec:: State Client
    :id: DD_EXM_STATE_CLIENT
    :status: accepted
    :relates_to: SC_EXM_STATE_CLIENT, SC_EXM_FGCLT

.. des_dec:: StateClient support for parallel calls
    :id: DD_EXM_STATE_CLIENT_PARALLEL_CALLS
    :status: accepted
    :relates_to: SC_EXM_STATE_CLIENT, SC_EXM_FGCLT

    The StateClient implementation has to support parallel state transition requests from different FunctionGroups.
    Based on AUTOSAR 21-11 the APIs which could be parallelized are GetInitialMachineStateTransitionResult(), GetExecutionError()
    and SetState().

    - The API GetInitialMachineStateTransitionResult() is used only once by the StateManagement at the startup phase and therefore
    it does not bring any advantage to parallelize it.

    - The SetState() due to safety reasons has to be parallelized. Otherwise recovery actions would be queued instead of be processed
    immediately cancelling any ongoing state transition from the affected FunctionGroup (see :need:`SWS_EM_EXT_100171` as well).

    - For the GetExecutionError() there are two options:

        - Option 1: Parallelize GetExecutionError()
            - Advantages:
                - StateManagement can request the ExecutionErrorEvent from different failed FunctionGroups at the same time.
            - Disadvantages:
                - The ExecutionErrorEvent is also used for the StateClient undefinedStateCallback function. The implementation effort is higher since parallelizing the GetExecutionError API should not affect any interaction with the undefinedStateCallback.
        - Option 2: Not parallelize GetExecutionError()
            - Disadvantages:
                - Several calls to the GetExecutionError() from different FunctionGroups are queued.
            - Advantages:
                - The probability that several FunctionGroup state transitions fail at exactly the same time, and therefore the StateManagement would need to call the GetExecutionError() from each failed FunctionGroup parallelly is very unlikely.
                - For safety relevant Processes/FunctionGroups PHM would react with a recovery action request to StateManagement. And StateManagement would request a new FunctionGroupState via the SetState(), which would cancel any ongoing transition without any help from the GetExecutionError().
                - Adding less complexity in the code (code more maintainable).

    **Final decision**

    Option 2 is chosen. GetExecutionError() remains sequential. Even if the StateManagement would request several GetExecutionError() calls
    almost parallelly, the response time is minimal, since there is no time-consuming action to be done besides answering to the StateManagement
    with the ExecutionError stored information.



***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_STATE_CLIENT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_STATE_CLIENT" in tests
    :style: table
    :columns: id;status
