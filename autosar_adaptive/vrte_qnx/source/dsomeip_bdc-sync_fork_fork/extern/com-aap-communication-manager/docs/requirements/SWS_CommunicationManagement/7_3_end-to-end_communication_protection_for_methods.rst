End-to-end communication protection for Methods
===============================================

This section specifies the integration of E2E communication protection in *ara::com* for the processing of *Methods*\ s. This includes E2E communication protection for a *Method*'s request as well as E2E communication protection for any kind of *Method*'s response (i.e., normal or error response).

.. sw_req:: SWS_CM_EXT_10460_1
   :id: SWS_CM_EXT_10460_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   An E2E-protected *Method* shall have its options configured in :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>` and :ref:`E2EProfileConfiguration<ARMetaClass_E2EProfileConfiguration>`.
   
   

   .. note:: The requirement references autosar meta model entities. We do not use them, the generator evaluates it and forwards the value to us (dsl, ftl). If the requirement is not met, so any configuration uses e.g. End2EndEventProtectionPropsExtended the generator has to report an error.
   
   .. verify:: Configured protection options are used.
      :id: VC_SWS_CM_EXT_10460_1
      
      Configured protection options are used.
   

E2E protection of the service method request (Client)
-----------------------------------------------------

.. sw_req:: SWS_CM_EXT_10462_1
   :id: SWS_CM_EXT_10462_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method*\ s, E2E protection of the request message shall be performed within the context of the *operator()* of the *Method* class (see [:need:`SWS_CM_EXT_00196_1`]) of the respective service method.
   
   .. verify:: Calling operator() performs E2E_Protect for e2e protected methods
      :id: VC_SWS_CM_EXT_10462_1
      
      Call method's operator() and expect its protect() to be called once.


.. sw_req:: SWS_CM_EXT_10463
   :id: SWS_CM_EXT_10463
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For E2E-protected *Method* requests, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to the protector constructor. The *dataID* shall be a member of the protector class.
   
   
      
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_EXT_10463
      
      End2EndMethodProtectionProps.dataId is used in the Implementation and initialized using the protectors constructor. After the construction, the dataID member value is equal to the passed argument of the constructor.


Serializing the payload
^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_EXT_90458_1
   :id: SWS_CM_EXT_90458_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests with SOME/IP network binding, *operator()* shall serialize the *Method*'s *in* argument and potentially add a protocol header 
   according to [:need:`SWS_CM_EXT_10301`, :need:`PRS_E2E_USE_00741`], resulting in the serialized data. 
   
   .. verify:: Operator() shall serialize the *in* argument data according to SOME/IP serialization protocol
      :id: VC_SWS_CM_EXT_90458_1
      
      Operator() shall serialize the *in* argument data according to SOME/IP serialization protocol
   
.. sw_req:: SWS_CM_EXT_90458_2
   :id: SWS_CM_EXT_90458_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests with SOME/IP network binding, *operator()* shall serialize the *Method*'s *inout* argument and potentially add a protocol header 
   according to [:need:`SWS_CM_EXT_10301`, :need:`PRS_E2E_USE_00741`], resulting in the serialized data. 

   .. note:: inout argument of Method is not supported.

   .. verify:: Operator() shall serialize the *inout* argument data according to SOME/IP serialization protocol
      :id: VC_SWS_CM_EXT_90458_2
      
      Operator() shall serialize the *inout* argument data according to SOME/IP serialization protocol
   
.. sw_req:: SWS_CM_EXT_90458_3
   :id: SWS_CM_EXT_90458_3
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests with network bindings other than SOME/IP, *operator()* shall serialize the *Method*'s *in* and *inout* arguments and potentially add a protocol header 
   according to the rules of the respective network binding, resulting in the serialized data.

   .. note:: Bindings other than SOMEIP currently do not support E2E

   .. verify:: Operator() shall serialize the data according to the agreed serialization protocol
      :id: VC_SWS_CM_EXT_90458_3
      
      Operator() shall serialize the data according to the agreed serialization protocol


E2E protection of the payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_EXT_90479_1
   :id: SWS_CM_EXT_90479_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* requests, *E2E_protect* shall be invoked on the to be protected serialized data (passed as argument *serializedData* to *E2E_protect*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   .. verify:: Check that E2E_Protect is invoked on the serialized data.
      :id: VC_SWS_CM_EXT_90479_1
      
      Call method's operator() and expect its protect() to be invoked once on the to-be-protected serialized data.
   
.. sw_req:: SWS_CM_EXT_90486_1
   :id: SWS_CM_EXT_90486_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For server side E2E-protected *Method* requests using profile P04m the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as argument *sourceID* to *E2E_protect*.
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is passed as argument *sourceID* to *E2E_protect*
      :id: VC_SWS_CM_EXT_90486_1
      
      For the profile P04m End2EndMethodProtectionProps.sourceId is passed as argument *sourceID* to *E2E_protect*.

.. sw_req:: SWS_CM_EXT_90486_2
   :id: SWS_CM_EXT_90486_2
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For client side E2E-protected *Method* requests using profile P04m the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as an argument of constructor of protector and stored in member variable of protector.
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is used in the implementation
      :id: VC_SWS_CM_EXT_90486_2
      
      For the profile P04m End2EndMethodProtectionProps.sourceId is passed as an argument of constructor of protector and stored in member variable of protector..

.. sw_req:: SWS_CM_EXT_90486_3
   :id: SWS_CM_EXT_90486_3
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profiles P07m, P08m, or P44m, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as argument *sourceID* to *E2E_protect*.
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is used in the implementation
      :id: VC_SWS_CM_EXT_90486_3
      
      For the profiles P07m, P08m, or P44m End2EndMethodProtectionProps.sourceId is used in the implementation.

   
.. sw_req:: SWS_CM_EXT_90487_1
   :id: SWS_CM_EXT_90487_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

      
   For E2E-protected *Method* requests using profile P04m, *STD_MESSAGETYPE_REQUEST* (\ *0*\ ) shall be passed as argument *messageType* to *E2E_protect*.
   
   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_protect.
      :id: VC_SWS_CM_EXT_90487_1
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_protect.

.. sw_req:: SWS_CM_EXT_90487_2
   :id: SWS_CM_EXT_90487_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profiles P07m, P08m, or P44m, *STD_MESSAGETYPE_REQUEST* (\ *0*\ ) shall be passed as argument *messageType* to *E2E_protect*.

   .. note:: P07m, P08m and P44m are not supported

   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_protect.
      :id: VC_SWS_CM_EXT_90487_2
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_protect.
   
.. sw_req:: SWS_CM_EXT_90488_1
   :id: SWS_CM_EXT_90488_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

      
   For E2E-protected *Method* requests using profile P04m, *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageResult to E2E_protect.
      :id: VC_SWS_CM_EXT_90488_1
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageResult to E2E_protect.


.. sw_req:: SWS_CM_EXT_90488_2
   :id: SWS_CM_EXT_90488_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profiles P07m, P08m, or P44m, *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   .. note:: P07m, P08m and P44m are not supported

   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageResult to E2E_protect.
      :id: VC_SWS_CM_EXT_90488_2
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageResult to E2E_protect.
   
.. sw_req:: SWS_CM_EXT_10464_1
   :id: SWS_CM_EXT_10464_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* requests, the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   .. verify:: Check that methods have an e2e protection header which is placed after Return Code
      :id: VC_SWS_CM_EXT_10464_1
      
      Check the packet that have an e2e protection header which is placed after Return Code.
   

E2E checking the service method request (Server)
------------------------------------------------

.. sw_req:: SWS_CM_EXT_10466_1
   :id: SWS_CM_EXT_10466_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* requests, E2E checking shall be performed within the context of the message reception within the *ServiceSkeleton* if the *MethodCallProcessingMode* is set to *kEventSingleThread*.
   
   .. verify:: Check that E2E_Check is performed within the context of the message reception when MethodCallProcessingMode is set to kEventSingleThread
      :id: VC_SWS_CM_EXT_10466_1
      
      Check that E2E checking is performed on the same thread that is used in method's thread pool.
   
.. sw_req:: SWS_CM_EXT_10468_1
   :id: SWS_CM_EXT_10468_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* requests, E2E checking shall be performed within the context of *ProcessNextMethodCall* within the *ServiceSkeleton* if the *MethodCallProcessingMode* is set to *kPoll*.
   
   .. verify:: Check that E2E_Check is performed within the context of ProcessNextMethodCall() when MethodCallProcessingMode is set to kPoll
      :id: VC_SWS_CM_EXT_10468_1
      
      Check that E2E checking is performed on same thread id as *ProcessNextMethodCall*.
   
.. sw_req:: SWS_CM_EXT_10467_1
   :id: SWS_CM_EXT_10467_1
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
    In case a *MethodCallProcessingMode* of *kEvent* has been passed to the named constructor of the *ServiceSkeleton* for a service using e2e-protected methods (see [:need:`STK_CM_10436`] or [:need:`STK_CM_10435`]), an error code kWrongMethodCallProcessingMode shall be returned in the Result of the named constructor Create(). If logging is enabled, the error shall be logged.
   
   (`RS_CM_00402`_, `RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: Create() is not supported

   .. verify:: An error code kWrongMethodCallProcessingMode shall be returned when Create() is called on a skeleton with E2E methods configured using kEvent.
      :id: VC_SWS_CM_EXT_10467_1
      
      An error code kWrongMethodCallProcessingMode shall be returned when Create() is called on a skeleton with E2E methods configured using kEvent.

