End-to-end communication protection for Methods
===============================================

This section specifies the integration of E2E communication protection in *ara::com* for the processing of *Methods*\ s. This includes E2E communication protection for a *Method*'s request as well as E2E communication protection for any kind of *Method*'s response (i.e., normal or error response).

.. sw_req:: SWS_CM_10460
   :id: SWS_CM_10460
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   An E2E-protected *Method* shall have its options configured in :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>` and :ref:`E2EProfileConfiguration<ARMetaClass_E2EProfileConfiguration>`.
   
   (`RS_CM_00400`_, `RS_E2E_08540`_)
   
   .. verify:: Configured protection options are used.
      :id: VC_SWS_CM_10460
      
      Configured protection options are used.
   
.. sw_req:: SWS_CM_90485
   :id: SWS_CM_90485
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   The E2E functions mentioned in this section using the name *E2E_protect* and *E2E_check* shall meet the requirements on E2E protection as defined in `DOC_RS_2d_RSE2E`_ and comply with the E2E protection protocol specification of `DOC_PRS_2d_E2EProtocol`_ (especially [PRS_E2E_00828]).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_, `RS_CM_00223`_)

   .. note:: The following are not yet supported:

      - PRS_E2E_00828(for method) is not implemented correctly. (API parameters are not matching to PRSs).

   .. verify:: Design review.
      :id: VC_SWS_CM_90485
      
      Design review.
   
For each specific *Method* class ([:need:`SWS_CM_00196`]) belonging to a specific *ServiceProxy* class and for each provided method (see [:need:`SWS_CM_00191`]) belonging to a specific *ServiceSkeleton* class the E2E *dataID* - based on, e.g., a combination of Service ID, Service Instance ID and Method ID - is available.

Within the scope of this section a failed E2E check is an invocation of *E2E_check* returning an *e2eStatus* of either *REPEATED*, *WRONGSEQUENCE*, *NOTAVAILABLE*, or *NONEWDATA*. A successful E2E check is an invocation of *E2E_check* returning an *e2eStatus* different from *REPEATED*, *WRONGSEQUENCE*, *NOTAVAILABLE*, and *NONEWDATA*.


.. _chap_3a_E2EForMethodsLimitations:

Limitations
-----------

The specified E2E communication protection for *method*\ s is limited.

- The processing mode kEvent (concurrent threads) is not supported for E2E protected methods.
- :ref:`EndToEndTransformationComSpecProps<ARMetaClass_EndToEndTransformationComSpecProps>` are not supported.

General limitations regarding E2E protection and the detectable failure modes are described in `DOC_PRS_2d_E2EProtocol`_.

The values of the following E2E parameters are defined as fixed by the standard and shall not be changed. See [PRS_E2E_00324] of `DOC_PRS_2d_E2EProtocol`_:

- `EndToEndTransformationDescription.counterOffset`_
- `EndToEndTransformationDescription.crcOffset`_
- `EndToEndTransformationDescription.dataIdNibbleOffset`_

The value of following E2E parameters shall be set to the default values specified by [PRS_E2E_00324] of `DOC_PRS_2d_E2EProtocol`_:

- `EndToEndTransformationDescription.offset`_

The value of *dataIdMode* for *Method*\ s and the getters and setters of *Field*\ s shall be set according to the dataIdMode of the :ref:`E2EProfileConfiguration<ARMetaClass_E2EProfileConfiguration>` which is referenced (in role `End2EndMethodProtectionProps.e2eProfileConfiguration`_\ ) by the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`.\ `AdaptivePlatformServiceInstance.e2eMethodProtectionProps`_ which reference (in role `End2EndMethodProtectionProps.method`_\ ) the :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>` of the particular *Method* or the *Field* getter/setter.


E2E protection of the service method request (Client)
-----------------------------------------------------

.. sw_req:: SWS_CM_10462
   :id: SWS_CM_10462
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method*\ s, E2E protection of the request message shall be performed within the context of the *operator()* of the *Method* class (see [:need:`SWS_CM_00196`]) of the respective service method.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Calling operator() performs E2E_Protect for e2e protected methods
      :id: VC_SWS_CM_10462
      
      Call method's operator() and expect its protect() to be called once.
   
Figure `Interaction of components during E2E protection of the Method request at the client side`_ shows an overview of the interaction of components involved during the E2E protection of the *Method* request at the client side.

.. _`Interaction of components during E2E protection of the Method request at the client side`:

.. figure:: img/E2E_Client_Request.png
   
   Interaction of components during E2E protection of the *Method* request at the client side
   

Serializing the payload
^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_90458
   :id: SWS_CM_90458
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests, *operator()* shall serialize the *Method*'s *in* and *inout* arguments and potentially add a protocol header according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_10301`] in case of SOME/IP network binding), resulting in the serialized data.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: PRS_E2E_USE_00741 notes that the E2E CRC is calculated over only payload in the serialized SOME/IP message
   
   .. verify:: Operator() shall serialize the data according to the agreed serialization protocol
      :id: VC_SWS_CM_90458
      
      Operator() shall serialize the data according to the agreed serialization protocol
   
From E2E protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).


E2E protection of the payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_90479
   :id: SWS_CM_90479
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests, *E2E_protect* shall be invoked on the to be protected serialized data (passed as argument *serializedData* to *E2E_protect*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that E2E_Protect is invoked on the serialized data.
      :id: VC_SWS_CM_90479
      
      Call method's operator() and expect its protect() to be invoked once on the to-be-protected serialized data.
   
.. sw_req:: SWS_CM_10463
   :id: SWS_CM_10463
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   For E2E-protected *Method* requests, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: In implementation, dataID is not passed by an argument of E2E_protect but passed by an argument of constructor of protector and stored in member variable of protector
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_10463
      
      End2EndMethodProtectionProps.dataId is used in the Implementation.
   
.. sw_req:: SWS_CM_90486
   :id: SWS_CM_90486
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   For E2E-protected *Method* requests using profiles P04m, P07m, P08m, or P44m, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as argument *sourceID* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: In implementation, sourceID is not passed by an argument of E2E_protect but passed by an argument of constructor of protector and stored in member variable of protector
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is used in the Implementation
      :id: VC_SWS_CM_90486
      
      End2EndMethodProtectionProps.sourceId is used in the Implementation.
   
.. sw_req:: SWS_CM_90487
   :id: SWS_CM_90487
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests using profiles P04m, P07m, P08m, or P44m, *STD_MESSAGETYPE_REQUEST* (\ *0*\ ) shall be passed as argument *messageType* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_protect.
      :id: VC_SWS_CM_90487
      
      Check that STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_protect.
   
.. sw_req:: SWS_CM_90488
   :id: SWS_CM_90488
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests using profiles P04m, P07m, P08m, or P44m, *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
      :id: VC_SWS_CM_90488
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
   
.. sw_req:: SWS_CM_10464
   :id: SWS_CM_10464
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests, the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that methods have an e2e protection header which is placed after Return Code
      :id: VC_SWS_CM_10464
      
      Check the packet that have an e2e protection header which is placed after Return Code.
   

E2E checking the service method request (Server)
------------------------------------------------

.. sw_req:: SWS_CM_10466
   :id: SWS_CM_10466
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests, E2E checking shall be performed within the context of the message reception within the *ServiceSkeleton* if the *MethodCallProcessingMode* is set to *kEventSingleThread*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that E2E_Check is performed within the context of the message reception when MethodCallProcessingMode is set to kEventSingleThread
      :id: VC_SWS_CM_10466
      
      Check that E2E checking is performed on the same thread that is used in method's thread pool.
   
.. sw_req:: SWS_CM_10468
   :id: SWS_CM_10468
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests, E2E checking shall be performed within the context of *ProcessNextMethodCall* within the *ServiceSkeleton* if the *MethodCallProcessingMode* is set to *kPoll*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that E2E_Check is performed within the context of ProcessNextMethodCall() when MethodCallProcessingMode is set to kPoll
      :id: VC_SWS_CM_10468
      
      Check that E2E checking is performed on same thread id as *ProcessNextMethodCall*.
   
.. sw_req:: SWS_CM_10467
   :id: SWS_CM_10467
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   In case a *MethodCallProcessingMode* of *kEvent* has been passed to the named constructor of the *ServiceSkeleton* for a service using e2e-protected methods (see [:need:`SWS_CM_10436`] or [:need:`SWS_CM_10435`]), an error code kWrongMethodCallProcessingMode shall be returned in the Result of the named constructor Create(). If logging is enabled, the error shall be logged.
   
   (`RS_CM_00402`_, `RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: Create() is not supported
   .. note:: In implementation, in case a MethodCallProcessingMode of kEvent has been passed to the normal constructor of the ServiceSkeleton for a service using e2e-protected methods, it throws exception with the value ara::com::ComErrc::kWrongMethodCallProcessingMode
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10467
      
      <Verification criteria text>
   
**Note:** A *MethodCallProcessingMode* set to *kEvent* is not supported for E2E-protected *Method*\ s.

Figures `Interaction of components during E2E checking of the Method request at the server side - polling`_ and `Interaction of components during E2E checking of the Method request at the server side - event driven`_ show an overview of the interaction of components involved during the E2E checking of the *Method* request at the server side.

.. _`Interaction of components during E2E checking of the Method request at the server side - polling`:

.. figure:: img/E2E_Server_Request_kPoll.png
   
   Interaction of components during E2E checking of the *Method* request at the server side - polling
   
.. _`Interaction of components during E2E checking of the Method request at the server side - event driven`:

.. figure:: img/E2E_Server_Request_kSingleThread.png
   
   Interaction of components during E2E checking of the *Method* request at the server side - event driven
   

.. _chap_3a_E2Emethodresponseclientcheckingpayload:

E2E checking of the payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Method* requests, in case serialized data are available the following steps are to be done:

.. sw_req:: SWS_CM_90459
   :id: SWS_CM_90459
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* request, the non-E2E-protected header (if any) of the *Method* request's serialized data shall be processed.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that processing of request reception in skeleton processes the e2e-header of the serialized data
      :id: VC_SWS_CM_90459
      
      Check that the output of processing request is passed as arguments to the Method call.
   
.. sw_req:: SWS_CM_90480
   :id: SWS_CM_90480
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* request, *E2E_check()* shall be invoked on the protected serialized data (passed as argument *serializedData* to *E2E_check()*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that processing of request reception in skeleton invokes E2E_Check with E2E dataID and the serialized data.
      :id: VC_SWS_CM_90480
      
      Check that processing of request reception in skeleton invokes E2E_Check with E2E dataID and the serialized data.
   
.. sw_req:: SWS_CM_90460
   :id: SWS_CM_90460
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   For the given E2E-protected *Method* request, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_check()*\ ).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: In implementation, dataID is not passed by an argument of E2E_check but passed by an argument of constructor of checker and stored in member variable of checker
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_90460
      
      End2EndMethodProtectionProps.dataId is used in the Implementation.
   
.. sw_req:: SWS_CM_90489
   :id: SWS_CM_90489
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests using profiles P04m, P07m, P08m, or P44m, a reference to a variable to store the *sourceID* to shall be passed as argument *sourceID* to *E2E_check*. *E2E_check* shall extract the E2E Source ID contained in the E2E protection header into this variable. This extracted *sourceID* shall be stored for later use during E2E protection of response payload (see [:need:`SWS_CM_90492`]).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: Verify that a reference for a variable to store sourceId is passed as argument to E2E_check and the variable is updated by E2E_check
      :id: VC_SWS_CM_90489
      
      Verify that a reference for a variable to store sourceId is passed as argument to E2E_check and the variable is updated by E2E_check.
   
.. sw_req:: SWS_CM_90490
   :id: SWS_CM_90490
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests using profiles P04m, P07m, P08m, or P44m, *STD_MESSAGETYPE_REQUEST* (\ *0*\ ) shall be passed as argument *messageType* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   .. note:: We regard "E2E_protect" in requirement description as "E2E_check"
   
   .. verify:: STD_MESSAGETYPE_REQUEST (0) is passed as argument messageType to E2E_check in implementation
      :id: VC_SWS_CM_90490
      
      Covered by code review.
   
.. sw_req:: SWS_CM_90491
   :id: SWS_CM_90491
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* requests using profiles P04m, P07m, P08m, or P44m, *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   .. note:: We regard "E2E_protect" in requirement description as "E2E_check"
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check in implementation
      :id: VC_SWS_CM_90491
      
      Covered by code review.
   
.. sw_req:: SWS_CM_90461
   :id: SWS_CM_90461
   :status: rejected
   :reject_reason: In this context E2E_check is called internally by the middleware implementer, the exact definition of the return type is invisible to the user.
   :safety_level: QM
   
   In return, for the given E2E-protected *Method* request, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   (`RS_E2E_08541`_, `RS_E2E_08534`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_90461

      Not relevant, as rejected.
   
.. sw_req:: SWS_CM_90462
   :id: SWS_CM_90462
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* request, the E2E protection header shall be removed from the serialized data.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that the E2E protection header is removed from the serialized data
      :id: VC_SWS_CM_90462
      
      Check that the E2E protection header is removed from the serialized data when processing an E2E-protected Method request.
   

.. _chap_3a_Desing_the_payoad__abf816c4:

Deserializing the payload
^^^^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_90459`]) indicated a successful E2E check of the request message further processing of the request message shall take place.

.. sw_req:: SWS_CM_90463
   :id: SWS_CM_90463
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* request, the resulting serialized data shall be deserialized according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_10304`] in case of SOME/IP network binding), resulting in the deserialized *in* and *inout* arguments to the *Method* call.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check whether the arguments of Method match with the arguments of request
      :id: VC_SWS_CM_90463
      
      Check whether the arguments of Method match with the arguments of request.
   

.. _chap_3a_E2Emethodrequestservererrornotification:

E2E error notification
^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_90459`]) indicated a failed E2E check of the request message, the server application can get notified via an E2E error handler.

.. sw_req:: E2E Error Handler - Existence
   :id: SWS_CM_10470
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_SERVICE_DEPLOYMENT
   
   The *ServiceSkeleton* shall provide a virtual *E2EErrorHandler* method with arguments for *errorCode*, *dataID*, and *messageCounter*. This *E2EErrorHandler* function shall have an empty implementation which may be overridden by the actual *ServiceSkeleton* implementation. The *E2EErrorHandler* implementation is not required to be reentrant.
   
   
   .. code-block:: 
      
      virtual void E2EErrorHandler(
          ara::com::e2e::E2EErrorCode errorCode,
          ara::com::e2e::DataID dataID,
          ara::com::e2e::MessageCounter messageCounter
          )
      {
      };
      
   (`RS_CM_00401`_, `RS_CM_00402`_)
   
   .. verify:: The ServiceSkeleton provides a virtual E2EErrorHandler method
      :id: VC_SWS_CM_10470
      
      The ServiceSkeleton provides a method with the same API as described in the requirement.
   
