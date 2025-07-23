.. _sec_3a_Limitations:

Limitations
===========

The current version of this document is missing some functionality which is not standardized and specified within the *SWS Communication Management* document but described in *Explanation of ara::com API* `DOC_EXP_2d_ARAComAPI`_ and implemented in the demonstrator code:

- **Local Buffer Overruns**
  
  Currently it is not specified what happens if local buffers are full because the application accesses data slower than they are received over the network.

The general limitations regarding E2E protection and the detectable failure modes are described in `DOC_PRS_2d_E2EProtocol`_. Additional, platform specific limitations regarding E2E protection are described in chapter :ref:`Limitations<chap_3a_E2EForMethodsLimitations>` and :ref:`Limitations<chap_3a_E2EForEventsLimitations>`.

The following limitations regarding optionality introduced with the Tag-Length-Value serialization principle described in `DOC_PRS_2d_SOMEIPProtocol`_ and `DOC_TPS_2d_ManifestSpecification`_ apply:

- **Optional method arguments**
  
  

  .. sw_req:: SWS_CM_CONSTR_00001
     :id: SWS_CM_CONSTR_00001
     :status: verified
     :safety_level: QM
     
     Communication Management does currently not support the existence of optional method arguments.
     
     .. verify:: Nothing to verify
        :id: VC_SWS_CM_CONSTR_00001
        
        Nothing to verify, as the requirement only defines a constraint.
        The requirement can be rather seen as limitation for the user.
     

In addition the following features are not supported in the current version of this document:

- E2E protection of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.trigger`_\ s
