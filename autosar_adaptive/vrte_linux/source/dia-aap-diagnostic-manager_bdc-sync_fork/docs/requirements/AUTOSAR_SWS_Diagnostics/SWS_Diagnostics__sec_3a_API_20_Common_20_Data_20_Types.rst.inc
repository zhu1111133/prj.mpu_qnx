API Common Data Types
=====================


C++ Diagnostic Error Types
--------------------------

.. sw_req:: Use of general ara::diag errors
   :id: SWS_DM_00544
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain, PUB_ara_diag_DiagReportingErrorDomain, PUB_ara_diag_DiagUdsNrcErrorDomain

   _`chap_3a_ErrorTypes`\ Any *Checked Error* of a service interface shall be reported via the return type as specified in
   `DOC_SWS_2d_AdaptivePlatformCore`_.

   (`RS_AP_00128`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00544

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

In *ara::diag*, there are the following types of Checked Errors:

#. Offer ara::diag errors: These errors can occur in a call of a any Offer interface method. They are defined in the error
   domain `ara::diag::DiagErrorDomain`_.
#. Reporting ara::diag errors: These errors can occur in a call of a ReportMonitorAction interface method. They are
   defined in the error domain `ara::diag::DiagErrorDomain`_.
#. UDS NRC ara::diag errors: These errors can be returned by the skeletons. They are defined in the error domain
   `ara::diag::DiagUdsNrcErrorDomain`_.

.. sw_req:: SWS_DM_00514
   :id: SWS_DM_00514
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                              |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DiagErrc\ _`ara::diag::DiagErrc`                                                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::diag                                                                                                                                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class DiagErrc : ara::core::ErrorDomain::CodeType {...};``                                                                                                                                        |
   +----------------------+--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   | **Values:**          | kAlreadyOffered= 101\ _`ara::diag::DiagErrc.kAlreadyOffered`                                           | The service is already offered.                                                                 |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kConfigurationMismatch= 102\ _`ara::diag::DiagErrc.kConfigurationMismatch`                             | monitor configuration does not match dext                                                       |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kDebouncingConfigurationInconsistent= 103\ _`ara::diag::DiagErrc.kDebouncingConfigurationInconsistent` | monitor debouncing configuration invalid, e.g. passed threshold larger than failed threshold... |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kReportIgnored= 104\ _`ara::diag::DiagErrc.kReportIgnored`                                             | Enable Conditions disabled, OC not started, ...                                                 |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kInvalidArgument= 105\ _`ara::diag::DiagErrc.kInvalidArgument`                                         | e.g. kPreFailed with internal debouncing                                                        |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kNotOffered= 106\ _`ara::diag::DiagErrc.kNotOffered`                                                   | Offer not called before reporting.                                                              |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kGenericError= 107\ _`ara::diag::DiagErrc.kGenericError`                                               | generic issue, e.g. connection to DM lost                                                       |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kNoSuchDTC= 108\ _`ara::diag::DiagErrc.kNoSuchDTC`                                                     | No DTC available.                                                                               |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kBusy= 109\ _`ara::diag::DiagErrc.kBusy`                                                               | Interface is busy with processing.                                                              |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kFailed= 110\ _`ara::diag::DiagErrc.kFailed`                                                           | Failed to process.                                                                              |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kMemoryError= 111\ _`ara::diag::DiagErrc.kMemoryError`                                                 | A memory error occurred during processing.                                                      |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kWrongDtc= 112\ _`ara::diag::DiagErrc.kWrongDtc`                                                       | A wrong DTC number was requested.                                                               |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kRejected= 113\ _`ara::diag::DiagErrc.kRejected`                                                       | Requested operation was rejected due to StateManagements/machines internal state.               |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kResetTypeNotSupported= 114\ _`ara::diag::DiagErrc.kResetTypeNotSupported`                             | The requested Diagnostic reset type is not supported by the Diagnostic Address instance.        |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kRequestFailed= 115\ _`ara::diag::DiagErrc.kRequestFailed`                                             | Diagnostic request could not be performed successfully.                                         |
   +                      +--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kCustomResetTypeNotSupported\ _`ara::diag::DiagErrc.kCustomResetTypeNotSupported`                      | The requested Diagnostic custom reset type is not supported by the Diagnostic Address instance. |
   +----------------------+--------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/diag_error_domain.h"                                                                                                                                                                  |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Specifies the types of internal errors that can occur upon calling Offer or ReportMonitorAction.                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00514

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00515
   :id: SWS_DM_00515
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +------------------+-------------------------------------------------------+
   | **Kind:**        | class                                                 |
   +------------------+-------------------------------------------------------+
   | **Symbol:**      | DiagException\ _`ara::diag::DiagException`            |
   +------------------+-------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                   |
   +------------------+-------------------------------------------------------+
   | **Base class:**  | ara::core::Exception                                  |
   +------------------+-------------------------------------------------------+
   | **Syntax:**      | ``class DiagException : public Exception {...};``     |
   +------------------+-------------------------------------------------------+
   | **Header file:** | #include "ara/diag/diag_error_domain.h"               |
   +------------------+-------------------------------------------------------+
   | **Description:** | Exception type thrown by Diag classes.                |
   +------------------+-------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00515

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00516
   :id: SWS_DM_00516
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DiagException(ara::core::ErrorCode err)\ _`SWS_DM_00516.ara::diag::DiagException::DiagException` |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagException                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``explicit DiagException (ara::core::ErrorCode err) noexcept;``                                  |
   +-----------------------+----------------------------------------------------------------------------------+---------------+
   | **Parameters (in):**  | err\ _`ARCppParam_SWS_DM_00516.ara::diag::DiagException::DiagException.err`      | the ErrorCode |
   +-----------------------+----------------------------------------------------------------------------------+---------------+
   | **Exception Safety:** | noexcept                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Description:**      | Construct a new DiagException from an ErrorCode.                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00516

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00517
   :id: SWS_DM_00517
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +------------------+-----------------------------------------------------------------+
   | **Kind:**        | class                                                           |
   +------------------+-----------------------------------------------------------------+
   | **Symbol:**      | DiagErrorDomain\ _`ara::diag::DiagErrorDomain`                  |
   +------------------+-----------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                             |
   +------------------+-----------------------------------------------------------------+
   | **Base class:**  | ara::core::ErrorDomain                                          |
   +------------------+-----------------------------------------------------------------+
   | **Syntax:**      | ``class DiagErrorDomain final : public ErrorDomain {...};``     |
   +------------------+-----------------------------------------------------------------+
   | **Unique ID:**   | 0x8000'0000'0000'0401                                           |
   +------------------+-----------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/diag_error_domain.h"                         |
   +------------------+-----------------------------------------------------------------+
   | **Description:** | Error domain for diagnostic errors.                             |
   +------------------+-----------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00517

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00518
   :id: SWS_DM_00518
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-------------------+------------------------------------------------+
   | **Kind:**         | type alias                                     |
   +-------------------+------------------------------------------------+
   | **Symbol:**       | Errc\ _`ara::diag::DiagErrorDomain::Errc`      |
   +-------------------+------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagErrorDomain               |
   +-------------------+------------------------------------------------+
   | **Derived from:** | DiagErrc                                       |
   +-------------------+------------------------------------------------+
   | **Syntax:**       | ``using Errc = DiagErrc;``                     |
   +-------------------+------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_error_domain.h"        |
   +-------------------+------------------------------------------------+
   | **Description:**  | Alias for the error code value enumeration.    |
   +-------------------+------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00518

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00519
   :id: SWS_DM_00519
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-------------------+--------------------------------------------------------+
   | **Kind:**         | type alias                                             |
   +-------------------+--------------------------------------------------------+
   | **Symbol:**       | Exception\ _`ara::diag::DiagErrorDomain::Exception`    |
   +-------------------+--------------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagErrorDomain                       |
   +-------------------+--------------------------------------------------------+
   | **Derived from:** | DiagException                                          |
   +-------------------+--------------------------------------------------------+
   | **Syntax:**       | ``using Exception = DiagException;``                   |
   +-------------------+--------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_error_domain.h"                |
   +-------------------+--------------------------------------------------------+
   | **Description:**  | Alias for the exception base class.                    |
   +-------------------+--------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00519

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00520
   :id: SWS_DM_00520
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+-----------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Symbol:**           | DiagErrorDomain()\ _`SWS_DM_00520.ara::diag::DiagErrorDomain::DiagErrorDomain`    |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagErrorDomain                                                  |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr DiagErrorDomain () noexcept;``                                        |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                           |
   +-----------------------+-----------------------------------------------------------------------------------+
   | **Description:**      | Default constructor.                                                              |
   +-----------------------+-----------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00520

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00521
   :id: SWS_DM_00521
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+--------------------------------------------------------------------------+
   | **Kind:**             | function                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Symbol:**           | Name()\ _`SWS_DM_00521.ara::diag::DiagErrorDomain::Name`                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagErrorDomain                                         |
   +-----------------------+--------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Name () const noexcept override;``                         |
   +-----------------------+-----------------------------------------------------------------+--------+
   | **Return value:**     | const char \*                                                   | "Diag" |
   +-----------------------+-----------------------------------------------------------------+--------+
   | **Exception Safety:** | noexcept                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                  |
   +-----------------------+--------------------------------------------------------------------------+
   | **Description:**      | Return the "shortname" ApApplicationErrorDomain.SN of this error domain. |
   +-----------------------+--------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00521

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00522
   :id: SWS_DM_00522
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Message(ara::core::ErrorDomain::CodeType errorCode)\ _`SWS_DM_00522.ara::diag::DiagErrorDomain::Message`              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagErrorDomain                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Message (ara::core::ErrorDomain::CodeType errorCode) const noexcept override;``                         |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_00522.ara::diag::DiagErrorDomain::Message.errorCode` | the error code value            |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------+
   | **Return value:**     | const char \*                                                                       | the text message, never nullptr |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------+
   | **Exception Safety:** | noexcept                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Translate an error code value into a text message.                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00522

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00523
   :id: SWS_DM_00523
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ThrowAsException(const ara::core::ErrorCode &errorCode)\ _`SWS_DM_00523.ara::diag::DiagErrorDomain::ThrowAsException` |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagErrorDomain                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ThrowAsException (const ara::core::ErrorCode &errorCode) const noexcept(false) override;``                     |
   +-----------------------+----------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_00523.ara::diag::DiagErrorDomain::ThrowAsException.errorCode` | the ErrorCode instance |
   +-----------------------+----------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | None                                                                                                                  |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept(false)                                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Throw the exception type corresponding to the given ErrorCode.                                                        |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00523

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00524
   :id: SWS_DM_00524
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+----------------------------------------------------------------------------+
   | **Kind:**             | function                                                                   |
   +-----------------------+----------------------------------------------------------------------------+
   | **Symbol:**           | GetDiagDomain()\ _`SWS_DM_00524.ara::diag::GetDiagDomain`                  |
   +-----------------------+----------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::diag                                                        |
   +-----------------------+----------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr const ara::core::ErrorDomain& GetDiagDomain () noexcept;``     |
   +-----------------------+--------------------------------+-------------------------------------------+
   | **Return value:**     | const ara::core::ErrorDomain & | reference to the DiagErrorDomain instance |
   +-----------------------+--------------------------------+-------------------------------------------+
   | **Exception Safety:** | noexcept                                                                   |
   +-----------------------+----------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                    |
   +-----------------------+----------------------------------------------------------------------------+
   | **Description:**      | Obtain the reference to the single global DiagErrorDomain instance.        |
   +-----------------------+----------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00524

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00525
   :id: SWS_DM_00525
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | MakeErrorCode(DiagErrc code, ara::core::ErrorDomain::SupportDataType data)\ _`SWS_DM_00525.ara::diag::MakeErrorCode`    |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::diag                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr ara::core::ErrorCode MakeErrorCode (ara::diag::DiagErrc code, ara::core::ErrorDomain::SupportDataType data) |
   |                       | noexcept;``                                                                                                             |
   +-----------------------+---------------------------------------------------------------------------------+---------------------------------------+
   | **Parameters (in):**  | code\ _`ARCppParam_SWS_DM_00525.ara::diag::MakeErrorCode.code`                  | an enumeration value from future_errc |
   +                       +---------------------------------------------------------------------------------+---------------------------------------+
   |                       | data\ _`ARCppParam_SWS_DM_00525.ara::diag::MakeErrorCode.data`                  | a vendor-defined supplementary value  |
   +-----------------------+---------------------------------------------------------------------------------+---------------------------------------+
   | **Return value:**     | ara::core::ErrorCode                                                            | the new ErrorCode instance            |
   +-----------------------+---------------------------------------------------------------------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                                 |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a new ErrorCode for DiagErrorDomain with the given support data type.                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00525

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: Definition Offer ara::diag errors
   :id: SWS_DM_00545
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   Offer ara::diag errors shall be defined in the error domain `ara::diag::DiagErrorDomain`_ in accordance with
   `DOC_SWS_2d_AdaptivePlatformCore`_.

   (`RS_AP_00119`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00545

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00559
   :id: SWS_DM_00559
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DiagOfferErrc\ _`ara::diag::DiagOfferErrc`                                                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::diag                                                                                                                                                                                           |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class DiagOfferErrc : ara::core::ErrorDomain::CodeType {...};``                                                                                                                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   | **Values:**          | kAlreadyOffered= 101\ _`ara::diag::DiagOfferErrc.kAlreadyOffered`                                           | The service is already offered.                                                                 |
   +                      +-------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kConfigurationMismatch= 102\ _`ara::diag::DiagOfferErrc.kConfigurationMismatch`                             | monitor configuration does not match dext                                                       |
   +                      +-------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kDebouncingConfigurationInconsistent= 103\ _`ara::diag::DiagOfferErrc.kDebouncingConfigurationInconsistent` | monitor debouncing configuration invalid, e.g. passed threshold larger than failed threshold... |
   +----------------------+-------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/diag_error_domain.h"                                                                                                                                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | The DiagOfferErrc enumeration defines the error codes for the DiagOfferErrorDomain.                                                                                                                           |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00559

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_01005
   :id: SWS_DM_01005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | MakeErrorCode(DiagOfferErrc code, ara::core::ErrorDomain::SupportDataType data)\                                       |
   |                       | _`SWS_DM_01005.ara::diag::MakeErrorCode`                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::diag                                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr ara::core::ErrorCode MakeErrorCode (ara::diag::DiagOfferErrc code, ara::core::ErrorDomain::SupportDataType |
   |                       | data) noexcept;``                                                                                                      |
   +-----------------------+--------------------------------------------------------------------------------+---------------------------------------+
   | **Parameters (in):**  | code\ _`ARCppParam_SWS_DM_01005.ara::diag::MakeErrorCode.code`                 | an enumeration value from future_errc |
   +                       +--------------------------------------------------------------------------------+---------------------------------------+
   |                       | data\ _`ARCppParam_SWS_DM_01005.ara::diag::MakeErrorCode.data`                 | a vendor-defined supplementary value  |
   +-----------------------+--------------------------------------------------------------------------------+---------------------------------------+
   | **Return value:**     | ara::core::ErrorCode                                                           | the new ErrorCode instance            |
   +-----------------------+--------------------------------------------------------------------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                                |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a new ErrorCode for DiagOfferErrorDomain with the given support data type.                                      |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01005

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00991
   :id: SWS_DM_00991
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-------------------+-------------------------------------------------------------+
   | **Kind:**         | type alias                                                  |
   +-------------------+-------------------------------------------------------------+
   | **Symbol:**       | Exception\ _`ara::diag::DiagOfferErrorDomain::Exception`    |
   +-------------------+-------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagOfferErrorDomain                       |
   +-------------------+-------------------------------------------------------------+
   | **Derived from:** | DiagException                                               |
   +-------------------+-------------------------------------------------------------+
   | **Syntax:**       | ``using Exception = DiagException;``                        |
   +-------------------+-------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_error_domain.h"                     |
   +-------------------+-------------------------------------------------------------+
   | **Description:**  | Alias for the exception base class.                         |
   +-------------------+-------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00991

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00990
   :id: SWS_DM_00990
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-------------------+---------------------------------------------------+
   | **Kind:**         | type alias                                        |
   +-------------------+---------------------------------------------------+
   | **Symbol:**       | Errc\ _`ara::diag::DiagOfferErrorDomain::Errc`    |
   +-------------------+---------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagOfferErrorDomain             |
   +-------------------+---------------------------------------------------+
   | **Derived from:** | DiagOfferErrc                                     |
   +-------------------+---------------------------------------------------+
   | **Syntax:**       | ``using Errc = DiagOfferErrc;``                   |
   +-------------------+---------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_error_domain.h"           |
   +-------------------+---------------------------------------------------+
   | **Description:**  | Alias for the error code value enumeration.       |
   +-------------------+---------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00990

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00995
   :id: SWS_DM_00995
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ThrowAsException(const ara::core::ErrorCode &errorCode)\                                                                   |
   |                       | _`SWS_DM_00995.ara::diag::DiagOfferErrorDomain::ThrowAsException`                                                          |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagOfferErrorDomain                                                                                      |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ThrowAsException (const ara::core::ErrorCode &errorCode) const noexcept(false) override;``                          |
   +-----------------------+---------------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_00995.ara::diag::DiagOfferErrorDomain::ThrowAsException.errorCode` | the ErrorCode instance |
   +-----------------------+---------------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | None                                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept(false)                                                                                                            |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                                    |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Throw the exception type corresponding to the given ErrorCode.                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00995

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00994
   :id: SWS_DM_00994
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Message(ara::core::ErrorDomain::CodeType errorCode)\ _`SWS_DM_00994.ara::diag::DiagOfferErrorDomain::Message`              |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagOfferErrorDomain                                                                                      |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Message (ara::core::ErrorDomain::CodeType errorCode) const noexcept override;``                              |
   +-----------------------+------------------------------------------------------------------------------------------+---------------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_00994.ara::diag::DiagOfferErrorDomain::Message.errorCode` | the error code value            |
   +-----------------------+------------------------------------------------------------------------------------------+---------------------------------+
   | **Return value:**     | const char \*                                                                            | the text message, never nullptr |
   +-----------------------+------------------------------------------------------------------------------------------+---------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                                    |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Translate an error code value into a text message.                                                                         |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00994

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00993
   :id: SWS_DM_00993
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-----------------------+--------------------------------------------------------------------------+
   | **Kind:**             | function                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Symbol:**           | Name()\ _`SWS_DM_00993.ara::diag::DiagOfferErrorDomain::Name`            |
   +-----------------------+--------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagOfferErrorDomain                                    |
   +-----------------------+--------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Name () const noexcept override;``                         |
   +-----------------------+------------------------------------------------------------+-------------+
   | **Return value:**     | const char \*                                              | "DiagOffer" |
   +-----------------------+------------------------------------------------------------+-------------+
   | **Exception Safety:** | noexcept                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                  |
   +-----------------------+--------------------------------------------------------------------------+
   | **Description:**      | Return the "shortname" ApApplicationErrorDomain.SN of this error domain. |
   +-----------------------+--------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00993

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00992
   :id: SWS_DM_00992
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DiagOfferErrorDomain()\ _`SWS_DM_00992.ara::diag::DiagOfferErrorDomain::DiagOfferErrorDomain`    |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagOfferErrorDomain                                                            |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr DiagOfferErrorDomain () noexcept;``                                                  |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------+
   | **Description:**      | Default constructor.                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00992

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00989
   :id: SWS_DM_00989
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagOfferErrorDomain

   +------------------+----------------------------------------------------------------------+
   | **Kind:**        | class                                                                |
   +------------------+----------------------------------------------------------------------+
   | **Symbol:**      | DiagOfferErrorDomain\ _`ara::diag::DiagOfferErrorDomain`             |
   +------------------+----------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                                  |
   +------------------+----------------------------------------------------------------------+
   | **Base class:**  | ara::core::ErrorDomain                                               |
   +------------------+----------------------------------------------------------------------+
   | **Syntax:**      | ``class DiagOfferErrorDomain final : public ErrorDomain {...};``     |
   +------------------+----------------------------------------------------------------------+
   | **Unique ID:**   | 0x8000'0000'0000'0403                                                |
   +------------------+----------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/diag_error_domain.h"                              |
   +------------------+----------------------------------------------------------------------+
   | **Description:** | Error domain for diagnostic offer errors.                            |
   +------------------+----------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00989

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: Definition Reporting ara::diag errors
   :id: SWS_DM_00546
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagErrorDomain

   Reporting ara::diag errors shall be defined in the error domain `ara::diag::DiagErrorDomain`_ in accordance with
   `DOC_SWS_2d_AdaptivePlatformCore`_.

   (`RS_AP_00119`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00546

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00560
   :id: SWS_DM_00560
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                                       |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DiagReportingErrc\ _`ara::diag::DiagReportingErrc`                                                                                                                                                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::diag                                                                                                                                                                                               |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                                                                                                                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class DiagReportingErrc : ara::core::ErrorDomain::CodeType {...};``                                                                                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   | **Values:**          | kAlreadyOffered= 101\ _`ara::diag::DiagReportingErrc.kAlreadyOffered`                                           | The service is already offered.                                                                 |
   +                      +-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kConfigurationMismatch= 102\ _`ara::diag::DiagReportingErrc.kConfigurationMismatch`                             | monitor configuration does not match dext                                                       |
   +                      +-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kDebouncingConfigurationInconsistent= 103\ _`ara::diag::DiagReportingErrc.kDebouncingConfigurationInconsistent` | monitor debouncing configuration invalid, e.g. passed threshold larger than failed threshold... |
   +                      +-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kReportIgnored= 104\ _`ara::diag::DiagReportingErrc.kReportIgnored`                                             | Enable Conditions disabled, OC not started, ...                                                 |
   +                      +-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kInvalidArgument= 105\ _`ara::diag::DiagReportingErrc.kInvalidArgument`                                         | e.g. kPreFailed with internal debouncing                                                        |
   +                      +-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kNotOffered= 106\ _`ara::diag::DiagReportingErrc.kNotOffered`                                                   | Offer not called before reporting.                                                              |
   +                      +-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   |                      | kGenericError= 107\ _`ara::diag::DiagReportingErrc.kGenericError`                                               | generic issue, e.g. connection to DM lost                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/diag_error_domain.h"                                                                                                                                                                           |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | The DiagReportingErrc enumeration defines the error codes for the DiagReportingErrorDomain. .                                                                                                                     |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00560

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_01006
   :id: SWS_DM_01006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | MakeErrorCode(DiagReportingErrc code, ara::core::ErrorDomain::SupportDataType data)\                   |
   |                       | _`SWS_DM_01006.ara::diag::MakeErrorCode`                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::diag                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr ara::core::ErrorCode MakeErrorCode (ara::diag::DiagReportingErrc code,                     |
   |                       | ara::core::ErrorDomain::SupportDataType data) noexcept;``                                              |
   +-----------------------+----------------------------------------------------------------+---------------------------------------+
   | **Parameters (in):**  | code\ _`ARCppParam_SWS_DM_01006.ara::diag::MakeErrorCode.code` | an enumeration value from future_errc |
   +                       +----------------------------------------------------------------+---------------------------------------+
   |                       | data\ _`ARCppParam_SWS_DM_01006.ara::diag::MakeErrorCode.data` | a vendor-defined supplementary value  |
   +-----------------------+----------------------------------------------------------------+---------------------------------------+
   | **Return value:**     | ara::core::ErrorCode                                           | the new ErrorCode instance            |
   +-----------------------+----------------------------------------------------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a new ErrorCode for DiagReportingErrorDomain with the given support data type.                  |
   +-----------------------+--------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01006

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00998
   :id: SWS_DM_00998
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-------------------+-----------------------------------------------------------------+
   | **Kind:**         | type alias                                                      |
   +-------------------+-----------------------------------------------------------------+
   | **Symbol:**       | Exception\ _`ara::diag::DiagReportingErrorDomain::Exception`    |
   +-------------------+-----------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagReportingErrorDomain                       |
   +-------------------+-----------------------------------------------------------------+
   | **Derived from:** | DiagReportingException                                          |
   +-------------------+-----------------------------------------------------------------+
   | **Syntax:**       | ``using Exception = DiagReportingException;``                   |
   +-------------------+-----------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_error_domain.h"                         |
   +-------------------+-----------------------------------------------------------------+
   | **Description:**  | Alias for the exception base class.                             |
   +-------------------+-----------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00998

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00997
   :id: SWS_DM_00997
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-------------------+-------------------------------------------------------+
   | **Kind:**         | type alias                                            |
   +-------------------+-------------------------------------------------------+
   | **Symbol:**       | Errc\ _`ara::diag::DiagReportingErrorDomain::Errc`    |
   +-------------------+-------------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagReportingErrorDomain             |
   +-------------------+-------------------------------------------------------+
   | **Derived from:** | DiagReportingErrc                                     |
   +-------------------+-------------------------------------------------------+
   | **Syntax:**       | ``using Errc = DiagReportingErrc;``                   |
   +-------------------+-------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_error_domain.h"               |
   +-------------------+-------------------------------------------------------+
   | **Description:**  | Alias for the error code value enumeration.           |
   +-------------------+-------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00997

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_01002
   :id: SWS_DM_01002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ThrowAsException(const ara::core::ErrorCode &errorCode)\                                                                       |
   |                       | _`SWS_DM_01002.ara::diag::DiagReportingErrorDomain::ThrowAsException`                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagReportingErrorDomain                                                                                      |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ThrowAsException (const ara::core::ErrorCode &errorCode) const noexcept(false) override;``                              |
   +-----------------------+-------------------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_01002.ara::diag::DiagReportingErrorDomain::ThrowAsException.errorCode` | the ErrorCode instance |
   +-----------------------+-------------------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | None                                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept(false)                                                                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Throw the exception type corresponding to the given ErrorCode.                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01002

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_01001
   :id: SWS_DM_01001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Message(ara::core::ErrorDomain::CodeType errorCode)\ _`SWS_DM_01001.ara::diag::DiagReportingErrorDomain::Message`              |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagReportingErrorDomain                                                                                      |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Message (ara::core::ErrorDomain::CodeType errorCode) const noexcept override;``                                  |
   +-----------------------+----------------------------------------------------------------------------------------------+---------------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_01001.ara::diag::DiagReportingErrorDomain::Message.errorCode` | the error code value            |
   +-----------------------+----------------------------------------------------------------------------------------------+---------------------------------+
   | **Return value:**     | const char \*                                                                                | the text message, never nullptr |
   +-----------------------+----------------------------------------------------------------------------------------------+---------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                                        |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Translate an error code value into a text message.                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01001

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_01000
   :id: SWS_DM_01000
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-----------------------+--------------------------------------------------------------------------+
   | **Kind:**             | function                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Symbol:**           | Name()\ _`SWS_DM_01000.ara::diag::DiagReportingErrorDomain::Name`        |
   +-----------------------+--------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagReportingErrorDomain                                |
   +-----------------------+--------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Name () const noexcept override;``                         |
   +-----------------------+--------------------------------------------------------+-----------------+
   | **Return value:**     | const char \*                                          | "DiagReporting" |
   +-----------------------+--------------------------------------------------------+-----------------+
   | **Exception Safety:** | noexcept                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                  |
   +-----------------------+--------------------------------------------------------------------------+
   | **Description:**      | Return the "shortname" ApApplicationErrorDomain.SN of this error domain. |
   +-----------------------+--------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01000

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00999
   :id: SWS_DM_00999
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DiagReportingErrorDomain()\ _`SWS_DM_00999.ara::diag::DiagReportingErrorDomain::DiagReportingErrorDomain`    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagReportingErrorDomain                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr DiagReportingErrorDomain () noexcept;``                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_error_domain.h"                                                                      |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Default constructor.                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00999

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00996
   :id: SWS_DM_00996
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagReportingErrorDomain

   +------------------+--------------------------------------------------------------------------+
   | **Kind:**        | class                                                                    |
   +------------------+--------------------------------------------------------------------------+
   | **Symbol:**      | DiagReportingErrorDomain\ _`ara::diag::DiagReportingErrorDomain`         |
   +------------------+--------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                                      |
   +------------------+--------------------------------------------------------------------------+
   | **Base class:**  | ara::core::ErrorDomain                                                   |
   +------------------+--------------------------------------------------------------------------+
   | **Syntax:**      | ``class DiagReportingErrorDomain final : public ErrorDomain {...};``     |
   +------------------+--------------------------------------------------------------------------+
   | **Unique ID:**   | 0x8000'0000'0000'0402                                                    |
   +------------------+--------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/diag_error_domain.h"                                  |
   +------------------+--------------------------------------------------------------------------+
   | **Description:** | Error domain for diagnostic reporting errors.                            |
   +------------------+--------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00996

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: Definition UDS NRC ara::diag errors
   :id: SWS_DM_00547
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   UDS NRC ara::diag errors shall be defined in the error domain `ara::diag::DiagUdsNrcErrorDomain`_ in accordance with
   `DOC_SWS_2d_AdaptivePlatformCore`_.

   (`RS_AP_00119`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00547

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00526
   :id: SWS_DM_00526
   :status: rejected
   :reject_reason: Requirement migrated to ar22-11. See SWS_DM_00526_EXT
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DiagUdsNrcErrc\ _`ara::diag::DiagUdsNrcErrc`                                                                                                                                                                                |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::diag                                                                                                                                                                                                         |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | int32_t                                                                                                                                                                                                                     |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class DiagUdsNrcErrc : int32_t {...};``                                                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Values:**          | kGeneralReject= 0x10\ _`ara::diag::DiagUdsNrcErrc.kGeneralReject`                                                   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kServiceNotSupported= 0x11\ _`ara::diag::DiagUdsNrcErrc.kServiceNotSupported`                                       | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSubfunctionNotSupported= 0x12\ _`ara::diag::DiagUdsNrcErrc.kSubfunctionNotSupported`                               | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kIncorrectMessageLengthOrInvalidFormat= 0x13\ _`ara::diag::DiagUdsNrcErrc.kIncorrectMessageLengthOrInvalidFormat`   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kResponseTooLong= 0x14\ _`ara::diag::DiagUdsNrcErrc.kResponseTooLong`                                               | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kBusyRepeatRequest= 0x21\ _`ara::diag::DiagUdsNrcErrc.kBusyRepeatRequest`                                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kConditionsNotCorrect= 0x22\ _`ara::diag::DiagUdsNrcErrc.kConditionsNotCorrect`                                     | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRequestSequenceError= 0x24\ _`ara::diag::DiagUdsNrcErrc.kRequestSequenceError`                                     | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kNoResponseFromSubnetComponent= 0x25\ _`ara::diag::DiagUdsNrcErrc.kNoResponseFromSubnetComponent`                   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kFailurePreventsExecutionOfRequestedAction= 0x26\                                                                   | According to ISO.                                                                                     |
   |                      | _`ara::diag::DiagUdsNrcErrc.kFailurePreventsExecutionOfRequestedAction`                                             |                                                                                                       |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRequestOutOfRange= 0x31\ _`ara::diag::DiagUdsNrcErrc.kRequestOutOfRange`                                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSecurityAccessDenied= 0x33\ _`ara::diag::DiagUdsNrcErrc.kSecurityAccessDenied`                                     | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kInvalidKey= 0x35\ _`ara::diag::DiagUdsNrcErrc.kInvalidKey`                                                         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kExceedNumberOfAttempts= 0x36\ _`ara::diag::DiagUdsNrcErrc.kExceedNumberOfAttempts`                                 | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRequiredTimeDelayNotExpired= 0x37\ _`ara::diag::DiagUdsNrcErrc.kRequiredTimeDelayNotExpired`                       | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kUploadDownloadNotAccepted= 0x70\ _`ara::diag::DiagUdsNrcErrc.kUploadDownloadNotAccepted`                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTransferDataSuspended= 0x71\ _`ara::diag::DiagUdsNrcErrc.kTransferDataSuspended`                                   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kGeneralProgrammingFailure= 0x72\ _`ara::diag::DiagUdsNrcErrc.kGeneralProgrammingFailure`                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kWrongBlockSequenceCounter= 0x73\ _`ara::diag::DiagUdsNrcErrc.kWrongBlockSequenceCounter`                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSubFunctionNotSupportedInActiveSession= 0x7E\ _`ara::diag::DiagUdsNrcErrc.kSubFunctionNotSupportedInActiveSession` | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kServiceNotSupportedInActiveSession= 0x7F\ _`ara::diag::DiagUdsNrcErrc.kServiceNotSupportedInActiveSession`         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRpmTooHigh= 0x81\ _`ara::diag::DiagUdsNrcErrc.kRpmTooHigh`                                                         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRpmTooLow= 0x82\ _`ara::diag::DiagUdsNrcErrc.kRpmTooLow`                                                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kEngineIsRunning= 0x83\ _`ara::diag::DiagUdsNrcErrc.kEngineIsRunning`                                               | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kEngineIsNotRunning= 0x84\ _`ara::diag::DiagUdsNrcErrc.kEngineIsNotRunning`                                         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kEngineRunTimeTooLow= 0x85\ _`ara::diag::DiagUdsNrcErrc.kEngineRunTimeTooLow`                                       | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTemperatureTooHigh= 0x86\ _`ara::diag::DiagUdsNrcErrc.kTemperatureTooHigh`                                         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTemperatureTooLow= 0x87\ _`ara::diag::DiagUdsNrcErrc.kTemperatureTooLow`                                           | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVehicleSpeedTooHigh= 0x88\ _`ara::diag::DiagUdsNrcErrc.kVehicleSpeedTooHigh`                                       | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVehicleSpeedTooLow= 0x89\ _`ara::diag::DiagUdsNrcErrc.kVehicleSpeedTooLow`                                         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kThrottlePedalTooHigh= 0x8A\ _`ara::diag::DiagUdsNrcErrc.kThrottlePedalTooHigh`                                     | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kThrottlePedalTooLow= 0x8B\ _`ara::diag::DiagUdsNrcErrc.kThrottlePedalTooLow`                                       | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTransmissionRangeNotInNeutral= 0x8C\ _`ara::diag::DiagUdsNrcErrc.kTransmissionRangeNotInNeutral`                   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTransmissionRangeNotInGear= 0x8D\ _`ara::diag::DiagUdsNrcErrc.kTransmissionRangeNotInGear`                         | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kBrakeSwitchNotClosed= 0x8F\ _`ara::diag::DiagUdsNrcErrc.kBrakeSwitchNotClosed`                                     | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kShifterLeverNotInPark= 0x90\ _`ara::diag::DiagUdsNrcErrc.kShifterLeverNotInPark`                                   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTorqueConverterClutchLocked= 0x91\ _`ara::diag::DiagUdsNrcErrc.kTorqueConverterClutchLocked`                       | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVoltageTooHigh= 0x92\ _`ara::diag::DiagUdsNrcErrc.kVoltageTooHigh`                                                 | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVoltageTooLow= 0x93\ _`ara::diag::DiagUdsNrcErrc.kVoltageTooLow`                                                   | According to ISO.                                                                                     |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kResourceTemporarilyNotAvailable= 0x94\ _`ara::diag::DiagUdsNrcErrc.kResourceTemporarilyNotAvailable`               | According to ISO 14229-1 Table A.1.14229-1 Table A.1.                                                 |
   +                      +---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kNoProcessingNoResponse= 0xFF\ _`ara::diag::DiagUdsNrcErrc.kNoProcessingNoResponse`                                 | Deviating from ISO - no further service processing and no response (silently ignore request message). |
   +----------------------+---------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                                                                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Specifies the types of internal errors that can occur upon calling Offer or ReportMonitorAction.                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00526

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00527
   :id: SWS_DM_00527
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +------------------+-------------------------------------------------------------+
   | **Kind:**        | class                                                       |
   +------------------+-------------------------------------------------------------+
   | **Symbol:**      | DiagUdsNrcException\ _`ara::diag::DiagUdsNrcException`      |
   +------------------+-------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                         |
   +------------------+-------------------------------------------------------------+
   | **Base class:**  | ara::core::Exception                                        |
   +------------------+-------------------------------------------------------------+
   | **Syntax:**      | ``class DiagUdsNrcException : public Exception {...};``     |
   +------------------+-------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/diag_uds_nrc_error_domain.h"             |
   +------------------+-------------------------------------------------------------+
   | **Description:** | Exception type thrown by Diag classes.                      |
   +------------------+-------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00527

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00528
   :id: SWS_DM_00528
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DiagUdsNrcException(ara::core::ErrorCode err)\ _`SWS_DM_00528.ara::diag::DiagUdsNrcException::DiagUdsNrcException` |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagUdsNrcException                                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``explicit DiagUdsNrcException (ara::core::ErrorCode err) noexcept;``                                              |
   +-----------------------+----------------------------------------------------------------------------------------------------+---------------+
   | **Parameters (in):**  | err\ _`ARCppParam_SWS_DM_00528.ara::diag::DiagUdsNrcException::DiagUdsNrcException.err`            | the ErrorCode |
   +-----------------------+----------------------------------------------------------------------------------------------------+---------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Construct a new DiagException from an ErrorCode.                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00528

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00529
   :id: SWS_DM_00529
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +------------------+-------------------------------------------------------------------------+
   | **Kind:**        | class                                                                   |
   +------------------+-------------------------------------------------------------------------+
   | **Symbol:**      | DiagUdsNrcErrorDomain\ _`ara::diag::DiagUdsNrcErrorDomain`              |
   +------------------+-------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                                     |
   +------------------+-------------------------------------------------------------------------+
   | **Base class:**  | ara::core::ErrorDomain                                                  |
   +------------------+-------------------------------------------------------------------------+
   | **Syntax:**      | ``class DiagUdsNrcErrorDomain final : public ErrorDomain {...};``       |
   +------------------+-------------------------------------------------------------------------+
   | **Unique ID:**   | 0x8000'0000'0000'0411                                                   |
   +------------------+-------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/diag_uds_nrc_error_domain.h"                         |
   +------------------+-------------------------------------------------------------------------+
   | **Description:** | Error domain for errors originating from several diagnostic classes.    |
   +------------------+-------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00529

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00530
   :id: SWS_DM_00530
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-------------------+----------------------------------------------------+
   | **Kind:**         | type alias                                         |
   +-------------------+----------------------------------------------------+
   | **Symbol:**       | Errc\ _`ara::diag::DiagUdsNrcErrorDomain::Errc`    |
   +-------------------+----------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagUdsNrcErrorDomain             |
   +-------------------+----------------------------------------------------+
   | **Derived from:** | DiagUdsNrcErrc                                     |
   +-------------------+----------------------------------------------------+
   | **Syntax:**       | ``using Errc = DiagUdsNrcErrc;``                   |
   +-------------------+----------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_uds_nrc_error_domain.h"    |
   +-------------------+----------------------------------------------------+
   | **Description:**  | Alias for the error code value enumeration.        |
   +-------------------+----------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00530

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00531
   :id: SWS_DM_00531
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-------------------+--------------------------------------------------------------+
   | **Kind:**         | type alias                                                   |
   +-------------------+--------------------------------------------------------------+
   | **Symbol:**       | Exception\ _`ara::diag::DiagUdsNrcErrorDomain::Exception`    |
   +-------------------+--------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DiagUdsNrcErrorDomain                       |
   +-------------------+--------------------------------------------------------------+
   | **Derived from:** | DiagUdsNrcException                                          |
   +-------------------+--------------------------------------------------------------+
   | **Syntax:**       | ``using Exception = DiagUdsNrcException;``                   |
   +-------------------+--------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/diag_uds_nrc_error_domain.h"              |
   +-------------------+--------------------------------------------------------------+
   | **Description:**  | Alias for the exception base class.                          |
   +-------------------+--------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00531

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00532
   :id: SWS_DM_00532
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DiagUdsNrcErrorDomain()\ _`SWS_DM_00532.ara::diag::DiagUdsNrcErrorDomain::DiagUdsNrcErrorDomain`    |
   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagUdsNrcErrorDomain                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr DiagUdsNrcErrorDomain () noexcept;``                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                     |
   +-----------------------+-----------------------------------------------------------------------------------------------------+
   | **Description:**      | Default constructor.                                                                                |
   +-----------------------+-----------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00532

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00533
   :id: SWS_DM_00533
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+--------------------------------------------------------------------------+
   | **Kind:**             | function                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Symbol:**           | Name()\ _`SWS_DM_00533.ara::diag::DiagUdsNrcErrorDomain::Name`           |
   +-----------------------+--------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagUdsNrcErrorDomain                                   |
   +-----------------------+--------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Name () const noexcept override;``                         |
   +-----------------------+-----------------------------------------------------------+--------------+
   | **Return value:**     | const char \*                                             | "DiagUdsNrc" |
   +-----------------------+-----------------------------------------------------------+--------------+
   | **Exception Safety:** | noexcept                                                                 |
   +-----------------------+--------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                          |
   +-----------------------+--------------------------------------------------------------------------+
   | **Description:**      | Return the "shortname" ApApplicationErrorDomain.SN of this error domain. |
   +-----------------------+--------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00533

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00534
   :id: SWS_DM_00534
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Message(ara::core::ErrorDomain::CodeType errorCode)\ _`SWS_DM_00534.ara::diag::DiagUdsNrcErrorDomain::Message`              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagUdsNrcErrorDomain                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``const char* Message (ara::core::ErrorDomain::CodeType errorCode) const noexcept override;``                               |
   +-----------------------+-------------------------------------------------------------------------------------------+---------------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_00534.ara::diag::DiagUdsNrcErrorDomain::Message.errorCode` | the error code value            |
   +-----------------------+-------------------------------------------------------------------------------------------+---------------------------------+
   | **Return value:**     | const char \*                                                                             | the text message, never nullptr |
   +-----------------------+-------------------------------------------------------------------------------------------+---------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Translate an error code value into a text message.                                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00534

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00535
   :id: SWS_DM_00535
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ThrowAsException(const ara::core::ErrorCode &errorCode)\                                                                    |
   |                       | _`SWS_DM_00535.ara::diag::DiagUdsNrcErrorDomain::ThrowAsException`                                                          |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DiagUdsNrcErrorDomain                                                                                      |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ThrowAsException (const ara::core::ErrorCode &errorCode) const noexcept(false) override;``                           |
   +-----------------------+----------------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | errorCode\ _`ARCppParam_SWS_DM_00535.ara::diag::DiagUdsNrcErrorDomain::ThrowAsException.errorCode` | the ErrorCode instance |
   +-----------------------+----------------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | None                                                                                                                        |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept(false)                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Throw the exception type corresponding to the given ErrorCode.                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00535

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00536
   :id: SWS_DM_00536
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+----------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                         |
   +-----------------------+----------------------------------------------------------------------------------+
   | **Symbol:**           | GetDiagUdsNrcDomain()\ _`SWS_DM_00536.ara::diag::GetDiagUdsNrcDomain`            |
   +-----------------------+----------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::diag                                                              |
   +-----------------------+----------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr const ara::core::ErrorDomain& GetDiagUdsNrcDomain () noexcept;``     |
   +-----------------------+--------------------------------+-------------------------------------------------+
   | **Return value:**     | const ara::core::ErrorDomain & | reference to the DiagUdsNrcErrorDomain instance |
   +-----------------------+--------------------------------+-------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                         |
   +-----------------------+----------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                                  |
   +-----------------------+----------------------------------------------------------------------------------+
   | **Description:**      | Obtain the reference to the single global DiagUdsNrcErrorDomain instance.        |
   +-----------------------+----------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00536

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

.. sw_req:: SWS_DM_00537
   :id: SWS_DM_00537
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | MakeErrorCode(DiagUdsNrcErrc code, ara::core::ErrorDomain::SupportDataType data)\                                       |
   |                       | _`SWS_DM_00537.ara::diag::MakeErrorCode`                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | namespace ara::diag                                                                                                     |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``constexpr ara::core::ErrorCode MakeErrorCode (ara::diag::DiagUdsNrcErrc code, ara::core::ErrorDomain::SupportDataType |
   |                       | data) noexcept;``                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------+--------------------------------------+
   | **Parameters (in):**  | code\ _`ARCppParam_SWS_DM_00537.ara::diag::MakeErrorCode.code`                   | an enumeration value from diag_errc  |
   +                       +----------------------------------------------------------------------------------+--------------------------------------+
   |                       | data\ _`ARCppParam_SWS_DM_00537.ara::diag::MakeErrorCode.data`                   | a vendor-defined supplementary value |
   +-----------------------+----------------------------------------------------------------------------------+--------------------------------------+
   | **Return value:**     | ara::core::ErrorCode                                                             | the new ErrorCode instance           |
   +-----------------------+----------------------------------------------------------------------------------+--------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                                         |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Create a new ErrorCode for DiagUdsNrcErrorDomain with the given support data type and message.                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------+


   (`RS_AP_00119`_, `RS_AP_00132`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00537

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly

