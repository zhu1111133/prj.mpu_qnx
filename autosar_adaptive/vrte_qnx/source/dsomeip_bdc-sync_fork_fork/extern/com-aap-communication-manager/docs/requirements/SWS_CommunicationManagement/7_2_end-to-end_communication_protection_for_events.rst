End-to-end communication protection for Events
==============================================

This section specifies the integration of E2E communication protection in *ara::com* for the processing of *Event*\ s.

.. sw_req:: SWS_CM_EXT_90402_1
   :id: SWS_CM_EXT_90402_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   An E2E-protected *Event* shall have its options configured in :ref:`End2EndEventProtectionProps<ARMetaClass_End2EndEventProtectionProps>` and :ref:`E2EProfileConfiguration<ARMetaClass_E2EProfileConfiguration>`.
   
   
   
   .. note:: The requirement references autosar meta model entities. We do not use them, the generator evaluates it and forwards the value to us (dsl, ftl). If the requirement is not met, so any configuration uses e.g. End2EndEventProtectionPropsExtended the generator has to report an error.

   .. verify:: Configured protection options are evaluated and used in implementation.
      :id: VC_SWS_CM_EXT_90402_1
      
      Configured protection options are evaluated and used in implementation.
   
For each specific *Event* class belonging to a specific *ServiceProxy*/*ServiceSkeleton* class the E2E *dataID* - based on, e.g., a combination of Service ID, Service Instance ID and Event ID - is available.


Publisher
---------

.. sw_req:: SWS_CM_EXT_90430
   :id: SWS_CM_EXT_90430
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, *Send* shall serialize the sample and potentially add a protocol header according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_EXT_10291_1`] in case of SOME/IP network binding), resulting in serialized data.
   
   .. verify:: Send shall serialize the sample according to the agreed serialization protocol
      :id: VC_SWS_CM_EXT_90430
      
      Send shall serialize the sample according to the agreed serialization protocol
   
From E2E protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).

.. sw_req:: SWS_CM_EXT_90401
   :id: SWS_CM_EXT_90401
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, *E2E_protect* shall be invoked on the to be protected serialized data (passed as argument *serializedData* to *E2E_protect*\ ) according to [PRS_E2E_00323].
   
   .. verify:: Check that E2E_Protect is called within the Send() context
      :id: VC_SWS_CM_EXT_90401
      
      Check that E2E_Protect is called within the Send() context
   
.. sw_req:: SWS_CM_EXT_90403
   :id: SWS_CM_EXT_90403
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, the :ref:`End2EndEventProtectionProps<ARMetaClass_End2EndEventProtectionProps>`.\ `End2EndEventProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_protect*.
   
   .. verify:: Verify that End2EndEventProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_EXT_90403
      
      Verify that End2EndEventProtectionProps.dataId is used in the Implementation
   
.. sw_req:: E2E Supported Event Header Placement - profiles 4, 5, 6, 7 and 11
   :id: SWS_CM_EXT_90404_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, using profiles 4, 5, 6, 7 and 11, in case of SOME/IP serialization the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   .. verify:: Check that events have an e2e protection header which is placed after Return Code
      :id: VC_SWS_CM_EXT_90404_1
      
      Check that events have an e2e protection header which is placed after Return Code
   
.. sw_req:: E2E Supported Event Header Placement - profiles 1, 2, 8, 22 and 44
   :id: SWS_CM_EXT_90404_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, using profiles 1, 2, 8, 22 and 44, in case of SOME/IP serialization the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   .. note:: Profiles 1, 2, 8, 22 and 44 are not supported
   
   .. verify:: Check that events have an e2e protection header which is placed after Return Code
      :id: VC_SWS_CM_EXT_90404_2
      
      Check that events have an e2e protection header which is placed after Return Code
   

Subscriber - GetNewSamples
--------------------------

.. sw_req:: SWS_CM_EXT_90406
   :id: SWS_CM_EXT_90406
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, E2E checking shall be performed within the context of *GetNewSamples*.
   
   .. verify:: Check that GetNewSamples performs E2E_Check for e2e events
      :id: VC_SWS_CM_EXT_90406
      
      Check that GetNewSamples performs E2E_Check for e2e events

   
.. sw_req:: SWS_CM_EXT_90407
   :id: SWS_CM_EXT_90407
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, *GetNewSamples* shall first get the collection of all serialized data that have not been fetched during the last call of this *GetNewSamples* function.
   
   .. verify:: Check that GetNewSamples gets all the SerializedSamples from the last trigger of GetNewSamples which have not been fetched
      :id: VC_SWS_CM_EXT_90407
      
      Check that GetNewSamples gets all the SerializedSamples from the last trigger of GetNewSamples which have not been fetched
   
From E2E protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).


Case 1 - there are one or more serialized samples
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Event*\ s, in case serialized data for one or more samples are received, then for each sample, the following steps are to be done:

.. sw_req:: SWS_CM_EXT_90408_1
   :id: SWS_CM_EXT_90408_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SIPGW_GATEWAY
   :securityrelevant: False
   
   The non-E2E protected header of the E2E-protected sample is processed.
   
   .. verify:: Check that the non-E2E protected header of the E2E-protected sample is processed
      :id: VC_SWS_CM_EXT_90408_1
      
      Check that the non-E2E protected header of the E2E-protected sample is processed

.. sw_req:: SWS_CM_EXT_90408_2
   :id: SWS_CM_EXT_90408_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   The non-E2E protected header is processed by a function *GetNewSamples*.
   
   .. note:: The implementation is processing the non-E2E protected header in gateway process.
      
   .. verify:: Check that the non-E2E protected header is processed by a function GetNewSamples
      :id: VC_SWS_CM_EXT_90408_2
      
      Check that the non-E2E protected header is processed by a function GetNewSamples
   
.. sw_req:: SWS_CM_EXT_90410
   :id: SWS_CM_EXT_90410
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For the given E2E-protected sample, *E2E_check* shall be invoked on the protected serialized data (passed as argument *serializedData* to *E2E_check*\ ) according to [RS_E2E_08540] and [PRS_E2E_00323].
   
   .. verify:: Check that GetNewSamples invokes E2E_Check with E2E dataID and serializedSample
      :id: VC_SWS_CM_EXT_90410
      
      Check that GetNewSamples invokes E2E_Check with E2E dataID and serializedSample
 
.. sw_req:: SWS_CM_EXT_90411
   :id: SWS_CM_EXT_90411
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   In return, for the given E2E-protected sample, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   .. note:: The values contained in Result are stored the values of COM specifications (accrding to [:need:`SWS_CM_EXT_90426`] and [:need:`SWS_CM_EXT_90427`]) instead of the values of E2E ((accrding to [:need:`PRS_E2E_00322`]) specification.

   .. verify:: Check the content of E2E_Check result
      :id: VC_SWS_CM_EXT_90411
      
      Check that for e2e-protected SerializedSample, E2E_Check provides a return containing Result. Result should contain the SMState and ProfileCheckStatus
 
.. sw_req:: SWS_CM_EXT_90412
   :id: SWS_CM_EXT_90412
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For the given E2E-protected sample, *GetNewSamples* shall deserialize the resulting serialized data according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_EXT_10294_1`] in case of SOME/IP network binding), resulting in the deserialized sample.
   
   .. verify:: Check that GetNewSamples provides a sample from deserializing SerializedSample
      :id: VC_SWS_CM_EXT_90412
      
      Check that GetNewSamples provides a sample from deserializing SerializedSample
   
.. sw_req:: SWS_CM_EXT_90413
   :id: SWS_CM_EXT_90413
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For the given E2E-protected sample, *GetNewSamples* shall store the *ProfileCheckStatus* in the *SamplePtr* and shall update/overwrite the global *SMState* within its specific *Event* class of the specific E2E-protected *Event*.
   
   .. verify:: After reading an e2e protected sample, the ProfileCheckStatus of SamplePtr and SMState is updated.
      :id: VC_SWS_CM_EXT_90413
      
      After reading an e2e protected sample, the ProfileCheckStatus of SamplePtr and SMState is updated.
   

Case 2 - there are no serialized samples
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Event*\ s, in case no serialized data are received, the steps are simpler and E2E protection works as timeout detection.

.. sw_req:: SWS_CM_EXT_90415
   :id: SWS_CM_EXT_90415
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   *E2E_check* shall be invoked on a null sample (i.e., a null pointer shall be passed as argument *serializedData* to *E2E_check*\ ) according to [RS_E2E_08540] and [PRS_E2E_00323].
   
   .. verify:: Check that GetNewSamples invokes E2E_Check with dataID and a null sample if no e2e-protected sample is received
      :id: VC_SWS_CM_EXT_90415
      
      Check that GetNewSamples invokes E2E_Check with dataID and a null sample if no e2e-protected sample is received
 
.. sw_req:: SWS_CM_EXT_90416
   :id: SWS_CM_EXT_90416
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   In return, for the given null sample, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   .. note:: The values contained in Result are stored the values of COM specifications (accrding to [:need:`SWS_CM_EXT_90426`] and [:need:`SWS_CM_EXT_90427`]) instead of the values of E2E ((accrding to [:need:`PRS_E2E_00322`]) specification.

   .. verify:: Independent test of E2E_check to return the correct values.
      :id: VC_SWS_CM_EXT_90416
      
      Independent test of E2E_check to return the correct values.
   
.. sw_req:: SWS_CM_EXT_90417
   :id: SWS_CM_EXT_90417
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   *GetNewSamples* shall update/overwrite the global *SMState* within its specific *Event* class of the specific E2E-protected *Event*.
   
   .. verify:: After reading an e2e protected sample, the ProfileCheckStatus SMState is updated.
      :id: VC_SWS_CM_EXT_90417
      
      After reading an e2e protected sample, the ProfileCheckStatus SMState is updated.
   

Subscriber - Callable f
-----------------------

The user provided *Callable* *f* is invoked for each received sample. The *Callable* *f* is called with the *SamplePtr* of the corresponding sample as parameter. The *SamplePtr* contains the deserialized sample including the *ProfileCheckStatus*.


Subscriber - Access to E2E information
--------------------------------------
 
.. sw_req:: SWS_CM_EXT_10475
   :id: SWS_CM_EXT_10475
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   A *GetE2EStateMachineState* method shall be provided for each *Event* class of a specific *ServiceProxy* class.
   
   

   .. verify:: Calling GetE2EStateMachineState on a generated Event class works.
      :id: VC_SWS_CM_EXT_10475
      
      Calling GetE2EStateMachineState on a generated Event class works.
   
.. sw_req:: SWS_CM_EXT_90431_1
   :id: SWS_CM_EXT_90431_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The *GetE2EStateMachineState* method shall provide access to the global *SMState* of the specific *Event* class, which was determined by the last run of *E2E_check* function invoked during the last call of *GetNewSamples* (see [:need:`SWS_CM_EXT_90417`]).
   
   

   .. verify:: Check that global access is available after the GetE2EStateMachineState method is called after the last run of E2E_Check in the GetNewSamples method
      :id: VC_SWS_CM_EXT_90431_1
      
      After the GetE2EStateMachineState method is called, there should be global access provided. 
      The access is determined in the last run of E2E_Check function (called by GetNewSamples).   


.. code-block:: 
   
   ara::com::e2e::SMState GetE2EStateMachineState() const noexcept;
   
