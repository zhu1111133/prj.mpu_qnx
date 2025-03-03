Class Definitions
=================

As specified in [AUTOSAR_SWS_AdaptiveCore] AUTOSAR Adaptive Platform requires initialization and deinitialization, please see [SWS_CORE_10001] and [SWS_CORE_10002] for more details. Usage of `Execution Management`_ API before a call to [ara::core::Initialize], or after [ara::core::Deinitialize] is considered to be a systematic error and should result in a violation (see [SWS_CORE_90020]).


ExecutionClient class
---------------------

The Execution State API provides the functionality for a `process`_ to report its state to the `Execution Management`_.

.. sw_req:: SWS_EM_02001
   :id: SWS_EM_02001
   :dng_id: 153446
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_UTILS

   +------------------+---------------------------------------------------------+
   | **Kind:**        | class                                                   |
   +------------------+---------------------------------------------------------+
   | **Symbol:**      | ExecutionClient\ _`ara::exec::ExecutionClient`          |
   +------------------+---------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                     |
   +------------------+---------------------------------------------------------+
   | **Syntax:**      | ``class ExecutionClient final {...};``                  |
   +------------------+---------------------------------------------------------+
   | **Header file:** | #include "ara/exec/execution_client.h"                  |
   +------------------+---------------------------------------------------------+
   | **Description:** | Class to implement operations on Execution Client.      |
   +------------------+---------------------------------------------------------+


   (`RS_EM_00103`_)

   .. verify:: It shall be possible to use the ExecutionClient from the mentioned header.
      :id: VC_SWS_EM_02001

     It shall be possible to use the ExecutionClient from the mentioned header.

