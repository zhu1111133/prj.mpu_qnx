.. _SWS_Diagnostics_Ext:

#####################################
Specification of Extended Diagnostics
#####################################

Introduction and functional overview
====================================

Use cases
=========

Acronyms and abbreviations
==========================

Related documentation
=====================

Constraints and assumptions
===========================

Functional requirements
=======================

DoIP
----

General considerations
^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: DoIP Version : DM shall support following version of the DoIP ISO13400-2 specification: 2012
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_140726
   :dng_id: 140726
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip

   DoIP Version : DM shall support following version of the DoIP ISO13400-2 specification: 2012

   .. verify:: Verify that Communication channel can be established and able to connect to the port 13400
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_140726

      Verify that Communication channel can be established and able to connect to the port 13400


Note: According to the specification, for the vehicle identification request message 0xFF shall be expected for the protocol version parameter in the DoIP header

.. sw_req:: Supported DoIP message types
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_140728
   :dng_id: 140728
   :status: rejected
   :reject_reason: duplicate to SWS_DM_00449
   :safety_level: not relevant

   Supported DoIP message types : DM shall support following listed DoIP message types:\ |Embedded image|


   .. verify:: Verify that DM is supporting all the listed DoIP message types
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_140728

      Verify that DM is supporting all the listed DoIP message types


.. image:: img/9557d77c-3356-4045-bc9c-4f8e92751832_url_e1e1a087-3830-4c0e-87cf-e40dbd134d79.tmp
   :class: image_class17

.. sw_req:: DoIP shall support data transfer upto 1 MB per data transfer request
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_186126
   :dng_id: 186126
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   DoIP shall support data transfer upto 1 MB per data transfer request

   .. verify:: Verify
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_186126

      Verify
      1) if upto 1MB of data can be transferred correctly using the a single service TransferData 0x36 request

.. sw_req:: Default VIN
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00052
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip

   Default value of VIN shall be '0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00 0x00'.

   .. verify:: Verify that default VIN value is used by DM if it's not configured
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00052

      If neither VIN is configured in json file nor representsVIN is set to true in the DEXT, verify that default VIN value is used.

.. sw_req::  Default EID
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00053
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg

   Default value of EID shall be '0x00 0x00 0x00 0x00 0x00 0x00'.

   .. verify:: Verify that default EID value is used by DM if it's not configured
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00053

      If EID is not configured in json file then verify that default EID value is used.

.. sw_req::  Default GID
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00054
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg

   Default value of GID shall be '0x00 0x00 0x00 0x00 0x00 0x00'.

   .. verify:: Verify that default GID value is used by DM if it's not configured
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00054

      If GID is not configured in json file then verify that default GID value is used.

.. sw_req:: Secure Communication for DoIP using TLS
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00056
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The Diagnostic Server Instance shall secure its DoIP connections using TLS according ISO 13400-2[5] considering the configuration referenced by DoIpNetworkConfiguration.networkConfiguration.secureComPropsForTcp (SRS_Eth_00140)

   .. verify:: Verify secure communication is successful.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00056_1

      Verify that the DoIP entity sends a routing activation response code 1016 for a routing activation request sent on TLS TCP_DATA socket.

   .. verify:: Verify secure communication is failing.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00056_2

      Verify that the socket is closed when on a TLS TCP_DATA socket the TLS handshake failed (e.g. invalid certificate, unsupported cipher suite,..).

Execution of Diagnostic Management
----------------------------------

.. sw_req:: The Execution Management shall be responsible for the start/stop of Diagnostic Manager Application. After the Start-up DM shall report ApplicationState.kRunning to the execution management.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_140016
   :dng_id: 140016
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteadapter_app_state_management

   The Execution Management shall be responsible for the start/stop of Diagnostic Manager Application. After the Start-up DM shall report ApplicationState.kRunning to the execution management.

   .. verify:: Verify that DM is getting started after the corresponding process is invoked by ExM. Also verify that the State reporting is properly done to ExM
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_140016

      Verify that DM is getting started after the corresponding process is invoked by ExM. Also verify that the State reporting is properly done to ExM


.. sw_req:: DM shall terminate itself when it receives SIGTERM signal from execution management.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_140429
   :dng_id: 140429
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteadapter_app_state_management

   DM shall terminate itself when it receives SIGTERM signal from execution management.

   .. verify:: Verify that Handling of the signal SIGTERM is done properly
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_140429

      Verify that Handling of the signal SIGTERM is done properly


.. sw_req:: Processing of configuration update triggers.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00005
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   DM shall reload its configuration when it receives a callback with DIA_Message::Action::kUpdate from the bosch::vrte::dia::ucm::ipc::DIA_Server.

   .. verify:: Updated configuration is not loaded before update trigger
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00005_1

      Change the configuration without giving an update trigger. Verify that the daemon is still using the old configuration.

   .. verify:: Updated configuration is loaded after update trigger
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00005_2

      Change the configuration and send update trigger. Verify that the daemon is using the new configuration.


.. sw_req:: Warning if no DTC is configured for event memory.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00031
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg

   DM shall issue a warning when no DTC is configured for event memory.

   .. verify:: Warning is issued if configuration parser found no DTC configured for event memory
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00031

      Verify if warning is issued when configuration which has no DTC configured for event memory is given.


Interface requirements
======================

DiagUdsNrcErrc Error domain
---------------------------

.. sw_req:: SWS_DM_00526_EXT
   :id: SWS_DM_00526_EXT
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DiagUdsNrcErrorDomain

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DiagUdsNrcErrc\ _`ara::diag::DiagUdsNrcErrc`                                                                                                                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::diag                                                                                                                                                                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | int32_t                                                                                                                                                                                                                                          |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class DiagUdsNrcErrc : int32_t {...};``                                                                                                                                                                                                   |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Values:**          | kGeneralReject= 0x10\ _`ara::diag::DiagUdsNrcErrc.kGeneralReject`                                                                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kServiceNotSupported= 0x11\ _`ara::diag::DiagUdsNrcErrc.kServiceNotSupported`                                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSubfunctionNotSupported= 0x12\ _`ara::diag::DiagUdsNrcErrc.kSubfunctionNotSupported`                                                    | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kIncorrectMessageLengthOrInvalidFormat= 0x13\ _`ara::diag::DiagUdsNrcErrc.kIncorrectMessageLengthOrInvalidFormat`                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kResponseTooLong= 0x14\ _`ara::diag::DiagUdsNrcErrc.kResponseTooLong`                                                                    | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kBusyRepeatRequest= 0x21\ _`ara::diag::DiagUdsNrcErrc.kBusyRepeatRequest`                                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kConditionsNotCorrect= 0x22\ _`ara::diag::DiagUdsNrcErrc.kConditionsNotCorrect`                                                          | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRequestSequenceError= 0x24\ _`ara::diag::DiagUdsNrcErrc.kRequestSequenceError`                                                          | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kNoResponseFromSubnetComponent= 0x25\ _`ara::diag::DiagUdsNrcErrc.kNoResponseFromSubnetComponent`                                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kFailurePreventsExecutionOfRequestedAction= 0x26\                                                                                        | According to ISO.                                                                                     |
   |                      | _`ara::diag::DiagUdsNrcErrc.kFailurePreventsExecutionOfRequestedAction`                                                                  |                                                                                                       |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRequestOutOfRange= 0x31\ _`ara::diag::DiagUdsNrcErrc.kRequestOutOfRange`                                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSecurityAccessDenied= 0x33\ _`ara::diag::DiagUdsNrcErrc.kSecurityAccessDenied`                                                          | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kInvalidKey= 0x35\ _`ara::diag::DiagUdsNrcErrc.kInvalidKey`                                                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kExceedNumberOfAttempts= 0x36\ _`ara::diag::DiagUdsNrcErrc.kExceedNumberOfAttempts`                                                      | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRequiredTimeDelayNotExpired= 0x37\ _`ara::diag::DiagUdsNrcErrc.kRequiredTimeDelayNotExpired`                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidTimePeriod= 0x50\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidTimePeriod`      | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidSignature= 0x51\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidSignature`        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidChainOfTrust= 0x52\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidChainOfTrust`  | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidType= 0x53\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidType`                  | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidFormat= 0x54\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidFormat`              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidContent= 0x55\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidContent`            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidScope= 0x56\ _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidScope`                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kCertificateVerificationFailedInvalidCertificateRevoked= 0x57\                                                                           |                                                                                                       |
   |                      | _`ara::diag::DiagUdsNrcErrc.kCertificateVerificationFailedInvalidCertificateRevoked`                                                     | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kOwnershipVerificationFailed= 0x58\ _`ara::diag::DiagUdsNrcErrc.kOwnershipVerificationFailed`                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kChallengeCalculationFailed= 0x59\ _`ara::diag::DiagUdsNrcErrc.kChallengeCalculationFailed`                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSettingAccessRightsFailed= 0x5A\ _`ara::diag::DiagUdsNrcErrc.kSettingAccessRightsFailed`                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSessionKeyCreationDerivationFailed= 0x5B\ _`ara::diag::DiagUdsNrcErrc.kSessionKeyCreationDerivationFailed`                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kConfigurationDataUsageFailed= 0x5C\ _`ara::diag::DiagUdsNrcErrc.kConfigurationDataUsageFailed`                                          | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kDeAuthenticationFailed= 0x5D\ _`ara::diag::DiagUdsNrcErrc.kDeAuthenticationFailed`                                                      | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kUploadDownloadNotAccepted= 0x70\ _`ara::diag::DiagUdsNrcErrc.kUploadDownloadNotAccepted`                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTransferDataSuspended= 0x71\ _`ara::diag::DiagUdsNrcErrc.kTransferDataSuspended`                                                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kGeneralProgrammingFailure= 0x72\ _`ara::diag::DiagUdsNrcErrc.kGeneralProgrammingFailure`                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kWrongBlockSequenceCounter= 0x73\ _`ara::diag::DiagUdsNrcErrc.kWrongBlockSequenceCounter`                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kSubFunctionNotSupportedInActiveSession= 0x7E\ _`ara::diag::DiagUdsNrcErrc.kSubFunctionNotSupportedInActiveSession`                      | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kServiceNotSupportedInActiveSession= 0x7F\ _`ara::diag::DiagUdsNrcErrc.kServiceNotSupportedInActiveSession`                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRpmTooHigh= 0x81\ _`ara::diag::DiagUdsNrcErrc.kRpmTooHigh`                                                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kRpmTooLow= 0x82\ _`ara::diag::DiagUdsNrcErrc.kRpmTooLow`                                                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kEngineIsRunning= 0x83\ _`ara::diag::DiagUdsNrcErrc.kEngineIsRunning`                                                                    | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kEngineIsNotRunning= 0x84\ _`ara::diag::DiagUdsNrcErrc.kEngineIsNotRunning`                                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kEngineRunTimeTooLow= 0x85\ _`ara::diag::DiagUdsNrcErrc.kEngineRunTimeTooLow`                                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTemperatureTooHigh= 0x86\ _`ara::diag::DiagUdsNrcErrc.kTemperatureTooHigh`                                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTemperatureTooLow= 0x87\ _`ara::diag::DiagUdsNrcErrc.kTemperatureTooLow`                                                                | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVehicleSpeedTooHigh= 0x88\ _`ara::diag::DiagUdsNrcErrc.kVehicleSpeedTooHigh`                                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVehicleSpeedTooLow= 0x89\ _`ara::diag::DiagUdsNrcErrc.kVehicleSpeedTooLow`                                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kThrottlePedalTooHigh= 0x8A\ _`ara::diag::DiagUdsNrcErrc.kThrottlePedalTooHigh`                                                          | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kThrottlePedalTooLow= 0x8B\ _`ara::diag::DiagUdsNrcErrc.kThrottlePedalTooLow`                                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTransmissionRangeNotInNeutral= 0x8C\ _`ara::diag::DiagUdsNrcErrc.kTransmissionRangeNotInNeutral`                                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTransmissionRangeNotInGear= 0x8D\ _`ara::diag::DiagUdsNrcErrc.kTransmissionRangeNotInGear`                                              | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kBrakeSwitchNotClosed= 0x8F\ _`ara::diag::DiagUdsNrcErrc.kBrakeSwitchNotClosed`                                                          | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kShifterLeverNotInPark= 0x90\ _`ara::diag::DiagUdsNrcErrc.kShifterLeverNotInPark`                                                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kTorqueConverterClutchLocked= 0x91\ _`ara::diag::DiagUdsNrcErrc.kTorqueConverterClutchLocked`                                            | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVoltageTooHigh= 0x92\ _`ara::diag::DiagUdsNrcErrc.kVoltageTooHigh`                                                                      | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kVoltageTooLow= 0x93\ _`ara::diag::DiagUdsNrcErrc.kVoltageTooLow`                                                                        | According to ISO.                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kResourceTemporarilyNotAvailable= 0x94\ _`ara::diag::DiagUdsNrcErrc.kResourceTemporarilyNotAvailable`                                    | According to ISO 14229-1 Table A.1.14229-1 Table A.1.                                                 |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   |                      | kNoProcessingNoResponse= 0xFF\ _`ara::diag::DiagUdsNrcErrc.kNoProcessingNoResponse`                                                      | Deviating from ISO - no further service processing and no response (silently ignore request message). |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/diag_uds_nrc_error_domain.h"                                                                                                                                                                                                  |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Specifies the types of internal errors that can occur upon calling Offer or ReportMonitorAction.                                                                                                                                                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   .. verify:: <VC Head>
      :id: VC_SWS_DM_00526_EXT

      Verify if
      1) the error handling of the DiagnosticPortInterfaces (inside ara::diag library) are handled properly


ara::diag::Authentication class
-------------------------------

diag::Authentication::VerifyCertificateUnidirectional function
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_01126_EXT
   :id: SWS_DM_01126_EXT
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Authentication

   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | VerifyCertificateUnidirectional(ara::core::Byte communicationConfiguration, ara::core::Span<ara::core::Byte> clientCertificate,                                                                                                                 |
   |                      | ara::core::Span<ara::core::Byte> clientChallenge, const MetaInfo &metaInfo, CancellationHandler                                                                                                                                                 |
   |                      | cancellationHandler)\ _`SWS_DM_01126_EXT.ara::diag::Authentication::VerifyCertificateUnidirectional`                                                                                                                                            |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::Authentication                                                                                                                                                                                                                 |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte> > >                                                                                                                                   |
   |                      | VerifyCertificateUnidirectional (ara::core::Byte communicationConfiguration, ara::core::Span< ara::core::Byte >                                                                                                                                 |
   |                      | clientCertificate, ara::core::Span< ara::core::Byte > clientChallenge, const ara::diag::MetaInfo &metaInfo,                                                                                                                                     |
   |                      | ara::diag::CancellationHandler cancellationHandler)=0;``                                                                                                                                                                                        |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | communicationConfiguration\                                                                                                | As defined in ISO14229-1:2020, this parameter provides information about how to proceed with security in further   |
   |                      | _`ARCppParam_SWS_DM_01126_EXT.ara::diag::Authentication::VerifyCertificateUnidirectional.communicationConfiguration`       | diagnostic communication after the Authentication.                                                                 |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | clientCertificate\                                                                                                         | The certificate that is received from the tester during Unidirectional Authentication.                             |
   |                      | _`ARCppParam_SWS_DM_01126_EXT.ara::diag::Authentication::VerifyCertificateUnidirectional.clientCertificate`                |                                                                                                                    |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | clientChallenge\ _`ARCppParam_SWS_DM_01126_EXT.ara::diag::Authentication::VerifyCertificateUnidirectional.clientChallenge` | As defined in ISO14229-1:2020, this parameter provides the challenge received fom the tester during Unidirectional |
   |                      |                                                                                                                            | Authentication. This parameter has a dependency on the CommunicationConfiguration used                             |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | metaInfo\ _`ARCppParam_SWS_DM_01126_EXT.ara::diag::Authentication::VerifyCertificateUnidirectional.metaInfo`               | MetaInfo of the request.                                                                                           |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | cancellationHandler\                                                                                                       | Set if the current conversation is canceled.                                                                       |
   |                      | _`ARCppParam_SWS_DM_01126_EXT.ara::diag::Authentication::VerifyCertificateUnidirectional.cancellationHandler`              |                                                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Future< std::tuple< ara::core::Span< ara::core::Byte >, ara::core::Span< ara::core::Byte > > >                  | Challenge created by the application, Ephemeral Public Key of Server                                               |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Errors:**          | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod                                     | Date and time of the server does not match the validity period of the Certificate.                                 |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature                                      | Signature of the Certificate could not be verified.                                                                |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust                                   | Certificate could not be verified against stored information about the issuing authority.                          |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType                                           | Certificate does not match the current requested use case.                                                         |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat                                         | Certificate could not be evaluated because the format requirement has not been met.                                |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent                                        | Certificate could not be verified because the content does not match.                                              |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope                                          | The scope of the Certificate does not match the contents of the server.                                            |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCert                                           | Certificate received from client is invalid, because the server has revoked access for some reason.                |
   +                      +----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kChallengeCalculationFailed                                                         | The challenge could not be calculated on the server side.                                                          |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/authentication.h"                                                                                                                                                                                                            |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This function accepts the certificate received from the tester, verifies it, and creates a challenge and ephemeral                                                                                                                              |
   |                      | public key that must be returned to the tester.                                                                                                                                                                                                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04251<RS_Diag_04251>`)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01126_EXT

      Verify if
      1) the ara::diag::Authentication class with all relevant types, structs, enumerations and functions is provided and handled properly.


