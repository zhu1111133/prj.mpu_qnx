Execution Management Responsibilities
=====================================

`Execution Management`_ is responsible for all aspects of `process`_ execution management. A `process`_ is a loaded instance of an `Executable`_, which is part of an `Application`_. `Execution Management`_ is started as part of the `AUTOSAR Adaptive Platform`_ startup phase and is responsible for starting and terminating `process`_. `Execution Management`_ determines when, and possibly in which order, to start or stop `process`_, i.e. instances of the deployed `Executable`_, based on information in the `Machine Manifest`_ and `Execution Manifest`_.

`Execution Management`_ ensures that the integrity and authenticity of all `Executable`_ and `Executable`_-related data (e.g. manifests) is checked. In the case of a failed integrity or authenticity check, `Execution Management`_ carries out the measures defined in Section `Security`_.

.. sw_req:: Restriction of process creation right for processes
   :id: SWS_EM_01030
   :dng_id: 153028
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_PRD_QNX,
      SC_EXM_PRD_LINUX
   
   `Execution Management`_ shall restrict the rights of `process`_ such that they cannot start other processes.
   
   (`RS_EM_00009`_)
   
   .. verify:: No spawned process by the `Execution Management`_ is able to spawn child-processes.
      :id: VC_SWS_EM_01030
      
      This is as for this AUTOSAR release a mandatory restriction, and not optional. 
      When `Execution Management`_ creates a child-process, it shall already be configured with the restriction for no-creation of child-processes.
   
The mechanism by which the restriction of [:need:`SWS_EM_01030`] is implementation-specific, but could be realized by configuring the process capability attribute mask at the time of process creation.

Depending on the `Machine State`_ or on any other `Function Group State`_, deployed `Executable`_ are started during `AUTOSAR Adaptive Platform`_ startup or later, however it is not expected that all will begin active work immediately since many `process`_ will provide services to other `process`_ and therefore wait and \`\`listen'' for incoming service requests.

`Execution Management`_ derives an ordering for startup/shutdown of deployed `Executable`_ within the context of Machine and/or Function Group State changes based on declared `Execution Dependency`_ [:need:`SWS_EM_01050`]. The dependencies are described in the `Execution Manifest`_, see [TPS_MANI_01041].

`Execution Management`_ is **not** responsible for run-time scheduling of `process`_ since this is the responsibility of the Operating System [SWS_OSI_01003]. However, `Execution Management`_ is responsible for initialization / configuration of the OS to enable it to perform the necessary run-time scheduling and resource management based on information extracted by `Execution Management`_ from the `Machine Manifest`_ and `Execution Manifest`_.

`Execution Management`_ does not perform standardized termination handling - the response to receipt of a signal, e.g. ``SIGTERM`` , by `Execution Management`_ is therefore implementation defined.


Error handling
--------------

All API operations can potentially raise errors.

.. sw_req:: Obtain error information
   :id: SWS_EM_02547
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_STATE_CLIENT
   
   `Execution Management`_ shall provide a means to obtain information about errors during API calls.
   
   The type `ara::exec::ExecException`_, see [:need:`SWS_EM_02282`] defines a generic exception and [:need:`SWS_EM_02281`] associated error codes. An `ara::exec::ExecutionErrorEvent`_ signals the occurrence of such an Error in a Function Group. The attribute `ara::exec::ExecutionErrorEvent.executionError`_ identifies the associated error.
   
   An error is also associated with a domain, as identified by the type `ara::exec::ExecErrorDomain`_, see [:need:`SWS_EM_02284`]. The domain can be obtained from an exception via the function `SWS_EM_02290.ara::exec::GetExecErrorDomain`_. The domain provides the method `SWS_EM_02287.ara::exec::ExecErrorDomain::Name`_ which returns a string constant, more specifically the NULL-terminated string "Exec", see [:need:`SWS_EM_02292`]. It also provides a means to obtain the message associated with an error code via the method `SWS_EM_02288.ara::exec::ExecErrorDomain::Message`_.
   
   (`RS_EM_00150`_)
   
   .. verify:: All responses from the `Execution Management`_ towards its child processes as well as to `State Management`_ can retrieve the defined errors. 
      :id: VC_SWS_EM_02547
      
      Any spawned process from `Execution Management`_ can retrieve the specific error via the `SWS_EM_02290.ara::exec::GetExecErrorDomain`_.
      The `State Management`_ daemon can retrieve the specific error code via `SWS_EM_02290.ara::exec::GetExecErrorDomain`_.
   
.. sw_req:: Create error information
   :id: SWS_EM_02548
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_STATE_CLIENT
   
   `Execution Management`_ shall provide a means to create error information.
   
   The function `SWS_EM_02289.ara::exec::ExecErrorDomain::ThrowAsException`_ takes an error code as parameter. It creates a new instance of `ara::exec::ExecException`_ from the error code and throws it as a C++ exception. This error code can be created via the function `SWS_EM_02291.ara::exec::MakeErrorCode`_.
   
   (`RS_EM_00150`_)
   
   .. verify:: The function `SWS_EM_02289.ara::exec::ExecErrorDomain::ThrowAsException`_ creates a C++ exception.
      :id: VC_SWS_EM_02548
      
      Whenever an error happens during a state transition, or when starting, running, stopping a process, the function `SWS_EM_02289.ara::exec::ExecErrorDomain::ThrowAsException`_ can created the corresponding exception.
   
