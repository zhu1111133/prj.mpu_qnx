Functional Cluster Lifecycle
============================


Startup
-------

Using ``ara::core::Intitialize`` and ``ara::core::Deinitialize``, the application can initialize and deinitialize `FC Crypto`_ resources allocated to the application.

.. sw_req:: SWS_CRYPT_00101
   :id: SWS_CRYPT_00101
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When ``ara::core::Intitialize`` is called, the `FC Crypto`_ shall read in the manifest information and prepare the access structures to :ref:`CryptoProvider<ARMetaClass_CryptoProvider>` and :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` that are defined in the manifest.
   
   (`RS_CRYPTO_02110`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_00101
      
      <Verification criteria text>
   


Hint: Access structures may encompass the communication channel between the application process and the stack process or other resource required by the CryptoAPI.


Shutdown
--------

.. sw_req:: SWS_CRYPT_00102
   :id: SWS_CRYPT_00102
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When ``ara::core::Deinitialize`` is called, the `FC Crypto`_ shall ensure that all open contexts are closed and all occupied ressources are freed.
   
   (`RS_CRYPTO_02004`_, `RS_CRYPTO_02007`_, `RS_CRYPTO_02102`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_00102
      
      <Verification criteria text>
   
`SWS_CRYPT_20503.ara::crypto::cryp::CryptoObject::CryptoObject`_, `ara::crypto::cryp::CryptoContext`_

.. sw_req:: SWS_CRYPT_00103
   :id: SWS_CRYPT_00103
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   When ara::core::Deinitilize is called, the `FC Crypto`_ shall ensure that all associated persist operations in this context of this application are executed successfully and no new persist operations are started.
   
   (`RS_CRYPTO_02004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_00103
      
      <Verification criteria text>
   
Note: the application is expected not to call any API of `FC Crypto`_ before ``ara::core::Intitialize`` or after ``ara::core::Deinitialize``.

.. sw_req:: SWS_CRYPT_00104
   :id: SWS_CRYPT_00104
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   All functions of `FC Crypto`_ and all methods of its classes shall return the error ``kNotInitialized`` when they are called after static initialization but before ``ara::core::Intitialize`` was called or after ``ara::core::Deinitialize`` was called.
   
   (`RS_CRYPTO_02310`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_00104
      
      <Verification criteria text>
   