diag::Authentication::VerifyCertificateBidirectional function
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_01127_EXT
   :id: SWS_DM_01127_EXT
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Authentication

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | VerifyCertificateBidirectional(ara::core::Byte communicationConfiguration,, ara::core::Span< ara::core::Byte >                                                                                                                                    |
   |                      | clientCertificate,, ara::core::Span<ara::core::Byte> clientChallenge,, const MetaInfo &metaInfo, CancellationHandler                                                                                                                              |
   |                      | cancellationHandler)\ _`SWS_DM_01127_EXT.ara::diag::Authentication::VerifyCertificateBidirectional`                                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::Authentication                                                                                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>,                                                                                                                                        |
   |                      | ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte> > > VerifyCertificateBidirectional (ara::core::Byte                                                                                                                            |
   |                      | communicationConfiguration, ara::core::Span< ara::core::Byte > clientCertificate, ara::core::Span< ara::core::Byte >                                                                                                                              |
   |                      | clientChallenge, const ara::diag::MetaInfo &metaInfo, ara::diag::CancellationHandler cancellationHandler)=0;``                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | communicationConfiguration\                                                                                               | As defined in ISO14229-1:2020, this parameter provides information about how to proceed with security in further      |
   |                      | _`ARCppParam_SWS_DM_01127_EXT.ara::diag::Authentication::VerifyCertificateBidirectional.communicationConfiguration`       | diagnostic communication after the Authentication.                                                                    |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      | clientCertificate\                                                                                                        | The certificate that is received from the tester during Bidirectional Authentication.                                 |
   |                      | _`ARCppParam_SWS_DM_01127_EXT.ara::diag::Authentication::VerifyCertificateBidirectional.clientCertificate`                |                                                                                                                       |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      | clientChallenge\ _`ARCppParam_SWS_DM_01127_EXT.ara::diag::Authentication::VerifyCertificateBidirectional.clientChallenge` | As defined in ISO14229-1:2020, this parameter provides the challenge received from the tester during Bidirectional    |
   |                      |                                                                                                                           | Authentication.                                                                                                       |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      | metaInfo\ _`ARCppParam_SWS_DM_01127_EXT.ara::diag::Authentication::VerifyCertificateBidirectional.metaInfo`               | MetaInfo of the request.                                                                                              |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      | cancellationHandler\                                                                                                      | Set if the current conversation is canceled.                                                                          |
   |                      | _`ARCppParam_SWS_DM_01127_EXT.ara::diag::Authentication::VerifyCertificateBidirectional.cancellationHandler`              |                                                                                                                       |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Future< std::tuple< ara::core::Span< ara::core::Byte >, ara::core::Span< ara::core::Byte >,                    | Challenge created by the application, Certificate of the server, ProofOfOwnership calculated by the server, Ephemeral |
   |                      |  ara::core::Span< ara::core::Byte >, ara::core::Span< ara::core::Byte > > >                                               | Public Key of server                                                                                                  |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Errors:**          |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod                                   | Date and time of the server does not match the validity period of the Certificate.                                    |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature                                    | Signature of the Certificate could not be verified.                                                                   |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust                                 | Certificate could not be verified against stored information about the issuing authority.                             |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType                                         | Certificate does not match the current requested use case.                                                            |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat                                       | Certificate could not be evaluated because the format requirement has not been met.                                   |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent                                      | Certificate could not be verified because the content does not match.                                                 |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope                                        | The scope of the Certificate does not match the contents of the server.                                               |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCert                                         | Certificate received from client is invalid, because the server has revoked access for some reason.                   |
   +                      +---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kChallengeCalculationFailed                                                       | The challenge could not be calculated on the server side.                                                             |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/authentication.h"                                                                                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This function accepts the certificate and challenge received from the tester, verifies the certificate, and creates a                                                                                                                             |
   |                      | challenge, Ephemeral Public Key and Proof Of Ownership that must be returned to the tester. The function also returns                                                                                                                             |
   |                      | the server certificate that will be used by the tester to verify the Proof Of Ownership.                                                                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04251<RS_Diag_04251>`)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01127_EXT

      Verify if
      1) the ara::diag::Authentication class with all relevant types, structs, enumerations and functions is provided and handled properly.


diag::Authentication::VerifyOwnership function
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_01128_EXT
   :id: SWS_DM_01128_EXT
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Authentication

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                      |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | VerifyOwnership(ara::core::Span< ara::core::Byte > clientPOWN, ara::core::Span< ara::core::Byte > clientEphemeralPublicKey,                                                                                                                   |
   |                      | const MetaInfo &metaInfo, CancellationHandler cancellationHandler)\                                                                                                                                                                           |
   |                      | _`SWS_DM_01128_EXT.ara::diag::Authentication::VerifyOwnership`                                                                                                                                                                                |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::Authentication                                                                                                                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result< ara::core::Span<ara::core::Byte > > VerifyOwnership (ara::core::Span< ara::core::Byte > clientPOWN, ara::core::Span<                                                                                             |
   |                      | ara::core::Byte > clientEphemeralPublicKey, const ara::diag::MetaInfo &metaInfo, ara::diag::CancellationHandler                                                                                                                               |
   |                      | cancellationHandler)=0;``                                                                                                                                                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | clientPOWN\ _`ARCppParam_SWS_DM_01128_EXT.ara::diag::Authentication::VerifyOwnership.clientPOWN`                             | The Proof Of Ownership provided by the Tester to the previously exchanged Server Challenge                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      | clientEphemeralPublicKey\ _`ARCppParam_SWS_DM_01128_EXT.ara::diag::Authentication::VerifyOwnership.clientEphemeralPublicKey` | As defined in ISO14229-1:2020, this is the Ephemeral public key generated by the client for Diffie-Hellman key |
   |                      |                                                                                                                              | agreement.                                                                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      | metaInfo\ _`ARCppParam_SWS_DM_01128_EXT.ara::diag::Authentication::VerifyOwnership.metaInfo`                                 | MetaInfo of the request.                                                                                       |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      | cancellationHandler\ _`ARCppParam_SWS_DM_01128_EXT.ara::diag::Authentication::VerifyOwnership.cancellationHandler`           | Set if the current conversation is canceled.                                                                   |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result< ara::core::Span<ara::core::Byte > >                                                                       | Session Key Info or error                                                                                      |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | **Errors:**          |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidTimePeriod                                      | Date and time of the server does not match the validity period of the Certificate.                             |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidSignature                                       | Signature of the Certificate could not be verified.                                                            |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust                                    | Certificate could not be verified against stored information about the issuing authority.                      |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidType                                            | Certificate does not match the current requested use case.                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidFormat                                          | Certificate could not be evaluated because the format requirement has not been met.                            |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent                                         | Certificate could not be verified because the content does not match.                                          |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidScope                                           | The scope of the Certificate does not match the contents of the server.                                        |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCert                                            | Certificate received from client is invalid, because the server has revoked access for some reason.            |
   +                      +------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   |                      |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kChallengeCalculationFailed                                                          | The challenge could not be calculated on the server side.                                                      |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/authentication.h"                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This function accepts the Proof Of Ownership received from the tester and verifies it with the Public Key of the                                                                                                                              |
   |                      | certificate received in the verifycertificateunidirectional/ verifycertificatebidirectional against the server                                                                                                                                |
   |                      | challenge created in the last call to verifycertificateunidirectional/ verifycertificatebidirectional.                                                                                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04251<RS_Diag_04251>`)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01128_EXT

      Verify if
      1) the ara::diag::Authentication class with all relevant types, structs, enumerations and functions is provided and handled properly.


