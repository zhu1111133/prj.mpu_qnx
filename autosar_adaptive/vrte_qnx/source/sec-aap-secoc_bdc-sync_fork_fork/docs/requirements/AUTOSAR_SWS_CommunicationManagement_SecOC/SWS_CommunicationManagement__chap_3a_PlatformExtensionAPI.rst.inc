Platform Extension API (normative)
==================================

The focus of the APIs in this section are for OEM-specific platform extensions. The abstraction of the interfaces is
lower which could lead to a higher machine dependency


Freshness Value Management(FVM) Library API
-------------------------------------------

The following section provides the Freshness Value Management Library API as defined in fvm.h header file which is part
of the *ara::com:secoc* namespace.


Library API Reference
^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_11287
   :id: SWS_CM_11287_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                                                 |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | FVM\ _`ara::com::secoc::FVM`                                                                                          |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::com::secoc                                                                                             |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class FVM {...};``                                                                                                  |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/com/secoc/fvm.h"                                                                                        |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description:** | A freshness value management interface to be implmented by the OEM/stack vendor.                                      |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | To be used by the freshness value management library implementer either OEM or stack vendor. The class will have a    |
   |                  | single instance in the CM.                                                                                            |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11287
      
      Verify whether a FVM class can be constructed 
   
.. sw_req:: SWS_CM_11288
   :id: SWS_CM_11288_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetRxFreshness(std::uint16_t SecOCFreshnessValueID, const FVContainer &SecOCTruncatedFreshnessValue, std::uint16_t                                                                                                                         |
   |                       | SecOCAuthVerifyAttempts)\ _`SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness`                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::com::secoc::FVM                                                                                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<ara::com::secoc::FVContainer, ara::com::secoc::SecOcFvmErrc> GetRxFreshness (std::uint16_t                                                                                                                             |
   |                       | SecOCFreshnessValueID, const ara::com::secoc::FVContainer &SecOCTruncatedFreshnessValue, std::uint16_t                                                                                                                                     |
   |                       | SecOCAuthVerifyAttempts) noexcept;``                                                                                                                                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | SecOCFreshnessValueID\ _`ARCppParam_SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCFreshnessValueID`     | the identifier of the freshness value.                                                                                  |
   +                       +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                       | SecOCTruncatedFreshnessValue\                                                                                    | the freshness value container with the values from the received Secured I-PDU/ message                                  |
   |                       | _`ARCppParam_SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCTruncatedFreshnessValue`                     |                                                                                                                         |
   +                       +------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   |                       | SecOCAuthVerifyAttempts\ _`ARCppParam_SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCAuthVerifyAttempts` | the number of authentication verify attempts of this I-PDU/message since the last reception. The value is 0 for the     |
   |                       |                                                                                                                  | first attempt and incremented on every unsuccessful verification attempt.                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< FVContainer, SecOcFvmErrc >                                                                   | freshness value container that holds the freshness value to be used for the calculation of the the authenticator by the |
   |                       |                                                                                                                  | SecOC or recoverable error.                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/com/secoc/fvm.h"                                                                                                                                                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | This method is used by the SecOC to obtain the current freshness value.                                                                                                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | synchronous, reentrant                                                                                                                                                                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11288
      
     Verify whether a call to GetRxFreshness returns FVContainer
   
   .. note::
      SecOC just provides the API interface.
      There is no underlying logic in the API implementation.Logic will be updated by the customer
   
.. sw_req:: SWS_CM_11289
   :id: SWS_CM_11289_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetTxFreshness(std::uint16_t SecOCFreshnessValueID)\ _`SWS_CM_11289.ara::com::secoc::FVM::GetTxFreshness`                                                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::com::secoc::FVM                                                                                                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<ara::com::secoc::FVContainer, ara::com::secoc::SecOcFvmErrc> GetTxFreshness (std::uint16_t                                                                                                                     |
   |                       | SecOCFreshnessValueID) noexcept;``                                                                                                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):**  | SecOCFreshnessValueID\ _`ARCppParam_SWS_CM_11289.ara::com::secoc::FVM::GetTxFreshness.SecOCFreshnessValueID` | the identifier of the freshness value.                                                                              |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< FVContainer, SecOcFvmErrc >                                                               | freshness value container that holds the freshness value to be used for the calculation of the authenticator by the |
   |                       |                                                                                                              | SecOC or recoverable error.                                                                                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                                                           |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/com/secoc/fvm.h"                                                                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | This method is used by the SecOC to obtain the current freshness value.                                                                                                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**            | synchronous, reentrant                                                                                                                                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11289
      
      Verify whether a call to GetTxFreshness returns FVContainer

   .. note::
      SecOC just provides the API interface.
      There is no underlying logic in the API implementation. Logic will be updated by the customer

   
.. sw_req:: SWS_CM_11290
   :id: SWS_CM_11290_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Symbol:**           | Initialize()\ _`SWS_CM_11290.ara::com::secoc::FVM::Initialize`                                 |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::com::secoc::FVM                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::core::Result<void> Initialize () noexcept;``                                            |
   +-----------------------+---------------------------+--------------------------------------------------------------------+
   | **Return value:**     | ara::core::Result< void > | no return value in case of success, kFVInitializeFailed otherwise. |
   +-----------------------+---------------------------+--------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/com/secoc/fvm.h"                                                                 |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Description:**      | This method initializes FVM plugin implementation.                                             |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Notes:**            | synchronous, non-reentrant                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11290

      Verify by review whether FVM class provides Initialize interface
      
   .. note::
      SecOC just provides the API interface.This API is not called from SecOC
      There is no underlying logic in the API implementation. Logic will be updated by the customer
   
