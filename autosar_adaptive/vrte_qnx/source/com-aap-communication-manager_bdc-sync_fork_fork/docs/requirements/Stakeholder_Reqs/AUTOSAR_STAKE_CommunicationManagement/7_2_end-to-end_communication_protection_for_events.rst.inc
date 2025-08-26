End-to-end communication protection for Events
==============================================

This section specifies the integration of E2E communication protection in *ara::com* for the processing of *Event*\ s.

.. stake_req:: STK_CM_90402
   :id: STK_CM_90402
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90402_1
   :securityrelevant: False
   
   An E2E-protected *Event* shall have its options configured in :ref:`End2EndEventProtectionProps<ARMetaClass_End2EndEventProtectionProps>` and :ref:`E2EProfileConfiguration<ARMetaClass_E2EProfileConfiguration>`.
   
   (`RS_E2E_08540`_)
   
   .. note:: The requirement references autosar meta model entities. We do not use them, the generator evaluates it and forwards the value to us (dsl, ftl). If the requirement is not met, so any configuration uses e.g. End2EndEventProtectionPropsExtended the generator has to report an error.

   .. verify:: Configured protection options are evaluated and used in implementation.
      :id: VC_STK_CM_90402
      
      Configured protection options are evaluated and used in implementation.
   
.. stake_req:: STK_CM_90433
   :id: STK_CM_90433
   :status: rejected
   :reject_reason: The E2E functions *E2E_protect* and *E2E_check* are addressed by requirements mentioned in the protocol.
   :tags: INFO
   :safety_level: QM
   :securityrelevant: False
   
   The E2E functions mentioned in this section using the names *E2E_protect* and *E2E_check* shall meet the requirements on E2E protection as defined in `DOC_RS_2d_RSE2E`_ and comply with the E2E protection protocol specification of `DOC_PRS_2d_E2EProtocol`_ (especially [PRS_E2E_00323]).
   
   (`RS_E2E_08540`_, `RS_CM_00223`_)
   