.. sw_req:: SWS_CM_EXT_10467_2
   :id: SWS_CM_EXT_10467_2
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_SERVICE_IF
   :securityrelevant: False
   
   During skeleton construction, if the passed method mode is *kEvent* and the service instance has E2E methods configured, an exception with a return code kWrongMethodCallProcessingMode is thrown.

   .. verify:: Skeleton construction with kEvent throws kWrongMethodCallProcessingMode when the service has E2E configured methods.
      :id: VC_SWS_CM_EXT_10467_2
      
      Skeleton construction with kEvent throws kWrongMethodCallProcessingMode when the service has E2E configured methods.
  

E2E checking of the payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Method* requests, in case serialized data are available the following steps are to be done:

.. sw_req:: SWS_CM_EXT_90459_1
   :id: SWS_CM_EXT_90459_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* request, the non-E2E-protected header (if any) of the *Method* request's serialized data shall be processed.
   
   .. verify:: Check that processing of request reception in skeleton processes the e2e-header of the serialized data
      :id: VC_SWS_CM_EXT_90459_1
      
      Check that the output of processing request is passed as arguments to the Method call.
   
.. sw_req:: SWS_CM_EXT_90480_1
   :id: SWS_CM_EXT_90480_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* request, *E2E_check()* shall be invoked on the protected serialized data (passed as argument *serializedData* to *E2E_check()*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   .. verify:: Check that processing of request reception in skeleton invokes E2E_Check with E2E dataID and the serialized data.
      :id: VC_SWS_CM_EXT_90480_1
      
      Check that processing of request reception in skeleton invokes E2E_Check with E2E dataID and the serialized data.
   
.. sw_req:: SWS_CM_EXT_90460_1
   :id: SWS_CM_EXT_90460_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For the given E2E-protected *Method* request, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_check()*\ ).
   
   
   
   .. note:: In implementation, dataID is not passed by an argument of E2E_check but passed by an argument of constructor of checker and stored in member variable of checker. Discussions are needed for ASIL-B.
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_EXT_90460_1
      
      End2EndMethodProtectionProps.dataId is used in the Implementation.
   
