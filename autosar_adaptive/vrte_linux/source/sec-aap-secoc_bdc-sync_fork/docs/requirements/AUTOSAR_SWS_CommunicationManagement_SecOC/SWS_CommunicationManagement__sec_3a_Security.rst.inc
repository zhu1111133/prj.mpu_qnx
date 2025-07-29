Security
========

In the following chapter the behavior according to the meta model of access control and secure communication shall be
described.


Secure Communication
--------------------

.. _chap_3a_SecOC__e9badc76:

SecOC
^^^^^

The Secure Onboard Communication (SecOC) feature is embedded into the Adaptive Communication Management. The behavioral
aspects of the SecOC protocol are specified in the *PRS_SecOcProtocolSpecification*.

One major goal is to achieve interoperability with the AUTOSAR Classic Platform *SecOC* functionality. This is
especially applicable to the usage of *UDP multicast* messages (where SecOC is currently the only protocol supported)
and secured signal-based communication with AUTOSAR Classic Platfrom through the signal-based network binding.

The SecOC secure channel may provide authenticity and integrity.

.. _`SecOC embedded in the Adaptive Communication Management`:

.. figure:: img/SecOC_Architecture.png
   
   SecOC embedded in the Adaptive Communication Management
   
In order to achieve interoperability with the AUTOSAR Classic Platform the SecOC should be applied identically also in
Adaptive Communication Management. The authentication information comprises of an Authenticator (e.g. Message
Authentication Code) and optionally a Freshness Value.

The SOME/IP Message Header as shown in figure `SOME/IP header structure`_ divided into two parts: Part I containing the
Message ID and the Length and Part II containing Request ID, Protocol Version, Interface Version, Message Type and
Return Code(SOME/IP Protocol Specification `DOC_PRS_2d_SOMEIPProtocol`_\ ).

.. _`SOME/IP header structure`:

.. figure:: img/SOME-IP-Header.png
   
   SOME/IP header structure
   
In figure `Payload covered by SecOC and SOME/IP transport`_ the handling of the SOME/IP payload, the SecOC part, and
the SOME/IP Message Header are illustrated. This setup is defined by the AUTOSAR Classic platform. In order to achieve
interoperability the Communication Management shall implement an identical behavior. It is essential that the Part I of
the SOME/IP Message header is NOT covered by the SecOC calculation.

.. _`Payload covered by SecOC and SOME/IP transport`:

.. figure:: img/SecOC_PayloadStructure.png
   
   Payload covered by SecOC and SOME/IP transport
   
To keep the interoperability with the AUTOSAR Classic Platfrom and provide the optional Freshhness Value Management
functionality the Adaptive Communication Management will rely on a pluggable Freshness Value Management Library.

.. _`Freshness Value Management Pluggable Library`:

.. figure:: img/FVM-Library.png
   
   Freshness Value Management Pluggable Library
   
This library will provide the Freshness Value Management API comprising the replica of the AUTOSAR Classic Platform
*FreshnessManagement* Client Server Interface and corresponding functions of the *Callout Definitions*.

.. sw_req:: Lifecycle management of FVM
   :id: SWS_CM_11272_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   The lifecycle of an *SecOC FreshnessValueManager* implementation shall be managed by ara::com.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11272
      
      Verify whether a FVM instance is created when SecOCAuthenticate or SecOCVerify object is created

   ..note ::
    A dummy implementation of FVM is currently supported.
   
.. sw_req:: Initialization of the FVM
   :id: SWS_CM_11273_impl
   :status: in clarification
   :safety_level: QM
   
   - Initializing of the *SecOC FreshnessValueManager* implementation by calling *Freshness Value Mananement Library API*
     `SWS_CM_11290.ara::com::secoc::FVM::Initialize`_.

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11273
      
      <Verification criteria text>
   
