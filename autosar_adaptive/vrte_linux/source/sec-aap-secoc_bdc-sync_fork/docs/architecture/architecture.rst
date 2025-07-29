#####################
Software Architecture
#####################


Software Components
===================

.. uml:: swcomp_overview.puml

.. toctree::
   :maxdepth: 1

.. sw_comp:: SW_component_secoc
              :id: SC_SECOC
              :status: accepted

               
               Contains the implementation for all public interfaces that are used by ARA::COM for the Communication Data Unit's authentication and verification.
              
                  .. uml:: /docs/architecture/component.plantuml

                    
              **Provided Interface**

              :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate`
              :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify`

              **Required Interface**

              :cpp:class:`ara::com::secoc::FVMImpl`
            
              - Types

              **Detailed Design**
              - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate`
              - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify`

              **Sequence Diagram**

              .. uml::  secoc_sequence.plantuml


Public Interfaces
=================

.. pub_if:: AraSecOc
  :id: PUB_SECOC
  :status: accepted
  :realized_by: SC_SECOC

   Though as per process work instructions, a public interface is tested by component test CT. 
   However, in the specific context of AraSecOc, it is tested by binary tests (BT), because of the 
   fact that, secoc is being treated as a single component. No components have been defined and no CTs exit. 
   
  **Detailed Design**
   
	- :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate`
	- :cpp:class:`bosch::vrte::sec::secoc::SecOCMac`
 	- :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify`
 	
  **Provided Interface**

    - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCAuthenticateMessage`
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCGetAuthenticationLen`
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCVerifyMessage`
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCVerifyStatusOverride`
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCGetAuthenticationLen`
  
.. pub_if:: AraComSecOcFVM
  :id: PUB_FVM
  :status: accepted
  :realized_by: SC_FVM_DUMMY
   
  **Detailed Design**
   
	- :cpp:class:`ara::com::secoc::FVMImpl`
 	
  **Provided Interface**

    - :cpp:class:`ara::com::secoc::FVMImpl::Initialize`
    - :cpp:class:`ara::com::secoc::FVMImpl::GetRxFreshness`
    - :cpp:class:`ara::com::secoc::FVMImpl::GetTxFreshness`
    - :cpp:class:`ara::com::secoc::FVMImpl::SetVerificationStatus`


Design Decisions
================

.. des_dec:: FVM Mandatory Component
    :id: DD_FVM_MANDATORY
    :status: accepted
    :relates_to: SC_SECOC,SC_FVM_DUMMY
   
    The FVM component is mandatory in order to build SecOC. In order to allow development and testing, this repo comes with a dummy FVM implementation.
    
.. des_dec:: Pre-Built selection of FVM component
    :id: DD_FVM_SELECTION_PREBUILT
    :status: accepted
    :relates_to: SC_SECOC,SC_FVM_DUMMY

    FVM interface is defined non-virtual as on R21-11,thus no dynamic dispatching can happen at runtime
    The selection of a concrete FVM component should happen during build time, by creating a corresponding instance in SecOC. 

.. des_dec:: Retry Logic
    :id: DD_RETRY_LOGIC
    :status: accepted
    :relates_to: SC_SECOC
   
    The retry logic for FVM  recoverable errors will be implemented in the SecOC lib. 
    Probably it is ok that COM has to wait for some time till the max number has been reached. 
    For different SecOC instances, COM can configure different limits. 
    This way, COM can configure lower limits for more important messages.

    Because the logic is implemented in SecOC, there is no overhead in COM calling several times the apis.
    https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1164/-2021.07.01-
 	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCAuthenticateMessage`
 	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCVerifyMessage`   
    
.. des_dec:: Override Status
    :id: DD_OVERRIDE_STATUS
    :status: accepted
    :relates_to: SC_SECOC
	
	  If verify status has been overriden, SEC sends to COM an indiciation whether the message has to be dropped, 
	  skipped or passed (based on configuration) .SEC does not implement the service towards the external application.
	  https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1164/-2021.07.01-
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCUpdateOverrideStatus` 

.. des_dec:: Prerequisites check
    :id: DD_PREREQUISITE_CHECK
    :status: accepted
    :relates_to: SC_SECOC
    	
	  SecOC lib does not need to check any prerequisites before being functional. 
	  It is assumed that the system integrator has setup the system correctly.
	  https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1164/-2021.07.01-
	
.. des_dec:: Thread Safe
    :id: DD_THREAD_SAFE
    :status: accepted
    :relates_to: SC_SECOC
	
	  SecOC has to be implemented thread safe
	  https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1164/-2021.07.01-
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCAuthenticateMessage`
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCVerifyMessage`
	
		
.. des_dec:: Key Slot Support
    :id: DD_KEY_SLOT_SUPPORT
    :status: accepted
    :relates_to: SC_SECOC
    
    One SecOC instance has to provide  1 key slot mapped to n DataID's  and n FreshnessValueID's .
    This usecase will be further clarified with ARA::COM
    https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1164/-2021.07.01-
    
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCMac::SecOCGenerateMAC`
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCMac::SecOCVerifyMAC`
    
