Type Definitions
================


ExecutionState
--------------

.. sw_req:: SWS_EM_02000
   :id: SWS_EM_02000
   :dng_id: 153432
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      SC_EXM_EXCLT,
      SC_EXM_UTILS
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                        |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ExecutionState\ _`ara::exec::ExecutionState`                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::exec                                                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class ExecutionState : std::uint8_t {...};``                                                                                                |
   +----------------------+----------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | **Values:**          | kRunning= 0\ _`ara::exec::ExecutionState.kRunning` | After a Process has been started by Execution Management, it reports ExecutionState kRunning. |
   +----------------------+----------------------------------------------------+-----------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/exec/execution_client.h"                                                                                                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Defines the internal states of a Process (see 7.3.1). Scoped Enumeration of uint8_t .                                                              |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_EM_00103`_)
   
   .. verify:: Check the implemented enum value against the specified value.
      :id: VC_SWS_EM_02000
      
      Check the implemented enum value against the specified value.
   
Please note that ExecutionState includes only states reportable by the `process`_ to `Execution Management`_ and therefore does not include enumerations e.g. the "Initializing" state mentioned in figure `Execution States`_ and `Interaction between states`_, which are an implied states for `Execution Management`_. The Initializing state starts when `process`_ is first scheduled (so no code executed yet) and ends when `ara::exec::ExecutionState.kRunning`_ is reported ([:need:`SWS_EM_01004`]). The Terminating state starts when termination is requested by `Execution Management`_ and ends when the `process`_ terminates ([:need:`SWS_EM_01404`]). For the reasons mentioned, `Execution Management`_ assumes that `process`_ is in initializing state until `ara::exec::ExecutionState.kRunning`_ will be reported by it.


ActivationReturnType
--------------------

.. sw_req:: SWS_EM_02201
   :id: SWS_EM_02201
   :dng_id: 153439
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                         |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ActivationReturnType\ _`ara::exec::ActivationReturnType`                                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::exec                                                                                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint32_t                                                                                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class ActivationReturnType : std::uint32_t {...};``                                                                                                                                          |
   +----------------------+----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Values:**          | kRegisterServices= 0\ _`ara::exec::ActivationReturnType.kRegisterServices` | application shall register communication services(this must be the only occasion for performing service registering)   |
   +                      +----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kServiceDiscovery= 1\ _`ara::exec::ActivationReturnType.kServiceDiscovery` | application shall do communication service discovery (this must be the only occasion for performing service discovery) |
   +                      +----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kInit= 2\ _`ara::exec::ActivationReturnType.kInit`                         | application shall initialize its internal data structures (once)                                                       |
   +                      +----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kRun= 3\ _`ara::exec::ActivationReturnType.kRun`                           | application shall perform its normal operation                                                                         |
   +                      +----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kTerminate= 4\ _`ara::exec::ActivationReturnType.kTerminate`               | deterministic execution shall terminate                                                                                |
   +----------------------+----------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/exec/deterministic_client.h"                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Defines the return codes for WaitForNextActivation operations. Scoped Enumeration of uint8_t .                                                                                                      |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_EM_00052`_, `RS_AP_00122`_, `RS_AP_00143`_, `RS_AP_00129`_)
   
   .. verify:: Check the implemented enum value against the specified value.
      :id: VC_SWS_EM_02201
      
      Check the implemented enum value against the specified value.
   

DeterministicClient::TimeStamp
------------------------------