.. sw_req:: SecOC secure channel sending
   :id: SWS_CM_11274_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   If a message is configured to be *SecOC* sent, the message shall be secured accroding to  `DOC_PRS_2d_SecOcProtocol`_
   and following steps shall be performed:
   
   - the message shall be handled as Authentic message by the Communication Management
   - the message Authentication shall be perfromed in the order of operations after the E2E protection calculations
   - if the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` has an
     attribute `ServiceInterfaceElementSecureComConfig.freshnessValueId`_ defined, the Communication Management shall call
     the *Freshness Value Mananement Library API* `SWS_CM_11289.ara::com::secoc::FVM::GetTxFreshness`_ with the
     `ServiceInterfaceElementSecureComConfig.freshnessValueId`_
   - calculate the MAC using the Authentic message ([PRS_SecOc_00200] see `DOC_PRS_2d_SecOcProtocol`_\ ), (optionally the
     Freshness Value), and the `ServiceInterfaceElementSecureComConfig.dataId`_
   - if the attribute `SecOcSecureComProps.authInfoTxLength`_ is defined, the *Authenticator* ([PRS_SecOc_00210]
     see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be truncated
   - if the attribute `SecOcSecureComProps.freshnessValueTxLength`_ is defined, the *Freshness Value* shall be truncated
     ([PRS_SecOc_00201] see `DOC_PRS_2d_SecOcProtocol`_\ )
   - combine the Authentic message, (truncated) *Freshness Value*, and (truncated) *Authenticator* ([PRS_SecOc_00211]
     see `DOC_PRS_2d_SecOcProtocol`_\ )
   - continue in the Communication Management with the send processing

   The details for the construction of secure message are described in: [PRS_SecOc_00103, PRS_SecOc_00105,
   PRS_SecOc_00200, PRS_SecOc_00207, PRS_SecOc_00208, PRS_SecOc_00209, PRS_SecOc_00210, PRS_SecOc_00211, PRS_SecOc_00212]
   (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11274
      
      On call of SecOCAuthenticateMessage with valid configuration verify:

      #. GetTxFreshness is called to obtain the freshness value
      #.  MAC is calculated for the authentic message and freshness value
      #.  Authenticator and Freshness value are filled as per configuration
      #.  Message is constructed in the order and format described by PRS
   
.. sw_req:: SecOC secure message build attempts
   :id: SWS_CM_11275_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   For every message to be send and secured with *SecOC* `DOC_PRS_2d_SecOcProtocol`_ an *Authentication Build Counter*\
   ([PRS_SecOc_00202] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be maintained:
   
   - the *Authentication Build Counter* shall be set to 0 if the operation was successful.
   - if the query of the freshness value `SWS_CM_11289.ara::com::secoc::FVM::GetTxFreshness`_ return a recoverable error
     `ara::com::secoc::SecOcFvmErrc.kFVNotAvailable`_, or an error occurs during calculation of the *Authenticator*, the
     *Authentication Build Counter* is incremented and the process of securing the message will be retried in an
     implementation specific manner.
   - if the *Authentication Build Counter* has reached the *SecOC* implementation specific threshold
     *SecOCAuthenticationBuildAttempts*\ ([PRS_SecOc_00206] see `DOC_PRS_2d_SecOcProtocol`_\ ), the message shall be
     discarded and the incident shall be logged (if logging is enabled for the ara::com implementation).

   The process is described in: [PRS_SecOc_00201, PRS_SecOc_00202, PRS_SecOc_00203, PRS_SecOc_00204, PRS_SecOc_00205,
   PRS_SecOc_00206] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11275
      
      During SecOCAuthenticateMessage call if GetTxFreshness returns a recoverable error, then verify:

      #.  SecOC retries the process until its counter reaches SecOCAuthenticationBuildAttempts
      #.  SecOC discards the process when the counter reaches SecOCAuthenticationBuildAttempts
   
.. sw_req:: SecOC secure channel reception
   :id: SWS_CM_11276_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   If a message is configured to be *SecOC* received then the message shall be verified according to
    `DOC_PRS_2d_SecOcProtocol`_ and following steps shall be performed:
   
   - the message shall be handled as Secured message by the Communication Management
   - if the attribute `SecOcSecureComProps.freshnessValueTxLength`_ is defined, the *Freshness Value* will be calculated by
     calling the *Freshness Value Mananement Library API* `SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness`_ with
     :ref:`SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCFreshnessValueID<ARCppParam_SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCFreshnessValueID>`
     equals to defined `ServiceInterfaceElementSecureComConfig.freshnessValueId`_ and with the
     :ref:`SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCTruncatedFreshnessValue<ARCppParam_SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCTruncatedFreshnessValue>`
     equals to the extracted *Truncated Freshness Value*\ ([PRS_SecOc_00317] see `DOC_PRS_2d_SecOcProtocol`_\ ) from the
     Secured message, otherwise the *Freshness Value*\ ([PRS_SecOc_00316] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be
     extracted from the Secured message itself
   - if the attribute `SecOcSecureComProps.authInfoTxLength`_ is defined, the *Truncated Authenticator*\ ([PRS_SecOc_00315]
     see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be extracted from the Secured message, otherwise the *Authenticator*\
     ([PRS_SecOc_00317] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be extracted from the Secured message
   - verify the message by calculating the MAC using the Secured message, optionally the *Freshness Value*\
     ([PRS_SecOc_00300], and comparing the result with received *Truncated Authenticator*\ ([PRS_SecOc_00315] and continue
     in the Communication Management with the receive processing
   - the message authentication procedure is done before E2E checks

   The details for the verification of secure message are described in: [PRS_SecOc_00103, PRS_SecOc_00300,
   PRS_SecOc_00313, PRS_SecOc_00314, PRS_SecOc_00315, PRS_SecOc_00316, PRS_SecOc_00317, PRS_SecOc_00318, PRS_SecOc_00319,
   PRS_SecOc_00330] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11276
      
      On call of SecOCVerify with valid configuration verify:

      #.  GetRxFreshness is called to obtain the freshness value
      #.  Authentic message is extracted from secured message
      #.  MAC is calculated for the authentic message and freshness value
      #.  Authenticator and Freshness value calculated are verified against the value in secured message
      #. Message is verified in the order and format described by PRS
   
.. sw_req:: SecOC secure message verification attempts
   :id: SWS_CM_11277_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   For every message received and secured with SecOc, an *Authentication Build Counter*\ ([PRS_SecOc_00301] shall be
   maintained:
   
   - the *Authentication Build Counter* shall be set to 0 if the operation was successful.
   - if the query of the freshness value *Freshness Value Mananement Library API*
     `SWS_CM_11288.ara::com::secoc::FVM::GetRxFreshness`_ returns a recoverable error
     `ara::com::secoc::SecOcFvmErrc.kFVNotAvailable`_, or an error occurs during calculation of the *Authenticator*, the
     *Authentication Build Counter* shall be incremented and the process of message verification will be retried in an
     implementation specific manner.
   - if the counter has reached an implementation specific threshold *SecOCAuthVerifyAttempts*\ ([PRS_SecOc_00307]
     see `DOC_PRS_2d_SecOcProtocol`_\ ), the message shall be discarded and the incident shall be logged (if logging is
     enabled for the ara::com implementation).
   - if the calculation of the *Authenticator*\ ([PRS_SecOc_00315] was successful but the verification failed for the
     *SecOC* implementation specific threshold *SecOCAuthVerifyAttempts*\ ([PRS_SecOc_00306]
     see `DOC_PRS_2d_SecOcProtocol`_\ ), the message shall be discarded and the incident shall be logged (if logging is
     enabled for the ara::com implementation).

   The process is described in: [PRS_SecOc_00301, PRS_00302, PRS_00303, PRS_00304, PRS_00305, PRS_00306, PRS_00307,
   PRS_00308, PRS_00309, PRS_00310, PRS_00311, PRS_00312] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11277
      
      During SecOCAuthenticateMessage call if GetRxFreshness returns a recoverable error, then verify:
       
      #.  SecOC retries the process until its counter reaches SecOCAuthVerifyAttempts
      #.  SecOC discards the process when the counter reaches SecOCAuthVerifyAttempts
   
The *SecOC* `VerificationStatus`_ service is used to propagate the status of each verification attempt from the *SecOC*
to an application. It can be used to continuously monitor the number of failed verification attempts and would allow
setting up a security management system/intrusion detection system that is able to detect an attack flood and react
with adequate dynamic countermeasures.
 
.. sw_req:: SecOc override the verification result
   :id: SWS_CM_11279_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   Communication Management shall allow the configuration of *SecOC* behavior via the
   `VerificationStatusConfigurationByDataId.VerifyStatusOverride`_ or
   `VerificationStatusConfigurationByFreshnessId.VerifyStatusOverride`_ methods. The overwrite options are defined by
   ``OverrideStatus``. The configuration is available per
   `VerificationStatusConfigurationByDataId.VerifyStatusOverride.dataID`_ in the case of
   `VerificationStatusConfigurationByDataId`_ service or per
   `VerificationStatusConfigurationByFreshnessId.VerifyStatusOverride.freshnessID`_ in the case of
   `VerificationStatusConfigurationByFreshnessId`_ service.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11279
      
      Verify whether SecOC verification result can be overridden on call of SecOCUpdateOverrideStatus
   

