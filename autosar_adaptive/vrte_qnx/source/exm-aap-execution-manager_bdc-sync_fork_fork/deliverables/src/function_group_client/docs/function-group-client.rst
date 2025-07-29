.. _function_group_client:

##########################
Function Group Client
##########################

.. sw_comp:: Function Group Client
   :id: SC_EXM_FGCLT
   :status: accepted  

Client part of the Function Group functionality which is integrated into the SM. 
Implements the state client flavour of the xAAP. :need:`SC_EXM_STATE_CLIENT`
is implemented on to of this component.
Forwards all requests via PIPC to Execution Management and
handles a list of active jobs to correlate request and response calls.
The responses are collected in a separate read thread and a TimeoutServer monitors execution timeouts.
The class FuncGroupClient is the counterpart of FuncGroupController within ExM.

.. uml:: diagrams/sw_comp_fgclient.puml

**Required Interface::**
    * :cpp:class:`exm::utils::ITimeoutNotificator`
    * :cpp:class:`bosch::vrte::exm::IStateClientNotificator`

**Detailed Design**: 
    * :cpp:class:`exm::FuncGroupClient`
    * :cpp:class:`exm::FuncGroupJob`
    * :cpp:class:`exm::FuncGroupClientRequestHandler`
    * :cpp:class:`exm::FuncGroupClientResponseHandler`
    * :cpp:class:`exm::FuncGroupController`


.. uml:: diagrams/FGCLT_SequenceDiagram.puml

The following sequence diagram illustrates how the class FuncGroupClient participates in the function group state transition:

.. uml:: ../../../../docs/software_analysis/diagrams/EM_FG_state_transition_Sequence.puml
        :scale: 45%

**State Transition diagram for request**

.. uml:: diagrams/ClassStateTransitionDiagram-function_group_client.puml

**State Transition table for request**

   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   ||                          || **No request**         || **Termination**        || **Creation**           || **Responding**         |
   ||                          || **(Start/Finish)**     || **Phase**              || **Phase (1)**          || **Phase**              |
   +===========================+=========================+=========================+=========================+=========================+
   || A1:                      || Termination Phase      || Responding Phase       || Responding Phase       ||                        |
   || Recive valid request     || (Create Manage Object) || (Cancel Response)(2)   || (Cancel Response)(2)   || No action (4)          |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || A2:                      ||                        ||                        ||                        ||                        |
   || Recive invalid request   ||                        ||                        ||                        ||                        |
   || (Include Receive request || Responding Phase       ||                        ||                        ||                        |
   || same as current  FGS)    || (Error Responce)       || No action (3)          || No action (3)          || No action (4)          |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B1:                      ||                        ||                        ||                        ||                        |
   || Success to terminate     || N.P.                   || Creation Phase         || N.P.                   || N.P.                   |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || B2:                      ||                        || Responding Phase       ||                        ||                        |
   || Fail to terminate        || N.P.                   || (Error Responce)       || N.P.                   || N.P.                   |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C1:                      ||                        ||                        || Responding Phase       ||                        |
   || Success to create        || N.P.                   || N.P.                   || (Success Responce)     || N.P.                   |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || C2:                      ||                        ||                        || Responding Phase       ||                        |
   || Fail to create           || N.P.                   || N.P.                   || (Error Responce)       || N.P.                   |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || D1:                      ||                        ||                        ||                        ||                        |
   || Success to response      || N.P.                   || N.P.                   || N.P.                   || No request             |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+
   || D2:                      ||                        ||                        ||                        ||                        |
   || Fail to response         || N.P.                   || N.P.                   || N.P.                   || No request             |
   +---------------------------+-------------------------+-------------------------+-------------------------+-------------------------+

   | State transition always manage to reach to Responding Phase and make one response to one request.
   | The following are numbered (in parentheses) annotations.

   | 1.
   | It may be locked due to dependency matter, but it will resolved next same FGS request as cancel.

   | 2. 
   | In case of other than current target FGS. 
   | The current request transitions to the Response phase (Cancel Response) and the new request transitions to the Termination phase.
   | New "State change manage object" will be created for the request that cause of Cancel response. And it will start state manage as "Received A1 Event in No request state"

   | 3.
   | In case of same than current target FGS. 
   | Since it does not affect the current request, no state transition is performed and the new request transitions to the Response phase (Error Response).
   | New "State change manage object" will be created for the request that cause of Error response. And it will start state manage as "Received A2 Event in No request state"

   | 4.
   | When a request is received in the Responding Phase. 
   | Since it does not affect the current request, no state transition is performed.
   | Then, state management begins as "A2/A1 event received in No request" state depending on the new request.