.. sw_req:: SWS_CM_11286
   :id: SWS_CM_11286
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | struct                                                                                                            |
   +------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | FVContainer\ _`ara::com::secoc::FVContainer`                                                                      |
   +------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::com::secoc                                                                                         |
   +------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``struct FVContainer {...};``                                                                                     |
   +------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/com/secoc/fvm.h"                                                                                    |
   +------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Description:** | A freshness value container to hold the length of freshness value in bits and the freshness value itself as an    |
   |                  | ara::core::Vector .                                                                                               |
   +------------------+-------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: Definition of FVContainer as per AUTOSAR
      :id: VC_SWS_CM_11286
      
      Verify by code review whether FVContainer definition is as expected
   
.. sw_req:: SWS_CM_11344
   :id: SWS_CM_11344_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY

   +------------------+----------------------------------------------------------------+
   | **Kind:**        | variable                                                       |
   +------------------+----------------------------------------------------------------+
   | **Symbol:**      | length\ _`ara::com::secoc::FVContainer.length`                 |
   +------------------+----------------------------------------------------------------+
   | **Scope:**       | struct ara::com::secoc::FVContainer                            |
   +------------------+----------------------------------------------------------------+
   | **Type:**        | std::uint64_t                                                  |
   +------------------+----------------------------------------------------------------+
   | **Syntax:**      | ``std::uint64_t length;``                                      |
   +------------------+----------------------------------------------------------------+
   | **Header file:** | #include "ara/com/secoc/fvm.h"                                 |
   +------------------+----------------------------------------------------------------+
   | **Description:** | length in bits of the freshness value passed in FVContainer    |
   +------------------+----------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11344
      
      Verify by code review whether FVContainer length definition is as expected
   
.. sw_req:: SWS_CM_11345
   :id: SWS_CM_11345
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | variable                                                                                                                   |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | value\ _`ara::com::secoc::FVContainer.value`                                                                               |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | struct ara::com::secoc::FVContainer                                                                                        |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Type:**        | ara::core::Vector< std::uint8_t >                                                                                          |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::core::Vector<std::uint8_t> value;``                                                                                 |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/com/secoc/fvm.h"                                                                                             |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | vector of bytes containing the freshness value                                                                             |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**       | depends if the container is used as an input or returning value by the method it will contain either the full freshness    |
   |                  | or truncated values                                                                                                        |
   +------------------+----------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: Definition of FVContainer::value as per AUTOSAR
      :id: VC_SWS_CM_11345
      
      Verify by code review whether FVContainer::value definition is as expected
   

.. _chap_3a_Error_Types__a1eadab5:

Error Types
^^^^^^^^^^^

.. sw_req:: Definition general ara::com::secoc errors
   :id: SWS_CM_11340_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   _`chap_3a_FvmLibApiApiReference`\ _`chap_3a_FvmErrTypes`\ General ara::com::secoc errors shall be defined in the error
   domain *ara::com::secoc::SecOcFvmErrorDomain* in accordance with `DOC_SWS_2d_AdaptivePlatformCore`_.
   
   (`RS_AP_00130`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11340
      
      Verify whether the FVM errors are defined in SecOcFvmErrorDomain
   
.. sw_req:: SWS_CM_11342
   :id: SWS_CM_11342_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_FVM,SC_FVM_DUMMY
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | SecOcFvmErrc\ _`ara::com::secoc::SecOcFvmErrc`                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::com::secoc                                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class SecOcFvmErrc : ara::core::ErrorDomain::CodeType {...};``                                                                                     |
   +----------------------+------------------------------------------------------------------------------+----------------------------------------------------------------------------+
   | **Values:**          | kFVNotAvailable= 1\ _`ara::com::secoc::SecOcFvmErrc.kFVNotAvailable`         | Recoverable Error meaning the Freshness Value not available.               |
   +                      +------------------------------------------------------------------------------+----------------------------------------------------------------------------+
   |                      | kFVInitializeFailed= 2\ _`ara::com::secoc::SecOcFvmErrc.kFVInitializeFailed` | Unrecoverable Error meaning the Freshness Value Manager could not be used. |
   +----------------------+------------------------------------------------------------------------------+----------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/com/secoc/fvm_error_domain.h"                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | The enumeration class defines the error codes for the SecOcFvmErrorDomain .                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00130`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11342
      
      Verify by code review whether SecOcFvmErrc is implemented as expected
   
.. sw_req:: SecOcFvm errors domain
   :id: SWS_CM_11341_impl
   :status: rejected
   :safety_level: QM
   :reject_reason: Used within customer specific FVM implementation for error handling.
                   SecOC provides only a dummy implementation of FVM which uses SecOcFvmErrc
   
   Error domain to describe ara::com errors related to the Freshness Value Management Library API
   *ara::com::secoc::SecOcFvmErrorDomain* shall be defined. It shall have the shortname SecOcFvm and the identifier
   0x8000'0000'0000'1271.
   
   (`RS_AP_00130`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11341
      
      <Verification criteria text>
   