.. sw_req:: SWS_EM_02203
   :id: SWS_EM_02203
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.
   
   +-------------------+----------------------------------------------------------------------------+
   | **Kind:**         | type alias                                                                 |
   +-------------------+----------------------------------------------------------------------------+
   | **Symbol:**       | TimeStamp\ _`ara::exec::DeterministicClient::TimeStamp`                    |
   +-------------------+----------------------------------------------------------------------------+
   | **Scope:**        | class ara::exec::DeterministicClient                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **Derived from:** | std::chrono::time_point<ara::core::SteadyClock>                            |
   +-------------------+----------------------------------------------------------------------------+
   | **Syntax:**       | ``using TimeStamp = std::chrono::time_point<ara::core::SteadyClock>;``     |
   +-------------------+----------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/exec/deterministic_client.h"                                 |
   +-------------------+----------------------------------------------------------------------------+
   | **Description:**  | Time stamp of deterministic cycles .                                       |
   +-------------------+----------------------------------------------------------------------------+

   
   (`RS_EM_00052`_, `RS_EM_00053`_, `RS_AP_00122`_, `RS_AP_00127`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02203
      
      <Verification criteria text> "todo"
   

ExecutionError
--------------

.. sw_req:: SWS_EM_02541
   :id: SWS_EM_02541
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT
   
   +-------------------+-------------------------------------------------+
   | **Kind:**         | type alias                                      |
   +-------------------+-------------------------------------------------+
   | **Symbol:**       | ExecutionError\ _`ara::exec::ExecutionError`    |
   +-------------------+-------------------------------------------------+
   | **Scope:**        | namespace ara::exec                             |
   +-------------------+-------------------------------------------------+
   | **Derived from:** | std::uint32_t                                   |
   +-------------------+-------------------------------------------------+
   | **Syntax:**       | ``using ExecutionError = std::uint32_t;``       |
   +-------------------+-------------------------------------------------+
   | **Header file:**  | #include "ara/exec/execution_error_event.h"     |
   +-------------------+-------------------------------------------------+
   | **Description:**  | Represents the execution error.                 |
   +-------------------+-------------------------------------------------+

   
   (`RS_EM_00101`_, `RS_AP_00122`_)
   
   .. verify:: ExecutionError is used in any error handling from APIs.
      :id: VC_SWS_EM_02541
      
      - ExecutionError is used in any error handling from APIs.
      - Implement a test that strictly follows the interface specification. Build and run shall pass.
   

ExecutionErrorEvent
-------------------

.. sw_req:: SWS_EM_02544
   :id: SWS_EM_02544
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: 
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT
   
   +------------------+---------------------------------------------------------------------------+
   | **Kind:**        | struct                                                                    |
   +------------------+---------------------------------------------------------------------------+
   | **Symbol:**      | ExecutionErrorEvent\ _`ara::exec::ExecutionErrorEvent`                    |
   +------------------+---------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                                       |
   +------------------+---------------------------------------------------------------------------+
   | **Syntax:**      | ``struct ExecutionErrorEvent final {...};``                               |
   +------------------+---------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/execution_error_event.h"                               |
   +------------------+---------------------------------------------------------------------------+
   | **Description:** | Represents an execution error event which happens in a Function Group.    |
   +------------------+---------------------------------------------------------------------------+

   
   (`RS_EM_00101`_, `RS_AP_00116`_, `RS_AP_00122`_, `RS_AP_00124`_, `RS_AP_00140`_)
   
   .. verify:: ExecutionErrorEvent is used in any error handling from APIs.
      :id: VC_SWS_EM_02544
      
      - ExecutionErrorEvent is used in any error handling from APIs.
      - Implement a test that strictly follows the interface specification. Build and run shall pass.
   

ExecutionErrorEvent::executionError
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02545
   :id: SWS_EM_02545
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: 
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT
   
   +------------------+-----------------------------------------------------------------------+
   | **Kind:**        | variable                                                              |
   +------------------+-----------------------------------------------------------------------+
   | **Symbol:**      | executionError\ _`ara::exec::ExecutionErrorEvent.executionError`      |
   +------------------+-----------------------------------------------------------------------+
   | **Scope:**       | struct ara::exec::ExecutionErrorEvent                                 |
   +------------------+-----------------------------------------------------------------------+
   | **Type:**        | ExecutionError                                                        |
   +------------------+-----------------------------------------------------------------------+
   | **Syntax:**      | ``ExecutionError executionError;``                                    |
   +------------------+-----------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/execution_error_event.h"                           |
   +------------------+-----------------------------------------------------------------------+
   | **Description:** | The execution error of the Process which unexpectedly terminated .    |
   +------------------+-----------------------------------------------------------------------+

   
   (`RS_EM_00101`_, `RS_AP_00124`_)
   
   .. verify:: ExecutionErrorEvent is used in any error handling from APIs.
      :id: VC_SWS_EM_02545
      
      - ExecutionErrorEvent is used in any error handling from APIs.
      - Implement a test that strictly follows the interface specification. Build and run shall pass.
   

ExecutionErrorEvent::functionGroup
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02546
   :id: SWS_EM_02546
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT
   
   +------------------+-------------------------------------------------------------------+
   | **Kind:**        | variable                                                          |
   +------------------+-------------------------------------------------------------------+
   | **Symbol:**      | functionGroup\ _`ara::exec::ExecutionErrorEvent.functionGroup`    |
   +------------------+-------------------------------------------------------------------+
   | **Scope:**       | struct ara::exec::ExecutionErrorEvent                             |
   +------------------+-------------------------------------------------------------------+
   | **Type:**        | FunctionGroup                                                     |
   +------------------+-------------------------------------------------------------------+
   | **Syntax:**      | ``FunctionGroup functionGroup;``                                  |
   +------------------+-------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/execution_error_event.h"                       |
   +------------------+-------------------------------------------------------------------+
   | **Description:** | The function group in which the error occurred .                  |
   +------------------+-------------------------------------------------------------------+

   
   (`RS_EM_00101`_, `RS_AP_00124`_)
   
   .. verify:: The functionGroup is used in the ExecutionError hanlding when errors occur during StateClient API calls.
      :id: VC_SWS_EM_02546
      
      - The functionGroup is used in the ExecutionError hanlding when errors occur during StateClient API calls.
      - Implement a test that strictly follows the interface specification. Build and run shall pass.
   