diag::Authentication::TransmitCertificate function
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_01129_EXT
   :id: SWS_DM_01129_EXT
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Authentication

   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                           |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | TransmitCertificate(ara::core::Span< ara::core::Byte > certificateData, const MetaInfo &metaInfo, CancellationHandler                                                                                                              |
   |                      | cancellationHandler)\ _`SWS_DM_01129_EXT.ara::diag::Authentication::TransmitCertificate`                                                                                                                                           |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::Authentication                                                                                                                                                                                                    |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Result<void> TransmitCertificate (ara::core::Span< ara::core::Byte > certificateData, const                                                                                                                   |
   |                      | ara::diag::MetaInfo &metaInfo, ara::diag::CancellationHandler cancellationHandler)=0;``                                                                                                                                            |
   +----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | certificateData\ _`ARCppParam_SWS_DM_01129_EXT.ara::diag::Authentication::TransmitCertificate.certificateData`         | Certificate to be verified, transmitted by the tester                                                     |
   +                      +------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   |                      | metaInfo\ _`ARCppParam_SWS_DM_01129_EXT.ara::diag::Authentication::TransmitCertificate.metaInfo`                       | MetaInfo of the request.                                                                                  |
   +                      +------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   |                      | cancellationHandler\ _`ARCppParam_SWS_DM_01129_EXT.ara::diag::Authentication::TransmitCertificate.cancellationHandler` | Set if the current conversation is canceled.                                                              |
   +----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Result< void >                                                                                              | void                                                                                                      |
   +----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Errors:**          |  DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kOwnershipVerificationFailed                                                   | Delivered Ownership does not match the provided challenge or could not verified with the own private key. |
   +----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/authentication.h"                                                                                                                                                                                               |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | This function accepts the certificate received from the tester, verifies it, and takes necessary actions in the                                                                                                                    |
   |                      | applications. Typical use cases include updates to the access-rights provided to a tester that is already authenticated.                                                                                                           |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04251<RS_Diag_04251>`)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01129_EXT

      Verify if
      1) the ara::diag::Authentication class with all relevant types, structs, enumerations and functions is provided and handled properly.

diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder constructor
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_01169_EXT_1
   :id: SWS_DM_01169_EXT_1
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DynamicAccessListDiagServiceBuilder

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DynamicAccessListDiagServiceBuilder(DynamicAccessListDiagServiceBuilder::Byte value,                                                                                         |
   |                       | ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& content)\                                                          |
   |                       | _`SWS_DM_01169_EXT_1.ara::diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder`                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DynamicAccessListDiagServiceBuilder                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``DynamicAccessListDiagServiceBuilder(DynamicAccessListDiagServiceBuilder::Byte value,                                                                                       |
   |                       | ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& content) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | value\                                                                                                                       | value to be added to the DynamicAccessList    |
   |                       | _`ARCppParam_SWS_DM_01169_EXT_1.ara::diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder.value`   |                                               |
   +                       +------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------+
   |                       | content\                                                                                                                     | Stack holder for serialized DynamicAccessList |
   |                       | _`ARCppParam_SWS_DM_01169_EXT_1.ara::diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder.content` |                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/dynamic_access_list_diag_service_builder.h"                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor for DynamicAccessListDiagServiceBuilder.                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04251<RS_Diag_04251>`)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01169_EXT_1

      1) the ara::diag::DynamicAccessListDiagServiceBuilder class with all relevant types, structs, enumerations and functions is provided and handled properly.

.. sw_req:: SWS_DM_01169_EXT_2
   :id: SWS_DM_01169_EXT_2
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_DynamicAccessListDiagServiceBuilder

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | DynamicAccessListDiagServiceBuilder(DynamicAccessListDiagServiceBuilder::ByteString values,                                                                                  |
   |                       | ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& content)\                                                          |
   |                       | _`SWS_DM_01169_EXT_2.ara::diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder`                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DynamicAccessListDiagServiceBuilder                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``DynamicAccessListDiagServiceBuilder(DynamicAccessListDiagServiceBuilder::ByteString values,                                                                                |
   |                       | ara::core::Vector<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType>& content) noexcept;``                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------+
   | **Parameters (in):**  | values\                                                                                                                      | values to be added to the DynamicAccessList   |
   |                       | _`ARCppParam_SWS_DM_01169_EXT_2.ara::diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder.value`   |                                               |
   +                       +------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------+
   |                       | content\                                                                                                                     | Stack holder for serialized DynamicAccessList |
   |                       | _`ARCppParam_SWS_DM_01169_EXT_2.ara::diag::DynamicAccessListDiagServiceBuilder::DynamicAccessListDiagServiceBuilder.content` |                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/dynamic_access_list_diag_service_builder.h"                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Constructor for DynamicAccessListDiagServiceBuilder.                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04251<RS_Diag_04251>`)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01169_EXT_2

      1) the ara::diag::DynamicAccessListDiagServiceBuilder class with all relevant types, structs, enumerations and functions is provided and handled properly.

GenericDataElement class
------------------------

This interface allows a generic implementation of an data element handler.
The *InstanceSpecifier* is only compatible with :ref:`PortInterface<ARMetaClass_PortInterface>` of
:ref:`DiagnosticDataElementInterface<ARMetaClass_DiagnosticDataElementInterface>`.

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00907
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00907
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +------------------+---------------------------------------------------------------+
   | **Kind:**        | class                                                         |
   +------------------+---------------------------------------------------------------+
   | **Symbol:**      | GenericDataElement\ _`bosch::vrte::dia::GenericDataElement`   |
   +------------------+---------------------------------------------------------------+
   | **Scope:**       | namespace bosch::vrte::dia                                    |
   +------------------+---------------------------------------------------------------+
   | **Syntax:**      | ``class GenericDataElement {...};``                           |
   +------------------+---------------------------------------------------------------+
   | **Header file:** | #include "bosch/vrte/dia/generic_data_element.h"              |
   +------------------+---------------------------------------------------------------+
   | **Description:** | Generic GenericDataElement interface.                         |
   +------------------+---------------------------------------------------------------+


   (:ref:`RS_Diag_04169<RS_Diag_04169>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00907

      Verify if
      1) the bosch::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly


dia::GenericDataElement::OperationOutput type
---------------------------------------------

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00941
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00941
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +------------------+--------------------------------------------------------------------------+
   | **Kind:**        | struct                                                                   |
   +------------------+--------------------------------------------------------------------------+
   | **Symbol:**      | OperationOutput\ _`bosch::vrte::dia::GenericDataElement::OperationOutput`|
   +------------------+--------------------------------------------------------------------------+
   | **Scope:**       | class bosch::vrte::dia::GenericDataElement                               |
   +------------------+--------------------------------------------------------------------------+
   | **Syntax:**      | ``struct OperationOutput {...};``                                        |
   +------------------+--------------------------------------------------------------------------+
   | **Header file:** | #include "bosch/vrte/dia/generic_data_element.h"                         |
   +------------------+--------------------------------------------------------------------------+
   | **Description:** | Structure which contains response data.                                  |
   +------------------+--------------------------------------------------------------------------+


   (:ref:`RS_Diag_04169<RS_Diag_04169>`, :ref:`RS_Diag_04172<RS_Diag_04172>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00941

      Verify if
	  1) the bosch::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00931
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00931
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +------------------+------------------------------------------------------------------------------------+
   | **Kind:**        | variable                                                                           |
   +------------------+------------------------------------------------------------------------------------+
   | **Symbol:**      | responseData\ _`bosch::vrte::dia::GenericDataElement::OperationOutput.responseData`|
   +------------------+------------------------------------------------------------------------------------+
   | **Scope:**       | struct bosch::vrte::dia::GenericDataElement::OperationOutput                       |
   +------------------+------------------------------------------------------------------------------------+
   | **Type:**        | ara::core::Vector< std::uint8_t >                                                  |
   +------------------+------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::core::Vector<std::uint8_t> responseData;``                                  |
   +------------------+------------------------------------------------------------------------------------+
   | **Header file:** | #include "bosch/vrte/dia/generic_data_element.h"                                   |
   +------------------+------------------------------------------------------------------------------------+
   | **Description:** | Content of a data element                                                          |
   +------------------+------------------------------------------------------------------------------------+


   (:ref:`RS_AP_00137<RS_AP_00137>`, :ref:`RS_Diag_04169<RS_Diag_04169>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00931

      Verify if
      1) the bosch::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly


dia::GenericDataElement::GenericDataElement function
----------------------------------------------------

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00934
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00934
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GenericDataElement(const ara::core::InstanceSpecifier &specifier, ReentrancyType reentrancyType)\                                                                                                                  |
   |                      | _`SWS_AUTOSAR_DIAGNOSTICS_EXT_00934.bosch::vrte::dia::GenericDataElement::GenericDataElement`                                                                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class bosch::vrte::dia::GenericDataElement                                                                                                                                                                         |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit GenericDataElement (const ara::core::InstanceSpecifier &specifier,                                                                                                                                      |
   |                      | ara::diag::ReentrancyType reentrancyType);``                                                                                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------+
   | **Parameters (in):** | specifier\ _`ARCppParam_SWS_AUTOSAR_DIAGNOSTICS_EXT_00934.bosch::vrte::dia::GenericDataElement::GenericDataElement.specifier`          | InstanceSpecifier to an PortPrototype of an DiagnosticDataElementInterface|
   +                      +----------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------+
   |                      | reentrancyType\ _`ARCppParam_SWS_AUTOSAR_DIAGNOSTICS_EXT_00934.bosch::vrte::dia::GenericDataElement::GenericDataElement.reentrancyType`| specifies if interface is callable fully- or non-reentrant for reads      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------+
   | **Header file:**     | #include "bosch/vrte/dia/generic_data_element.h"                                                                                                                                                                   |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Class for an GenericDataElement.                                                                                                                                                                                   |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_AP_00137<RS_AP_00137>`, :ref:`RS_Diag_04169<RS_Diag_04169>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00934

      Verify if
      1) the bosch::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly


dia::GenericDataElement::~GenericDataElement function
-----------------------------------------------------

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00935
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00935
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~GenericDataElement()\ _`SWS_AUTOSAR_DIAGNOSTICS_EXT_00935.bosch::vrte::dia::GenericDataElement::GenericDataElement`|
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class bosch::vrte::dia::GenericDataElement                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~GenericDataElement () noexcept=default;``                                                                |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "bosch/vrte/dia/generic_data_element.h"                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of class GenericDataElement.                                                                             |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_AP_00134<RS_AP_00134>`, :ref:`RS_Diag_04169<RS_Diag_04169>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00935

      Verify if
      1) the bosch::vrte::dia::GenericDataElement  class with all relevant types, structs, enumerations and functions is provided and handled properly


dia::GenericDataElement::Offer function
---------------------------------------

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00938
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00938
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +-------------------+------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                       |
   +-------------------+------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Offer()\ _`SWS_AUTOSAR_DIAGNOSTICS_EXT_00938.bosch::vrte::dia::GenericDataElement::Offer`      |
   +-------------------+------------------------------------------------------------------------------------------------+
   | **Scope:**        | class bosch::vrte::dia::GenericDataElement                                                     |
   +-------------------+------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<void> Offer ();``                                                          |
   +-------------------+---------------------------------------------------+--------------------------------------------+
   | **Return value:** | ara::core::Result< void >                         | --                                         |
   +-------------------+---------------------------------------------------+--------------------------------------------+
   | **Errors:**       | DiagErrorDomain::DiagReportingErrc::kGenericError | General error occurred.                    |
   +                   +---------------------------------------------------+--------------------------------------------+
   |                   | DiagErrorDomain::DiagOfferErrc::kAlreadyOffered   | This service was already offered.          |
   +-------------------+---------------------------------------------------+--------------------------------------------+
   | **Header file:**  | #include "bosch/vrte/dia/generic_data_element.h"                                               |
   +-------------------+------------------------------------------------------------------------------------------------+
   | **Description:**  | This Offer will enable the DM to forward request messages to this handler.                     |
   +-------------------+------------------------------------------------------------------------------------------------+


   (:ref:`RS_AP_00139<RS_AP_00139>`, :ref:`RS_AP_00119<RS_AP_00119>`, :ref:`RS_Diag_04169<RS_Diag_04169>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00938

      Verify if
      1) the bosch::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly


