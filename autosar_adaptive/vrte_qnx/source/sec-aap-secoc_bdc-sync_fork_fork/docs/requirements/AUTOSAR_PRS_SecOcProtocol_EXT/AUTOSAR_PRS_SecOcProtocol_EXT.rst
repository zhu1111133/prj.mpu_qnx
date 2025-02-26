.. _PRS_SecOcProtocol_EXT:
Additional specification of the security solution
======================================


.. sw_req:: PRS_SecOc_EXT_00307_00001
   :id: PRS_SECOC_EXT_00307_00001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SECOC
   
   If the authentication build counter has reached the configuration value ``SecOCAuthenticationBuildAttempts`` the
   `SecOC`_ module shall remove the `Authentic I-PDU`_ from its internal buffer and shall drop the received message. The
   *VerificationResultType* shall be set to *SECOC_ AUTHENTICATIONBUILDFAILURE*.
   
   (`RS_Main_00510`_)

   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_EXT_00307_00001
      
      If authentication build counter reaches the threshold SecOCAuthenticationBuildAttempts, verify whether:

      #. SecOC drops the received message
      #. SecOC returns SECOC_AUTHENTICATIONBUILDFAILURE
      
      
.. sw_req:: PRS_SecOc_00307__COM
   :id: PRS_SECOC_00307__COM
   :status: rejected
   :tag: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
   
   
   If ``SecOC_VerifyStatusOverride`` is used in regards to the authentication build counter reaching the configuration value,
   the verification result and I-PDU are handled according to overrideStatus value.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00307__COM
      
      If authentication build counter reaches the threshold SecOCAuthenticationBuildAttempts, verify whether:

      #. Verification result and I-PDU are handled according to overrideStatus


.. sw_req:: PRS_SecOc_EXT_00309_00001
   :id: PRS_SECOC_EXT_00309_00001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SECOC
   
   If the authentication verify attempt counter has reached the configuration value ``SecOCAuthenticationVerifyAttempts``
   or the verification of the `Authenticator`_ has returned a non-recoverable error (example: a systematic error due to a
   not configured key) the `SecOC`_ module shall remove the Authentic I-PDU from its internal buffer and shall drop the
   received message. The *VerificationResultType* shall be set to *SECOC_ VERIFICATIONFAILURE*. If
   ``SecOC_VerifyStatusOverride`` is used, the verification result and I-PDU are handled according to overrideStatus value.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_EXT_00309_00001
      
      When authentication verify attempt counter reaches SecOCAuthenticationVerifyAttempts threshold or a process has 
      returned a non-recoverable error, verify whether:

      #. SecOC drops the received message
      #. SecOC returns SECOC_VERIFICATIONFAILURE
      
      
.. sw_req:: PRS_SecOc_00309__COM
   :id: PRS_SECOC_00309__COM
   :status: rejected
   :tag: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 

   
   If ``SecOC_VerifyStatusOverride`` is used in regards to the authentication verification build counter reaching the configuration value
   or the verification of the authenticator has returned a non-recoverable error, the verification result and I-PDU are handled according to overrideStatus value.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00309__COM
      
      When authentication verify attempt counter reaches SecOCAuthenticationVerifyAttempts threshold or a process has 
      returned a non-recoverable error, verify whether:

      #. Verification result and I-PDU are handled according to overrideStatus
      


.. sw_req:: PRS_SecOc_EXT_00317_00001
   :id: PRS_SECOC_EXT_00317_00001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SECOC
   
   The `SecOC`_ module shall verify the `Authenticator`_ by passing *DataToAuthenticator*, length of
   *DataToAuthenticator*, the `Authenticator`_ parsed from `Secured I-PDU`_, and ``SecOCAuthInfoTruncLength`` into the
   authentication algorithm corresponding to configured cryptographic service.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_EXT_00317_00001
      
      Verify whether SecOC:

      #. Verifies whether the received authenticator matches with the constructor authenticator 
   
.. _`Verification of MAC`:

.. figure:: img/Verification_of_MAC.png
   
   Verification of `MAC`_
   
.. sw_req:: PRS_SecOc_00317__COM
   :id: PRS_SECOC_00317__COM
   :status: rejected
   :tag: DELEGATED
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
   
   If ``SecOC_VerifyStatusOverride`` is used when the `SecOC`_ module is performing the verification of the `Authenticator`
   the verification result and I-PDU are handled according to *overrideStatus* value.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00317__COM
      
      Verify whether COM:

      #. Final verification result is handled based on  overrideStatus value
   