.. des_dec:: Authentication API
    :id: DD_AUTH_API
    :status: accepted
    :relates_to: SC_SECOC
  
    COM will provide Authentication Msg pointer large enough so that complete authenticator with  authentic message can be copied .
    No further length check will be performed by SecOC.
    https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1804/-2021.07.29-
   
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCGetAuthenticationLen`

.. des_dec:: Verification API
    :id: DD_VERIFY_API
    :status: accepted
    :relates_to: SC_SECOC

 
    During verification COM needs to know the size of authenticator(security tag) .
    SecOC to provide an API for this.
    https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/1804/-2021.07.29-
    
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCGetAuthenticationLen`

.. des_dec:: Synchronous API
    :id: DD_SYNCH_API
    :status: accepted
    :relates_to: SC_SECOC
    
    Interface used for MAC value generation/verification is synchronous.
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCMac::SecOCGenerateMAC`
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCMac::SecOCVerifyMAC`
	 
.. des_dec:: Config Params
    :id: DD_CONFIG_PARAMS
    :status: accepted
    :relates_to: SC_SECOC
	
	  All SecOC configuration parameters are passed to SecOC by COM.
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCAuthenticateMessage`
	
.. des_dec:: Message handling
    :id: DD_MSG_HANDLING
    :status: accepted
    :relates_to: SC_SECOC
    
	  ARA::COM event,field and method handling has to be done by COM FC.
	  SecOC will provide API's to generate/verify MAC+Freshness values.
	  SecOC will take no part in the actual reception/transmission of the message on the bus.

.. des_dec:: Recoverable and non recoverable errors for Message Authentication Code calls
    :id: DD_MAC_ERROR_RETURN_HANDLING
    :status: accepted
    :relates_to: SC_SECOC
	
    Authentication build and verify attempt counters are dependent on type of error, whether error is recoverable
    or non recoverable. If the error returned is recoverable , that means retrying certain API calls may lead to a
    successful operation next in the next call, hence retry has to be made in case of recoverable error but not
    non-recoverable error.Looking at current set of error codes returned from the ara::crypto stack's
    "class ara::crypto::cryp::MessageAuthnCodeCtx", None of the errors are recoverable. 
    Hence Currently Handling of recoverable error during call to crypto stack not handled
    - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCMac`
	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCAuthenticate::SecOCAuthenticateMessage`
 	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCVerifyMessage`  

.. des_dec:: Retry logic in case of erros from FVM library and crypto stack when verification status override is set
    :id: DD_RETRY_VERIFY_STATUS_OVERRIDE
    :status: accepted
    :relates_to: SC_SECOC
	
    This design decision is about retry operations on FVM / Crypto stack based on maximum value of build authentication and
    verification attempt counters. When kSecOcOverridePassUntilNotice/Limit is set, this is not during a normal use case.
    This is most probably a development use case when User is explicitly requesting to bypass SecOC Authentication result.
    In this case, there is no need to attempt Overriding, and keeping the user waiting for apparent no reason.
    Hence the expectation is not to retry upon failure as there is no interest in the result of the verification operation.

 	  - :cpp:class:`bosch::vrte::sec::secoc::SecOCVerify::SecOCVerifyMessage`  

Software Binaries
=================
.. sw_bin:: secoc-lib.a
   :id: SB_LIB_RB_SECOC
   :status: accepted
   :includes: SC_SECOC,PUB_SECOC,SB_LIB_RB_FVM_DUMMY
   :bin_type: static_lib
   :safety_level: QM

   SecOC library is used by ARA::COM for Authenitcating and Verifying the Communication Data Unit's using  secoc interface.

.. sw_bin:: fvmDummy-lib.a
   :id: SB_LIB_RB_FVM_DUMMY
   :status: accepted
   :includes: SC_FVM_DUMMY,PUB_FVM
   :bin_type: static_lib
   :safety_level: QM

   Dummy implementation of FVM to allow development and testing of SecOC.
   
Binary depedencies
==================

.. uml:: binary_dependencies.puml
   
Build Packages
==============
.. package:: secoc-lib
    :id: BP_SECOC_LIB
    :status: accepted
    :includes: SB_LIB_RB_SECOC,SB_LIB_RB_FVM_DUMMY

        ``secoc-lib`` Conan Package.

        Here are the provided binaries:

.. needflow::
     :link_types: includes
     :types: package, sw_bin
     :show_link_names:
     :scale: 70%


