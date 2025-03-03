=================
EXM - StateClient
=================

Interfaces to interact with ExecutionManagement.

.. pub_if:: SetState
    :id: PUB_ARA_STM_SETSTATE
    :status: accepted
    :realized_by: SC_STM_FGM
    :tags: architecture_public_Interfaces
   
    StateClient class has to be instantiated by StateManagement for each FunctionGroup to be handled.
    Method has to be called when StateManagement wants to change the state of the FunctionGroup
    Parameters: state : FunctionGroupState 

.. pub_if:: GetExecutionError
    :id: PUB_ARA_STM_GETEXECUTIONERROR
    :status: accepted
    :realized_by: SC_STM_FGM
    :tags: architecture_public_Interfaces
   
    GetExecutionError method of StateClient has to be called in case that setState method has returned with an error.
    This method will provide the FUnctionGroup and the errorcode of the Process which caused the problem.

.. pub_if:: GetInitialMachineStateTransitionResult
    :id: PUB_ARA_STM_GETINITIALMACHINESTATETRANSITIONRESULT
    :status: accepted
    :realized_by: SC_STM_FGM
    :tags: architecture_public_Interfaces
    

    StateClient class has to be instantiated by StateManagement for MachineFG.
    Method has to be called once StateManagement(after reporting kRunning via ExecutionClient), thus
    StateManagement is informed by ExecutionManagement when startup state of MachineFG has been processed.
    Parameters: state : FunctionGroupState 