.. sw_req:: E2E Error Handler - Invocation
   :id: SWS_CM_90464
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   *E2EErrorHandler* shall be invoked from within a separate thread by the Communication Management software in case *E2E_check* reports an E2E error.
   
   (`RS_CM_00401`_, `RS_CM_00402`_)
   
   .. note:: E2EErrorHandler is invoked from within the thread for processing Methods
   
   .. verify:: When E2E_check reports an E2E error, E2EErrorHandler is invoked from within a separate thread
      :id: VC_SWS_CM_90464
      
      Covered by code review.
   
.. sw_req:: E2E Error Handler - Invocation Arguments
   :id: SWS_CM_10471
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   In case a new request message is available, *E2EErrorHandler* shall be called with the following arguments: *errorCode* shall be set to the *ProfileCheckStatus* obtained in [:need:`SWS_CM_90411`], *dataID* shall be set to :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_, and *messageCounter* shall be set to the E2E counter of the received request message.
   
   (`RS_CM_00223`_, `RS_CM_00401`_, `RS_CM_00402`_)
   
   .. verify:: When a new request message is available and E2E_check fails, E2EErrorHandler is invoked with arguments (ProfileCheckStatus, End2EndMethodProtectionProps.dataId, E2E counter of request)
      :id: VC_SWS_CM_10471
      
      Check that E2EErrorHandler is invoked with arguments (ProfileCheckStatus, End2EndMethodProtectionProps.dataId, E2E counter of request) when a new request message is available and E2E_check fails.
   
.. sw_req:: E2E Error Handler - Invocation Arguments
   :id: SWS_CM_90465
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   In case no new request message is available, *E2EErrorHandler* shall be called with the following arguments: *errorCode* shall be set to the *kNotAvailable*, *dataID* shall be set to *0*, and *messageCounter* shall be set *0*.
   
   (`RS_CM_00401`_, `RS_CM_00402`_)
   
   .. verify:: In case no new request message is available, E2EErrorHandler is invoked with arguments (kNotAvailable, 0, 0)
      :id: VC_SWS_CM_90465
      
      Check that E2EErrorHandler is invoked with arguments (kNotAvailable, 0, 0) when no new request message is available.
   

E2E protection of the service method response (Server))
-------------------------------------------------------

.. sw_req:: SWS_CM_90481
   :id: SWS_CM_90481
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method*\ s, E2E protection of the response message shall be performed after the execution of the service method (in case of a successful E2E check according to [:need:`SWS_CM_90480`]) or after the execution of the E2E error handler (in case of a failed E2E check according to [:need:`SWS_CM_90480`]).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: About the case that E2E_check succeed it is implemented and tested
   .. note:: Error response is not supported
   
   .. verify:: Check that processing of request reception in skeleton performs E2E_Protect on the response message
      :id: VC_SWS_CM_90481
      
      Check that at processing of request reception in skeleton, E2E protection of the response message is performed after the execution of the service method.
   
Figure `Interaction of components during E2E protection of the Method response at the server side`_ shows an overview of the interaction of components involved during the E2E protection of the *Method* response at the server side.