dia::GenericDataElement::StopOffer function
-------------------------------------------

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00939
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00939
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                         |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**       | StopOffer()\ _`SWS_AUTOSAR_DIAGNOSTICS_EXT_00939.bosch::vrte::dia::GenericDataElement::StopOffer`|
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**        | class bosch::vrte::dia::GenericDataElement                                                       |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``void StopOffer ();``                                                                           |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Return value:** | None                                                                                             |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "bosch/vrte/dia/generic_data_element.h"                                                 |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Description:**  | This StopOffer will disable the forwarding of request messages from DM.                          |
   +-------------------+--------------------------------------------------------------------------------------------------+


   (:ref:`RS_Diag_04169<RS_Diag_04169>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00939

      Verify if
      1) the bosc::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly


dia::GenericDataElement::ReadGenericDataElement function
--------------------------------------------------------

.. sw_req:: SWS_AUTOSAR_DIAGNOSTICS_EXT_00936
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00936
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_bosch_vrte_dia_GenericDataElement

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                                                    |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ReadGenericDataElement(MetaInfo &metaInfo, CancellationHandler cancellationHandler)\                                                                                                                                                                                        |
   |                      | _`SWS_AUTOSAR_DIAGNOSTICS_EXT_00936.bosch::vrte::dia::GenericDataElement::ReadGenericDataElement`                                                                                                                                                                           |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class bosch::vrte::dia::GenericDataElement                                                                                                                                                                                                                                  |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual ara::core::Future<OperationOutput> ReadGenericDataElement (const ara::diag::MetaInfo &metaInfo,                                                                                                                                                                   |
   |                      | ara::diag::CancellationHandler cancellationHandler)=0;``                                                                                                                                                                                                                    |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | metaInfo\ _`ARCppParam_SWS_AUTOSAR_DIAGNOSTICS_EXT_00936.bosch::vrte::dia::GenericDataElement::ReadGenericDataElement.metaInfo`                      | contains additional meta information                                                                                 |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | cancellationHandler\ _`ARCppParam_SWS_AUTOSAR_DIAGNOSTICS_EXT_00936.bosch::vrte::dia::GenericDataElement::ReadGenericDataElement.cancellationHandler`| informs if the current conversation is canceled                                                                      |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | ara::core::Future< OperationOutput >                                                                                                                 | a Result with either OperationOutput (for a positive response message) or an UDS NRC value (for an negative response |
   |                      |                                                                                                                                                      | message)                                                                                                             |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Errors:**          | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kGeneralReject                                                                                                | 0x10, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kServiceNotSupported                                                                                          | 0x11, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kSubfunctionNotSupported                                                                                      | 0x12, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat                                                                        | 0x13, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kResponseTooLong                                                                                              | 0x14, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kBusyRepeatRequest                                                                                            | 0x21, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kConditionsNotCorrect                                                                                         | 0x22, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kRequestSequenceError                                                                                         | 0x24, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kNoResponseFromSubnetComponent                                                                                | 0x25, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kFailurePreventsExecutionOfRequestedAction                                                                    | 0x26, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kRequestOutOfRange                                                                                            | 0x31, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kSecurityAccessDenied                                                                                         | 0x33, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kInvalidKey                                                                                                   | 0x35, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kExceedNumberOfAttempts                                                                                       | 0x36, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kRequiredTimeDelayNotExpired                                                                                  | 0x37, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kUploadDownloadNotAccepted                                                                                    | 0x70, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kTransferDataSuspended                                                                                        | 0x71, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kGeneralProgrammingFailure                                                                                    | 0x72, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kWrongBlockSequenceCounter                                                                                    | 0x73, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kSubFunctionNotSupportedInActiveSession                                                                       | 0x7E, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kServiceNotSupportedInActiveSession                                                                           | 0x7F, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kRpmTooHigh                                                                                                   | 0x81, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kRpmTooLow                                                                                                    | 0x82, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kEngineIsRunning                                                                                              | 0x83, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kEngineIsNotRunning                                                                                           | 0x84, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kEngineRunTimeTooLow                                                                                          | 0x85, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kTemperatureTooHigh                                                                                           | 0x86, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kTemperatureTooLow                                                                                            | 0x87, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kVehicleSpeedTooHigh                                                                                          | 0x88, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kVehicleSpeedTooLow                                                                                           | 0x89, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kThrottlePedalTooHigh                                                                                         | 0x8A, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kThrottlePedalTooLow                                                                                          | 0x8B, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kTransmissionRangeNotInNeutral                                                                                | 0x8C, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kTransmissionRangeNotInGear                                                                                   | 0x8D, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kBrakeSwitchNotClosed                                                                                         | 0x8F, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kShifterLeverNotInPark                                                                                        | 0x90, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kTorqueConverterClutchLocked                                                                                  | 0x91, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kVoltageTooHigh                                                                                               | 0x92, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kVoltageTooLow                                                                                                | 0x93, Negative return code according to ISO 14229.                                                                   |
   +                      +------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   |                      | DiagUdsNrcErrorDomain::DiagUdsNrcErrc::kResourceTemporarilyNotAvailable                                                                              | 0x94, Negative return code according to ISO 14229-1.                                                                 |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "bosch/vrte/dia/generic_data_element.h"                                                                                                                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Called for reading a DataElement.                                                                                                                                                                                                                                           |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (:ref:`RS_AP_00138<RS_AP_00138>`, :ref:`RS_AP_00119<RS_AP_00119>`, :ref:`RS_Diag_04169<RS_Diag_04169>`, :ref:`RS_Diag_04170<RS_Diag_04170>`, :ref:`RS_Diag_04172<RS_Diag_04172>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00936

      Verify if
      1) the bosch::vrte::dia::GenericDataElement class with all relevant types, structs, enumerations and functions is provided and handled properly


UDS Transport Layer
-------------------

Diagnostic Server
-----------------

.. sw_req:: DM functionalities are distributed into 'Plugins' which can be loaded independently during runtime. The DM can be started with a minimal set of plugins at Start-up and can then load the other plugins On-demand during runtime.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_190878
   :dng_id: 190878
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   DM functionalities are distributed into 'Plugins' which can be loaded independently during runtime. The DM can be started with a minimal set of plugins at Start-up and can then load the other plugins On-demand during runtime.
   This mechanism ensures that the:
   1) Start-up time is reduced due to minimal system construction and activation at start-up
   2) System is easily portable
   3) Maintenance of the system is easier
   4) Efficient way of handling different variants ( project specific or domain specific)
   There is no difference in the mechanism of installation and activation of the Plugins during Start-up or during runtime.

   .. verify:: Verify
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_190878

      Verify
      1) if DM is functional after start-up

      2) if the Plugins are installed and available for use

      3) that there is no difference between the plugins installed during start-up or during runtime


Diagnostic Communication Management
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Diagnostic Conversations
""""""""""""""""""""""""

.. sw_req:: Assigning a UDS request to a new Diagnostic Conversation in active default session
   :id: SWS_DM_01581_EXT
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   If a UDS request is received and there exists no Diagnostic Conversation associated to the transmitting Diagnostic Client,
   then the Diagnostic Server instance shall check the available Diagnostic Conversation resources according to [SWS_DM_00840].
   In case a resource is free, the UDS request is assigned to the new Diagnostic Conversation.
   In case no resource is free, the priority handling according to [SWS_DM_00430] takes place.

   .. verify:: Verify that
      :id: VC_SWS_DM_01581_EXT

	  1) the Diagnostic Server assign a new diagnostic conversation, when the diagnostic client has no associated diagnostic conversation and resource is free.
	  2) the Diagnostic Server assign a diagnostic conversation, when the diagnostic client has no associated diagnostic conversation, no resource is free and its priority is higher than processing ones.
	  3) the Diagnostic Server does not assign a diagnostic conversation, when the diagnostic client has no associated diagnostic conversation, no resource is free and its priority is lower than or equal to processing ones.

   Note: this extended requirement is same as SWS_DM_01581 in R23-11. It should be removed when we apply R23-11.

Assignment of UDS requests to Diagnostic Conversation
"""""""""""""""""""""""""""""""""""""""""""""""""""""

Handling Authentication State and DynamicAccessLists
""""""""""""""""""""""""""""""""""""""""""""""""""""

ClientAuthentication

.. sw_req:: Support for authentication per Diagnostic Client
   :id: SWS_DM_01229_EXT
   :dng_id:
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices
   :reject_reason: DoIP Priority Check Feature for wave3 will allow only one connection at a time.

   The Diagnostic Server instance shall support the Authentication service independently for every Diagnostic Client.

   .. verify:: Verify that
      :id: VC_SWS_DM_01229_EXT

      Diagnostic Manager maintains the authentication state individually per client.

UDS request Validation/Verification
"""""""""""""""""""""""""""""""""""

UDS request format checks

Supported service checks

Session and Security Checks

.. sw_req:: Validation of Security Level (0x00 - Locked) in diag::Conversation::GetDiagnosticSecurityLevelShortName
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00007
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application calls the :ref:`ara::diag::Conversation::GetDiagnosticSecurityLevelShortName() <SWS_DM_00708.ara::diag::Conversation::GetDiagnosticSecurityLevelShortName>` method with the parameter ``securityLevel`` set to :ref:`ara::diag::SecurityLevelType::kLocked <ara::diag::SecurityLevelType.kLocked>`, the Diagnostic Server instance shall return error code :ref:`ara::diag::DiagErrc::kInvalidArgument<ara::diag::DiagErrc.kInvalidArgument>`

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00007

	  an errorcode 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSecurityLevelShortName is called from application with Locked Security Level (0x00)

.. sw_req:: Validation of Invalid / Non-Configured Security Level in diag::Conversation::GetDiagnosticSecurityLevelShortName
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00008
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application calls the :ref:`ara::diag::Conversation::GetDiagnosticSecurityLevelShortName() <SWS_DM_00708.ara::diag::Conversation::GetDiagnosticSecurityLevelShortName>` method with the parameter ``securityLevel`` set to value that is not equal to any ((DiagnosticSecurityAccess.requestSeedId + 1) / 2) in the DiagnosticContributionSet, the Diagnostic Server instance shall return error code :ref:`ara::diag::DiagErrc::kInvalidArgument<ara::diag::DiagErrc.kInvalidArgument>`.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00008

	  an errorcode 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSecurityLevelShortName is called from application with Security Level which is not existing / configured

.. sw_req:: Validation of Invalid / Non-Configured Session Level in diag::Conversation::GetDiagnosticSessionShortName
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00009
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application calls the :ref:`ara::diag::Conversation::GetDiagnosticSessionShortName() <SWS_DM_00707.ara::diag::Conversation::GetDiagnosticSessionShortName>` method with the parameter ``sessionLevel`` set to value that is not equal to any configured DiagnosticSession in the DiagnosticContributionSet, the Diagnostic Server instance shall return error code :ref:`ara::diag::DiagErrc::kInvalidArgument<ara::diag::DiagErrc.kInvalidArgument>`.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00009

	  an errorcode 'kInvalidArgument' (105) is returned when API diag::Conversation::GetDiagnosticSessionShortName is called from application with Session Level which is not existing / configured

.. sw_req:: General Reject for SequrityAccess if the response length returned by the application via SecurityAccess::GetSeed does not match the configured size
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_coreplugin_security

   If the application returns a response via the ara::diag::SecurityAccess::GetSeed() API and the response size is not equal to the configured length, then the Diagnostic Manager shall send an NRC 0x10 (General Reject) to the tester.

   .. verify:: Seed length mismatch check
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00016

	  Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the ara::diag::SecurityAccess::GetSeed() API less or more data than the expected size.

	  Expected size: configured seedSize of the relevant DiagnosticSecurityLevel

Manufacturer and Supplier Permission Checks and Confirmation

.. sw_req:: Response for the situation application not respond on a service validation check
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00001
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   Response for the situation application not respond on a service validation check
   If the Diagnostic Server instance is not able to perform Manufacturer / Supplier Permission Check, because a necessary application is temporarily not available, the Diagnostic Server instance shall send a negative response along to SWS_AUTOSAR_DIAGNOSTICS_EXT_222982.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00001

      Verify that

      1) a negative response along to SWS_AUTOSAR_DIAGNOSTICS_EXT_222982 is sent when application is temporarily not available (e.g. failed service discovery or timeout after a sucessful service discovery between DM and application)

      2) after Diagnostic Server instance sends the negative response, an application receives confirmation with kNegResOk

UDS response handling
"""""""""""""""""""""

Positive and negative responses

.. sw_req:: Configurable NRC for the situation application not available
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222982
   :dng_id: 222982
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   Configurable NRC for the situation application not available
   The NRC value for the situation, that the application is temporarily not available shall be selectable via configuration of DiagnosticCommonProps.NRCAppNotAvailable. A selection between NRC 0x10 (generalReject)and NRC 0x94 (ResourceTemporarilyNotAvailable) shall be possible.
   The default configuration is with NRC 0x10 (generalReject).

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222982

      Verify that
      1) in case an application is temporarily not available either NRC 0x10 or NRC 0x94 is given, depending on the configuration of DiagnosticCommonProps.NRCAppNotAvailable


.. sw_req:: NRC for the situation application not respond on request for UDS service processing
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00002
   :dng_id:
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   NRC for the situation application not respond on request for UDS service processing
   If the Diagnostic Server instance is not able to perform a diagnostic service, because a necessary application is temporarily not available, the Diagnostic Server instance shall send a negative response along to SWS_AUTOSAR_DIAGNOSTICS_EXT_222982.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00002

      Verify that

      1) a negative response along to SWS_AUTOSAR_DIAGNOSTICS_EXT_222982 is sent when application is temporarily not available (e.g. failed service discovery or timeout after a sucessful service discovery between DM and application)


Suppression of responses

.. sw_req:: Execution of service in case of suppression of positive response
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222979
   :dng_id: 222979
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   Execution of service in case of suppression of positive response
   Even if a positive response is not required (i.e. SPRMIB = true), the execution of the service shall be completely passed to keep the implementation consistent regardless of SPRMIB value

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222979

      Verify that
      1) a service is completely passed, although suppressPosRspMsgIndicationBit is set


.. sw_req:: Suppression of positive response, when NRC 0x78 is used
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222980
   :dng_id: 222980
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   Suppression of positive response, when NRC 0x78 is used
   When NRC 0x78 is used, the diagnostic server instance shall always send a final response (positive or negative (which is not NRC 0x78)) independent of the suppressPosRspMsgIndicationBit value.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222980

      Verify that
      1) after a transmission of NRC 0x78 a final response (positive or negative (which is not NRC 0x78)) is send although suppressPosRspMsgIndicationBit is set


