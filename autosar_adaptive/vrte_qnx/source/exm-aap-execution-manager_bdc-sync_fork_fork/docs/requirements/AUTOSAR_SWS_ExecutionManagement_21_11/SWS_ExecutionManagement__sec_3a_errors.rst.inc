Errors
======

The `Execution Management`_ cluster implements an error handling based on *ara::core::Result*. The errors supported by the `Execution Management`_ cluster are listed in section `Execution Management error codes`_.


Execution Management error codes
--------------------------------

.. sw_req:: SWS_EM_02281
   :id: SWS_EM_02281
   :dng_id: 199006
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_ARA_EXEC_EXECUTION_CLIENT,
      SC_EXM_STATE_CLIENT

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ExecErrc\ _`ara::exec::ExecErrc`                                                                                                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::exec                                                                                                                                                                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                                                                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class ExecErrc : ara::core::ErrorDomain::CodeType {...};``                                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Values:**          | kGeneralError= 1\ _`ara::exec::ExecErrc.kGeneralError`                                             | Some unspecified error occurred                                                                                      |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kInvalidArguments= 2\ _`ara::exec::ExecErrc.kInvalidArguments`                                     | Invalid argument was passed                                                                                          |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kCommunicationError= 3\ _`ara::exec::ExecErrc.kCommunicationError`                                 | Communication error occurred                                                                                         |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kMetaModelError= 4\ _`ara::exec::ExecErrc.kMetaModelError`                                         | Wrong meta model identifier passed to a function                                                                     |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kCancelled= 5\ _`ara::exec::ExecErrc.kCancelled`                                                   | Transition to the requested Function Group state was cancelled by a newer request                                    |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kFailed= 6\ _`ara::exec::ExecErrc.kFailed`                                                         | Requested operation could not be performed                                                                           |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kFailedUnexpectedTerminationOnExit= 7\ _`ara::exec::ExecErrc.kFailedUnexpectedTerminationOnExit`   | Unexpected Termination during transition in Process of previous Function Group State happened                        |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kFailedUnexpectedTerminationOnEnter= 8\ _`ara::exec::ExecErrc.kFailedUnexpectedTerminationOnEnter` | Unexpected Termination during transition in Process of target Function Group State happened                          |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kInvalidTransition= 9\ _`ara::exec::ExecErrc.kInvalidTransition`                                   | Transition invalid (e.g. report kRunning when already in Running Process State)                                      |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kAlreadyInState= 10\ _`ara::exec::ExecErrc.kAlreadyInState`                                        | Transition to the requested Function Group state failed because it is already in requested state                     |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kInTransitionToSameState= 11\ _`ara::exec::ExecErrc.kInTransitionToSameState`                      | Transition to the requested Function Group state failed because transition to requested state is already in progress |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kNoTimeStamp= 12\ _`ara::exec::ExecErrc.kNoTimeStamp`                                              | DeterministicClient time stamp information is not available                                                          |
   +                      +----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | kCycleOverrun= 13\ _`ara::exec::ExecErrc.kCycleOverrun`                                            | Deterministic activation cycle time exceeded                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/exec/exec_error_domain.h"                                                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Defines an enumeration class for the Execution Management error codes.                                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00130`_, `RS_AP_00122`_, `RS_AP_00127`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02281

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecException type
------------------