.. sw_req:: SWS_CM_EXT_90489_1
   :id: SWS_CM_EXT_90489_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profile P04m, a reference to a variable to store the *sourceID* to shall be passed as argument *sourceID* to *E2E_check*. *E2E_check* shall extract the E2E Source ID contained in the E2E protection header into this variable. This extracted *sourceID* shall be stored for later use during E2E protection of response payload (see [:need:`SWS_CM_EXT_90492`]).
   
   .. verify:: Verify that a reference for a variable to store sourceId is passed as argument to E2E_check and the variable is updated by E2E_check
      :id: VC_SWS_CM_EXT_90489_1
      
      Verify that a reference for a variable to store sourceId is passed as argument to E2E_check and the variable is updated by E2E_check.

.. sw_req:: SWS_CM_EXT_90489_2
   :id: SWS_CM_EXT_90489_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profiles P07m, P08m, or P44m, a reference to a variable to store the *sourceID* to shall be passed as argument *sourceID* to *E2E_check*. *E2E_check* shall extract the E2E Source ID contained in the E2E protection header into this variable. This extracted *sourceID* shall be stored for later use during E2E protection of response payload (see [:need:`SWS_CM_EXT_90492`]).
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: Verify that a reference for a variable to store sourceId is passed as argument to E2E_check and the variable is updated by E2E_check
      :id: VC_SWS_CM_EXT_90489_2
      
      Verify that a reference for a variable to store sourceId is passed as argument to E2E_check and the variable is updated by E2E_check.

.. sw_req:: SWS_CM_EXT_90490_1
   :id: SWS_CM_EXT_90490_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profile P04m, *STD_MESSAGETYPE_REQUEST* (\ *0*\ ) shall be passed as argument *messageType* to *E2E_check*.
    
   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_check in implementation
      :id: VC_SWS_CM_EXT_90490_1
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageResult to E2E_check.

.. sw_req:: SWS_CM_EXT_90490_2
   :id: SWS_CM_EXT_90490_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profiles P07m, P08m, or P44m, *STD_MESSAGETYPE_REQUEST* (\ *0*\ ) shall be passed as argument *messageType* to *E2E_check*.
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_check in implementation
      :id: VC_SWS_CM_EXT_90490_2
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageResult to E2E_check.

.. sw_req:: SWS_CM_EXT_90491_1
   :id: SWS_CM_EXT_90491_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profile P04m, *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_check*.
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check in implementation
      :id: VC_SWS_CM_EXT_90491_1
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.

.. sw_req:: SWS_CM_EXT_90491_2
   :id: SWS_CM_EXT_90491_2
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* requests using profiles P07m, P08m, or P44m, *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_check*.
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check in implementation
      :id: VC_SWS_CM_EXT_90491_2
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.

.. sw_req:: SWS_CM_EXT_90461
   :id: SWS_CM_EXT_90461
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In return, for the given E2E-protected *Method* request, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   (`RS_E2E_08541`_, `RS_E2E_08534`_)

   .. note:: The values contained in Result are stored the values of COM specifications (accrding to [:need:`SWS_CM_EXT_90426`] and [:need:`SWS_CM_EXT_90427`]) instead of the values of E2E ((accrding to [:need:`PRS_E2E_00322`]) specification.

   .. verify:: E2E_check provides a result that contains the elements SMState and ProfileCheckStatus
      :id: VC_SWS_CM_EXT_90461
      
      E2E_check provides a result that contains the elements SMState and ProfileCheckStatus   

.. sw_req:: SWS_CM_EXT_90462_1
   :id: SWS_CM_EXT_90462_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* request, the E2E protection header shall be removed from the serialized data.
   
   .. verify:: Check that the E2E protection header is removed from the serialized data
      :id: VC_SWS_CM_EXT_90462_1
      
      Check that the E2E protection header is removed from the serialized data when processing an E2E-protected Method request.
   

Deserializing the payload
^^^^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_EXT_90459_1`]) indicated a successful E2E check of the request message further processing of the request message shall take place.

.. sw_req:: SWS_CM_EXT_90463_1
   :id: SWS_CM_EXT_90463_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* request, the resulting serialized data shall be deserialized according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_EXT_10304_1`] in case of SOME/IP network binding), resulting in the deserialized *in* and *inout* arguments to the *Method* call.
   
   .. verify:: Check whether the arguments of Method match with the arguments of request
      :id: VC_SWS_CM_EXT_90463_1
      
      Check whether the arguments of Method match with the arguments of request.
   