.. sw_req:: Suppression of negative response for functional requests, when NRC 0x78 is used
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222981
   :dng_id: 222981
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   Suppression of negative response for functional requests, when NRC 0x78 is used
   When NRC 0x78 is used, the diagnostic server instance shall always send a final response (positive or negative (which is not NRC 0x78) independent of the suppress requirement for responses with NRCs SNS, SFNS, SNSIAS, SFNSIAS and ROOR on functionally addressed requests.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222981

      Verify that
      1) after a transmission of NRC 0x78 a final response (positive or negative (which is not NRC 0x78)) is send although the functionally addressed request would result in NRCs SNS, SFNS, SNSIAS, SFNSIAS and ROOR

Size of UDS requests / responses

.. sw_req:: Size of UDS requests / responses
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00017
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   The Diagnostic Server instance shall support the reception of UDS requests and the transmission of UDS responses with a size up to 10 kB

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00017

      Verify that

      1) the Diagnostic Server is able to receive UDS requests / transmits UDS responses up to a size of 10 kB


Keep track of active non-default sessions
"""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Keep-alive logic with TesterPresent
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222983
   :dng_id: 222983
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip

   Keep-alive logic with TesterPresent
   The keep-alive logic is used by a client to keep a previously enabled session active in one or multiple servers. Keep-Alive-Logic is defined as the functionally addressed valid TesterPresent message with SPRMIB=true and shall be processed by bypass logic. It is up to the diagnostic server  instance to make sure that this specific message cannot "block" the server's application layer and that an immediately following addressed message can be processed.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222983

      Verify that
      1) the keep-alive logic (functionally addressed TesterPresent message with SPRMIB=true) is processed in bypass mode and with this not blocking normal diagnostic requests


UDS service processing
""""""""""""""""""""""

Supported UDS Services

Common service processing items

Service 0x10 - DiagnosticSessionControl

Service 0x11 - ECUReset

.. sw_req:: Ignoring of UDS requests after positive response
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222413
   :dng_id: 222413
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_ecureset

   Ignoring of UDS requests after positive response
   After sending the positive response of EcuReset the Diagnostic Service instance shall ignore all further requests during reset processing.

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222413

      Verify if
      1)
      the Diagnostic Server ignore all further UDS requests during reset processing after sending the positive response for EcuReset


Service 0x14 - ClearDiagnosticInformation

.. sw_req:: Usage of ClearDTC Interface limited to GroupOfAllDTCs
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00032
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If the function ara::diag::DTCInformation::Clear is called, the DM shall clear all configured DTCs
   The clear DTC shall clear the fault memory associated to the instance of the ara::diag::DTCInformation class only

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00032

      Verify if
      1)
      all the DTCs from the fault memory associated to the instance of the ara::diag::DTCInformation were cleared


.. sw_req:: ClearDTC call on DTCGroup not equal to GroupOfAllDTCs
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00033
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If the function ara::diag::DTCInformation::Clear is called and the function parameter DTCGroup is not of value 0xFFFFFF (GroupOfAllDTCs),
   the DM shall trigger the error kWrongDtc for that function call and the DM shall return without any further action

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00033

      Verify if
      1)
      the Diagnostic Server returns kWrongDtc in case the function ara::diag::DTCInformation::Clear is called and the functions parameter DTCGroup is not of value 0xFFFFFF


.. sw_req:: ClearDTC called while another clear operation in context of application is in progress
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00034
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the function ara::diag::DTCInformation::Clear is called and another clear DTC operation, in context of application, is currently in progress, the DM shall trigger the error kBusy.

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00034

      Verify if
      1)
      the Diagnostic Server returns kBusy in case the function ara::diag::DTCInformation::Clear is called while another Clear in context of application is in progress


Service 0x19 - ReadDTCInformation