.. _`Interaction of components during E2E protection of the Method response at the server side`:

.. figure:: img/E2E_Server_Response.png
   
   Interaction of components during E2E protection of the *Method* response at the server side
   

Serializing the E2E error response payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: E2E Error Response
   :id: SWS_CM_10472
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   In case *E2E_check* (according to [:need:`SWS_CM_90480`]) reported an E2E error, an error response message according to the used network binding (e.g., [:need:`SWS_CM_10312`] in case of SOME/IP) shall be sent to the client.
   
   (`RS_CM_00223`_, `RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: Error response is not supported
   
   .. verify:: The error response message is sent when E2E_check of request reports an E2E error.
      :id: VC_SWS_CM_10472
      
      Check the error response packet contained ErrorCode according to the rules of the respective network binding when E2E_check of request reports an E2E error.
   
.. sw_req:: Payload of the E2E Error Response
   :id: SWS_CM_90466
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   The payload of this error response message shall contain an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain*. The value of this *ara::core::ErrorCode* shall be set to the corresponding error value of *E2E_check* according to [:need:`SWS_CM_90421`]. The serialization of this error code and the potential adding of a protocol header shall take place according to the used network binding (e.g., according to [:need:`SWS_CM_10312`] and [:need:`SWS_CM_10428`] in case of SOME/IP).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: Error response is not supported
   
   .. verify:: The error response message contains the serialized error code of e2e error domain. 
      :id: VC_SWS_CM_90466
      
      Check the error response packet contained ErrorCode according to the rules of the respective network binding when E2E_check of request reports an E2E error.
   

Serializing the response payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Payload of the Normal or Application Error Response
   :id: SWS_CM_90467
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method*\ s the *Method* *inout* and *out* arguments or the application error shall be serialized and a protocol header shall be potentially added according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_10312`] in case of SOME/IP network binding), resulting in the serialized data.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: PRS_E2E_USE_00741 notes that the E2E CRC is calculated over only payload in the serialized SOME/IP message
   .. note:: Application error is not supported
   
   .. verify:: Processing of request reception in skeleton shall serialize the data according to the agreed serialization protocol
      :id: VC_SWS_CM_90467
      
      Check the Normal and Application Error packet according to the rules of the respective network binding.
   
From E2E communication protection perspective this serialized data include both a non-protected part as well as the part to be protected (see [PRS_E2E_USE_00236] and [PRS_E2E_USE_00741]).