E2E error notification
^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_EXT_90459_1`]) indicated a failed E2E check of the request message, the server application can get notified via an E2E error handler.

.. sw_req:: E2E Error Handler - Existence
   :id: SWS_CM_EXT_10470_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_SERVICE_DEPLOYMENT
   :securityrelevant: False
   
   The *ServiceSkeleton* shall provide a virtual *E2EErrorHandler* method with arguments for *errorCode*, *dataID*, and *messageCounter*. This *E2EErrorHandler* function shall have an empty implementation which may be overridden by the actual *ServiceSkeleton* implementation. The *E2EErrorHandler* implementation is not required to be reentrant.
   
   
   .. code-block:: 
      
      virtual void E2EErrorHandler(
          ara::com::e2e::E2EErrorCode errorCode,
          ara::com::e2e::DataID dataID,
          ara::com::e2e::MessageCounter messageCounter
          )
      {
      };.
   
   
   .. verify:: The ServiceSkeleton provides a virtual E2EErrorHandler method
      :id: VC_SWS_CM_EXT_10470_1
      
      The ServiceSkeleton provides a method with the same API as described in the requirement.
   
.. sw_req:: E2E Error Handler - Invocation
   :id: SWS_CM_EXT_90464
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   *E2EErrorHandler* shall be invoked from within a separate thread by the Communication Management software in case *E2E_check* reports an E2E error.

   .. note:: E2EErrorHandler is invoked from within the thread for processing Methods
   
   .. verify:: When E2E_check reports an E2E error, E2EErrorHandler is invoked from within a separate thread
      :id: VC_SWS_CM_EXT_90464
      
      Covered by code review.
   
.. sw_req:: E2E Error Handler - Invocation Arguments
   :id: SWS_CM_EXT_10471_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In case a new request message is available, *E2EErrorHandler* shall be called with the following arguments: *errorCode* shall be set to the *ProfileCheckStatus* obtained in [:need:`SWS_CM_EXT_90411`], *dataID* shall be set to :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_, and *messageCounter* shall be set to the E2E counter of the received request message.
   
   .. verify:: When a new request message is available and E2E_check fails, E2EErrorHandler is invoked with arguments (ProfileCheckStatus, End2EndMethodProtectionProps.dataId, E2E counter of request)
      :id: VC_SWS_CM_EXT_10471_1
      
      Check that E2EErrorHandler is invoked with arguments (ProfileCheckStatus, End2EndMethodProtectionProps.dataId, E2E counter of request) when a new request message is available and E2E_check fails.
   
.. sw_req:: E2E Error Handler - Invocation Arguments
   :id: SWS_CM_EXT_90465_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In case no new request message is available, *E2EErrorHandler* shall be called with the following arguments: *errorCode* shall be set to the *kNotAvailable*, *dataID* shall be set to *0*, and *messageCounter* shall be set *0*.
   
   .. verify:: In case no new request message is available, E2EErrorHandler is invoked with arguments (kNotAvailable, 0, 0)
      :id: VC_SWS_CM_EXT_90465_1
      
      Check that E2EErrorHandler is invoked with arguments (kNotAvailable, 0, 0) when no new request message is available.
   

E2E protection of the service method response (Server)
-------------------------------------------------------

.. sw_req:: E2E protect performed after successful E2E check
   :id: SWS_CM_EXT_90481_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method*\ s, E2E protection of the response message shall be performed after the execution of the service method (in case of a successful E2E check according to [:need:`SWS_CM_EXT_90480_1`]).
   
   .. verify:: In case of a successful E2E check, verify if the processing of request reception in skeleton performs E2E_Protect on the response message
      :id: VC_SWS_CM_EXT_90481_1
      
      Check that at processing of request reception in skeleton, E2E protection of the response message is performed after the execution of the service method in case the E2E check is successful.

.. sw_req:: E2E protect performed after unsuccessful E2E check
   :id: SWS_CM_EXT_90481_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method*\ s, E2E protection of the response message shall be performed after the execution of the E2E error handler (in case of a failed E2E check according to [:need:`SWS_CM_EXT_90480_1`]).

   .. note:: Error response is not supported
   
   .. verify:: In case of a failed E2E check, verify that processing of request reception in skeleton performs E2E_Protect on the error response afterwards
      :id: VC_SWS_CM_EXT_90481_2
      
      Check that at processing of request reception in skeleton, E2E protection of the error response is performed after the execution of the error handler.


Figure `Interaction of components during E2E protection of the Method response at the server side`_ shows an overview of the interaction of components involved during the E2E protection of the *Method* response at the server side.

.. _`Interaction of components during E2E protection of the Method response at the server side`:

.. figure:: img/E2E_Server_Response.png
   
   Interaction of components during E2E protection of the *Method* response at the server side
   

Serializing the E2E error response payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: E2E Error Response
   :id: SWS_CM_EXT_10472
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   In case *E2E_check* (according to [:need:`SWS_CM_EXT_90480_1`]) reported an E2E error, an error response message according to the used network binding (e.g., [:need:`SWS_CM_EXT_10312_1`] in case of SOME/IP) shall be sent to the client.

   .. note:: Error response is not supported
   
   .. verify:: The error response message is sent when E2E_check of request reports an E2E error.
      :id: VC_SWS_CM_EXT_10472
      
      Check the error response packet contained ErrorCode according to the rules of the respective network binding when E2E_check of request reports an E2E error.

.. sw_req:: Payload of the E2E Error Response
   :id: SWS_CM_EXT_90466
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   The payload of this error response message shall contain an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain*. The value of this *ara::core::ErrorCode* shall be set to the corresponding error value of *E2E_check* according to [:need:`SWS_CM_EXT_90421_1`]. The serialization of this error code and the potential adding of a protocol header shall take place according to the used network binding (e.g., according to [:need:`SWS_CM_EXT_10312_1`] and [:need:`SWS_CM_EXT_10428_1`] in case of SOME/IP).

   .. note:: Error response is not supported
   
   .. verify:: The error response message contains the serialized error code of e2e error domain. 
      :id: VC_SWS_CM_EXT_90466
      
      Check the error response packet contained ErrorCode according to the rules of the respective network binding when E2E_check of request reports an E2E error.


Serializing the response payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Payload of the Normal or Application Error Response
   :id: SWS_CM_EXT_90467_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method*\ s the *Method* *inout* and *out* arguments or the application error shall be serialized and a protocol header shall be potentially added according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_EXT_10312_1`] in case of SOME/IP network binding), resulting in the serialized data.
   
   .. verify:: Processing of request reception in skeleton shall serialize the data according to the agreed serialization protocol
      :id: VC_SWS_CM_EXT_90467_1
      
      Check the Normal and Application Error packet according to the rules of the respective network binding.
   
