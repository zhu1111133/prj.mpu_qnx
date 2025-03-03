.. _sec_3a_Limitations:

Limitations
===========

The current version of this document is missing some functionality which is not standardized and specified within the *SWS Communication Management* document but described in *Explanation of ara::com API* `DOC_EXP_2d_ARAComAPI`_ and implemented in the demonstrator code:

- **Local Buffer Overruns**
  
  Currently it is not specified what happens if local buffers are full because the application accesses data slower than they are received over the network.

The general limitations regarding E2E protection and the detectable failure modes are described in `DOC_PRS_2d_E2EProtocol`_. Additional, platform specific limitations regarding E2E protection are described in chapter :ref:`Limitations<chap_3a_E2EForMethodsLimitations>` and :ref:`Limitations<chap_3a_E2EForEventsLimitations>`.

The following limitations regarding optionality introduced with the Tag-Length-Value serialization principle described in `DOC_PRS_2d_SOMEIPProtocol`_ and `DOC_TPS_2d_ManifestSpecification`_ apply:

- **Optional method arguments**
  
  

  .. stake_req:: STK_CM_CONSTR_00001
     :id: STK_CM_CONSTR_00001
     :status: accepted
     :safety_level: QM
     :securityrelevant: False
     :tags: INFO
     
     Communication Management does currently not support the existence of optional method arguments.
     
     .. note:: No support of optional method arguments is implemented.
     
     .. verify:: No support of optional method arguments implemented.
        :id: VC_STK_CM_CONSTR_00001
        
        No idea is given how they could be configured. Hence there is no way of checking that such an attempt leads to a proper error. Only validation by global knowledge that optional method arguments were never implemented.
        

In addition the following features are not supported in the current version of this document:

- E2E protection of :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `ServiceInterface.trigger`_\ s