E2E protection of the response payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_CM_90468
   :id: SWS_CM_90468
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses, *E2E_protect* shall be invoked on the to be protected serialized data (passed as argument *serializedData* to *E2E_protect*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that E2E_Protect is invoked on the serialized data within the sending of response context in skeleton.
      :id: VC_SWS_CM_90468
      
      Check that, when the skeleton sends a response, the E2E_Protect method is invoked properly on the serialized data.
   
.. sw_req:: SWS_CM_10469
   :id: SWS_CM_10469
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   For E2E-protected *Method* responses, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: In implementation, dataID is not passed by an argument of E2E_protect but passed by an argument of constructor of protector and stored in member variable of protector
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_10469
      
      End2EndMethodProtectionProps.dataId is used in the Implementation.
   
**Note:** This is the same *dataID* that has been contained in the corresponding *Method* request.

.. sw_req:: SWS_CM_90492
   :id: SWS_CM_90492
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, the stored *sourceID* (which has been extracted according to [:need:`SWS_CM_90489`]) shall shall be passed as argument *sourceID* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: Verify that the sourceId value stored when request message is checked is passed as argument to E2E_protect
      :id: VC_SWS_CM_90492
      
      Verify that the sourceId value stored when request message is checked is passed as argument to E2E_protect.
   
.. sw_req:: SWS_CM_90493
   :id: SWS_CM_90493
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, *STD_MESSAGETYPE_RESPONSE* (\ *1*\ ) shall be passed as argument *messageType* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_protect.
      :id: VC_SWS_CM_90493
      
      Check that STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_protect.
   
.. sw_req:: SWS_CM_90494
   :id: SWS_CM_90494
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, in case of a normal response (i.e., neither an application error response message nor an E2E error response message), *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
      :id: VC_SWS_CM_90494
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_protect.
   
.. sw_req:: SWS_CM_90495
   :id: SWS_CM_90495
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, in case of an error response (i.e., either an application error response message or an E2E error response message), *STD_MESSAGERESULT_ERROR* (\ *1*\ ) shall be passed as argument *messageResult* to *E2E_protect*.
   
   (`RS_CM_00401`_, `RS_E2E_08541`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_90495
      
      <Verification criteria text>
   
.. sw_req:: SWS_CM_90469
   :id: SWS_CM_90469
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses, the E2E counter contained in the corresponding *Method* request shall be used as E2E counter in the call to *E2E_protect*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: The counter value which is contained in method request is used for protection of method response
      :id: VC_SWS_CM_90469
      
      Check that the counter value which is contained in method request is used for protection of method response.
   
**Note:** The *Method* response carries the same *dataID* and E2E counter as the corresponding *Method* request to simplify the multiple client scenarios and allow the client to monitor the E2E counter.

.. sw_req:: SWS_CM_90470
   :id: SWS_CM_90470
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses, the E2E protection header shall be added to the message. If the protocol specification of the respective network binding imposes restrictions on the placement of the E2E protection header (e.g., [PRS_SOMEIP_00941] in case of SOME/IP network binding), then these restrictions shall be honored.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that methods have an e2e protection header which is placed after Return Code
      :id: VC_SWS_CM_90470
      
      Check the packet that have an e2e protection header which is placed after Return Code.
   

E2E checking the service method response (Client)
-------------------------------------------------

.. sw_req:: SWS_CM_90471
   :id: SWS_CM_90471
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses, E2E checking shall be performed within the context of the message reception within the *ServiceProxy*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that the message reception within the ServiceProxy performs E2E_Check for e2e methods
      :id: VC_SWS_CM_90471
      
      On Response reception, check that E2E_Check is called on received data for e2e protected methods
   
Figure `Interaction of components during E2E checking of the Method response at the client side`_ shows an overview of the interaction of components involved during the E2E checking of the *Method* response at the client side.

.. _`Interaction of components during E2E checking of the Method response at the client side`:

.. figure:: img/E2E_Client_Response.png
   
   Interaction of components during E2E checking of the *Method* response at the client side
   

.. _chap_3a_E2E_cheing_of_the_payoad__d7bf5007:

E2E checking of the payload
^^^^^^^^^^^^^^^^^^^^^^^^^^^

For E2E-protected *Method* responses, in case serialized data are available the following steps are to be done:

.. sw_req:: SWS_CM_90472
   :id: SWS_CM_90472
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* responses, the non-E2E-protected header (if any) of the *Method* response's serialized data shall be processed.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: Error response is not supported. So Message Type in the SOME/IP header(non-E2E-protected header) is not checked .
   
   .. verify:: Check that the processing of response reception in proxy processes the e2e-header of the serialized data
      :id: VC_SWS_CM_90472
      
      Check that the output of processing normal or error response is stored in the Future.
   
.. sw_req:: SWS_CM_90473
   :id: SWS_CM_90473
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* response, *E2E_check()* shall be invoked on the protected serialized data (passed as argument *serializedData* to *E2E_check()*\ ) according to [RS_E2E_08541], [PRS_E2E_00323], and [PRS_E2E_00828].
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: We pass the protected serialized data -which includes the E2E header- to the e2e check().

   .. verify:: Check that E2E_Check is invoked on the protected serialized data
      :id: VC_SWS_CM_90473
      
      On Response reception, check that E2E_Check is invoked on the protected serialized data.
   
.. sw_req:: SWS_CM_90474
   :id: SWS_CM_90474
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   For the given E2E-protected *Method* response, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.dataId`_ shall be passed as argument *dataID* to *E2E_check()*\ ).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: In implementation, dataID is not passed by an argument of E2E_check but passed by an argument of constructor of checker and stored in member variable of checker
   
   .. verify:: Verify that End2EndMethodProtectionProps.dataId is used in the Implementation
      :id: VC_SWS_CM_90474
      
      End2EndMethodProtectionProps.dataId is used in the Implementation.
   
.. sw_req:: SWS_CM_10465
   :id: SWS_CM_10465
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* response, the response message shall carry the same E2E counter value as the request message. In case the E2E counter is different, the response message shall be discarded (without any further processing).
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: If E2E counter of the request and response does match, the response payload shall not be processed and ara::com::e2e::E2EErrorDomain::kWrongSequence is returned to the user.
      :id: VC_SWS_CM_10465
      
      Check that Future result .HasValue() returns true in case the counters are the same. Check that Future result .HasValue() returns false and .Error() returns ara::com::e2e::E2EErrorDomain::kWrongSequence, in case the counters are not the same.
   
**Implementation Hint:** The E2E counter can be extracted from the resulting state of the *E2E_Protect()*/*E2E_Check()* function.

.. sw_req:: SWS_CM_90496
   :id: SWS_CM_90496
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_GEN_MAPPING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, the :ref:`End2EndMethodProtectionProps<ARMetaClass_End2EndMethodProtectionProps>`.\ `End2EndMethodProtectionProps.sourceId`_ shall be passed as argument *sourceID* to *E2E_check*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: In implementation, sourceID is not passed by an argument of E2E_check but passed by an argument of constructor of checker and stored in member variable of checker
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: Verify that End2EndMethodProtectionProps.sourceId is used in the Implementation
      :id: VC_SWS_CM_90496
      
      End2EndMethodProtectionProps.sourceId is used in the Implementation.
   
.. sw_req:: SWS_CM_90497
   :id: SWS_CM_90497
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, *STD_MESSAGETYPE_RESPONSE* (\ *1*\ ) shall be passed as argument *messageType* to *E2E_check*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_check.
      :id: VC_SWS_CM_90497
      
      Check that STD_MESSAGETYPE_RESPONSE (1) is passed as argument messageType to E2E_check.
   
.. sw_req:: SWS_CM_90498
   :id: SWS_CM_90498
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, in case of a normal response (i.e., neither an application error response message nor an E2E error response message), *STD_MESSAGERESULT_OK* (\ *0*\ ) shall be passed as argument *messageResult* to *E2E_check*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: P07m, P08m and P44m are not supported
   
   .. verify:: STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.
      :id: VC_SWS_CM_90498
      
      Check that STD_MESSAGERESULT_OK (0) is passed as argument messageResult to E2E_check.
   
.. sw_req:: SWS_CM_90499
   :id: SWS_CM_90499
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For E2E-protected *Method* responses using profiles P04m, P07m, P08m, or P44m, in case of an error response (i.e., either an application error response message or an E2E error response message), *STD_MESSAGERESULT_ERROR* (\ *1*\ ) shall be passed as argument *messageResult* to *E2E_check*.
   
   (`RS_CM_00401`_, `RS_E2E_08541`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_90499
      
      <Verification criteria text>
   
.. sw_req:: SWS_CM_90478
   :id: SWS_CM_90478
   :status: rejected
   :reject_reason: In this context E2E_check is called internally by the middleware implementer, the exact definition of the return type is invisible to the user.
   :safety_level: QM
   
   In return, for the given E2E-protected *Method* response, *E2E_check* shall provide a *Result* (\ *e2eResult* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) containing the elements *SMState* (\ *e2eState* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ) and *ProfileCheckStatus* (\ *e2eStatus* according to [PRS_E2E_00322] of `DOC_PRS_2d_E2EProtocol`_\ ).
   
   (`RS_E2E_08541`_, `RS_E2E_08534`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_90478

      Not relevant, as rejected.
   
.. sw_req:: SWS_CM_90482
   :id: SWS_CM_90482
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   The global *SMState* within its specific *Method* class of a specific *ServiceProxy* class shall be updated/overwriten with the element *SMState* of the *Result* provided by *E2E_check* according to [:need:`SWS_CM_90478`].
   
   (`RS_CM_00400`_, `RS_E2E_08541`_, `RS_E2E_08534`_)
   
   .. verify:: The global SMState within Method class of  ServiceProxy is updated with SMState resulted by E2E_check
      :id: VC_SWS_CM_90482
      
      The global SMState within Method class of  ServiceProxy is updated with SMState resulted by E2E_check
   
.. sw_req:: SWS_CM_90475
   :id: SWS_CM_90475
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* response, the E2E protection header shall be removed from the serialized data.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. verify:: Check that in implementationthe E2E protection header is removed from the serialized data
      :id: VC_SWS_CM_90475
      
      Covered by code review.
   

.. _chap_3a_Desing_the_payoad__05b6f1da:

Deserializing the payload
^^^^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_90473`]) indicated a successful E2E check of the response message, further processing of the response message shall take place.