ExecutionClient::ExecutionClient
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02030
   :id: SWS_EM_02030
   :dng_id: 153449
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_UTILS

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ExecutionClient()\ _`SWS_EM_02030.ara::exec::ExecutionClient::ExecutionClient`                                                                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecutionClient                                                                                                                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ExecutionClient () noexcept;``                                                                                                                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/execution_client.h"                                                                                                                                                                                     |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor that creates the Execution Client .                                                                                                                                                                            |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | Constructor for ExecutionClient which opens the Execution Management communication channel (e.g. POSIX FIFO) for reporting the Execution State. Each Process shall create an instance of this class to report its state    |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00103`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02030

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecutionClient::~ExecutionClient
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02002
   :id: SWS_EM_02002
   :dng_id: 153452
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_UTILS

   +-----------------------+------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                           |
   +-----------------------+------------------------------------------------------------------------------------+
   | **Symbol:**           | ~ExecutionClient()\ _`SWS_EM_02002.ara::exec::ExecutionClient::ExecutionClient`    |
   +-----------------------+------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecutionClient                                                   |
   +-----------------------+------------------------------------------------------------------------------------+
   | **Syntax:**           | ``~ExecutionClient () noexcept;``                                                  |
   +-----------------------+------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                           |
   +-----------------------+------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/execution_client.h"                                             |
   +-----------------------+------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of the Execution Client instance .                                      |
   +-----------------------+------------------------------------------------------------------------------------+


   (`RS_EM_00103`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02002

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecutionClient::ReportExecutionState
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02003
   :id: SWS_EM_02003
   :dng_id: 153455
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte;dasy_idc5
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_UTILS


   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ReportExecutionState(ExecutionState state)\ _`SWS_EM_02003.ara::exec::ExecutionClient::ReportExecutionState`                                                                                                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecutionClient                                                                                                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<void> ReportExecutionState (ara::exec::ExecutionState state) const noexcept;``                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | state\ _`ARCppParam_SWS_EM_02003.ara::exec::ExecutionClient::ReportExecutionState.state` | Value of the Execution State                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                                                | An instance of ara::core::Result. The instance holds an ErrorCode containing either one of the specified errors or a void-value. |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kGeneralError                                                       | if some unspecified error occurred                                                                                               |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kCommunicationError                                                 | Communication error between Application and Execution Management, e.g. unable to report state for Non-reporting Process.         |
   +                       +------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kInvalidTransition                                                  | Invalid transition request (e.g. to Running when already in Running state)                                                       |
   +-----------------------+------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/execution_client.h"                                                                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Interface for a Process to report its internal state to Execution Management.                                                                                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00103`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02003

      Implement a test that strictly follows the interface specification. Build and run shall pass.

.. sw_req:: Reporting Non-reporting Process
   :id: SWS_EM_01403
   :dng_id: 198958
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT

   `SWS_EM_02003.ara::exec::ExecutionClient::ReportExecutionState`_ shall return error `ara::exec::ExecErrc.kCommunicationError`_ when invoked by a `Non-reporting Process`_.

   (`RS_EM_00103`_)

   .. verify:: Child processes started by EXM, which are marked as non-reporting processes shall not communicate with EXM daemon.
      :id: VC_SWS_EM_01403

      Based on the File Descriptor it shall be possible to determine if the process is a non-reporting process and therefore trigger an error if communication is done.


WorkerRunnable class
--------------------

The ``WorkerRunnable``  class provides a base-class defining the expected interface for :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` worker definition.

.. sw_req:: SWS_EM_02510
   :id: SWS_EM_02510
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**           | class                                                                                                                                                                     |
   +---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**         | WorkerRunnable\ _`ara::exec::WorkerRunnable`                                                                                                                              |
   +---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**          | namespace ara::exec                                                                                                                                                       |
   +---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**         | ``template <typename ValueType>``                                                                                                                                         |
   |                     |                                                                                                                                                                           |
   |                     | ``class WorkerRunnable {...};``                                                                                                                                           |
   +---------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | **Template param:** | typename ValueType\ _`ARCppTemplateParam_SWS_EM_02510.ara::exec::WorkerRunnable.typenameValueType` | Value type of Container passed to DeterministicClient::RunWorkerPool |
   +---------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------+
   | **Header file:**    | #include "ara/exec/worker_runnable.h"                                                                                                                                     |
   +---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**    | Base-class for implementation of worker runnable for Deterministic Client.                                                                                                |
   +---------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00116`_, `RS_AP_00122`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02510

      <Verification criteria text> "todo"


WorkerRunnable::Run
^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02520
   :id: SWS_EM_02520
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | Run(ValueType &element, ara::exec::WorkerThread &t)\ _`SWS_EM_02520.ara::exec::WorkerRunnable::Run`                          |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::exec::WorkerRunnable                                                                                              |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void Run (ValueType &element, ara::exec::WorkerThread &t)=0;``                                                     |
   +----------------------+----------------------------------------------------------------------------+-------------------------------------------------+
   | **Parameters (in):** | element\ _`ARCppParam_SWS_EM_02520.ara::exec::WorkerRunnable::Run.element` | Reference to container element                  |
   +                      +----------------------------------------------------------------------------+-------------------------------------------------+
   |                      | t\ _`ARCppParam_SWS_EM_02520.ara::exec::WorkerRunnable::Run.t`             | Reference to worker thread (for random numbers) |
   +----------------------+----------------------------------------------------------------------------+-------------------------------------------------+
   | **Return value:**    | None                                                                                                                         |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/exec/worker_runnable.h"                                                                                        |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Deterministic client worker runnable.                                                                                        |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00120`_, `RS_AP_00121`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02520

      <Verification criteria text> "todo"


WorkerThread class
------------------

The ``WorkerThread``  class provides class defining the expected interface for :ref:`DeterministicClient<ARMetaClass_DeterministicClient>` worker threads, in particular, access to deterministic random numbers.

.. sw_req:: SWS_EM_02530
   :id: SWS_EM_02530
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +------------------+----------------------------------------------------------------+
   | **Kind:**        | class                                                          |
   +------------------+----------------------------------------------------------------+
   | **Symbol:**      | WorkerThread\ _`ara::exec::WorkerThread`                       |
   +------------------+----------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                            |
   +------------------+----------------------------------------------------------------+
   | **Syntax:**      | ``class WorkerThread {...};``                                  |
   +------------------+----------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/worker_thread.h"                            |
   +------------------+----------------------------------------------------------------+
   | **Description:** | Class to implement worker thread for Deterministic Client .    |
   +------------------+----------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00116`_, `RS_AP_00122`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02530

      <Verification criteria text> "todo"


WorkerThread::WorkerThread
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02531
   :id: SWS_EM_02531
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +------------------+--------------------------------------------------------------------------+
   | **Kind:**        | function                                                                 |
   +------------------+--------------------------------------------------------------------------+
   | **Symbol:**      | WorkerThread()\ _`SWS_EM_02531.ara::exec::WorkerThread::WorkerThread`    |
   +------------------+--------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::WorkerThread                                            |
   +------------------+--------------------------------------------------------------------------+
   | **Syntax:**      | ``WorkerThread ();``                                                     |
   +------------------+--------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/worker_thread.h"                                      |
   +------------------+--------------------------------------------------------------------------+
   | **Description:** | Constructor .                                                            |
   +------------------+--------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00122`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02531

      <Verification criteria text> "todo"


WorkerThread::~WorkerThread
^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02532
   :id: SWS_EM_02532
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +------------------+---------------------------------------------------------------------------+
   | **Kind:**        | function                                                                  |
   +------------------+---------------------------------------------------------------------------+
   | **Symbol:**      | ~WorkerThread()\ _`SWS_EM_02532.ara::exec::WorkerThread::WorkerThread`    |
   +------------------+---------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::WorkerThread                                             |
   +------------------+---------------------------------------------------------------------------+
   | **Syntax:**      | ``virtual ~WorkerThread ();``                                             |
   +------------------+---------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/worker_thread.h"                                       |
   +------------------+---------------------------------------------------------------------------+
   | **Description:** | Destructor .                                                              |
   +------------------+---------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00122`_, `RS_AP_00134`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02532

      <Verification criteria text> "todo"


WorkerThread::GetRandom
^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02540
   :id: SWS_EM_02540
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetRandom()\ _`SWS_EM_02540.ara::exec::WorkerThread::GetRandom`                          |
   +-----------------------+------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::WorkerThread                                                            |
   +-----------------------+------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``std::uint64_t GetRandom () noexcept;``                                                 |
   +-----------------------+------------------------------------------------------------+-----------------------------+
   | **Return value:**     | std::uint64_t                                              | Deterministic random number |
   +-----------------------+------------------------------------------------------------+-----------------------------+
   | **Exception Safety:** | noexcept                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/worker_thread.h"                                                      |
   +-----------------------+------------------------------------------------------------------------------------------+
   | **Description:**      | Returns a deterministic pseudo-random number which is unique for each container element. |
   +-----------------------+------------------------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00120`_, `RS_AP_00132`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02540

      <Verification criteria text> "todo"


DeterministicClient class
-------------------------

The ``DeterministicClient``  class provides the functionality for an `Application`_ to run a cyclic deterministic execution, see :ref:`Cyclic Deterministic Execution<sec_3a_DetExeCyclicDetExe>`. Each `Modelled Process`_ which needs support for cyclic deterministic execution has to instantiate this class.

.. sw_req:: SWS_EM_02210
   :id: SWS_EM_02210
   :dng_id: 153458
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +------------------+------------------------------------------------------------+
   | **Kind:**        | class                                                      |
   +------------------+------------------------------------------------------------+
   | **Symbol:**      | DeterministicClient\ _`ara::exec::DeterministicClient`     |
   +------------------+------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                        |
   +------------------+------------------------------------------------------------+
   | **Syntax:**      | ``class DeterministicClient final {...};``                 |
   +------------------+------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/deterministic_client.h"                 |
   +------------------+------------------------------------------------------------+
   | **Description:** | Class to implement operations on Deterministic Client .    |
   +------------------+------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00116`_, `RS_AP_00122`_, `RS_AP_00140`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02210

      <Verification criteria text> "todo"


DeterministicClient::DeterministicClient
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02211
   :id: SWS_EM_02211
   :dng_id: 153461
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DeterministicClient()\ _`SWS_EM_02211.ara::exec::DeterministicClient::DeterministicClient`                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``DeterministicClient () noexcept;``                                                                                                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor for DeterministicClient which opens the Execution Management communication channel (e.g. POSIX FIFO) to access a wait point for cyclic execution, a worker pool, deterministic random numbers and time stamps .    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_EM_00053`_, `RS_AP_00132`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02211

      <Verification criteria text> "todo"


DeterministicClient::~DeterministicClient
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02215
   :id: SWS_EM_02215
   :dng_id: 153464
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~DeterministicClient()\ _`SWS_EM_02215.ara::exec::DeterministicClient::DeterministicClient`    |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``~DeterministicClient () noexcept;``                                                          |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of the Deterministic Client instance .                                              |
   +-----------------------+------------------------------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_EM_00053`_, `RS_AP_00134`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02215

      <Verification criteria text> "todo"


DeterministicClient::WaitForActivation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02217
   :id: SWS_EM_02217
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | WaitForActivation()\ _`SWS_EM_02217.ara::exec::DeterministicClient::WaitForActivation`                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                                                                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<ara::exec::ActivationReturnType> WaitForActivation () noexcept;``                                                                                                               |
   +-----------------------+-------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< ActivationReturnType > | Process control value (or error) In the absence of an error, the return value contains the activation state defined by ara::exec::ActivationReturnType. |
   +-----------------------+-------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                            |
   +-----------------------+-------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kCycleOverrun        | The deterministic activation cycle time exceeded.                                                                                                       |
   +                       +-------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kFailed              | Requested operation could not be performed.                                                                                                             |
   +-----------------------+-------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Blocks and returns with a process control value when the next activation is triggered by the Runtime .                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00052`_, `RS_AP_00120`_, `RS_AP_00132`_, `RS_AP_00127`_, `RS_AP_00139`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02217

      <Verification criteria text> "todo"


DeterministicClient::RunWorkerPool
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02221
   :id: SWS_EM_02221
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | RunWorkerPool(WorkerRunnable< ValueType > &runnableObj, Container &container)\ _`SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool`                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``template <typename ValueType, typename Container>``                                                                                                                                                                                                                    |
   |                       |                                                                                                                                                                                                                                                                          |
   |                       | ``ara::core::Result<void> RunWorkerPool (ara::exec::WorkerRunnable< ValueType > &runnableObj, Container &container) noexcept;``                                                                                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Template param:**   | ValueType\ _`ARCppTemplateParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.ValueType`                                       | Element type of container                                                                                                  |
   +                       +---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   |                       | Container\ _`ARCppTemplateParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.Container`                                       | Container for which method WorkerRunnable::Run is invoked for each element                                                 |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | runnableObj\ _`ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.runnableObj`                                           | Object derived from WorkerRunnable that provides a method called Run(...), which will be called on every container element |
   +                       +---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   |                       | container\ _`ARCppParam_SWS_EM_02221.ara::exec::DeterministicClient::RunWorkerPool.container`                                               | C++ container which supports a standard iterator interface with - begin() - end() - operator\*() operator++                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void >                                                                                                                   | --                                                                                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                 |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::kFailed                                                                                                                          | Not in ActivationReturnType::kRun/ActivationReturnType::kInit cycle state                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                                                                                                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Run a deterministic worker pool.                                                                                                                                                                                                                                         |
   |                       |                                                                                                                                                                                                                                                                          |
   |                       | Uses a pool of Deterministic workers to call a method WorkerRunnable::Run for every element of the container. The sequential iteration is guaranteed by using the container's increment operator. The API provides the guarantee that no other iteration scheme is used. |
   |                       |                                                                                                                                                                                                                                                                          |
   |                       | This function shall not participate in overload resolution unless ValueType is compatible with Container::value_type.                                                                                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00053`_, `RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00132`_, `RS_AP_00127`_, `RS_AP_00139`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02221

      <Verification criteria text> "todo"


DeterministicClient::GetRandom
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02225
   :id: SWS_EM_02225
   :dng_id: 153473
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetRandom()\ _`SWS_EM_02225.ara::exec::DeterministicClient::GetRandom`                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``std::uint64_t GetRandom () noexcept;``                                                                                                                                                                                                                                 |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Return value:**     | std::uint64_t                                                                                                                                                                                                 | uint64_t 64 bit uniform distributed pseudo random number |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                                                                                                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Return deterministic sequence of random numbers.                                                                                                                                                                                                                         |
   |                       |                                                                                                                                                                                                                                                                          |
   |                       | This returns the next in a sequence of \`Deterministic' random numbers. Deterministic' means, that the returned random numbers are identical within redundant DeterministicClient::WaitForNextActivation() cycles, which are used within redundantly executed Processes. |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00053`_, `RS_AP_00120`_, `RS_AP_00132`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02225

      <Verification criteria text> "todo"


DeterministicClient::SetRandomSeed
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02226
   :id: SWS_EM_02226
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | SetRandomSeed(std::uint64_t seed)\ _`SWS_EM_02226.ara::exec::DeterministicClient::SetRandomSeed`                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void SetRandomSeed (std::uint64_t seed) noexcept;``                                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------+-----------------------------------------------------------+
   | **Parameters (in):**  | seed\ _`ARCppParam_SWS_EM_02226.ara::exec::DeterministicClient::SetRandomSeed.seed` | Random number seed to DeterministicClient::SetRandomSeed. |
   +-----------------------+-------------------------------------------------------------------------------------+-----------------------------------------------------------+
   | **Return value:**     | None                                                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Seed random number generator used for redundantly executed deterministic clients.                                                               |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00053`_, `RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00132`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02226

      <Verification criteria text> "todo"


DeterministicClient::GetActivationTime
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02231
   :id: SWS_EM_02231
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetActivationTime()\ _`SWS_EM_02231.ara::exec::DeterministicClient::GetActivationTime`                                                                                                                                                                                                                                                    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                                                                                                                                                                                                                      |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<ara::exec::DeterministicClient::TimeStamp> GetActivationTime () noexcept;``                                                                                                                                                                                                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------+
   | **Return value:**     | ara::core::Result< TimeStamp >                                                                                                                                                                                                                                                                    | TimeStamp of current activation cycle |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kNoTimeStamp                                                                                                                                                                                                                                                                 | Time stamp not available              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                                                                                                                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | TimeStamp of activation point.                                                                                                                                                                                                                                                                                                            |
   |                       |                                                                                                                                                                                                                                                                                                                                           |
   |                       | This method provides the timestamp that represents the point in time when the activation was triggered by DeterministicClient::WaitForNextActivation() with return value kRun. Subsequent calls within an activation cycle will always provide the same value. The same value will also be provided within redundantly executed Processes |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00053`_, `RS_AP_00120`_, `RS_AP_00127`_, `RS_AP_00132`_, `RS_AP_00139`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02231

      <Verification criteria text> "todo"


DeterministicClient::GetNextActivationTime
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02236
   :id: SWS_EM_02236
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :tags: vrte
   :reject_reason: The DeterminiticClient will be removed from EXM AUTOSAR 23-11. There is no plan for implementation in XAAP until then. See #41604.

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetNextActivationTime()\ _`SWS_EM_02236.ara::exec::DeterministicClient::GetNextActivationTime`                                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::DeterministicClient                                                                                                                                                                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<ara::exec::DeterministicClient::TimeStamp> GetNextActivationTime () noexcept;``                                                                                                                                                                                                                                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------+
   | **Return value:**     | ara::core::Result< TimeStamp >                                                                                                                                                                                                                                                                              | TimeStamp of next activation cycle |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                         |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kNoTimeStamp                                                                                                                                                                                                                                                                           | Time stamp not available           |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------+
   | **Header file:**      | #include "ara/exec/deterministic_client.h"                                                                                                                                                                                                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Timestamp of next activation point.                                                                                                                                                                                                                                                                                                              |
   |                       |                                                                                                                                                                                                                                                                                                                                                  |
   |                       | This method provides the timestamp that represents the point in time when the next activation will be triggered by DeterministicClient::WaitForNextActivation() with return value kRun. Subsequent calls within an activation cycle will always provide the same value. The same value will also be provided within redundantly executed Process |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00053`_, `RS_AP_00120`_, `RS_AP_00132`_, `RS_AP_00127`_, `RS_AP_00139`_)

   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02236

      <Verification criteria text> "todo"


FunctionGroup class
-------------------

An instance of this class will represent `Function Group`_ defined inside meta-model (ARXML). This class is intended to be an implementation specific representation, of information inside meta-model. Once created based on ARXML path, its internal value stays bounded to it for entire lifetime of a object.

.. sw_req:: SWS_EM_02263
   :id: SWS_EM_02263
   :dng_id: 199048
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                                         |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | FunctionGroup\ _`ara::exec::FunctionGroup`                                                                    |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                                                                           |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class FunctionGroup final {...};``                                                                          |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group.h"                                                                          |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Description:** | Class representing Function Group defined in meta-model (ARXML).                                              |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | Once created based on ARXML path, it's internal value stay bounded to it for entire lifetime of an object.    |
   +------------------+---------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02263

      Implement a test that strictly follows the interface specification. Build and run shall pass.

      The instantiated class only represents element configured in ARXML

FunctionGroup::Create
^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02323
   :id: SWS_EM_02323
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Create(ara::core::StringView metaModelIdentifier)\ _`SWS_EM_02323.ara::exec::FunctionGroup::Create`                                                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroup                                                                                                                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``static ara::core::Result<ara::exec::FunctionGroup> Create (ara::core::StringView metaModelIdentifier) noexcept;``                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | metaModelIdentifier\ _`ARCppParam_SWS_EM_02323.ara::exec::FunctionGroup::Create.metaModelIdentifier` | stringified meta model identifier (short name path) where path separator is '/'.                 |
   +-----------------------+------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< FunctionGroup >                                                                   | an instance of FunctionGroup, or ExecErrc error.                                                 |
   +-----------------------+------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kMetaModelError                                                                 | if metaModelIdentifier passed is incorrect (e.g. FunctionGroupState identifier has been passed). |
   +                       +------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kGeneralError                                                                   | if any other error occurs.                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group.h"                                                                                                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Named constructor for FunctionGroup.                                                                                                                                                                    |
   |                       |                                                                                                                                                                                                         |
   |                       | This method shall validate/verify meta-model path passed and perform FunctionGroup object creation.                                                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02323

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::FunctionGroup
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02321
   :id: SWS_EM_02321
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+-----------------------------------------------------------------------------+
   | **Kind:**        | function                                                                    |
   +------------------+-----------------------------------------------------------------------------+
   | **Symbol:**      | FunctionGroup()\ _`SWS_EM_02321.ara::exec::FunctionGroup::FunctionGroup`    |
   +------------------+-----------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::FunctionGroup                                              |
   +------------------+-----------------------------------------------------------------------------+
   | **Syntax:**      | ``FunctionGroup ()=delete;``                                                |
   +------------------+-----------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group.h"                                        |
   +------------------+-----------------------------------------------------------------------------+
   | **Description:** | Default constructor.                                                        |
   +------------------+-----------------------------------------------------------------------------+
   | **Notes:**       | Default constructor is deleted in favour of named constructor (Create).     |
   +------------------+-----------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02321

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::FunctionGroup (Copy Constructor)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02322
   :id: SWS_EM_02322
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                              |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | FunctionGroup(const FunctionGroup &other)\ _`SWS_EM_02322.ara::exec::FunctionGroup::FunctionGroup`    |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::FunctionGroup                                                                        |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::exec::FunctionGroup (const ara::exec::FunctionGroup &other)=delete;``                          |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group.h"                                                                  |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Description:** | Copy constructor.                                                                                     |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Notes:**       | To prevent problems with resource allocations during copy operation, this class is non-copyable.      |
   +------------------+-------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02322

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::FunctionGroup (Move Constructor)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02328
   :id: SWS_EM_02328
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +---------------------------+-----------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                      |
   +---------------------------+-----------------------------------------------------------------------------------------------+
   | **Symbol:**               | FunctionGroup(FunctionGroup &&other)\ _`SWS_EM_02328.ara::exec::FunctionGroup::FunctionGroup` |
   +---------------------------+-----------------------------------------------------------------------------------------------+
   | **Scope:**                | class ara::exec::FunctionGroup                                                                |
   +---------------------------+-----------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``ara::exec::FunctionGroup (ara::exec::FunctionGroup &&other) noexcept;``                     |
   +---------------------------+------------------------------------------------------------------------------------------+----+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_02328.ara::exec::FunctionGroup::FunctionGroup.other`          | -- |
   +---------------------------+------------------------------------------------------------------------------------------+----+
   | **Exception Safety:**     | noexcept                                                                                      |
   +---------------------------+-----------------------------------------------------------------------------------------------+
   | **Header file:**          | #include "ara/exec/function_group.h"                                                          |
   +---------------------------+-----------------------------------------------------------------------------------------------+
   | **Description:**          | Move constructor.                                                                             |
   +---------------------------+-----------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02328

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::operator= (Copy assignment operator)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02327
   :id: SWS_EM_02327
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                            |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Symbol:**      | operator=(const FunctionGroup &other)\ _`SWS_EM_02327.ara::exec::FunctionGroup::operator`           |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::FunctionGroup                                                                      |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::exec::FunctionGroup& operator= (const ara::exec::FunctionGroup &other)=delete;``             |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group.h"                                                                |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Description:** | Copy assignment operator.                                                                           |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Notes:**       | To prevent problems with resource allocations during copy operation, this class is non-copyable.    |
   +------------------+-----------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02327

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::operator= (Move assignment operator)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02329
   :id: SWS_EM_02329
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +---------------------------+---------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                              |
   +---------------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**               | operator=(FunctionGroup &&other)\ _`SWS_EM_02329.ara::exec::FunctionGroup::operator`  |
   +---------------------------+---------------------------------------------------------------------------------------+
   | **Scope:**                | class ara::exec::FunctionGroup                                                        |
   +---------------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**               | ``ara::exec::FunctionGroup& operator= (ara::exec::FunctionGroup &&other) noexcept;``  |
   +---------------------------+----------------------------------------------------------------------------------+----+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_02329.ara::exec::FunctionGroup::operator.other`       | -- |
   +---------------------------+----------------------------------------------------------------------------------+----+
   | **Return value:**         | FunctionGroup &                                                                  | -- |
   +---------------------------+----------------------------------------------------------------------------------+----+
   | **Exception Safety:**     | noexcept                                                                              |
   +---------------------------+---------------------------------------------------------------------------------------+
   | **Header file:**          | #include "ara/exec/function_group.h"                                                  |
   +---------------------------+---------------------------------------------------------------------------------------+
   | **Description:**          | Move assignment operator.                                                             |
   +---------------------------+---------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02329

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::~FunctionGroup
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02266
   :id: SWS_EM_02266
   :dng_id: 199043
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                     |
   +-----------------------+------------------------------------------------------------------------------+
   | **Symbol:**           | ~FunctionGroup()\ _`SWS_EM_02266.ara::exec::FunctionGroup::FunctionGroup`    |
   +-----------------------+------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroup                                               |
   +-----------------------+------------------------------------------------------------------------------+
   | **Syntax:**           | ``~FunctionGroup () noexcept;``                                              |
   +-----------------------+------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                     |
   +-----------------------+------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group.h"                                         |
   +-----------------------+------------------------------------------------------------------------------+
   | **Description:**      | Destructor of the FunctionGroup instance.                                    |
   +-----------------------+------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02266

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::operator==
^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02267
   :id: SWS_EM_02267
   :dng_id: 199041
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator==(const FunctionGroup &other)\ _`SWS_EM_02267.ara::exec::FunctionGroup::operator`                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroup                                                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``bool operator== (const ara::exec::FunctionGroup &other) const noexcept;``                                                                                                          |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | other\ _`ARCppParam_SWS_EM_02267.ara::exec::FunctionGroup::operator.other` | FunctionGroup instance to compare this one with.                                                        |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Return value:**     | bool                                                                       | true in case both FunctionGroups are representing exactly the same meta-model element, false otherwise. |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group.h"                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | eq operator to compare with other FunctionGroup instance.                                                                                                                            |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02267

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroup::operator!=
^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02268
   :id: SWS_EM_02268
   :dng_id: 199039
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator!=(const FunctionGroup &other)\ _`SWS_EM_02268.ara::exec::FunctionGroup::operator`                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroup                                                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``bool operator!= (const ara::exec::FunctionGroup &other) const noexcept;``                                                                                                          |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | other\ _`ARCppParam_SWS_EM_02268.ara::exec::FunctionGroup::operator.other` | FunctionGroup instance to compare this one with.                                                        |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Return value:**     | bool                                                                       | false in case both FunctionGroups are representing exactly the same meta-model element, true otherwise. |
   +-----------------------+----------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group.h"                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | uneq operator to compare with other FunctionGroup instance.                                                                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02268

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState class
------------------------

An instance of this class will represent `Function Group State`_ defined inside meta-model (ARXML). This class is intended to be an implementation specific representation, of information inside meta-model. Once created based on ARXML path, its internal value stays bounded to it for entire lifetime of a object.

.. sw_req:: SWS_EM_02269
   :id: SWS_EM_02269
   :dng_id: 199035
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                                         |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | FunctionGroupState\ _`ara::exec::FunctionGroupState`                                                          |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                                                                           |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class FunctionGroupState final {...};``                                                                     |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group_state.h"                                                                    |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Description:** | Class representing Function Group State defined in meta-model (ARXML).                                        |
   +------------------+---------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | Once created based on ARXML path, it's internal value stay bounded to it for entire lifetime of an object.    |
   +------------------+---------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02269

      Implement a test that strictly follows the interface specification. Build and run shall pass.

      The instantiated class only represents element configured in ARXML.

FunctionGroupState::Create
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02326
   :id: SWS_EM_02326
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Create(const FunctionGroup &functionGroup, ara::core::StringView metaModelIdentifier)\ _`SWS_EM_02326.ara::exec::FunctionGroupState::Create`                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroupState                                                                                                                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``static ara::core::Result<ara::exec::FunctionGroupState> Create (const ara::exec::FunctionGroup &functionGroup, ara::core::StringView metaModelIdentifier) noexcept;``                                 |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | functionGroup\ _`ARCppParam_SWS_EM_02326.ara::exec::FunctionGroupState::Create.functionGroup`             | the FunctionGroup instance the state shall be connected with.                               |
   +                       +-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   |                       | metaModelIdentifier\ _`ARCppParam_SWS_EM_02326.ara::exec::FunctionGroupState::Create.metaModelIdentifier` | stringified meta model identifier (short name path) where path separator is '/'.            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< FunctionGroupState >                                                                   | an instance of FunctionGroupState, or ExecErrorDomain error.                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kMetaModelError                                                                      | if metaModelIdentifier passed is incorrect (e.g. FunctionGroup identifier has been passed). |
   +                       +-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kGeneralError                                                                        | if any other error occurs.                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group_state.h"                                                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Named constructor for FunctionGroupState.                                                                                                                                                               |
   |                       |                                                                                                                                                                                                         |
   |                       | This method shall validate/verify meta-model path passed and perform FunctionGroupState object creation.                                                                                                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02326

      Implement a test that strictly follows the interface specification. Build and run shall pass.

      The instantiated class only represents element configured in ARXML.


FunctionGroupState::FunctionGroupState
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02324
   :id: SWS_EM_02324
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+--------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                   |
   +------------------+--------------------------------------------------------------------------------------------+
   | **Symbol:**      | FunctionGroupState()\ _`SWS_EM_02324.ara::exec::FunctionGroupState::FunctionGroupState`    |
   +------------------+--------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::FunctionGroupState                                                        |
   +------------------+--------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``FunctionGroupState ()=delete;``                                                          |
   +------------------+--------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group_state.h"                                                 |
   +------------------+--------------------------------------------------------------------------------------------+
   | **Description:** | Default constructor.                                                                       |
   +------------------+--------------------------------------------------------------------------------------------+
   | **Notes:**       | Default constructor is deleted in favour of named constructor (Create).                    |
   +------------------+--------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02324

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::FunctionGroupState (Copy Constructor)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02325
   :id: SWS_EM_02325
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                                  |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | FunctionGroupState(const FunctionGroupState &other)\ _`SWS_EM_02325.ara::exec::FunctionGroupState::FunctionGroupState`    |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::FunctionGroupState                                                                                       |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::exec::FunctionGroupState (const ara::exec::FunctionGroupState &other)=delete;``                                    |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group_state.h"                                                                                |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Copy constructor.                                                                                                         |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | To prevent problems with resource allocations during copy operation, this class is non-copyable.                          |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02325

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::FunctionGroupState (Move Constructor)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02331
   :id: SWS_EM_02331
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +---------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                          |
   +---------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | FunctionGroupState(FunctionGroupState &&other)\ _`SWS_EM_02331.ara::exec::FunctionGroupState::FunctionGroupState` |
   +---------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Scope:**                | class ara::exec::FunctionGroupState                                                                               |
   +---------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``ara::exec::FunctionGroupState (ara::exec::FunctionGroupState &&other) noexcept;``                               |
   +---------------------------+--------------------------------------------------------------------------------------------------------------+----+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_02331.ara::exec::FunctionGroupState::FunctionGroupState.other`                    | -- |
   +---------------------------+--------------------------------------------------------------------------------------------------------------+----+
   | **Exception Safety:**     | noexcept                                                                                                          |
   +---------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Header file:**          | #include "ara/exec/function_group_state.h"                                                                        |
   +---------------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Description:**          | Move constructor.                                                                                                 |
   +---------------------------+-------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02331

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::operator= (Copy assignment operator)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02330
   :id: SWS_EM_02330
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                               |
   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | operator=(const FunctionGroupState &other)\ _`SWS_EM_02330.ara::exec::FunctionGroupState::operator`    |
   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::exec::FunctionGroupState                                                                    |
   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::exec::FunctionGroupState& operator= (const ara::exec::FunctionGroupState &other)=delete;``      |
   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/function_group_state.h"                                                             |
   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Description:** | Copy assignment operator.                                                                              |
   +------------------+--------------------------------------------------------------------------------------------------------+
   | **Notes:**       | To prevent problems with resource allocations during copy operation, this class is non-copyable.       |
   +------------------+--------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02330

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::operator= (Move assignment operator)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02332
   :id: SWS_EM_02332
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +---------------------------+-------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                        |
   +---------------------------+-------------------------------------------------------------------------------------------------+
   | **Symbol:**               | operator=(FunctionGroupState &&other)\ _`SWS_EM_02332.ara::exec::FunctionGroupState::operator`  |
   +---------------------------+-------------------------------------------------------------------------------------------------+
   | **Scope:**                | class ara::exec::FunctionGroupState                                                             |
   +---------------------------+-------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``ara::exec::FunctionGroupState& operator= (ara::exec::FunctionGroupState &&other) noexcept;``  |
   +---------------------------+--------------------------------------------------------------------------------------------+----+
   | **DIRECTION NOT DEFINED** | other\ _`ARCppParam_SWS_EM_02332.ara::exec::FunctionGroupState::operator.other`            | -- |
   +---------------------------+--------------------------------------------------------------------------------------------+----+
   | **Return value:**         | FunctionGroupState &                                                                       | -- |
   +---------------------------+--------------------------------------------------------------------------------------------+----+
   | **Exception Safety:**     | noexcept                                                                                        |
   +---------------------------+-------------------------------------------------------------------------------------------------+
   | **Header file:**          | #include "ara/exec/function_group_state.h"                                                      |
   +---------------------------+-------------------------------------------------------------------------------------------------+
   | **Description:**          | Move assignment operator.                                                                       |
   +---------------------------+-------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02332

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::~FunctionGroupState
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02272
   :id: SWS_EM_02272
   :dng_id: 199030
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~FunctionGroupState()\ _`SWS_EM_02272.ara::exec::FunctionGroupState::FunctionGroupState`    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroupState                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``~FunctionGroupState () noexcept;``                                                        |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group_state.h"                                                  |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of the FunctionGroupState instance.                                              |
   +-----------------------+---------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02272

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::operator==
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02273
   :id: SWS_EM_02273
   :dng_id: 199028
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator==(const FunctionGroupState &other)\ _`SWS_EM_02273.ara::exec::FunctionGroupState::operator`                                                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroupState                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``bool operator== (const ara::exec::FunctionGroupState &other) const noexcept;``                                                                                                               |
   +-----------------------+---------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | other\ _`ARCppParam_SWS_EM_02273.ara::exec::FunctionGroupState::operator.other` | FunctionGroupState instance to compare this one with.                                                        |
   +-----------------------+---------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | bool                                                                            | true in case both FunctionGroupStates are representing exactly the same meta-model element, false otherwise. |
   +-----------------------+---------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group_state.h"                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | eq operator to compare with other FunctionGroupState instance.                                                                                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02273

      Implement a test that strictly follows the interface specification. Build and run shall pass.


FunctionGroupState::operator!=
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02274
   :id: SWS_EM_02274
   :dng_id: 199026
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator!=(const FunctionGroupState &other)\ _`SWS_EM_02274.ara::exec::FunctionGroupState::operator`                                                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::FunctionGroupState                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``bool operator!= (const ara::exec::FunctionGroupState &other) const noexcept;``                                                                                                               |
   +-----------------------+---------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | other\ _`ARCppParam_SWS_EM_02274.ara::exec::FunctionGroupState::operator.other` | FunctionGroupState instance to compare this one with.                                                        |
   +-----------------------+---------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | bool                                                                            | false in case both FunctionGroupStates are representing exactly the same meta-model element, true otherwise. |
   +-----------------------+---------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | Thread-safe                                                                                                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/function_group_state.h"                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | uneq operator to compare with other FunctionGroupState instance.                                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02274

      Implement a test that strictly follows the interface specification. Build and run shall pass.


StateClient class
-----------------

Class used to perform `Function Group`_ state management operation needed during lifetime of a `Machine`_. `State Management`_ during its own lifetime will need to start and stop software, that is intended to run on a `Machine`_ managed by it. This can be achieved by performing state transition of a `Function Group`_ to which required software is assigned. Integrator will assign software to run in a particular state (of `Function Group`_\ ) and `State Management`_ can start it, by requesting `Execution Management`_ to perform state transition (of this `Function Group`_\ ) to the mentioned state. `Execution Management`_ will then start mentioned software and report transition result back to `State Management`_. Please note that stopping software can be done in similar way (i.e. `Function Group`_ state transition, to a state in which software is not configured to be run).

.. sw_req:: SWS_EM_02275
   :id: SWS_EM_02275
   :dng_id: 199022
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                                                                                                                                                   |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | StateClient\ _`ara::exec::StateClient`                                                                                                                                                                                  |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                                                                                                                                                                                     |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class StateClient final {...};``                                                                                                                                                                                      |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/state_client.h"                                                                                                                                                                                      |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Class representing connection to Execution Management that is used to request Function Group state transitions (or other operations).                                                                                   |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | StateClient opens communication channel to Execution Management (e.g. POSIX FIFO). Each Process that intends to perform state management, shall create an instance of this class and it shall have rights to use it.    |
   +------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02275

      Implement a test that strictly follows the interface specification. Build and run shall pass.

      A Process that isn't configured with the SM role shall not be able to use the state client API

StateClient::StateClient
^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02276
   :id: SWS_EM_02276
   :dng_id: 199021
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                                                                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | StateClient(std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback)\ _`SWS_EM_02276.ara::exec::StateClient::StateClient`                                                                                                                                                                                                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::StateClient                                                                                                                                                                                                                                                                                                                                                                                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``explicit StateClient (std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback) noexcept;``                                                                                                                                                                                                                                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | undefinedStateCallback\ _`ARCppParam_SWS_EM_02276.ara::exec::StateClient::StateClient.undefinedStateCallback` | callback to be invoked by StateClient library if a FunctionGroup changes its state unexpectedly to an Undefined Function Group State, i.e. without previous request by SetState(). The affected FunctionGroup and ExecutionError is provided as an argument to the callback in form of ExecutionErrorEvent. |
   +-----------------------+---------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                                                                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/state_client.h"                                                                                                                                                                                                                                                                                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor that creates State Client instance.                                                                                                                                                                                                                                                                                                                                                                             |
   |                       |                                                                                                                                                                                                                                                                                                                                                                                                                             |
   |                       | Registers given callback which is called in case a Function Group changes its state unexpectedly to an Undefined Function Group State.                                                                                                                                                                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_, `RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02276

      Implement a test that strictly follows the interface specification. Build and run shall pass.


StateClient::~StateClient
^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02277
   :id: SWS_EM_02277
   :dng_id: 199019
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+------------------------------------------------------------------------+
   | **Kind:**             | function                                                               |
   +-----------------------+------------------------------------------------------------------------+
   | **Symbol:**           | ~StateClient()\ _`SWS_EM_02277.ara::exec::StateClient::StateClient`    |
   +-----------------------+------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::StateClient                                           |
   +-----------------------+------------------------------------------------------------------------+
   | **Syntax:**           | ``~StateClient () noexcept;``                                          |
   +-----------------------+------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                               |
   +-----------------------+------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/state_client.h"                                     |
   +-----------------------+------------------------------------------------------------------------+
   | **Description:**      | Destructor of the State Client instance.                               |
   +-----------------------+------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02277

      Implement a test that strictly follows the interface specification. Build and run shall pass.


StateClient::SetState
^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02278
   :id: SWS_EM_02278
   :dng_id: 199017
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                        |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | SetState(const FunctionGroupState &state)\ _`SWS_EM_02278.ara::exec::StateClient::SetState`                                                                                                                                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::StateClient                                                                                                                                                                                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Future<void> SetState (const ara::exec::FunctionGroupState &state) const noexcept;``                                                                                                                                                                               |
   +-----------------------+--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | state\ _`ARCppParam_SWS_EM_02278.ara::exec::StateClient::SetState.state` | representing meta-model definition of a state inside a specific Function Group. Execution Management will perform state transition from the current state to the state identified by this parameter. |
   +-----------------------+--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Future< void >                                                | void if requested transition is successful, otherwise it returns ExecErrorDomain error.                                                                                                              |
   +-----------------------+--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                        |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | thread-safe                                                                                                                                                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kCancelled                                          | if transition to the requested Function Group state was cancelled by a newer request                                                                                                                 |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kFailed                                             | if transition to the requested Function Group state failed                                                                                                                                           |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kFailedUnexpectedTerminationOnExit                  | if Unexpected Termination in Process of previous Function Group State happened.                                                                                                                      |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter                 | if Unexpected Termination in Process of target Function Group State happened.                                                                                                                        |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kInvalidArguments                                   | if arguments passed doesn't appear to be valid (e.g. after a software update, given functionGroup doesn't exist anymore)                                                                             |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kCommunicationError                                 | if StateClient can't communicate with Execution Management (e.g. IPC link is down)                                                                                                                   |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kAlreadyInState                                     | if the FunctionGroup is already in the requested state                                                                                                                                               |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kInTransitionToSameState                            | if a transition to the requested state is already ongoing                                                                                                                                            |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kInvalidTransition                                  | if transition to the requested state is prohibited (e.g. Off state for MachineFG)                                                                                                                    |
   +                       +--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kGeneralError                                       | if any other error occurs.                                                                                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/state_client.h"                                                                                                                                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Method to request state transition for a single Function Group.                                                                                                                                                                                                                 |
   |                       |                                                                                                                                                                                                                                                                                 |
   |                       | This method will request Execution Management to perform state transition and return immediately. Returned ara::core::Future can be used to determine result of requested transition.                                                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02278

      The kFailedUnexpectedTerminationOnExit error will not be tested, because it is removed in the AR 22-11 version (https://www.autosar.org/fileadmin/standards/adaptive/22-11/AUTOSAR_SWS_ExecutionManagement.pdf#page=124).
      The reason is SWS_EM_02314 mandates only logging of Unexpected Termination of terminating processes. The state transition itself will not fail. Therefore, this error code should be removed from StateClient's SetState method. As it seems that this error code is also not used anywhere else, it might also be deleted from the list of Execution Management error codes in chapter 8.3.1.

      The kGeneralError error cannot be tested within QT, because no scenario was found to reproduce it. This error is tested in exm::testing::T_SetState::FailureCase_GeneralError.

      Implement a test that strictly follows the interface specification. Build and run shall pass.

      State transition shall be triggered for the change to a configured function group state

Asynchronous nature of `SWS_EM_02278.ara::exec::StateClient::SetState`_ makes the returned *ara::core::Future* dependable on lifetime of the instance from which it was received. It is expected that once state change request is received by `Execution Management`_, it will be processed independently of lifetime of the instance from which it was requested.

Requesting the same `Function Group State`_ like before (independently if the previous state request is already finished or still ongoing) shall be prevented, because it might lead to unwanted execution dependencies. When the same `Function Group State`_ is to be requested again another state has to be requested before. Please note that `State Management`_ can repeat state transition request (to the same state) if previous transition ended with error. This is allowed because a failed state transition is considered as invalid `Function Group State`_.

Since `Execution Management`_ allows a new `SWS_EM_02278.ara::exec::StateClient::SetState`_ call to interrupt an ongoing transition and thus change the destination `Function Group State`_ of the transition, it may happen (especially in misconfigured system, or during the development phase) that some of `SWS_EM_02278.ara::exec::StateClient::SetState`_ requests will be issued by mistake. It is in the best interest of `Execution Management`_ to inform requester (instance of `ara::exec::StateClient`_\ ) of the ongoing transition, that it had been canceled by a newer request as soon as possible.

.. sw_req:: Canceling ongoing state transition
   :id: SWS_EM_02298
   :dng_id: 199014
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   When `Execution Management`_ receives `SWS_EM_02278.ara::exec::StateClient::SetState`_ request for a `Function Group`_ that is already under state transition. `Execution Management`_ shall cancel the ongoing state transition, by sending `ara::exec::ExecErrc.kCancelled`_ transition result to the requester, before accepting new request.

   (`RS_EM_00101`_)

   .. verify:: ExM receives SetState requests while still being in a start transition. It first cancels current transition and then initiates new state transition.
      :id: VC_SWS_EM_02298

      ExM receives SetState requests while still being in a start transition. It first cancels current transition and then initiates new state transition.

Please note that [:need:`SWS_EM_02298`] merely ensures that `Execution Management`_ first informs requester of the ongoing transition (instance of `ara::exec::StateClient`_\ ) about cancellation, before informing new requester that the new request has been accepted. Both requesters could be the same instance of `ara::exec::StateClient`_. There are no other requirements or assumtions on order in which requests from `SWS_EM_02278.ara::exec::StateClient::SetState`_ are processed.


StateClient::GetInitialMachineStateTransitionResult
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02279
   :id: SWS_EM_02279
   :dng_id: 199011
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetInitialMachineStateTransitionResult()\ _`SWS_EM_02279.ara::exec::StateClient::GetInitialMachineStateTransitionResult`                                                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::StateClient                                                                                                                                                                                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Future<void> GetInitialMachineStateTransitionResult () const noexcept;``                                                                                                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Future< void >                                                                                                                                                               | void if requested transition is successful, otherwise it returns ExecErrorDomain error. |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | thread-safe                                                                                                                                                                                                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kCancelled                                                                                                                                                         | if transition to the requested Function Group state was cancelled by a newer request    |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kFailed                                                                                                                                                            | if transition to the requested Function Group state failed                              |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kCommunicationError                                                                                                                                                | if StateClient can't communicate with Execution Management (e.g. IPC link is down)      |
   +                       +-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kGeneralError                                                                                                                                                      | if any other error occurs.                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/state_client.h"                                                                                                                                                                                                                                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Method to retrieve result of Machine State initial transition to Startup state.                                                                                                                                                                                                   |
   |                       |                                                                                                                                                                                                                                                                                   |
   |                       | This method allows State Management to retrieve result of a transition specified by SWS_EM_01023 and SWS_EM_02241. Please note that this transition happens once per machine life cycle, thus result delivered by this method shall not change (unless machine is started again). |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02279

      Implement a test that strictly follows the interface specification. Build and run shall pass.

      SM initially waits for GetInitialMachineStateTransitionResult() to be completed.

Please note that concerns about returned *ara::core::Future* from `SWS_EM_02278.ara::exec::StateClient::SetState`_ apply for `SWS_EM_02279.ara::exec::StateClient::GetInitialMachineStateTransitionResult`_.


StateClient::GetExecutionError
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02542
   :id: SWS_EM_02542
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT


   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetExecutionError(const ara::exec::FunctionGroup &functionGroup)\ _`SWS_EM_02542.ara::exec::StateClient::GetExecutionError`                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::StateClient                                                                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<ara::exec::ExecutionErrorEvent> GetExecutionError (const ara::exec::FunctionGroup &functionGroup) noexcept;``                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | functionGroup\ _`ARCppParam_SWS_EM_02542.ara::exec::StateClient::GetExecutionError.functionGroup` | Function Group of interest.                                                                      |
   +-----------------------+---------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< ara::exec::ExecutionErrorEvent >                                               | The execution error which changed the given Function Group to an Undefined Function Group State. |
   +-----------------------+---------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | thread-safe                                                                                                                                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Errors:**           | ara::exec::ExecErrc::kFailed                                                                      | Given Function Group is not in an Undefined Function Group State.                                |
   +                       +---------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   |                       | ara::exec::ExecErrc::kCommunicationError                                                          | if StateClient can't communicate with Execution Management (e.g. IPC link is down)               |
   +-----------------------+---------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/state_client.h"                                                                                                                                                                   |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Returns the execution error which changed the given Function Group to an Undefined Function Group State.                                                                                             |
   |                       |                                                                                                                                                                                                      |
   |                       | This function will return with error and will not return an ExecutionErrorEvent object, if the given Function Group is in a defined Function Group state again.                                      |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_EM_00101`_, `RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00132`_, `RS_AP_00128`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02542

      For failed function group GetExecutionError will provide execution error else ExecError::kFailed.


.. sw_req:: Default value for ExecutionError
   :id: SWS_EM_02543
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      SC_EXM_STATE_CLIENT

   In case of `Unexpected Termination`_ or `Unexpected Self-termination`_ of a `Modelled Process`_ which does not have an `StartupConfig.executionError`_ configured, `Execution Management`_ shall report the ``ExecutionError``  value 1.

   (`RS_EM_00101`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02543

      Implement a test that strictly follows the interface specification. Build and run shall pass.