For each specific *Event* class belonging to a specific *ServiceProxy*/*ServiceSkeleton* class the E2E *dataID* - based on, e.g., a combination of Service ID, Service Instance ID and Event ID - is available.


.. _chap_3a_E2EForEventsLimitations:

Limitations
-----------

The specified E2E communication protection for *event*\ s is limited.

- :ref:`EndToEndTransformationComSpecProps<ARMetaClass_EndToEndTransformationComSpecProps>` are not supported.

General limitations regarding E2E protection and the detectable failure modes are described in `DOC_PRS_2d_E2EProtocol`_.

The values of the following E2E parameters are defined as fixed by the standard and shall not be changed. See [PRS_E2E_00324] of `DOC_PRS_2d_E2EProtocol`_:

- `EndToEndTransformationDescription.counterOffset`_
- `EndToEndTransformationDescription.crcOffset`_
- `EndToEndTransformationDescription.dataIdNibbleOffset`_

The value of following E2E parameters shall be set to the default values specified by [PRS_E2E_00324] of `DOC_PRS_2d_E2EProtocol`_:

- `EndToEndTransformationDescription.offset`_

The value of *dataIdMode* for *Event*\ s and the notifier of *Field*\ s shall be set according to the `E2EProfileConfiguration.dataIdMode`_ of the :ref:`E2EProfileConfiguration<ARMetaClass_E2EProfileConfiguration>` which is referenced (in role `End2EndEventProtectionProps.e2eProfileConfiguration`_\ ) by the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`.\ `AdaptivePlatformServiceInstance.e2eEventProtectionProps`_ which reference (in role `End2EndEventProtectionProps.event`_\ ) the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` of the particular *Event* or the *Field* notifier.


Publisher
---------

.. stake_req:: STK_CM_90453
   :id: STK_CM_90453
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, E2E protection shall be performed within the context of *Send*.
   
   (`RS_CM_00223`_, `RS_E2E_08540`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90453
      
      Check that E2E_Protect is called within the Send() context
   
Figure `E2E Publisher`_ shows an overview of the interaction of components involved during the E2E protection at the publisher side.

.. _`E2E Publisher`:

.. figure:: img/E2E_Publisher.png
   
   E2E Publisher
   
.. stake_req:: STK_CM_90430
   :id: STK_CM_90430
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90430
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, *Send* shall serialize the sample and potentially add a protocol header according to the rules of the respective network binding (e.g., according to [:need:`STK_CM_10291`] in case of SOME/IP network binding), resulting in serialized data.
   
   (`RS_CM_00223`_, `RS_E2E_08540`_)
   
   .. verify:: Send shall serialize the sample according to the agreed serialization protocol
      :id: VC_STK_CM_90430
      
      Send shall serialize the sample according to the agreed serialization protocol
   
From E2E protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).

.. stake_req:: STK_CM_90401
   :id: STK_CM_90401
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90401
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, *E2E_protect* shall be invoked on the to be protected serialized data (passed as argument *serializedData* to *E2E_protect*\ ) according to [PRS_E2E_00323].
   
   (`RS_E2E_08540`_)
   
   .. verify:: Check that E2E_Protect is called within the Send() context
      :id: VC_STK_CM_90401
      
      Check that E2E_Protect is called within the Send() context
   
.. stake_req:: STK_CM_90403
   :id: STK_CM_90403
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90403
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, the :ref:`End2EndEventProtectionProps<ARMetaClass_End2EndEventProtectionProps>`.\ `End2EndEventProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_protect*.
   
   (`RS_E2E_08540`_)
   
   .. verify:: Verify that End2EndEventProtectionProps.dataId is used in the Implementation
      :id: VC_STK_CM_90403
      
      Verify that End2EndEventProtectionProps.dataId is used in the Implementation
   
.. stake_req:: STK_CM_90404
   :id: STK_CM_90404
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90404_1, SWS_CM_EXT_90404_2
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, in case of SOME/IP serialization the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   (`RS_E2E_08540`_)
   
   .. verify:: Check that events have an e2e protection header which is placed after Return Code
      :id: VC_STK_CM_90404
      
      Check that events have an e2e protection header which is placed after Return Code
   

Subscriber - GetNewSamples
--------------------------

.. stake_req:: STK_CM_90406
   :id: STK_CM_90406
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90406
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, E2E checking shall be performed within the context of *GetNewSamples*.
   
   (`RS_CM_00223`_, `RS_E2E_08540`_)
   
   .. verify:: Check that GetNewSamples performs E2E_Check for e2e events
      :id: VC_STK_CM_90406
      
      Check that GetNewSamples performs E2E_Check for e2e events
   
Figure `E2E Subscriber`_ shows an overview of the interaction of components involved during the E2E checking at the subscriber side.

.. _`E2E Subscriber`:

.. figure:: img/E2E_Subscriber.png
   
   E2E Subscriber
   
.. stake_req:: STK_CM_90407
   :id: STK_CM_90407
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90407
   :securityrelevant: False
   
   For E2E-protected *Event*\ s, *GetNewSamples* shall first get the collection of all serialized data that have not been fetched during the last call of this *GetNewSamples* function.
   
   (`RS_CM_00224`_, `RS_E2E_08540`_)
   
   .. verify:: Check that GetNewSamples gets all the SerializedSamples from the last trigger of GetNewSamples which have not been fetched
      :id: VC_STK_CM_90407
      
      Check that GetNewSamples gets all the SerializedSamples from the last trigger of GetNewSamples which have not been fetched
   
From E2E protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).


Case 1 - there are one or more serialized samples
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Event*\ s, in case serialized data for one or more samples are received, then for each sample, the following steps are to be done:

.. stake_req:: STK_CM_90408
   :id: STK_CM_90408
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90408_1, SWS_CM_EXT_90408_2
   :securityrelevant: False
   
   For the given E2E-protected sample, *GetNewSamples* shall process the non-E2E protected header (if any) of the sample's serialized data.
   
   (`RS_CM_00224`_, `RS_E2E_08540`_)
   
   .. verify:: Check that GetNewSamples processes the e2e-header of the serializedSample
      :id: VC_STK_CM_90408
      
      Check that GetNewSamples processes the e2e-header of the serializedSample
   
.. stake_req:: STK_CM_90410
   :id: STK_CM_90410
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90410
   :securityrelevant: False
   
   For the given E2E-protected sample, *E2E_check* shall be invoked on the protected serialized data (passed as argument *serializedData* to *E2E_check*\ ) according to [RS_E2E_08540] and [PRS_E2E_00323].
   
   (`RS_E2E_08540`_)
   
   .. verify:: Check that GetNewSamples invokes E2E_Check with E2E dataID and serializedSample
      :id: VC_STK_CM_90410
      
      Check that GetNewSamples invokes E2E_Check with E2E dataID and serializedSample
   
.. stake_req:: STK_CM_90454
   :id: STK_CM_90454
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For the given E2E-protected sample, the :ref:`End2EndEventProtectionProps<ARMetaClass_End2EndEventProtectionProps>`.\ `End2EndEventProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_check*.
   
   (`RS_E2E_08540`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90454
      
      <Verification criteria text>
   
.. stake_req:: STK_CM_90411
   :id: STK_CM_90411
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90411
   :securityrelevant: False
   
   In return, for the given E2E-protected sample, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   (`RS_E2E_08540`_, `RS_E2E_08534`_)
   
   .. verify:: Check the content of E2E_Check result
      :id: VC_STK_CM_90411
      
      Check that for e2e-protected SerializedSample, E2E_Check provides a return containing Result. Result should contain the SMState and ProfileCheckStatus
   
.. stake_req:: STK_CM_90455
   :id: STK_CM_90455
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For the given E2E-protected sample, the E2E protection header shall be removed from the serialized data.
   
   (`RS_E2E_08540`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90455
      
      <Verification criteria text>
   
.. stake_req:: STK_CM_90412
   :id: STK_CM_90412
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90412
   :securityrelevant: False
   
   For the given E2E-protected sample, *GetNewSamples* shall deserialize the resulting serialized data according to the rules of the respective network binding (e.g., according to [:need:`STK_CM_10294`] in case of SOME/IP network binding), resulting in the deserialized sample.
   
   (`RS_CM_00224`_, `RS_E2E_08540`_)
   
   .. verify:: Check that GetNewSamples provides a sample from deserializing SerializedSample
      :id: VC_STK_CM_90412
      
      Check that GetNewSamples provides a sample from deserializing SerializedSample
   
.. stake_req:: STK_CM_90413
   :id: STK_CM_90413
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90413
   :securityrelevant: False
   
   For the given E2E-protected sample, *GetNewSamples* shall store the *ProfileCheckStatus* in the *SamplePtr* and shall update/overwrite the global *SMState* within its specific *Event* class of the specific E2E-protected *Event*.
   
   (`RS_CM_00224`_, `RS_E2E_08540`_, `RS_E2E_08534`_)
   
   .. verify:: After reading an e2e protected sample, the ProfileCheckStatus of SamplePtr and SMState is updated.
      :id: VC_STK_CM_90413
      
      After reading an e2e protected sample, the ProfileCheckStatus of SamplePtr and SMState is updated.
   

Case 2 - there are no serialized samples
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Event*\ s, in case no serialized data are received, the steps are simpler and E2E protection works as timeout detection.

.. stake_req:: STK_CM_90415
   :id: STK_CM_90415
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90415
   :securityrelevant: False
   
   *E2E_check* shall be invoked on a null sample (i.e., a null pointer shall be passed as argument *serializedData* to *E2E_check*\ ) according to [RS_E2E_08540] and [PRS_E2E_00323].
   
   (`RS_E2E_08540`_)
   
   .. verify:: Check that GetNewSamples invokes E2E_Check with dataID and a null sample if no e2e-protected sample is received
      :id: VC_STK_CM_90415
      
      Check that GetNewSamples invokes E2E_Check with dataID and a null sample if no e2e-protected sample is received
   
.. stake_req:: STK_CM_90456
   :id: STK_CM_90456
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The :ref:`End2EndEventProtectionProps<ARMetaClass_End2EndEventProtectionProps>`.\ `End2EndEventProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_check*.
   
   (`RS_E2E_08540`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90456
      
      <Verification criteria text>
   
.. stake_req:: STK_CM_90416
   :id: STK_CM_90416
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90416
   :securityrelevant: False
   
   In return, for the given null sample, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   (`RS_E2E_08540`_, `RS_E2E_08534`_)
   
   .. verify:: Independent test of E2E_check to return the correct values.
      :id: VC_STK_CM_90416
      
      Independent test of E2E_check to return the correct values.
   
.. stake_req:: STK_CM_90417
   :id: STK_CM_90417
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_90417
   :securityrelevant: False
   
   *GetNewSamples* shall update/overwrite the global *SMState* within its specific *Event* class of the specific E2E-protected *Event*.
   
   (`RS_CM_00224`_, `RS_E2E_08540`_, `RS_E2E_08534`_)
   
   .. verify:: After reading an e2e protected sample, the ProfileCheckStatus SMState is updated.
      :id: VC_STK_CM_90417
      
      After reading an e2e protected sample, the ProfileCheckStatus SMState is updated.
   

Subscriber - Callable f
-----------------------

The user provided *Callable* *f* is invoked for each received sample. The *Callable* *f* is called with the *SamplePtr* of the corresponding sample as parameter. The *SamplePtr* contains the deserialized sample including the *ProfileCheckStatus*.


Subscriber - Access to E2E information
--------------------------------------

.. stake_req:: STK_CM_90457
   :id: STK_CM_90457
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Each *SamplePtr* shall provide a *GetProfileCheckStatus* method to access the *ProfileCheckStatus* of each sample (see [:need:`STK_CM_90420`]).
   
   (`RS_CM_00224`_, `RS_E2E_08540`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90457
      
      <Verification criteria text>
   
.. stake_req:: STK_CM_10475
   :id: STK_CM_10475
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SWS_CM_EXT_10475
   :securityrelevant: False
   
   A *GetE2EStateMachineState* method shall be provided for each *Event* class of a specific *ServiceProxy* class.
   
   (`RS_CM_00224`_, `RS_E2E_08534`_)

   .. verify:: Calling GetE2EStateMachineState on a generated Event class works.
      :id: VC_STK_CM_10475
      
      Calling GetE2EStateMachineState on a generated Event class works.
   
.. stake_req:: STK_CM_90431
   :id: STK_CM_90431
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90431_1
   :securityrelevant: False
   
   The *GetE2EStateMachineState* method shall provide access to the global *SMState* of the specific *Event* class, which was determined by the last run of *E2E_check* function invoked during the last call of *GetNewSamples* (see [:need:`STK_CM_90417`]).
   
   (`RS_CM_00224`_, `RS_E2E_08534`_)

   .. verify:: Check that global access is available after the GetE2EStateMachineState method is called after the last run of E2E_Check in the GetNewSamples method
      :id: VC_STK_CM_90431
      
      After the GetE2EStateMachineState method is called, there should be global access provided. 
      The access is determined in the last run of E2E_Check function (called by GetNewSamples).   


.. code-block:: 
   
   ara::com::e2e::SMState GetE2EStateMachineState() const noexcept;
   