.. sw_req:: SWS_EM_02282
   :id: SWS_EM_02282
   :dng_id: 199004
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +------------------+-----------------------------------------------------------------------------+
   | **Kind:**        | class                                                                       |
   +------------------+-----------------------------------------------------------------------------+
   | **Symbol:**      | ExecException\ _`ara::exec::ExecException`                                  |
   +------------------+-----------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                                         |
   +------------------+-----------------------------------------------------------------------------+
   | **Base class:**  | ara::core::Exception                                                        |
   +------------------+-----------------------------------------------------------------------------+
   | **Syntax:**      | ``class ExecException : public Exception {...};``                           |
   +------------------+-----------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/exec_error_domain.h"                                     |
   +------------------+-----------------------------------------------------------------------------+
   | **Description:** | Defines a class for exceptions to be thrown by the Execution Management.    |
   +------------------+-----------------------------------------------------------------------------+


   (`RS_AP_00130`_, `RS_AP_00122`_, `RS_AP_00127`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02282

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecException::ExecException
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02283
   :id: SWS_EM_02283
   :dng_id: 199003
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ExecException(ara::core::ErrorCode errorCode)\ _`SWS_EM_02283.ara::exec::ExecException::ExecException`    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecException                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``explicit ExecException (ara::core::ErrorCode errorCode) noexcept;``                                     |
   +-----------------------+-----------------------------------------------------------------------------------------+-----------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_EM_02283.ara::exec::ExecException::ExecException.errorCode` | The error code. |
   +-----------------------+-----------------------------------------------------------------------------------------+-----------------+
   | **Exception Safety:** | noexcept                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                                                                   |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructs a new ExecException object containing an error code.                                           |
   +-----------------------+-----------------------------------------------------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00130`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02283

      Implement a test that strictly follows the interface specification. Build and run shall pass.


GetExecErrorDomain function
---------------------------

.. sw_req:: SWS_EM_02290
   :id: SWS_EM_02290
   :dng_id: 199000
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetExecErrorDomain()\ _`SWS_EM_02290.ara::exec::GetExecErrorDomain`                       |
   +-----------------------+-------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::exec                                                                       |
   +-----------------------+-------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const ara::core::ErrorDomain& GetExecErrorDomain () noexcept;``                         |
   +-----------------------+--------------------------------+----------------------------------------------------------+
   | **Return value:**     | const ara::core::ErrorDomain & | Return a reference to the global ExecErrorDomain object. |
   +-----------------------+--------------------------------+----------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                  |
   +-----------------------+-------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------+
   | **Description:**      | Returns a reference to the global ExecErrorDomain object.                                 |
   +-----------------------+-------------------------------------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00130`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02290

      Implement a test that strictly follows the interface specification. Build and run shall pass.


MakeErrorCode function
----------------------

.. sw_req:: SWS_EM_02291
   :id: SWS_EM_02291
   :dng_id: 198998
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                        |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | MakeErrorCode(ara::exec::ExecErrc code, ara::core::ErrorDomain::SupportDataType data)\ _`SWS_EM_02291.ara::exec::MakeErrorCode` |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::exec                                                                                                             |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::ErrorCode MakeErrorCode (ara::exec::ExecErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept;``       |
   +-----------------------+--------------------------------------------------------------------------------+------------------------------------------------+
   | **Parameters (in):**  | code\ _`ARCppParam_SWS_EM_02291.ara::exec::MakeErrorCode.code`                 | Error code number.                             |
   +                       +--------------------------------------------------------------------------------+------------------------------------------------+
   |                       | data\ _`ARCppParam_SWS_EM_02291.ara::exec::MakeErrorCode.data`                 | Vendor defined data associated with the error. |
   +-----------------------+--------------------------------------------------------------------------------+------------------------------------------------+
   | **Return value:**     | ara::core::ErrorCode                                                           | An ErrorCode object.                           |
   +-----------------------+--------------------------------------------------------------------------------+------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                        |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                                                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Creates an instance of ErrorCode.                                                                                               |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00130`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02291

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecErrorDomain type
--------------------

The error handling requires an *ara::core::ErrorDomain*, which can be used to check the errors returned via *ara::core::Result*.

.. sw_req:: SWS_EM_02284
   :id: SWS_EM_02284
   :dng_id: 198995
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +------------------+------------------------------------------------------------------------+
   | **Kind:**        | class                                                                  |
   +------------------+------------------------------------------------------------------------+
   | **Symbol:**      | ExecErrorDomain\ _`ara::exec::ExecErrorDomain`                         |
   +------------------+------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::exec                                                    |
   +------------------+------------------------------------------------------------------------+
   | **Base class:**  | ara::core::ErrorDomain                                                 |
   +------------------+------------------------------------------------------------------------+
   | **Syntax:**      | ``class ExecErrorDomain final : public ErrorDomain {...};``            |
   +------------------+------------------------------------------------------------------------+
   | **Unique ID:**   | 0x8000'0000'0000'0202                                                  |
   +------------------+------------------------------------------------------------------------+
   | **Header file:** | #include "ara/exec/exec_error_domain.h"                                |
   +------------------+------------------------------------------------------------------------+
   | **Description:** | Defines a class representing the Execution Management error domain.    |
   +------------------+------------------------------------------------------------------------+


   (`RS_AP_00130`_, `RS_AP_00122`_, `RS_AP_00127`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02284

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecErrorDomain::ExecErrorDomain
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02286
   :id: SWS_EM_02286
   :dng_id: 198994
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-----------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Symbol:**           | ExecErrorDomain()\ _`SWS_EM_02286.ara::exec::ExecErrorDomain::ExecErrorDomain`    |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecErrorDomain                                                  |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Syntax:**           | ``ExecErrorDomain () noexcept;``                                                  |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                                           |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Description:**      | Constructs a new ExecErrorDomain object.                                          |
   +-----------------------+-----------------------------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00130`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02286

      Implement a test that strictly follows the interface specification. Build and run shall pass.


ExecErrorDomain::Name
^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02287
   :id: SWS_EM_02287
   :dng_id: 198992
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+------------------------------------------------------------+
   | **Kind:**             | function                                                   |
   +-----------------------+------------------------------------------------------------+
   | **Symbol:**           | Name()\ _`SWS_EM_02287.ara::exec::ExecErrorDomain::Name`   |
   +-----------------------+------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecErrorDomain                           |
   +-----------------------+------------------------------------------------------------+
   | **Syntax:**           | ``const char* Name () const noexcept override;``           |
   +-----------------------+--------------------------------------------------+---------+
   | **Return value:**     | const char \*                                    | "Exec". |
   +-----------------------+--------------------------------------------------+---------+
   | **Exception Safety:** | noexcept                                                   |
   +-----------------------+------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                    |
   +-----------------------+------------------------------------------------------------+
   | **Description:**      | Returns a string constant associated with ExecErrorDomain. |
   +-----------------------+------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00130`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02287

      Implement a test that strictly follows the interface specification. Build and run shall pass.
      Note that it is not possible (or relevant) to test for the "override" qualifier.

.. sw_req:: SWS_EM_02292
   :id: SWS_EM_02292
   :dng_id: 198991
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   ExecErrorDomain::Name shall return the NULL-terminated string "Exec".

   (`RS_AP_00128`_)

   .. verify:: ExecErrorDomain::Name returs Null-terminated string "Exec"
      :id: VC_SWS_EM_02292

      ExecErrorDomain::Name returs Null-terminated string "Exec"


ExecErrorDomain::Message
^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02288
   :id: SWS_EM_02288
   :dng_id: 198989
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Message(CodeType errorCode)\ _`SWS_EM_02288.ara::exec::ExecErrorDomain::Message`                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecErrorDomain                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Message (CodeType errorCode) const noexcept override;``                                                             |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_EM_02288.ara::exec::ExecErrorDomain::Message.errorCode` | The error code number.                      |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------------------+
   | **Return value:**     | const char \*                                                                       | The message associated with the error code. |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                                                                                           |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Returns the message associated with errorCode.                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00130`_, `RS_AP_00132`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02288

      Implement a test that strictly follows the interface specification. Build and run shall pass.
      Note that it is not possible (or relevant) to test for the "override" qualifier.

ExecErrorDomain::ThrowAsException
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_EM_02289
   :id: SWS_EM_02289
   :dng_id: 198987
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by:
      PUB_ARA_EXM_STATECLIENT,
      PUB_ARA_EXM_EXECUTIONCLIENT,
      SC_EXM_EXCLT,
      SC_EXM_STATE_CLIENT

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ThrowAsException(const ara::core::ErrorCode &errorCode)\ _`SWS_EM_02289.ara::exec::ExecErrorDomain::ThrowAsException` |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::exec::ExecErrorDomain                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ThrowAsException (const ara::core::ErrorCode &errorCode) const noexcept(false) override;``                     |
   +-----------------------+-------------------------------------------------------------------------------------------------+---------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_EM_02289.ara::exec::ExecErrorDomain::ThrowAsException.errorCode`    | The error to throw. |
   +-----------------------+-------------------------------------------------------------------------------------------------+---------------------+
   | **Return value:**     | None                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept(false)                                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/exec/exec_error_domain.h"                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Creates a new instance of ExecException from errorCode and throws it as a C++ exception.                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00130`_)

   .. verify:: Implement a test that strictly follows the interface specification. Build and run shall pass.
      :id: VC_SWS_EM_02289

      Implement a test that strictly follows the interface specification. Build and run shall pass.
      Note that it is not possible (or relevant) to test for the "override" qualifier.

