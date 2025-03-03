Error detection
===============

.. sw_req:: PRS_SecOc_00500
   :id: PRS_SECOC_00500
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_SECOC,PUB_SECOC
   
   The `SecOC`_ module shall be able to report errors in case the module is called before initialization, in case a
   freshness value cannot be provided or in case a there is no cryptographic operation configured for the verification
   check.
   
   (`SRS_BSW_00337`_, `SRS_BSW_00350`_, `SRS_BSW_00385`_, `SRS_BSW_00450`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00500
      
      Verify whether:

      #. SecOC returns an error when it is called with invalid configuration parameters
      #. SecOC returns error when freshness value cannot be provided 
   