.. sw_req:: Providing rule for DTCFormatIdentifier in positive response ReadDTCInformation.reportNumberOfDTCByStatusMask
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_srvhdl

   While sending the positive response for ReadDTCInformation.reportNumberOfDTCByStatusMask, the :ref:`Diagnostic Server instance <Diagnostic Server instance>` shall set the response PDU \`\`DTCFormatIdentifier'' to the value 0x01 (iso14229_1).

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00003

      Verify if
      1) the Diagnostic Server returns the DTCFormatIdentifier value 0x01 in the response of service 0x19 0x01


.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x03
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222412
   :dng_id: 222412
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_srvhdl

   Support of UDS service ReadDTCInformation, Subfunction 0x03
   The Diagnostic Server instance shall support Subfunction 0x03 (reportDTCSnapshotIdentification) of the UDS service 0x19 ReadDTCInformation according to ISO 14229-1ISO_2d_14229_2d_1_2d_2013, provided the configuration contains a DiagnosticReadDTCInformation of category 'REPORT_DTC_SNAPSHOT_IDENTIFICATION'.

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222412

      Verify if
      1)
      the Diagnostic Server provides the UDS service 0x19 0x03 ReadDTCInformation reportDTCSnapshotIdentification according to ISO 14229 spec

      2) Table 257 from ISO spec for Request message definition is satisfied

      3) Table 273 from ISO spec for positive message definition is satisfied

      4) Table 286 from ISO spec for supported NRCs is satisfied


.. sw_req:: Subfunction 0x04: rule for DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) byte
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00006
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_srvhdl

   If a DTCSnapshotRecord contains more than 255 dataIdentifiers, the single byte response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) shall be set to 0 to indicate that an undefined number of dataIdentifiers are included in the corresponding DTCSnapshotRecord, according to Table 335 in ISO 14229-1:2020.

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00006

      Verify that

      1) if a DTCSnapshotRecord contains 255 dataIdentifiers, the response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) is set to 0xFF.

      2) If a DTCSnapshotRecord contains 257 (or more) dataIdentifiers, the response parameter DTCSnapshotRecordNumberOfIdentifiers (DTCSSRNI) is set to 0.

      Note: do not use 256 or multiple of 256 (=0x100) dataIdentifiers, because these values are truncated to single-byte value 0. Such values are not adequate to verify the implementation.


.. sw_req:: Subfunction 0x14: reporting of DTCFaultDetectionCounterRecord parameter
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222415
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   The *DTCFaultDetectionCounterRecord* parameter according to :ref:`ISO 14229-1<DOC_ISO_2d_14229_2d_1_2d_2013>` as part of the response
   shall consist of pairs of DTC number and its according fault detection counter (FDC) of all prefailed DTCs of the DM's primary
   memory with no fixed and specified order.

   .. verify:: Verify the content of DTCFaultDetectionCounterRecord parameter
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222415

      Verify that the Diagnostic Server provides the DTCFaultDetectionCounterRecord with the content of DTC number and its fault detection
      counter of all prefailed DTCs of the DM's primary memory.


.. sw_req:: Response larger than response buffer size
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222414
   :dng_id: 222414
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine, SC_rb_diag_udsservices, SC_rb_diag_eventmanagement

   Response larger than response buffer size
   If the generated response for a request is longer than the available response buffer, the Diagnostic Server instance shall respond with NRC 0x14 (responseTooLong) .

   .. verify:: Verify if
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222414

      Verify if
      1)
      the Diagnostic Server sends a NRC 0x14 in case the response is longer than the response buffer


Service 0x22 - ReadDataByIdentifier

The service interface for service 0x22 should support both: FIXED-SIZE and VARIABLE-SIZE for diagnostic data elements. The service interface only supports up to one data element with VARIABLE-SIZE per data identifier (DID). If multiple DIDs are requested using one service 0x22 message, only the last data element of each DID can provide the VARIABLE-SIZE. In this case the application is responsible for processing the length information.

If one DID consists of multiple data elements, the array-size-semantics of up to one data element can be specified with "VARIABLE-SIZE". Fulfilling this constraint is ensured by the DEXT file.

If multiple data elements are specified in one DID and the array-size-semantics of one data element is set to "VARIABLE-SIZE", this diagnostic data element is provided as the last argument in the interface definition. Fulfilling this constraint is ensured by the DEXT file.

.. sw_req:: If the application gives a data element of type VARIABLE-SIZE exceeding the maximum length configured, the Diagnostic Manager shall send an NRC 0x14 (Response too long) to the tester.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_186010
   :dng_id: 186010
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application gives a data element of type VARIABLE-SIZE exceeding the maximum length configured, the Diagnostic Manager shall send an NRC 0x14 (Response too long) to the tester.

   .. verify:: Response too long with variable sized data element for GenericDataIdentifier
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_186010_1

      Given a response with data element of vector type (DiagnosticDataElement.arraySizeSemantics set to VARIABLE-SIZE and DiagnosticDataElement.maxNumberOfElements set to non-zero value) and mapping to application is present at DataIdentifier level (i.e. GenericDataIdentifier)
      Verify that Response too long (NRC 0x14) is sent to the tester if application returns from the GenericDataIdentifier APIs more data than the expected size.
      Expected size: less than (bitOffset + (base type size * maxNumberOfElements)) of the DiagnosticParameter with the highest bitOffset.

   .. verify:: Response too long with variable sized data element for GenericDataElement
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_186010_2

      Given a response with data element of vector type (DiagnosticDataElement.arraySizeSemantics set to VARIABLE-SIZE and DiagnosticDataElement.maxNumberOfElements set to non-zero value) and mapping to application is present at individual DataElement level (i.e. GenericDataElement)
      Verify that Response too long (NRC 0x14) is sent to the tester if application returns from the GenericDataIdentifier APIs more data than the expected size.
      Expected size: less than (base type size * maxNumberOfElements) of the DiagnosticParameter of vector type.


.. sw_req:: General Reject for RDBI if the data element is fixed-size and the response length returned by the application via GenericDataElement does not match the configured size
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00013
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application returns a response via the bosch::vrte::GenericDataElement::ReadGenericDataElement() API for a data element of fixed size (DiagnosticDataElement.arraySizeSemantics not equal to variableSize) and the response size is not equal to the configured length, then the Diagnostic Manager shall send an NRC 0x10 (General Reject) to the tester.

   .. verify:: GenericDataElement: Response length mismatch for scalar values
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00013_1

      Given a dataelement with scalar value (DiagnosticDataElement.arraySizeSemantics and DiagnosticDataElement.maxNumberOfElements not set).
      Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the GenericDataElement::ReadGenericDataElement() API less or more data than the base type size.

   .. verify:: GenericDataElement: Response length mismatch for fixed-size array values
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00013_2

      Given a fixed-sized array dataelement (DiagnosticDataElement.arraySizeSemantics not set or fixedSize and DiagnosticDataElement.maxNumberOfElements > 0).
      Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the GenericDataElement::ReadGenericDataElement() API less or more data than maxNumberOfElements multiplied by the base type size.

.. sw_req:: General Reject for RDBI if the data element is fixed-size and the response length returned by the application via GenericDataIdentifier does not match the configured size
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00015
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application returns a response via the ara::diag::GenericDataIdentifier::Read() API for a data identifier of fixed size (none of the DiagnosticDataElement.arraySizeSemantics equal to variableSize) and the response size is not equal to the configured length, then the Diagnostic Manager shall send an NRC 0x10 (General Reject) to the tester.

   .. verify:: GenericDataIdentifier: Response length mismatch for scalar values
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00015_1

      Given a data identifier with scalar value (DiagnosticDataElement.arraySizeSemantics and DiagnosticDataElement.maxNumberOfElements not set).
      Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the ara::diag::GenericDataIdentifier::Read() API less or more data than the expected size.
      Expected size: (bitOffset + base type size) of the DiagnosticParameter with the highest bitOffset.

   .. verify:: GenericDataIdentifier: Response length mismatch for fixed-size array values
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00015_2

      Given a data identifier with fixed-sized array (for one of the DiagnosticParameters DiagnosticDataElement.maxNumberOfElements > 0 and DiagnosticDataElement.arraySizeSemantics not set or fixedSize).
      Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the ara::diag::GenericDataIdentifier::Read() API less or more data than the expected size.
      Expected size: (bitOffset + (base type size * maxNumberOfElements)) of the DiagnosticParameter with the highest bitOffset.

.. sw_req:: Handling of gaps in between data elements and after data Elements for GenericDataIdentifier interface.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the DID dataRecord has bytes, not defined by any data element, DM shall accept that request and forward it to application. Application shall pad 0x00 for the any of such bytes in response. If applications transmits response without consideration of these gaps, then DM shall send negative response with appropriate NRC.

   .. verify:: GenericDataIdentifier: Handling of request for DID with gaps inbetween or after data element
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00021_1

      Given that GenericDataIdentifier interface is used, if request is received for DID consisting bytes which are not defined by any data element, DM shall accept such request and shall forward that to application.

   .. verify:: GenericDataIdentifier: Handling of response from application for DID with gaps inbetween or after data element
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00021_2

      Given that GenericDataIdentifier interface is used and ReadDataByIdentifier request is received for DID consisting bytes which are not defined by any data element, if application transmits a response without padding of such bytes then DM shall send negative response with NRC 0x10.

   .. verify:: GenericDataIdentifier: Handling of gaps in case of WriteDataByIdentifier
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00021_3

      Given that GenericDataIdentifier interface is used and WriteDataByIdentifier request is received for DID consisting bytes which are not defined by any data element, if request consist of invalid number of gap bytes then DM shall send negative response with NRC 0x13.

.. sw_req:: Handling of gaps in between data elements and after data Elements for TypedDataIdentifier interface.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00022
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the DID dataRecord has bytes, not defined by any data element, DM shall accept that request and forward it to application. Application shall pad 0x00 for the any of such bytes in response. If applications transmits response without consideration of these gaps, then DM shall send negative response with NRC 0x10.

   .. verify:: TypedDataIdentifier: Handling of request for DID with gaps inbetween or after data element
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00022_1

      Given that TypedDataIdentifier interface is used, if request is received for DID consisting bytes which are not defined by any data element, DM shall accept such request and shall forward that to application.

   .. verify:: TypedDataIdentifier: Handling of response from application for DID with gaps gaps inbetween or after data element
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00022_2

      Given that TypedDataIdentifier interface is used and if request is received for DID consisting bytes which are not defined by any data element, if application transmits a response without padding of such bytes then DM shall send negative response with NRC 0x10.

.. sw_req:: Handling of gaps in between data elements and after data Elements for GenericDataElement interface.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00023
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the DID dataRecord has bytes, not defined by any data element, the DM shall fill these bytes with the value 0x00.

   .. verify:: GenericDataElement: Handling of gaps in between data elements
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00023_1

      Given that GenericDataElement interface is used and data identifier with multiple data elements of fixed size (DiagnosticDataElement.arraySizeSemantics is either not defined or it is FIXED-SIZE) gaps in between data elements shall be identified using DiagnosticDataIdentifier.dataElement.bitOffset.
      Gaps in between data elements shall be supported and these bytes shall be filled with value of 0x00.

   .. verify:: GenericDataElement: Handling of gaps after data elements
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00023_2

      Given that GenericDataElement interface is used and data identifier with multiple data elements of fixed size (DiagnosticDataElement.arraySizeSemantics is either not defined or it is FIXED-SIZE) gaps after data elements shall be identified using DiagnosticDataIdentifier.didSize.
      Gaps after data elements shall be supported and these bytes shall be filled with value of 0x00.

.. sw_req:: Handling of gaps in between data elements and after data Elements for TypedDataElement interface.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00024
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the DID dataRecord has bytes, not defined by any data element, the DM shall fill these bytes with the value 0x00.

   .. verify:: TypedDataElement: Handling of gaps in between data elements
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00024_1

      Given that TypedDataElement interface is used and data identifier with multiple data elements of fixed size (DiagnosticDataElement.arraySizeSemantics is either not defined or it is FIXED-SIZE) gaps in between data elements shall be identified using DiagnosticDataIdentifier.dataElement.bitOffset.
      Gaps in between data elements shall be supported and these bytes shall be filled with value of 0x00.

   .. verify:: TypedDataElement: Handling of gaps after data elements
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00024_2

      Given that TypedDataElement interface is used and data identifier with multiple data elements of fixed size (DiagnosticDataElement.arraySizeSemantics is either not defined or it is FIXED-SIZE) gaps after data elements shall be identified using DiagnosticDataIdentifier.didSize.
      Gaps after data elements shall be supported and these bytes shall be filled with value of 0x00.

Service 0x27 - SecurityAccess

.. sw_req:: Security Access Delay Timer on power up.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00035
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   If the restored failed attempt counter is not greater or equal to the threshold value DiagnosticSecurityLevel.numFailedSecurityAccess,
   the :ref:`Diagnostic Server instance <Diagnostic Server instance>` shall restart the security delay timer with the value of DiagnosticSecurityAccess.securityDelayTimeOnBoot.

   (:ref:`RS_Diag_04005<RS_Diag_04005>`)

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00035

      Verify if

      1) at startup, the server restarts the security delay timer with the value of DiagnosticSecurityAccess.securityDelayTimeOnBoot when the restored failed attempt counter has not reached the threshold value DiagnosticSecurityLevel.numFailedSecurityAccess.


Service 0x28 - CommunicationControl

.. sw_req:: Communication control service processing
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00011
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The :ref:`Diagnostic Server instance <Diagnostic Server instance>` shall call the method :ref:`ara::diag::GenericUDSService::HandleMessage() <SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage>` to process a communication control service.

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00011

      Verify that

      1) ara::diag::GenericUDSService::HandleMessage is called on each received request message for a communication control.

Service 0x2E - WriteDataByIdentifier

.. sw_req:: If the array-size-semantics of a diagnostic data element is set to "FIXED-SIZE", the length check shall return true, if the length of the received data element is exactly the size specified by maximum number of elements.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185783
   :dng_id: 185783
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element is set to "FIXED-SIZE", the length check shall return true, if the length of the received data element is exactly the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185783

      Verify that

      1) the DM sends an positive response if no NRC is triggered by application, or an NRC different from NRC 0x13.


.. sw_req:: If the array-size-semantics of a diagnostic data element is set to "FIXED-SIZE", the Diagnostic Manager shall send an NRC 0x13 (IncorrectMessageLengthOrInvalidFormat), if the length of the received data element is different from the size specified by maxim
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185784
   :dng_id: 185784
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element is set to "FIXED-SIZE", the Diagnostic Manager shall send an NRC 0x13 (IncorrectMessageLengthOrInvalidFormat), if the length of the received data element is different from the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185784

      Verify that

      1) the DM sends an NRC 0x13 if the tester gives data with length not equal to the configured length.


.. sw_req:: If the array-size-semantics of a diagnostic data element is set to "VARIABLE-SIZE", the length check shall return true, if the length of the received data element is smaller or equal as the size specified by maximum number of elements.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185785
   :dng_id: 185785
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element is set to "VARIABLE-SIZE", the length check shall return true, if the length of the received data element is smaller or equal as the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185785

      Verify that

      1) the DM sends an positive response if no NRC is triggered by application, or an NRC different from NRC 0x13.


.. sw_req:: If the array-size-semantics of a diagnostic data element is set to "VARIABLE-SIZE", the Diagnostic Manager shall send an NRC 0x13 (IncorrectMessageLengthOrInvalidFormat), if the length of the received data element is larger than the size specified by maxim
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185786
   :dng_id: 185786
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element is set to "VARIABLE-SIZE", the Diagnostic Manager shall send an NRC 0x13 (IncorrectMessageLengthOrInvalidFormat), if the length of the received data element is larger than the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185786

      Verify that

      1) the DM sends an NRC 0x13 if the tester gives data with length larger than the configured length.



If multiple data elements are specified in one DID and the array-size-semantics of one data element is set to "VARIABLE-SIZE", this diagnostic data element is provided as the last argument in the interface definition. Fulfilling this constraint is ensured by the DEXT file.

Service 0x29 - Authentication

.. sw_req:: Error handling for empty challengeServer returned from diag::Authentication::VerifyCertificateUnidirectional().
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Authentication

   If diag::Authentication::VerifyCertificateUnidirectional API sends an empty response for the mandatory parameter challengeServer then the DM shall log an error and send NRC 0x10 (generalReject).

   .. verify:: Verify error handling for empty challengeServer.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90005_1

      Verify that when the diag::Authentication::VerifyCertificateUnidirectional API returns an empty response for the challengeServer parameter, the DM logs an error and sends a response of NRC 0x10 (generalReject).

.. sw_req:: Error handling for empty mandatory parameters returned from diag::Authentication::verifyCertificateBidirectional().
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Authentication

   If the API diag::Authentication::verifyCertificateBidirectional sends an empty response for mandatory parameters (challengeServer, certificateServer, proofOfOwnershipServer), the DM should log an error and send NRC 0x10 (generalReject).

   .. verify:: Verify error handling for empty challengeServer.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90006_1

      Verify that when the diag::Authentication::verifyCertificateBidirectional API returns an empty response for the challengeServer parameter, the DM logs an error and sends a response of NRC 0x10 (generalReject).

   .. verify:: Verify error handling for empty certificateServer.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90006_2

      Verify that when the diag::Authentication::verifyCertificateBidirectional API returns an empty response for the certificateServer parameter, the DM logs an error and sends a response of NRC 0x10 (generalReject).

   .. verify:: Verify error handling for empty proofOfOwnershipServer.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90006_3

      Verify that when the diag::Authentication::verifyCertificateBidirectional API returns an empty response for the proofOfOwnershipServer parameter, the DM logs an error and sends a response of NRC 0x10 (generalReject).

Service 0x31 -- RoutineControl

.. sw_req:: Resetting on transition to default session
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00038
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine, SC_dia_coreplugin_routines

   If the subfunction stopRoutine is configured for a DiagnosticRoutine, a session transition to default session happens and the routine is active, the DM shall stop the routine according to SWS_DM_00576.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00038_1

      Verify that when subfunction stopRoutine is configured a session transitions to default session and the routine is active , DM stops the routine

.. sw_req:: Resetting on transition to non-default session
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00039
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine, SC_dia_coreplugin_routines

   If the subfunction stopRoutine is configured for a DiagnosticRoutine, a session transition to non-default session happens, the routine is active and the routine is not supported in the non-default session or security access permission is configured., the DM shall stop the routine according to SWS_DM_00576.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00039_1

      Verify that the routine is not stopped, when a non-default session (e.g. Extended session) transits to the same non-default session when this routine is active at the moment the session transitions occurs and the routine is having a subfunction StopRoutine configured, allowed in this non-default session and no security access permission configured.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00039_2

      Verify that the routine is stopped, when a non-default session (e.g. Extended session) transits to another non-default session when this routine is active at the moment the session transitions occurs and the routine is having a subfunction StopRoutine configured and not allowed in the new non-default session.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00039_3

      Verify that the routine is stopped, when a non-default session (e.g. Extended session) transits to the same non-default session when this routine is active at the moment the session transitions occurs and the routine is having a subfunction StopRoutine configured, allowed in this non-default session and a security access permission configured.

.. sw_req:: If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "FIXED-SIZE", the length check shall return true, if the length of the received data element is exactly the size specified by maximum number of elements.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185792
   :dng_id: 185792
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "FIXED-SIZE", the length check shall return true, if the length of the received data element is exactly the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185792

      Verify that

      1) the DM sends an positive response if no NRC is triggered by application, or an NRC different from NRC 0x13.


.. sw_req:: If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "FIXED-SIZE", the length check shall return false, if the length of the received data element is different from the size specified by maximum number of elements.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185793
   :dng_id: 185793
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "FIXED-SIZE", the length check shall return false, if the length of the received data element is different from the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185793

      Verify that

      1) the DM sends an NRC 0x13 if the tester gives data with length not equal to the configured length.


.. sw_req:: If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "VARIABLE-SIZE", the length check shall return true, if the length of the received data element is smaller or equal than the size specified by maximum number of el
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185794
   :dng_id: 185794
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "VARIABLE-SIZE", the length check shall return true, if the length of the received data element is smaller or equal than the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185794

      Verify that

      1) the DM sends an positive response if no NRC is triggered by application, or an NRC different from NRC 0x13.


.. sw_req:: If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "VARIABLE-SIZE", the length check shall return false, if the length of the received data element is larger than the size specified by maximum number of elements.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_185795
   :dng_id: 185795
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   If the array-size-semantics of a diagnostic data element specified as IN parameter is set to "VARIABLE-SIZE", the length check shall return false, if the length of the received data element is larger than the size specified by maximum number of elements.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_185795

      Verify that

      1) the DM sends an NRC 0x13 if the tester gives data with length larger than the configured length.

.. sw_req::  Stopping a routine on a session change runs into timeout
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00055
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_routines

   If the Diagnostic Server instance requests to stop a DiagnosticRoutine due to a session change (according to SWS_AUTOSAR_DIAGNOSTICS_EXT_00038,
      SWS_AUTOSAR_DIAGNOSTICS_EXT_00039), but the stop fails after 15s timeout, the Diagnostic Server instance shall cancel the processing (according to SWS_DM_00277).

   .. verify:: Verify that stopping a routine on a session change terminates
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00055

      verify that the Diagnostic Server instance cancel the processing of the routine stop after the timeout of 15s is reached.


If multiple data elements are specified in one RID specified as IN parameter and the array-size-semantics of one data element is set to "VARIABLE-SIZE", this diagnostic data element is provided as the last argument in the interface definition. Fulfilling this constraint is ensured by the DEXT file.

.. sw_req:: If the application gives a data element specified as OUT parameter and of type VARIABLE-SIZE exceeding the maximum length configured, the Diagnostic Manager shall send an NRC 0x14 (Response too long) to the tester.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_186011
   :dng_id: 186011
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application gives a data element specified as OUT parameter and of type VARIABLE-SIZE exceeding the maximum length configured, the Diagnostic Manager shall send an NRC 0x14 (Response too long) to the tester.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_186011

      Verify that

      1) the DM sends an NRC 0x14 if the test application gives data exceeding the configured length.


.. sw_req:: Realization of UDS service RoutineControl (0x31) subfunction RequestRoutineResults according to ISO 14229-1:2020
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices

   The Diagnostic Server instance shall implement the diagnostic service RoutineControl (0x31) according to ISO 14229-1:2020 for subFunctions requestRoutineResults in allowing to configure parameters in the request.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00004

      Verify that

      1) the DM passes data elements from a request of subfuntion requestRoutineResults to an application


.. sw_req:: General Reject for RoutineControl if the data element specified as OUT parameter is fixed-size and the response length returned by the application via GenericRoutine does not match the configured size
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00014
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the application returns a response via the ara::diag::GenericRoutine::Start(), ara::diag::GenericRoutine::Stop(), or ara::diag::GenericRoutine::RequestResults() APIs where the response is configured to be of fixed size (none of the DiagnosticDataElement.arraySizeSemantics equal to variableSize) and the response size is not equal to the configured length, then the Diagnostic Manager shall send an NRC 0x10 (General Reject) to the tester.

   .. verify:: GenericRoutine: Response length mismatch for scalar values
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00014_1

      Given a routine response with scalar value (DiagnosticDataElement.arraySizeSemantics and DiagnosticDataElement.maxNumberOfElements not set).
      Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the GenericRoutine APIs less or more data than the expected size.
      Expected size: (bitOffset + base type size) of the DiagnosticParameter with the highest bitOffset.

   .. verify:: GenericRoutine: Response length mismatch for fixed-size array values
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00014_2

      Given a routine response with fixed-sized array (for one of the DiagnosticParameters DiagnosticDataElement.maxNumberOfElements > 0 and DiagnosticDataElement.arraySizeSemantics not set or fixedSize).
      Verify that General Reject (NRC 0x10) is sent to the tester if application returns from the GenericRoutine APIs less or more data than the expected size.
      Expected size: (bitOffset + (base type size * maxNumberOfElements)) of the DiagnosticParameter with the highest bitOffset.


Service 0x34 - RequestDownload

To achieve improved flexibility in terms of download strategy the DM should provide a service handler providing only minimum length check for the service RequestDownload (0x34). The other checks of the sequence specified in figure 26 of ISO 14229-1 are to be performed by the application layer.

.. sw_req:: The DM shall process the service RequestDownload (0x34) performing only the minimum length check of the check sequence specified by ISO 14229-1 figure 26 linked in [SWS_DM_00128].
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_195949
   :dng_id: 195949
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   The DM shall process the service RequestDownload (0x34) performing only the minimum length check of the check sequence specified by ISO 14229-1 figure 26 linked in [SWS_DM_00128].

   .. verify:: For "minimum length check" the DM returns an NRC 0x13 if length is invalid.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_195949

      For "minimum length check" the DM returns an NRC 0x13 if length is invalid.


Service 0x35 - RequestUpload

Service 0x36 -- TransferData

.. sw_req:: The transfer data service 0x36 should support transfer of data upto 1 MB per Transfer data service request
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_186120
   :dng_id: 186120
   :status: rejected
   :reject_reason: according ISO specification the request download service returns the block size, which can be accepted for TransferData service due to the limitations of the system. The tester splits the data into blocks according to this given value. The system limitation is due to ara::com capability limited to a transfer of 10 kB. An additional split of data within the TransferData service shall not be done.
   :safety_level: QM
   :securityrelevant: False

   The transfer data service 0x36 should support transfer of data upto 1 MB per Transfer data service request

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_186120

      Verify that

      1) the DM accepts transfer data request up to 1 MB

Service 0x38 -- RequestFileTransfer

.. sw_req:: Realization of UDS service RequestFileTransfer (0x38)
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00019
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The Diagnostic Server instance shall implement the UDS service RequestFileTransfer (0x38) according to :ref:`ISO 14229-1<DOC_ISO_2d_14229_2d_1_2d_2013>`.

   .. verify:: Diagnostic Server instance implements the UDS service RequestFileTransfer (0x38)
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00019

      Verify

      1) That the UDS service 0x38 is implemented as per the UDS ISO 14229 spec

      2) Refer Chapter 14.6 RequestFileTransfer (0x38) service

      3) Refer Table 433 — Request message data-parameter definition

      4) Refer Table 435 — Response message data-parameter definition

      5) Refer Table 437 — Supported negative response codes

      6) Refer Figure 30 — NRC handling for RequestFileTransfer service

.. sw_req:: Processing of RequestFileTransfer service
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00020
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The Diagnostic Server instance shall call ara::diag::GenericUDSService::HandleMessage to process RequestFileTransfer UDS service.

   .. verify:: RequestFileTransfer service processing
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00020

      Verify

      1) that the Diagnostic Server calls the ara::diag::GenericUDSService::HandleMessage to process UDS service RequestFileTransfer (0x38).

Besides the :ref:`NRC<NRC>` checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the :ref:`DM<DM>` does no further service validation.
All other :ref:`NRC<NRC>` checks required by :ref:`ISO 14229-1<DOC_ISO_2d_14229_2d_1_2d_2013>` for UDS service RequestFileTransfer have to be implemented in the
application called in [:need:`SWS_AUTOSAR_DIAGNOSTICS_EXT_00019`] and [:need:`SWS_AUTOSAR_DIAGNOSTICS_EXT_00020`].

Service 0x85 -- ControlDTCSetting

.. sw_req:: Re-enabling on transition to non-default session
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00040
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine, SC_dia_coreplugin_dem_srvhdl

   If DTCsetting is disabled and DM is transitioning into a non-default session, which does not support the service ControlDTCSetting or security access permission is configured, then DM shall enable the DTC setting again.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00040_1

      Verify that the ControlDTCSetting is still disabled, when a non-default session (e.g. Extended session) transits to the same non-default session when the ControlDTCSetting is disabled at the moment the session transitions occurs and the ControlDTCSetting is allowed in this non-default session and no security access permission configured.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00040_2

      Verify that the ControlDTCSetting is enabled, when a non-default session (e.g. Extended session) transits to another non-default session when the ControlDTCSetting is disabled at the moment the session transitions occurs and the ControlDTCSetting not allowed in the new non-default session.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00040_3

      Verify that the ControlDTCSetting is enabled, when a non-default session (e.g. Extended session) transits to the same non-default session when ControlDTCSetting is disabled at the moment the session transitions occurs and the ControlDTCSetting is allowed in this non-default session and a security access permission configured.

Service 0x86 -- ResponseOnEvent

.. sw_req:: Supported sub functions of ResponseOnEvent service with reduced scope for  DID operation
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00025
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   The Diagnostic Server instance shall support the sub functions of diagnostic service 0x86 ResponseOnEvent as listed

   1) 0x00 - stopResponseOnEvent

   2) 0x03 - onChangeOfDataIdentifier

   3) 0x05 - startResponseOnEvent

   4) 0x06 - startResponseOnEvent

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00025

      Verify that

      1) The Diagnostic Server instance shall support all listed sub functions of diagnostic service 0x86 ResponseOnEvent

Provision of MetaInfo
^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Provision of source address
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00042
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the soure address (SA) of the diagnostic client from which the diganostic request was received within metaInfo using the Key kSA in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00042

      Verify that

      1) The source address (SA) of the diagnostic client from which the diganostic request was received within metaInfo using the Key kSA in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of target address
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00043
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the target address (TA) of the diagnostic server to which the diganostic request was sent within metaInfo using the Key kTA in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00043

      Verify that

      1) The target address (TA) of the diagnostic client from which the diganostic request was received within metaInfo using the Key kTA in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of UDS addressing mode
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00044
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the UDS addressing mode (TAType) of the diagnostic request (pyhsical or functional) within metaInfo using the Key kTAType in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00044

      Verify that

      1) The UDS addressing mode (TAType) of the diagnostic client from which the diganostic request was received within metaInfo using the Key kTAType in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of request handle
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00045
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the request handle of the diagnostic request within metaInfo using the Key kRequestHandle in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00045

      Verify that

      1) The DM provides the request handle of the diagnostic request within metaInfo using the Key kRequestHandle in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of local IP address
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00046
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the local IP address within metaInfo using the Key kLocalIP in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00046

      Verify that

      1) The DM provides the local IP address within metaInfo using the Key kLocalIP in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of local port number
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00047
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the local port number within metaInfo using the Key kLocalPort in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00047

      Verify that

      1) The DM provides the local port number within metaInfo using the Key kLocalPort in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of remote IP address
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00048
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the remote IP address within metaInfo using the Key kRemoteIP in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00048

      Verify that

      1) The DM provides the remote IP address within metaInfo using the Key kRemoteIP in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of remote port number
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00049
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_rbdiag_diagnosticservices, SC_rb_diag_udsservices, PUB_ara_diag_MetaInfo

   The DM shall provide the remote port number within metaInfo using the Key kRemotePort in all the subsequently called ara::diag interfaces.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00049

      Verify that

      1) The DM provides the remote port number within metaInfo using the Key kRemotePort in all the subsequently called ara::diag interfaces.


.. sw_req:: Provision of DTC number
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00050
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The DM shall provide the  DTC number for which the interfaces is triggered within metaInfo using the Key kDtc in all the subsequently called ara::diag interfaces for the purpose of extended data and snapshot data collection.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00050

      Verify that

      1) The DM provides the  DTC number for which the interfaces is triggered within metaInfo using the Key kDtc in all the subsequently called ara::diag interfaces for the purpose of extended data and snapshot data collection.


.. sw_req:: Provision of kDoIP context
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00051
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_rbdiag_diagnosticservices, SC_dia_vrte_flatcfg

   The DM shall use the context for metaInfo as kDoIP if a DataIdentifier is read according to SWS_DM_00855.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00051

      Verify that

      1) The DM uses the context for metaInfo as kDoIP if a DataIdentifier is read according to SWS_DM_00855.

Diagnostic Event Management
^^^^^^^^^^^^^^^^^^^^^^^^^^^

Diagnostic Events
"""""""""""""""""

Definition

Monitors

.. sw_req:: Monitor Initialization for ControlDTCSetting set to OFF.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00012
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   In case DTC-setting is disabled via the UDS service request ControlDTCSetting - 0x85 set to OFF (see ISO 14229-1\ DOC_ISO_2d_14229_2d_1_2d_2013),
   the DM shall call the registered notifier method (either

   \-
   :ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor>`
   (for Monitor-internal debouncing) or

   \-
   :ref:`SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor>`
   (for counter-based debouncing) or

   \-
   :ref:`SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor>`
   (for time-based debouncing)

   ) with the parameter ara::diag::InitMonitorReason set to ara::diag::InitMonitorReason.kDisabled.

   .. verify:: <VC Head>
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00012

      1) Verify that initMonitor is called with InitMonitorReason set to kDisabled when ControlDTCSetting is set to OFF
      2) Verify that the diagnostic results reported via ara::diag::Monitor::ReportMonitorAction is ignored when the ControlDTCSetting is disabled