**State Transition diagram for FuncGroupJob**

.. uml:: diagrams/ClassStateTransitionDiagram-function_group_job.puml

**State Transition table for FuncGroupJob**

   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   ||                           ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   ||                           || **NOT_INITIALIZED**    || **IDLE**                     || **WAIT_FOR_SET_STATE** || **WAIT_FOR_GET_STATE** || **WAIT_FOR_GET_STATE_BLOCKING** || **WAIT_FOR_RESEND**         || **WAIT_FOR_GET_EXECUTION_ERROR** |
   +============================+=========================+===============================+=========================+=========================+==================================+==============================+===================================+
   || A1:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Initialization Request    || IDLE                   || N.P.                         || N.P.                   || N.P.                   || N.P.                            || N.P.                        || N.P.                             |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || B1:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || SetState request received || N.P.                   || WAIT_FOR_SET_STATE           || No action              || No action              || No action                       || No action                   || No action                        |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || B2:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || GetState request received ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || (No timeout)              || N.P.                   || WAIT_FOR_GET_STATE           || No action              || No action              || No action                       || No action                   || No action                        |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || B3:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || GetState request received ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || (With timeout)            || N.P.                   || WAIT_FOR_GET_STATE_BLOCKING  || No action              || No action              || No action                       || No action                   || No action                        |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || B4:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || GetExecutionError request || N.P.                   || WAIT_FOR_GET_EXECUTION_ERROR || No action              || No action              || No action                       || No action                   || No action                        |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || C1:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Received response         ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || from ExM daemon           || N.P.                   || N.P.                         || IDLE                   || IDLE                   || IDLE                            || N.P.                        || IDLE                             |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || C2:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Error sending request     ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || to ExM daemon             || N.P.                   || N.P.                         || IDLE                   || IDLE                   || IDLE                            || IDLE                        || IDLE                             |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || C3:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Response received         ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || from ExM daemon timed out || N.P.                   || N.P.                         || IDLE                   || IDLE                   || IDLE                            || N.P.                        || IDLE                             |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || C4:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Received in_transition    ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || response from ExM daemon  || N.P.                   || N.P.                         || N.P.                   || N.P.                   || WAIT_FOR_RESEND                 || N.P.                        || N.P.                             |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || C5:                       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Request retransmission    ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || to ExM daemon             || N.P.                   || N.P.                         || N.P.                   || N.P.                   || N.P.                            || WAIT_FOR_GET_STATE_BLOCKING || N.P.                             |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+
   || D:                        ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || Receiving responses       ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || to other requests         ||                        ||                              ||                        ||                        ||                                 ||                             ||                                  |
   || from the ExM daemon       || N.P.                   || N.P.                         || No action              || No action              || No action                       || N.P.                        || No action                        |
   +----------------------------+-------------------------+-------------------------------+-------------------------+-------------------------+----------------------------------+------------------------------+-----------------------------------+



***************************
Design Decisions
***************************
.. des_dec:: Functional Group Client
    :id: DD_EXM_FGCLT
    :status: accepted
    :relates_to: SC_EXM_FGCLT

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_FGCLT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_FGCLT" in tests
    :style: table
    :columns: id;status
   