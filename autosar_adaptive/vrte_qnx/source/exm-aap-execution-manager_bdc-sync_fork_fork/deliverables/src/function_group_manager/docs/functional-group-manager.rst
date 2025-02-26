.. _function_group_manager:

##########################
Function Group Manager
##########################

.. sw_comp:: Function Group Manager
   :id: SC_EXM_FGM
   :status: accepted

Manages the function group state change request coming from the Function Group Controller.

Depending on the startup configuration of the processes, applications will be selected for stopping, starting or 
a sequence of stop/start that describes a restart.

   .. uml:: diagrams/sw_comp_fgm.puml

**Provided Interface:**
    * :cpp:class:`exm::IFuncGroup`
    * :cpp:class:`exm::IFuncGroupNotificator` implementation in: :ref:`ManifestFrontEnd<function_group_controller>`

**Required Interface:**
    * :cpp:class:`exm::IAppInstanceWorkerNotificator`
    * :cpp:class:`exm::apl::IAppInstPropertiesAccessor`  implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`
    * :cpp:class:`exm::fga::IFuncGroupStaticDataAccessor`  implementation in: :ref:`ManifestFrontEnd<manifest_front_end>`
    * :cpp:class:`exm::IAppInstanceWorker` implementation in: :ref:`Application Launcher<application_worker_arch>`

**Detailed Design**: 
    * :cpp:class:`exm::FuncGroupManager`
    * :cpp:class:`exm::fgm::FuncGroupContainer`
    * :cpp:class:`exm::fgm::AppInstanceController`
    * :cpp:class:`exm::fgm::FuncGroup`

.. uml:: diagrams/FGMNG_SequenceDiagram.puml

The following sequence diagram illustrates in more detail how the function FuncGroup::ProcessStateTransition() works:

    During the function group state transition, a list of elements of the class AppInstanceActionPair is created. 
    This is the appInstanceExpectedActionPairList. This structure consists of appInstId, action and the actionTransmitted flag. 
    To create this list, a list of application instance IDs for the old function group state is compared with 
    the list of application instance IDs for the new function group state. Depending on the result of this comparison, 
    an application instance ID can be inserted into the appInstanceExpectedActionPairList with a START or STOP action flag. 
    This happens in the FuncGroup::BuildAppInstIdAction() function. After this list is prepared, FuncGroup::ProcessStateTransition() is called. 
    The following sequence diagram goes into more detail about the process flow around the ProcessStateTransition function.

.. uml:: ../../../../docs/software_analysis/diagrams/EM_FG_processStateTransition_Sequence.puml
        :scale: 40%    

**State Transition diagram for FuncGroupStateId**

.. uml:: diagrams/ClassStateTransitionDiagram-FuncGroupStateId.puml

**State Transition table for FuncGroupStateId**

   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   ||                              ||                        || **OFF   or**           ||                        ||                        |
   ||                              || **INVALID**            || **FIRST_VALID_ID**     || **INTRANSITION**       || **ERROR**              |
   ||                              ||                        || **(+Index value) (1)** ||                        ||                        |
   +===============================+=========================+=========================+=========================+=========================+
   || A1:                          ||                        ||                        ||                        ||                        |
   || Initial transition           || OFF                    || N.P.                   || N.P.                   || N.P.                   |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B1:                          ||                        ||                        ||                        ||                        |
   || FGS transition request       || N.P.                   || INTRANSITION           || N.P.                   || N.P.                   |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B2:                          ||                        ||                        ||                        ||                        |
   || Transition request of        || N.P.                   || No action              || N.P.                   || N.P.                   |
   || the same FGS                 ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B3:                          ||                        ||                        ||                        ||                        |
   || Unexpected termination of    || N.P.                   || ERROR                  || N.P.                   || N.P.                   |
   || process                      ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C1:                          ||                        ||                        ||                        ||                        |
   || State transition completed   || N.P.                   || N.P.                   || FIRST_VALID_ID         || N.P.                   |
   ||                              ||                        ||                        || (+Index value)         ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C2:                          ||                        ||                        ||                        ||                        |
   || State(OFF) transition        || N.P.                   || N.P.                   || OFF                    || N.P.                   |
   || completed                    ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C3:                          ||                        ||                        ||                        ||                        |
   || Receive a transition request || N.P.                   || N.P.                   || No action (2)          || N.P.                   |
   || for the same FGS during      ||                        ||                        ||                        ||                        |
   || a state transition           ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C4:                          ||                        ||                        ||                        ||                        |
   || Receive a transition request || N.P.                   || N.P.                   || No action (3)          || N.P.                   |
   || for another FGS during       ||                        ||                        ||                        ||                        |
   || a state transition           ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C5:                          ||                        ||                        ||                        ||                        |
   || State transition failed      || N.P.                   || N.P.                   || ERROR                  || N.P.                   |
   ||                              ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || D1:                          ||                        ||                        ||                        ||                        |
   || FGS transition request       || N.P.                   || N.P.                   || N.P.                   || INTRANSITION           |
   || (recovery)                   ||                        ||                        ||                        ||                        |
   +-------------------------------+-------------------------+-------------------------+-------------------------+-------------------------+

   | The following are numbered (in parentheses) annotations.
   | 1.Each FuncGroupState is assigned an ID with a unique value for each FuncGroup based on the index.
   | 2.When a transition request for the same FGS is received during a state transition, the first request is not affected by subsequent requests and subsequent requests are invalid.
   | 3.When a different FGS transition request is received during the state transition, the previous successor's transition request is cancelled, and the successor sets the current state to "INTRANSITION" again and continues the newly requested transition.


***************************
Design Decisions
***************************

.. des_dec:: Function Group Manager
    :id: DD_EXM_FGM
    :status: accepted
    :relates_to: SC_EXM_FGM

    In case of an application entering timeout while in state transition, it will be restarted by the number of restart attempts left.
    Number of restart attempts is an attribute defined in ExecutionManifest.

.. des_dec:: State transition after Undefined Function Group State
    :id: DD_STATE_TRANSITION_UNDEFINED_FGS
    :status: accepted
    :relates_to: SC_EXM_FGM

    In case of fall into an Undefined Function Group State, it is necessary that all running processes are terminated once before  the next state transition.
    All processes are stopped at the next state transition from the Undefined Function Group State.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGM" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGM" in tests
    :style: table
    :columns: id;status