.. sw_req:: Value of FaultDetectionCounter in case of monitor internal debouncing
   :id: SWS_DM_01268_EXT
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If monitor internal debouncing is used, the DM shall use the value returned after calling the registered callback function getFaultDetectionCounter
   of the ara::diag::Monitor constructor as FDC. (:ref:`RS_Diag_04068<RS_Diag_04068>`)

   .. verify:: Verify the FDC value in case of monitor internal debouncing
      :id: VC_SWS_DM_01268_EXT

      Verify that for monitors with internal debouncing the value returned by the registered callback function getFaultDetectionCounter of
      the ara::diag::Monitor constructor is used as FDC.

Reporting

Debouncing

.. sw_req:: Reporting kPrepassed or kPrefailed for events without an assigned debouncing algorithm
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If ara::diag::Monitor::ReportMonitorAction is called with the parameter action set to kPrepassed or kPrefailed for a diagnostic event with monitor internal debouncing or without debouncing algorithm,
   the DM shall trigger a Log and Trace message and ignore the reported values. (:ref:`RS_Diag_04068<RS_Diag_04068>`)

   .. verify:: Verify that kPrepassed and kPrefailed are ignored for monitor-internal debouncing
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00018_1

      Verify that when calling ara::diag::Monitor::ReportMonitorAction with kPrepassed or kPrefailed for an event with monitor internal debouncing, the reported values are ignored.

   .. verify:: Verify that kPrepassed and kPrefailed are ignored for events without debouncing algorithm
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00018_2

      Verify that when calling ara::diag::Monitor::ReportMonitorAction with kPrepassed or kPrefailed for an event without assigned debouncing algorithm, the reported values are ignored.


Counter-based debouncing

.. sw_req:: The DM shall increment the event's internal debounce counter by 1, when the related monitor reports kPrefailed as its DiagnosticMonitor.MonitorAction ara::com event.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_194578
   :dng_id: 194578
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The DM shall increment the event's internal debounce counter by 1, when the related monitor reports kPrefailed as its DiagnosticMonitor.MonitorAction ara::com event.

   .. verify:: Start the operation cycle and
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_194578

      Start the operation cycle and
      send PREFAILED reports for an event X number of times where X is number configured as failed threshold, check the corresponding UDS status byte: kTestFailed, kTestFailedThisOperationCycle, kPendingDTC and kTestFailedSinceLastClear bits must have been set.