.. sw_req:: SWS_CM_90476
   :id: SWS_CM_90476
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* response, the resulting serialized data shall be deserialized according to the rules of the respective network binding (e.g., according to [:need:`SWS_CM_10316`] and [:need:`SWS_CM_10429`] in case of SOME/IP network binding), resulting in the deserialized *inout* and *out* arguments to the *Method* call or in the deserialized application error.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: About the normal response message it is implemented and tested
   .. note:: Error response is not supported
   
   .. verify:: Check that processing of response reception in proxy provides a data from deserializing data
      :id: VC_SWS_CM_90476
      
      Check that processing of response reception in proxy provides a data from deserializing data
   
.. sw_req:: Handling the E2E Error Response
   :id: SWS_CM_10473
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   Handling of an E2E error response message (sent due to a detected E2E error in request according to [:need:`SWS_CM_10472`]) shall be done in the same way as the reception and the handling of any other error response message according to the used network binding (e.g., according to [:need:`SWS_CM_10429`] in case of SOME/IP network binding).
   
   (`RS_CM_00223`_, `RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: Error response is not supported
   
   .. verify:: E2E error response message is processed in the same way as any other error response.
      :id: VC_SWS_CM_10473
      
      Check the contents of Future when E2E error response message is received.
   

.. _chap_3a_E2Emethodresponseclienterrornotification:

E2E error notification
^^^^^^^^^^^^^^^^^^^^^^

In case the call to *E2E_check* (according to [:need:`SWS_CM_90473`]) indicated a failed E2E check of the response message, the client application shall get notified in the following way:

.. sw_req:: E2E Error Return Code
   :id: SWS_CM_90477
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   For the given E2E-protected *Method* response in case of failed E2E check an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* with *value* set to *ProfileCheckStatus* obtained in [:need:`SWS_CM_90478`] shall be constructed according to [:need:`SWS_CM_90421`]. This *ara::core::ErrorCode* shall be passed as argument in a call to *SetError()* on the *Promise*.
   
   (`RS_CM_00400`_, `RS_E2E_08541`_)
   
   .. note:: About the normal response message it is implemented and tested
   .. note:: Error response is not supported
   
   .. verify:: When E2E_check reports an E2E error, ara::core::ErrorCode of ara::com::e2e::E2EErrorDomainbased on ProfileCheckStatus is passed to SetError
      :id: VC_SWS_CM_90477
      
      Check the contents of Future when E2E_check reports an E2E error.
   
The handling of normal and application error responses (according to [:need:`SWS_CM_90476`]) combined with the handlling of E2E error responses (according to [:need:`SWS_CM_10473`]) and the explicit notification of E2E errors detected in the response message (according to [:need:`SWS_CM_90477`]) will yield an *ara::core::Result* containing either

- the correct output of the server operation in case of absence of any error
- an *ara::core::ErrorCode* of the error domain :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorDomain`_ with the *value* set to :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`.\ `ApApplicationError.errorCode`_ of the raised :ref:`ApApplicationError<ARMetaClass_ApApplicationError>` in case the :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>` raised one of its configured possible :ref:`ClientServerOperation<ARMetaClass_ClientServerOperation>`.\ `ClientServerOperation.possibleApError`_\ s and no E2E error was detected in the request message and the response message
- an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* and the *value* set to the *ProfileCheckStatus* of the *Result* of the *E2E_check* call at the server side in case an E2E error was detected in the request message at the server side and no E2E error was detected in the response message at the client side
- an *ara::core::ErrorCode* of error domain *ara::com::e2e::E2EErrorDomain* and the *value* set to the *ProfileCheckStatus* of the *Result* of the *E2E_check* call at the client side in case an E2E error was detected in the response message at the client side

.. sw_req:: SWS_CM_90483
   :id: SWS_CM_90483
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_ARA_COM
   
   A *GetE2EStateMachineState* method shall be provided for each *Method* class of a specific *ServiceProxy* class.
   
   (`RS_E2E_08534`_)
   
   .. verify:: The class *ProxyMethod* provides a GetE2EStateMachineState method
      :id: VC_SWS_CM_90483
      
      The front-end class for non-FireAndForget Proxy Methods *ProxyMethod* provides the method GetE2EStateMachineState.

   
.. sw_req:: SWS_CM_90484
   :id: SWS_CM_90484
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   
   The *GetE2EStateMachineState* method shall provide access to the global *SMState* of the specific *Method* class, which was determined by the last run of *E2E_check* function invoked during the last reception of the *Method* response (see [:need:`SWS_CM_90482`]).
   
   (`RS_E2E_08534`_)
   
   .. verify:: GetE2EStateMachineState method returns the global SMState of the specific Method class
      :id: VC_SWS_CM_90484
      
      GetE2EStateMachineState method returns the global SMState of the specific Method class
   

.. code-block:: 
   
   ara::com::e2e::SMState GetE2EStateMachineState() const noexcept;
   

Timeout supervision
-------------------

*ara::com* does not support any timeout supervision for method calls. A lost response message could block some *ara::core::Future* methods like *wait()* forever. In case of E2E such a timeout supervision is desired, wherefore the adaptive application is strongly recommended to implement timeout supervision, e.g., by using the *ReportCheckpoint()* method of the *ara::phm::SupervisedEntity* or the *wait_for()*, *wait_until()*, or the *is_ready()* methods of the *ara::core::Future*.