From E2E communication protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).


E2E protection of the response payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_EXT_90468_1
   :id: SWS_CM_EXT_90468_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* responses, *E2E_protect* shall be invoked on the to be protected serialized data (passed as argument *serializedData* to *E2E_protect*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   .. verify:: Check that E2E_Protect is invoked on the serialized data within the sending of response context in skeleton.
      :id: VC_SWS_CM_EXT_90468_1
      
      Check that, when the skeleton sends a response, the E2E_Protect method is invoked properly on the serialized data.
   
.. sw_req:: SWS_CM_EXT_90492_1
   :id: SWS_CM_EXT_90492_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profile P04m, the stored *sourceID* (which has been extracted according to [:need:`SWS_CM_EXT_90489_1`]) shall be passed as argument *sourceID* to *E2E_protect*.

   .. verify:: Verify that the sourceId value stored when request message is checked is passed as argument to E2E_protect
      :id: VC_SWS_CM_EXT_90492_1
      
      Verify that the sourceId value stored when request message is checked is passed as argument to E2E_protect.

.. sw_req:: SWS_CM_EXT_90492_2
   :id: SWS_CM_EXT_90492_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profiles P07m, P08m, or P44m, the stored *sourceID* (which has been extracted according to [:need:`SWS_CM_EXT_90489_1`]) shall shall be passed as argument *sourceID* to *E2E_protect*.
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: Verify that the sourceId value stored when request message is checked is passed as argument to E2E_protect
      :id: VC_SWS_CM_EXT_90492_2
      
      Verify that the sourceId value stored when request message is checked is passed as argument to E2E_protect.

.. sw_req:: SWS_CM_EXT_90493_1
   :id: SWS_CM_EXT_90493_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profile P04m, *STD_MESSAGETYPE_RESPONSE* (\ *1*\ ) shall be passed as argument *messageType* to *E2E_protect*.
   
   .. verify:: STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_protect.
      :id: VC_SWS_CM_EXT_90493_1
      
      Check that STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_protect.

.. sw_req:: SWS_CM_EXT_90493_2
   :id: SWS_CM_EXT_90493_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profiles P07m, P08m, or P44m, *STD_MESSAGETYPE_RESPONSE* (\ *1*\ ) shall be passed as argument *messageType* to *E2E_protect*.

   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_protect.
      :id: VC_SWS_CM_EXT_90493_2
      
      Check that STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_protect.
   
.. sw_req:: SWS_CM_EXT_90494_1
   :id: SWS_CM_EXT_90494_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profile P04m in case of a normal response (i.e., neither an application error response message nor an E2E error response message), *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
      :id: VC_SWS_CM_EXT_90494_1
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.

.. sw_req:: SWS_CM_EXT_90494_2
   :id: SWS_CM_EXT_90494_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profiles P07m, P08m, or P44m, in case of a normal response (i.e., neither an application error response message nor an E2E error response message), *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
      :id: VC_SWS_CM_EXT_90494_2
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
  
.. sw_req:: SWS_CM_EXT_90469_1
   :id: SWS_CM_EXT_90469_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* responses, the E2E counter contained in the corresponding *Method* request shall be used as E2E counter in the call to *E2E_protect*.
   
   .. verify:: The counter value which is contained in method request is used for protection of method response
      :id: VC_SWS_CM_EXT_90469_1
      
      Check that the counter value which is contained in method request is used for protection of method response.
   
**Note:** The *Method* response carries the same *dataID* and E2E counter as the corresponding *Method* request to simplify the multiple client scenarios and allow the client to monitor the E2E counter.

.. sw_req:: SWS_CM_EXT_90470_1
   :id: SWS_CM_EXT_90470_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* responses, the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   .. verify:: Check that methods have an e2e protection header which is placed after Return Code
      :id: VC_SWS_CM_EXT_90470_1
      
      Check the packet that have an e2e protection header which is placed after Return Code.
   

E2E checking the service method response (Client)
-------------------------------------------------

.. sw_req:: SWS_CM_EXT_10469
   :id: SWS_CM_EXT_10469
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For E2E-protected *Method* responses, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to the protector constructor. The *dataID* shall be a member of the protector class.
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_EXT_10469
      
      End2EndMethodProtectionProps.dataId is used in the Implementation and initialized using the protectors constructor. After the construction, the dataID member value is equal to the passed argument of the constructor.
   
**Note:** This is the same *dataID* that has been contained in the corresponding *Method* request.

.. sw_req:: SWS_CM_EXT_90471_1
   :id: SWS_CM_EXT_90471_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* responses, E2E checking shall be performed within the context of the message reception within the *ServiceProxy*.
   
   .. verify:: Check that the message reception within the ServiceProxy performs E2E_Check for e2e methods
      :id: VC_SWS_CM_EXT_90471_1
      
      On Response reception, check that E2E_Check is called on received data for e2e protected methods
   
Figure `Interaction of components during E2E checking of the Method response at the client side`_ shows an overview of the interaction of components involved during the E2E checking of the *Method* response at the client side.

.. _`Interaction of components during E2E checking of the Method response at the client side`:

.. figure:: img/E2E_Client_Response.png
   
   Interaction of components during E2E checking of the *Method* response at the client side
   

.. _chap_3a_E2E_cheing_of_the_payoad__d7bf5007:

E2E checking of the payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Method* responses, in case serialized data are available the following steps are to be done:

.. sw_req:: SWS_CM_EXT_90472_1
   :id: SWS_CM_EXT_90472_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* normal response, the non-E2E-protected header (if any) of the *Method* response's serialized data shall be processed.
   
   .. verify:: Check that the processing of normal response reception in proxy processes the non-e2e-header of the serialized data
      :id: VC_SWS_CM_EXT_90472_1
      
      Check that the *Method* response *Future* contains the deserialized value from the data without the E2E header.
   
.. sw_req:: SWS_CM_EXT_90472_2
   :id: SWS_CM_EXT_90472_2
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* application error response, the non-E2E-protected header (if any) of the *Method* response's serialized data shall be processed.
   
   .. verify:: Check that the processing of application error response reception in proxy processes the non-e2e-header of the serialized data
      :id: VC_SWS_CM_EXT_90472_2
      
      Check that the *Method* response *Future* contains the deserialized application error from the data without the E2E header.

.. sw_req:: SWS_CM_EXT_90472_3
   :id: SWS_CM_EXT_90472_3
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* error response except for application error, the non-E2E-protected header (if any) of the *Method* response's serialized data shall be processed.
   
   .. verify:: Check that the processing of error response except for application error reception in proxy processes the non-e2e-header of the serialized data
      :id: VC_SWS_CM_EXT_90472_3
      
      Check that the *Method* response *Future* contains the deserialized error from the data without the E2E header.

.. sw_req:: SWS_CM_EXT_90473_1
   :id: SWS_CM_EXT_90473_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* response, *E2E_check()* shall be invoked on the protected serialized data (passed as argument *serializedData* to *E2E_check()*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   
   
   .. note:: We pass the protected serialized data -which includes the E2E header- to the e2e check().

   .. verify:: Check that E2E_Check is invoked on the protected serialized data
      :id: VC_SWS_CM_EXT_90473_1
      
      On Response reception, check that E2E_Check is invoked on the protected serialized data.
   
.. sw_req:: SWS_CM_EXT_90474_1
   :id: SWS_CM_EXT_90474_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For the given E2E-protected *Method* response, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_check()*\ ).
   
   
   
   .. note:: In implementation, dataID is not passed by an argument of E2E_check but passed by an argument of constructor of checker and stored in member variable of checker. Discussions are needed for ASIL-B.
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_EXT_90474_1
      
      End2EndMethodProtectionProps.dataId is used in the Implementation.
   
.. sw_req:: SWS_CM_EXT_10465_1
   :id: SWS_CM_EXT_10465_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For E2E-protected *Method* response, the response message shall carry the same E2E counter value as the request message. In case the E2E counter is different, the response message shall be discarded (without any further processing).
   
   .. verify:: If E2E counter of the request and response does match, the response payload shall not be processed and ara::com::e2e::E2EErrorDomain::kWrongSequence is returned to the user.
      :id: VC_SWS_CM_EXT_10465_1
      
      Check that Future result .HasValue() returns true in case the counters are the same. Check that Future result .HasValue() returns false and .Error() returns ara::com::e2e::E2EErrorDomain::kWrongSequence, in case the counters are not the same.
   
**Implementation Hint:** The E2E counter can be extracted from the resulting state of the *E2E_Protect()*/*E2E_Check()* function.

.. sw_req:: SWS_CM_EXT_90496_1
   :id: SWS_CM_EXT_90496_1
   :status: rejected
   :reject_reason: Since the same sourceID is used for a client's responses, it was decided to pass the variable as part of the E2E Checker constructor.
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as argument *sourceID* to *E2E_check*.

.. sw_req:: SWS_CM_EXT_90496_2
   :id: SWS_CM_EXT_90496_2
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profile P04m the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as part of the *ProfileXXm_Checker* constructor.
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is used in the Implementation
      :id: VC_SWS_CM_EXT_90496_2
      
      End2EndMethodProtectionProps.sourceId is used in the Implementation.

.. sw_req:: SWS_CM_EXT_90496_3
   :id: SWS_CM_EXT_90496_3
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profiles P07m, P08m, or P44m the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as part of the *ProfileXXm_Checker* constructor.
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is used in the Implementation
      :id: VC_SWS_CM_EXT_90496_3
      
      End2EndMethodProtectionProps.sourceId is used in the Implementation.
   
.. sw_req:: SWS_CM_EXT_90497_1
   :id: SWS_CM_EXT_90497_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profile P04m, *STD_MESSAGETYPE_RESPONSE* (\ *1*\ ) shall be passed as argument *messageType* to *E2E_check*.
   
   .. verify:: STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_check.
      :id: VC_SWS_CM_EXT_90497_1
      
      Check that STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_check.

.. sw_req:: SWS_CM_EXT_90497_2
   :id: SWS_CM_EXT_90497_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profiles P07m, P08m, or P44m, *STD_MESSAGETYPE_RESPONSE* (\ *1*\ ) shall be passed as argument *messageType* to *E2E_check*.

   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_check.
      :id: VC_SWS_CM_EXT_90497_2
      
      Check that STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_check.

.. sw_req:: SWS_CM_EXT_90498_1
   :id: SWS_CM_EXT_90498_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profile P04m, in case of a normal response (i.e., neither an application error response message nor an E2E error response message), *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_check*.
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.
      :id: VC_SWS_CM_EXT_90498_1
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.

.. sw_req:: SWS_CM_EXT_90498_2
   :id: SWS_CM_EXT_90498_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For E2E-protected *Method* responses using profiles P07m, P08m, or P44m, in case of a normal response (i.e., neither an application error response message nor an E2E error response message), *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_check*.
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.
      :id: VC_SWS_CM_EXT_90498_2
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.      

.. sw_req:: SWS_CM_EXT_90478
   :id: SWS_CM_EXT_90478
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In return, for the given E2E-protected *Method* response, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   (`RS_E2E_08541`_, `RS_E2E_08534`_)

   .. note:: The values contained in Result are stored the values of COM specifications (accrding to [:need:`SWS_CM_EXT_90426`] and [:need:`SWS_CM_EXT_90427`]) instead of the values of E2E ((accrding to [:need:`PRS_E2E_00322`]) specification.

   .. verify:: E2E_check provides a result that contains the elements SMState and ProfileCheckStatus
      :id: VC_SWS_CM_EXT_90478
      
      E2E_check provides a result that contains the elements SMState and ProfileCheckStatus  

.. sw_req:: SWS_CM_EXT_90482_1
   :id: SWS_CM_EXT_90482_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   The global *SMState* within its specific *Method* class of a specific *ServiceProxy* class shall be updated/overwritten with the element *SMState* of the *Result* provided by *E2E_check* according to [:need:`STK_CM_90478`].
   
   .. verify:: The global SMState within Method class of  ServiceProxy is updated with SMState resulted by E2E_check
      :id: VC_SWS_CM_EXT_90482_1
      
      The global SMState within Method class of  ServiceProxy is updated with SMState resulted by E2E_check
   
.. sw_req:: SWS_CM_EXT_90475_1
   :id: SWS_CM_EXT_90475_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* response, the E2E protection header shall be removed from the serialized data.
   
   .. verify:: Check that in implementation the E2E protection header is removed from the serialized data
      :id: VC_SWS_CM_EXT_90475_1
      
      Covered by code review.
   

Deserializing the payload
^^^^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_EXT_90473_1`]) indicated a successful E2E check of the response message, further processing of the response message shall take place.

.. sw_req:: SWS_CM_EXT_90476_1
   :id: SWS_CM_EXT_90476_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   For the given E2E-protected *Method* response, the resulting serialized data shall be deserialized according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_EXT_10316_1`] and [:need:`SWS_CM_EXT_10429_1`] in case of SOME/IP network binding), resulting in the deserialized *inout* and *out* arguments to the *Method* call or in the deserialized application error.
   
   .. verify:: Check that processing of response reception in proxy provides a data from deserializing data
      :id: VC_SWS_CM_EXT_90476_1
      
      Check that processing of response reception in proxy provides a data from deserializing data

.. sw_req:: E2E Normal Response Message
   :id: SWS_CM_EXT_90477_1
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* response, the result shall yield an *ara::core::Result* containing the expected output of the server operation in case of absence of any error.

   .. verify:: When E2E_check is successful, the response should contain the expected output.
      :id: VC_SWS_CM_EXT_90477_1
      
      Check that the Future of the *Method* response contains the expected output of the server operation when E2E_check is successful.

.. sw_req:: Handling the E2E Error Normal Response
   :id: SWS_CM_EXT_10473_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   Handling of an E2E error normal response message (sent due to a detected E2E error in request according to [:need:`SWS_CM_EXT_10472`]) shall be done in the same way as the reception and the handling of any other error response message according to the used network binding (e.g., according to [:need:`SWS_CM_EXT_10429_1`] in case of SOME/IP network binding).
   
   .. verify:: E2E error response message is processed in the same way as any other error response.
      :id: VC_SWS_CM_EXT_10473_1
      
      Check the contents of Future when E2E error response message is received.

.. sw_req:: Handling the E2E Error Response of Application Error 
   :id: SWS_CM_EXT_10473_2
   :status: accepted
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   Handling of an E2E error response message for Application Error (sent due to a detected E2E error in request according to [:need:`SWS_CM_EXT_10472`]) shall be done in the same way as the reception and the handling of any other error response message according to the used network binding (e.g., according to [:need:`SWS_CM_EXT_10429_1`] in case of SOME/IP network binding).

   .. verify:: E2E error response message is processed in the same way as any other error response.
      :id: VC_SWS_CM_EXT_10473_2
      
      Check the contents of Future when E2E error response message is received.   

.. sw_req:: Handling the E2E Error Response except for Application Error
   :id: SWS_CM_EXT_10473_3
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   Handling of an E2E error error response message except for Application Error (sent due to a detected E2E error in request according to [:need:`SWS_CM_EXT_10472`]) shall be done in the same way as the reception and the handling of any other error response message according to the used network binding (e.g., according to [:need:`SWS_CM_EXT_10429_1`] in case of SOME/IP network binding).
   
   .. note:: Error response is not supported
   
   .. verify:: E2E error response message is processed in the same way as any other error response.
      :id: VC_SWS_CM_EXT_10473_3
      
      Check the contents of Future when E2E error response message is received.       

E2E error notification
^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_EXT_90473_1`]) indicated a failed E2E check of the response message, the client application shall get notified in the following way:

.. sw_req:: E2E error Return Code in case of Application Error Response
   :id: SWS_CM_EXT_90477_2
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* error response for Application Error in case of failed E2E check an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* with *value* set to *ProfileCheckStatus* obtained in [:need:`STK_CM_90478`] shall be constructed according to [:need:`SWS_CM_EXT_90421_1`]. This *ara::core::ErrorCode* shall be passed as argument in a call to *SetError()* on the *Promise*.
   
   .. verify:: When E2E_check reports an E2E error, ara::core::ErrorCode of ara::com::e2e::E2EErrorDomainbased on ProfileCheckStatus is passed to SetError
      :id: VC_SWS_CM_EXT_90477_2
      
      Check the contents of Future when E2E_check reports an E2E error.
   
The handling of Application Error response (according to [:need:`SWS_CM_EXT_90476_1`]) and the explicit notification of E2E errors detected in the response message (according to [:need:`SWS_CM_EXT_90477_2`]) will yield an *ara::core::Result* containing either

- an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* and the *value* set to the *ProfileCheckStatus* of the *Result* of the *E2E_check* call at the client side in case an E2E error was detected in the response message at the client side

.. sw_req:: E2E error Return Code in case of Error Response except for Application Error
   :id: SWS_CM_EXT_90477_3
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* error response except for Application Error in case of failed E2E check an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* with *value* set to *ProfileCheckStatus* obtained in [:need:`STK_CM_90478`] shall be constructed according to [:need:`SWS_CM_EXT_90421_1`]. This *ara::core::ErrorCode* shall be passed as argument in a call to *SetError()* on the *Promise*.
   
   .. note:: Error response is not supported
   
   .. verify:: When E2E_check reports an E2E error, ara::core::ErrorCode of ara::com::e2e::E2EErrorDomainbased on ProfileCheckStatus is passed to SetError
      :id: VC_SWS_CM_EXT_90477_3
      
      Check the contents of Future when E2E_check reports an E2E error.
   
The handling of except for normal response and Application Error response (according to [:need:`SWS_CM_EXT_90476_1`]) combined with the handling of E2E error responses (according to [:need:`SWS_CM_EXT_10473_1`]) and the explicit notification of E2E errors detected in the response message (according to [:need:`SWS_CM_EXT_90477_3`]) will yield an *ara::core::Result* containing either

- an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* and the *value* set to the *ProfileCheckStatus* of the *Result* of the *E2E_check* call at the server side in case an E2E error was detected in the request message at the server side and no E2E error was detected in the response message at the client side
- an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* and the *value* set to the *ProfileCheckStatus* of the *Result* of the *E2E_check* call at the client side in case an E2E error was detected in the response message at the client side

.. sw_req:: E2E error Return Code in case of Normal Response
   :id: SWS_CM_EXT_90477_4
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING_PIPC
   :securityrelevant: False
   
   For the given E2E-protected *Method* normal response in case of failed E2E check an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* with *value* set to *ProfileCheckStatus* obtained in [:need:`STK_CM_90478`] shall be constructed according to [:need:`SWS_CM_EXT_90421_1`]. This *ara::core::ErrorCode* shall be passed as argument in a call to *SetError()* on the *Promise*.
   
   .. verify:: When E2E_check reports an E2E error, ara::core::ErrorCode of ara::com::e2e::E2EErrorDomainbased on ProfileCheckStatus is passed to SetError
      :id: VC_SWS_CM_EXT_90477_4
      
      Check the contents of Future when E2E_check reports an E2E error.
   
The handling of normal response (according to [:need:`SWS_CM_EXT_90476_1`]) and the explicit notification of E2E errors detected in the response message (according to [:need:`SWS_CM_EXT_90477_4`]) will yield an *ara::core::Result* containing either

- the correct output of the server operation in case of absence of any error
- an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* and the *value* set to the *ProfileCheckStatus* of the *Result* of the *E2E_check* call at the client side in case an E2E error was detected in the response message at the client side

.. sw_req:: SWS_CM_EXT_90483_1
   :id: SWS_CM_EXT_90483_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_ARA_COM
   :securityrelevant: False
   
   A *GetE2EStateMachineState* method shall be provided for each *Method* class of a specific *ServiceProxy* class.
   
   .. verify:: The class *ProxyMethod* provides a GetE2EStateMachineState method
      :id: VC_SWS_CM_EXT_90483_1
      
      The front-end class for non-FireAndForget Proxy Methods *ProxyMethod* provides the method GetE2EStateMachineState.

   
.. sw_req:: SWS_CM_EXT_90484_1
   :id: SWS_CM_EXT_90484_1
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   The *GetE2EStateMachineState* method shall provide access to the global *SMState* of the specific *Method* class, which was determined by the last run of *E2E_check* function invoked during the last reception of the *Method* response (see [:need:`SWS_CM_EXT_90482_1`]).
   
   .. verify:: GetE2EStateMachineState method returns the global SMState of the specific Method class
      :id: VC_SWS_CM_EXT_90484_1
      
      GetE2EStateMachineState method returns the global SMState of the specific Method class
   

.. code-block:: 
   
   ara::com::e2e::SMState GetE2EStateMachineState() const noexcept;
   