.. sw_req:: The DM shall decrement the events internal debounce counter by 1, when the related monitor reports kPrepassed as its DiagnosticMonitor.MonitorAction ara::com event.
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_194579
   :dng_id: 194579
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The DM shall decrement the events internal debounce counter by 1, when the related monitor reports kPrepassed as its DiagnosticMonitor.MonitorAction ara::com event.

   .. verify:: Start the operation cycle and
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_194579

      Start the operation cycle and
      send PREPASSED reports for an event X number of times where X is number configured as passed threshold, check the corresponding UDS status byte: kTestFailed,kTestFailedThisOperationCycle and kTestNotCompleteThisOperationCycle bits are reset.


DTC Status processing
"""""""""""""""""""""

Operation Cycles Management
"""""""""""""""""""""""""""

Event memory
""""""""""""

Aging

.. sw_req:: DiagnosticAging.threshold reached
   :id: SWS_DM_01264
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The DiagnosticAging.threshold defines the number of Aging cycles until Aging.
   If the threshold is reached, the event memory entry shall be deleted (aged) from the event memory
   including the snapshot records and extended data records belonging to that aged DTC.

   .. verify:: Verify that
      :id: VC_SWS_DM_01264

      Verify that

      1) the memory entry including their snapshot and extended data is deleted (aged) if the defined threshold is reached.

.. sw_req:: Aging requires tested cycles only
   :id: SWS_DM_01265
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If DiagnosticMemoryDestination.agingRequiresTestedCycle is set, the cycle shall only be considered
   in which the status was reported but not failed ("testNotCompletedThisOperationCycle" bit
   and "testFailedThisOperationCycle" bit are set to 0).

   .. verify:: Verify that
      :id: VC_SWS_DM_01265

      Verify that

      1) the cycle is only considered, if DiagnosticMemoryDestination.agingRequiresTestedCycle is set and if status was reported but not failed.

.. sw_req:: Persistence of aging counter
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00026
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The DM shall persist the aging counter over the DM shut down.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00026

	   Aging counter is stored and can be reloaded correctly on system restart.

Persistent storage

.. sw_req:: Immediate storage of event related data at first occurrence
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00036
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If a DTC is configured with DiagnosticTroubleCodeProps.immediateNvDataStorage = true, the DM shall persist its event related data to NvM
   on its first occurrence. Following the storage at first occurrence, any further changes in the event related data will be stored during shutdown.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00036

      Event related data of a DTC configured with DiagnosticTroubleCodeProps.immediateNvDataStorage = true is persisted at its first occurrence
      and any further changes will be stored only at shutdown.

.. sw_req:: Storage of event related data at shutdown
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00037
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The DM shall persist all event related data of the configured DTCs during shutdown.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00037

      Event related data of all configured DTCs is persisted at shutdown and can be correctly restored on system restart.

Event occurrence

.. sw_req:: Persistence of occurrence counter
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00041
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base, SC_dia_plugin_persistence

   The DM shall persist the occurrence counter over the DM shut down.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00041

	   Occurrence counter is stored and can be reloaded correctly on system restart.

DTC Introduction

Destination

EnableConditions

StorageConditions

DTC related data

Triggering for data storage

Storage of snapshot record data

Usecase of freeze frame storage strategy for OBDonUDS.
It requires to store the first FFD (0x00) and latest FFD (0xF0) with the same trigger(first testFailed in a Driving cycle).
new DiagnosticRecordTriggerEnum value in TPS DEXT R20-11: testFailedThisOperationCycle
Example in case of DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to configured :
For first failure in OperationCycle: trigger: testFailedThisOperationCycle   Number:0x00  Update:NO
For last failure in OperationCycle: trigger: testFailedThisOperationCycle   Number:0xF0  Update:YES

.. sw_req:: Triggering for snapshot record storage (calculated, maxNumberFreezeFrameRecords = 1 )
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222157
   :dng_id: 222157
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   Triggering for snapshot record storage (calculated,maxNumberFreezeFrameRecords = 1)
   If DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated, the snapshot record will be only updated for the first transition of UDS DTC status bit testFailed from 0 to 1

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222157

      Verify that

      1) the DM collect and store snapshot data only for the first transtion of testFailed bit from 0 to 1 when DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated and DiagnosticTroubleCodeProps.maxNumberFreezeFrameRecords is equal 1


.. sw_req:: Triggering for snapshot record storage (calculated, maxNumberFreezeFrameRecords > 1 )
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_222158
   :dng_id: 222158
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   Triggering for snapshot record storage (calculated,maxNumberFreezeFrameRecords > 1)
   If DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated, the last snapshot record will be always updated on transition of UDS DTC status bit testFailed from 0 to 1 and all other snapshot records already filled.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_222158

      Verify that

      1) the DM collect and store snapshot data in the last snapshot record in case testFailed bit transits from 0 to 1 when DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated and DiagnosticTroubleCodeProps.maxNumberFreezeFrameRecords is larger than 1 and all snapshot records are filled


.. sw_req:: Persistence of OperationCycles and trip counter
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00010
   :dng_id:
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The DM shall persist all configured OperationCycles and the trip counter over the DM shut down.

   .. verify:: Verify that
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00010

	  OperationCycles and trip counter are stored and can be reloaded correctly on system restart.


.. sw_req:: Monitor initialization for DTC setting re-enabling reason
   :id: SWS_DM_00565
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   In case DTC-setting is re-enabled via the UDS service request ControlDTCSetting - 0x85 (see ISO 14229-1\ DOC_ISO_2d_14229_2d_1_2d_2013 ), the DM shall call the registered notifier method (either

   - :ref:SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor> (for Monitor-internal debouncing) or

   - :ref:SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor> (for counter-based debouncing) or

   - :ref:SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor> (for time-based debouncing)

   ) with the parameter ara::diag::InitMonitorReason set to ara::diag::InitMonitorReason.kReenabled.

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00565

      1) Verify that InitMonitor is called with kReenabled if an associated DTC is re-enabled via UDS service request ControlDTC Setting - 0x85
      2) Verify that the diagnostic result reported via ara::diag::Monitor::ReportMonitorAction is not ignored, when the ControlDTCSetting is turned from OFF to ON


.. sw_req:: UDS service TransferData (0x36) validation
   :id: SWS_DM_00870
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The Diagnostic Server instance shall realize all service specific NRC validation with ara::diag::GenericUDSService.

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00870

      Verify
      1) If the Diagnostic Server realizes all service specific NRC validation with the ara::diag::GenericUDSService()


      Hint: there exist an alternative interface:
      ara::diag::DownloadService::DownloadData
      This will be clarified in AR R 20-11 with following Jira: AR-96281

.. sw_req:: UDS service RequestTransferExit (0x37) validation
   :id: SWS_DM_00872
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The Diagnostic Server instance shall realize all service specific NRC validation with the ara::diag::GenericUDSService class of the service processors.

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00872

      Verify
      1) If The Diagnostic Server realizes all service specific NRC validation with the ara::diag::GenericUDSService of the service processors

      Hint: there exist an alternative interface:
      ara::diag::DownloadService::RequestDownloadExit
      This will be clarified in AR R 20-11 with following Jira: AR-96281


.. sw_req:: Context id for log and trace (daemon)
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00027
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_logger

   Diagnostic manager shall use "#DIA" as the context id for log and trace.

   .. verify:: Verify the context id in the log file of daemon.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00027

      The log files of DM has "#DIA" as the context id for log messages that come from the diag-daemon.

.. sw_req:: Context id for log and trace (library)
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00028
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_common

   The ara-diag library shall use "#DIA" as the context id for log and trace.

   .. verify:: Verify the context id in the log files of ara-diag-lib.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00028

      The log files of applications have "#DIA" as the context id for log messages that come from the lib ara-diag.

.. sw_req:: DM is configurable at runtime
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00029
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg

   The DM shall read the configurations from flatcfg during runtime.

   .. verify:: Verify that the configurations loaded as bin files, are read during runtime.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00029

      The required configurations for deamon are read from provided .bin file into flatbuffer during runtime.

.. sw_req:: ara-diag library is configurable at runtime
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_00030
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_common

   Applications using ara-diag library shall read the configurations from flatcfg during runtime.

   .. verify:: Verify that the configurations loaded as bin files, are read during runtime.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_00030

      The required configurations for applications are read from provided .bin file into flatbuffer during runtime.

Non-functional requirements
===========================

Performance requirements
========================

Quality requirements
====================

Freedom from interference
-------------------------

.. sw_req:: No dynamic memory allocation in safety context
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90000
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Event, PUB_ara_diag_Monitor, SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common, DD_freedom_interference_memory

   The Diagnostic Management (DM) shall not cause any dynamic memory allocation when executing in the safety context.

   .. verify:: Meaning of safety context
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90000_1

      The safety context is entered by an Adaptive Application after initialization of the Adaptive Middleware via ara::core::Init() and reporting kRunning to the EXM.
      During the safety context the Adaptive Application may only use APIs that are marked as safe to use from a safety context.

   .. verify:: Verify safe APIs free from dynamic memory allocation
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90000_2

      For each of the APIs that are marked as safe to use from a safety context, verify that no memory is dynamically allocated.

.. sw_req:: Limitation of stack size in safety context
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Event, PUB_ara_diag_Monitor, SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common, DD_freedom_interference_stack

   The Diagnostic Management (DM) shall ensure that the allocated stack size caused by it does not exceed the predefined limit at any point when executing in the safety context.

   .. verify:: Meaning of safety context
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90001_1

      The safety context is entered by an Adaptive Application after initialization of the Adaptive Middleware via ara::core::Init() and reporting kRunning to the EXM.
      During the safety context the Adaptive Application may only use APIs that are marked as safe to use from a safety context.

   .. verify:: Verify safe APIs within stack limit
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90001_2

      For each of the APIs that are marked as safe to use from a safety context, verify that given any possibly large data they will stay within the predefined stack limit.

.. sw_req:: No thread creation in safety context
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ara_diag_Event, PUB_ara_diag_Monitor, SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common, DD_freedom_interference_thread

   The Diagnostic Management (DM) shall not cause that any threads are created when executing in the safety context.

   .. verify:: Meaning of safety context
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90002_1

      The safety context is entered by an Adaptive Application after initialization of the Adaptive Middleware via ara::core::Init() and reporting kRunning to the EXM.
      During the safety context the Adaptive Application may only use APIs that are marked as safe to use from a safety context.

   .. verify:: Verify safe APIs free from thread creation
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90002_2

      For each of the APIs that are marked as safe to use from a safety context, verify that no thread is created.

.. sw_req:: No blocking system calls in safety context
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90003
   :status: rejected
   :reject_reason: Already handled by coding guidelines.
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SB_rb_diag

   The Diagnostic Management (DM) shall not cause blocking system calls when executing in the safety context.

   .. verify:: Meaning of safety context
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90003_1

      The safety context is entered by an Adaptive Application after initialization of the Adaptive Middleware via ara::core::Init() and reporting kRunning to the EXM.
      During the safety context the Adaptive Application may only use APIs that are marked as safe to use from a safety context.

   .. verify:: Verify system calls caused by safe APIs
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90003_2

      For each of the APIs that are marked as safe to use from a safety context, verify that only non-blocking system calls are executed.

.. sw_req:: No busy waiting in safety context
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90004
   :status: rejected
   :reject_reason: Already handled by coding guidelines.
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SB_rb_diag

   The Diagnostic Management (DM) shall not repeatedly wait for some condition to become true that needs to be fulfilled by another thread.

   .. verify:: Meaning of safety context
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90004_1

      The safety context is entered by an Adaptive Application after initialization of the Adaptive Middleware via ara::core::Init() and reporting kRunning to the EXM.
      During the safety context the Adaptive Application may only use APIs that are marked as safe to use from a safety context.

   .. verify:: Verify execution in the safety context
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90004_2

      For each of the APIs that are marked as safe to use from a safety context, verify that there is no busy waiting taking place.

Security requirements
=====================

.. sw_req:: Secure communication between Diagnostic Management (DM) and Adaptive Application
   :id: SWS_AUTOSAR_DIAGNOSTICS_EXT_90007
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Communication between Diagnostic Management (DM) and adaptive applications shall be secured using local IAM (Identity and Access Management).

   .. verify:: Verify that communication between adative application (using ara::diag library) and Diagnostic Management is secured via local IAM.
      :id: VC_SWS_AUTOSAR_DIAGNOSTICS_EXT_90007

      1. Verify that DM and adaptive applications can communicate with each other using ara::diag interfaces with IAM activated.
      2. Verify that DM and adaptive applications cannot communicate if COM grants are improperly configured (For ex. an RDBI request is rejected with NRC 0x10).

Other requirements
==================

.. |Embedded image| image:: img/2af237ed-d865-4573-92f5-fb8a4914c080_url_016fbf8e-14ec-4b72-a1f4-42eac6aefe37.tmp
   :class: image_class15
