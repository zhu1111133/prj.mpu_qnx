Security
========

In the following chapter the behavior according to the meta-model of access control and secure communication shall be described.


IAM
---

Access control for Communication Management allows to restrict the instances and elements of services that a local application or a *remote subject* (e.g., a remote ECU) may request to access. Having access control in place reduces the potential damage that a compromised application (in case of local IAM) or a compromised ECU (in case of remote IAM) can cause.

Figure `Local and Remote Identity and Access Management`_ demonstrates an example scenario where local IAM and remote IAM can take place. Upon a method call from a service, the client's request will be checked by the local IAM to ensure that the application is issuing a legitimate request based on its configured access rights. After successful authorization, the request will be forwarded to the machine where the service is running. When the request arrives at the recipient machine, the remote IAM takes place and a check will be performed to verify if such a request coming from the given sender ECU was envisioned.

.. _`Local and Remote Identity and Access Management`:

.. figure:: img/IAM.png
   
   Local and Remote Identity and Access Management
   
The following assumptions have to be held true to realize access control:

#. Communication between two applications has to be realized by using ara::com interfaces Communication Management to enable access control.
#. Process separation as defined in SWS IdentityAndAccessManagement `DOC_SWS_2d_IdentityAndAccessManagement`_.

All access permissions for Communication Management are modeled using :ref:`ComGrant<ARMetaClass_ComGrant>` model elements. A :ref:`ComGrant<ARMetaClass_ComGrant>` can be used to model access permissions that either apply to a *Machine*-local :ref:`Process<ARMetaClass_Process>` or to a remote subject, i.e., either a local Process or a remote entity can be the *subject* of the access control policy: If a :ref:`ComGrant<ARMetaClass_ComGrant>` references an :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>` in the role `ComGrant.remoteSubject`_, then the subjects of the :ref:`ComGrant<ARMetaClass_ComGrant>` are all remote entities that can be identified using the information specified in the referenced :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`. If a :ref:`ComGrant<ARMetaClass_ComGrant>` does not reference any `ComGrant.remoteSubject`_, then the subjects of the :ref:`ComGrant<ARMetaClass_ComGrant>` are all :ref:`Process<ARMetaClass_Process>`\ es referenced in the role `ServiceInstanceToPortPrototypeMapping.process`_ by :ref:`ServiceInstanceToPortPrototypeMapping<ARMetaClass_ServiceInstanceToPortPrototypeMapping>`\ s which reference an :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` in the role `ServiceInstanceToPortPrototypeMapping.serviceInstance`_ that is referenced by the :ref:`ComGrant<ARMetaClass_ComGrant>` in the role `ComGrant.serviceInstance`_.

Local access control and remote access control may be enforced independently from each other.


Configuration of Access Control
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

While Identity and Access Management (IAM) serves as an umbrella for access control on the *Adaptive Platform*, the enforcement of access control is implemented in different functional clusters such as CM. If no IAM Functional Cluster is instantiated on a *Machine*, then no enforcement of access control by CM is expected.

.. stake_req:: IAM Module Instantiation
   :id: STK_CM_10492
   :status: verified
   :satisfied_by: SWS_CM_EXT_10492, SWS_CM_EXT_10604
   :safety_level: QM
   :securityrelevant: False
   
   If no :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine, CM shall perform no access control, i.e., no access to any service shall be restricted because of missing :ref:`ComGrant<ARMetaClass_ComGrant>`\ s.
   
   (`RS_IAM_00002`_)

   .. note:: SWS_CM_EXT_10604 is verified in COM and SWS_CM_EXT_10492 in SEC.

   .. verify:: <VC Head>
      :id: VC_STK_CM_10492
      
      <Verification criteria text>
   
   
Depending on the architecture and the security model, all local :ref:`Process<ARMetaClass_Process>`\ es might be trusted, thus not requiring local access control. Furthermore, it is possible that all remote ECUs are trusted, e.g., because access control is already performed locally. For these cases, there are two configuration options to enable remote access control and local access control independently.

.. stake_req:: Local Access Control Activation
   :id: STK_CM_10493
   :status: accepted
   :satisfied_by: SWS_CM_EXT_10604, SWS_CM_EXT_10493
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ `IamModuleInstantiation.localComAccessControlEnabled`_ is defined and is set to false, CM shall perform no local access control, i.e., no access to any service from a local :ref:`Process<ARMetaClass_Process>` shall be restricted because of missing :ref:`ComGrant<ARMetaClass_ComGrant>`\ s. If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine and :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ `IamModuleInstantiation.localComAccessControlEnabled`_ is not defined or is set to true, CM shall perform local access control.
   
   (`RS_IAM_00002`_)

   .. note:: SWS_CM_EXT_10604 is verified in COM and SWS_CM_EXT_10493 in SEC.
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10493
      
      <Verification criteria text>
   
.. stake_req:: Remote Access Control Activation
   :id: STK_CM_10494
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ `IamModuleInstantiation.remoteAccessControlEnabled`_ is defined and is set to false, CM shall perform no remote access control, i.e., no access to any service from a remote subject shall be restricted because of missing :ref:`ComGrant<ARMetaClass_ComGrant>`\ s. If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine and :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ `IamModuleInstantiation.remoteAccessControlEnabled`_ is not defined or is set to true, CM shall perform remote access control.
   
   (`RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10494
      
      <Verification criteria text>
   
.. stake_req:: Restrictions on executing methods
   :id: STK_CM_90001
   :status: verified
   :satisfied_by: SWS_CM_EXT_90001, SWS_CM_EXT_10605
   :safety_level: QM
   :securityrelevant: False
   
   The invocation of a method by an application shall be executed depending on the existence of :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>`, :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` without a reference `ComGrant.remoteSubject`_ and with the role attribute of :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` set to :ref:`FieldAccessEnum<ARMetaClass_FieldAccessEnum>`.\ `FieldAccessEnum.getter`_ or :ref:`FieldAccessEnum<ARMetaClass_FieldAccessEnum>`.\ `FieldAccessEnum.setter`_. From a temporal perspective the enforcement of intent shall take place between the invocation of one of the following methods and invocation of the continuation registered with *then()* (see [SWS_CORE_00331]) or the access to result of the *Future* (via the *get()* method (see [SWS_CORE_00326])) returned by these methods:
   
   - the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`])
   - the *Set()* method of the respective *Field* class (see [:need:`STK_CM_00113`])
   - the *Get()* method of the respective *Field* class (see [:need:`STK_CM_00112`])

   If the software tries to access a field/event/method in the absence of a *Grant* that controls access to the field/even/method then the error code *ComErrc::kGrantEnforcementError* shall be returned in the *Future* of the respective methods (operator(), Set(), Get()). The error shall be logged.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)

   .. note:: SWS_CM_EXT_90001 is verified in COM and SWS_CM_EXT_10605 in SEC.

   .. verify:: <VC Head>
      :id: VC_STK_CM_90001
   
      <Verification criteria text>  
   
.. stake_req:: Restrictions on sending events
   :id: STK_CM_90002
   :status: rejected
   :reject_reason: No valid usecase could be found that would require restrictions on sending events. 
   :safety_level: QM
   :securityrelevant: False
   
   Sending an event by an application shall be enabled depending on the existence of :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` or :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` without a reference `ComGrant.remoteSubject`_ and with the role attribute set to :ref:`FieldAccessEnum<ARMetaClass_FieldAccessEnum>`.\ `FieldAccessEnum.setter`_. From a temporal perspective the enforcement of intent shall take place after the invocation of the following method:
   
   - the *Send()* method of the respective *Event* class (see [:need:`STK_CM_00162`])
   - the *Update()* method of the respective *Field* class (see [:need:`STK_CM_00119`])

   A failure of the *Grant* enforcement (i.e., the triggering of an event without appropriate intent modeling) shall cause the event to be dropped silently.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
.. stake_req:: Restrictions on receiving events
   :id: STK_CM_90003
   :status: accepted
   :satisfied_by: SWS_CM_EXT_90003, SWS_CM_EXT_10605
   :safety_level: QM
   :securityrelevant: False
   
   Subscribing to event notifications shall be enabled depending on the existence of :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` or :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` without a reference `ComGrant.remoteSubject`_ and with the role attribute set to :ref:`FieldAccessEnum<ARMetaClass_FieldAccessEnum>`.\ `FieldAccessEnum.getter`_. From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the *Subscribe()* method of the respective *Event* class (see [:need:`STK_CM_00141`])

   A failure of the *Grant* enforcement (i.e., the subscription to an event without appropriate intent modeling) shall cause the subscription to the event to be dropped silently.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)

   .. note:: SWS_CM_EXT_90003 is verified in COM and SWS_CM_EXT_10605 in SEC.

   .. verify:: <VC Head>
      :id: VC_STK_CM_90003
      
      <Verification criteria text>
   
.. stake_req:: Restrictions on sending triggers
   :id: STK_CM_10538
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Sending a trigger by an application shall be enabled depending on the existence of :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` without a reference `ComGrant.remoteSubject`_. In case of a :ref:`Trigger<ARMetaClass_Trigger>` the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` references the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` that in turn references the `ServiceEventDeployment.trigger`_. From a temporal perspective the enforcement of intent shall take place after the invocation of the following method:
   
   - the *Send()* method of the respective *Trigger* class (see [:need:`STK_CM_00721`])

   A failure of the *Grant* enforcement (i.e., the triggering of a trigger without appropriate intent modeling) shall cause the trigger to be dropped silently.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10538
      
      <Verification criteria text>
   
.. stake_req:: Restrictions on receiving triggers
   :id: STK_CM_10539
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Receiving a trigger shall be enabled depending on the existence of :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` without a reference `ComGrant.remoteSubject`_. In case of a :ref:`Trigger<ARMetaClass_Trigger>` the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` references the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` that in turn references the `ServiceEventDeployment.trigger`_. From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the *Subscribe()* method of the respective *Trigger* class (see [:need:`STK_CM_00723`])

   A failure of the *Grant* enforcement (i.e., the subscription to a trigger without appropriate intent modeling) shall cause the subscription to the trigger to be dropped silently.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10539
      
      <Verification criteria text>
   
.. stake_req:: Restrictions on offering services
   :id: STK_CM_90005
   :status: accepted
   :satisfied_by: SWS_CM_EXT_90005_1, SWS_CM_EXT_90005_2, SWS_CM_EXT_10606
   :safety_level: QM
   :securityrelevant: False
   
   Offering a service instance shall be enabled depending on the presence of a :ref:`ComOfferServiceGrant<ARMetaClass_ComOfferServiceGrant>` without a reference `ComGrant.remoteSubject`_. From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the constructor of the respective *ServiceSkeleton* class (see [:need:`STK_CM_00130`])

   If the software tries to access a field/event/method in the absence of a *Grant* that controls access to the field/even/method then the error code *ComErrc::kGrantEnforcementError* shall be returned in the Result of the named constructor function Create() for the *ServiceSkeleton* class. The error shall be logged.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)

   .. verify:: <VC Head>
      :id: VC_STK_CM_90005
      
      <Verification criteria text>
   
.. stake_req:: Restrictions on using services
   :id: STK_CM_90006
   :status: accepted
   :satisfied_by: SWS_CM_EXT_90006_1, SWS_CM_EXT_90006_2, SWS_CM_EXT_10607
   :safety_level: QM
   :securityrelevant: False
   
   Using a service instance shall be enabled depending on the presence of a :ref:`ComFindServiceGrant<ARMetaClass_ComFindServiceGrant>` without a reference `ComGrant.remoteSubject`_. From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the constructor of the respective *ServiceProxy* class (see [:need:`STK_CM_00131`])

   If the software tries to access a field/event/method in the absence of a *Grant* that controls access to the field/even/method then the error code *ComErrc::kGrantEnforcementError* shall be returned in the Result of the named constructor function Create() for the *ServiceProxy* class. The error shall be logged.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)

   .. verify:: <VC Head>
      :id: VC_STK_CM_90006
      
      <Verification criteria text>
   
.. stake_req:: Restrictions on using RawDataStreams
   :id: STK_CM_90007
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Using a RawDataStream instance shall be enabled depending on the presence of a :ref:`RawDataStreamGrant<ARMetaClass_RawDataStreamGrant>`. From a temporal perspective the enforcement of the intent shall take place after the invocation of the following method:
   
   - the *Connect()* method of the respective *RawDataStream* class (see [:need:`STK_CM_10484`])

   If the software tries to access a field/event/method in the absence of a *Grant* that controls access to the field/even/method then the error code *ComErrc::kGrantEnforcementError* shall be returned in the Result of the Connect() function. The error shall be logged.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90007
      
      <Verification criteria text>
   
Note:

In case of [:need:`STK_CM_90002`] and [:need:`STK_CM_90003`] dropping data, the application will not be notified.

A logging facility for security events is currently not defined in the AUTOSAR Adaptive Platform. Logging violations of access restrictions according to [:need:`STK_CM_90001`], [:need:`STK_CM_90002`], [:need:`STK_CM_90003`], [:need:`STK_CM_90005`] and [:need:`STK_CM_90006`] is up to the implementation or specific ECU projects.


Remote Access Control
^^^^^^^^^^^^^^^^^^^^^

In order to enforce access control on remote entities, the requesting entity first has to be authenticated, i.e., the identity of the *remote subject* has to be established. Then, it has to be decided whether the access is allowed according to the modeled grants.

There are currently three ways to authenticate a remote subject:

- **TLS:** If the remote subject is connected via (D)TLS secure communication, properties of this TLS connection and the used certificates can be used for authenticating the remote subject.
- **IPsec:** If IPsec is used to establish secure communication, IP related information specified for IPsec configuration can be used for authenticating the remote subject.
- **IP:** If IP based communication is used and the authenticity of communication partners can be guaranteed by, e.g., the operational environment, IP related information can be used for authenticating the remote subject.

Please note that while *SecOC* can also provide authenticity of a communication partner, it is not used in this section, because the existing association between *SecOC* keys and DataIDs already provides a fine grained access control mechanism directly on the level of secure communication and thus additionally applying IAM would not yield any benefit.

.. stake_req:: TLS-based Authentication
   :id: STK_CM_10495
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Communication Management shall associate remote subjects communicating via an established (D)TLS connection to a :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` according to [TPS_MANI_TlsRemotePeer].
   
   (`RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10495
      
      <Verification criteria text>
   
.. stake_req:: IP and IPsec-based Authentication
   :id: STK_CM_10496
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Communication Management shall associate remote subjects communicating via IP to an :ref:`IPSecIamRemoteSubject<ARMetaClass_IPSecIamRemoteSubject>` or an :ref:`IpIamRemoteSubject<ARMetaClass_IpIamRemoteSubject>` according to [TPS_MANI_IPsecRemotePeer] and [TPS_MANI_IPGeneralRemotePeer].
   
   (`RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10496
      
      <Verification criteria text>
   
Please note that IPsec is usually handled by the OS and may therefore be transparent to Communication Management. Therefore, authentication of IPsec secured connections relies on tuples of IP addresses, protocols, and ports only.

.. stake_req:: Authentication Failure
   :id: STK_CM_10497
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ `IamModuleInstantiation.remoteAccessControlEnabled`_ is set to true and a remote subject cannot be authenticated, Communication Management shall silently drop all messages from this remote subject.
   
   (`RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10497
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on executing methods
   :id: STK_CM_10498
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject requests the execution of a method of a service interface, but there exists no :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` that
   
   - references the requesting remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the requested method in the role `ComMethodGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10498
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on providing methods
   :id: STK_CM_10499
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the execution of a method of a service interface provided by a remote subject is requested, but there exists no :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the requested method in the role `ComMethodGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10499
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on providing events
   :id: STK_CM_10500
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject provides an event of a service interface, but there exists no :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the provided event in the role `ComEventGrant.serviceDeployment`_,

   then Communication Management shall drop the provided event.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10500
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on consuming events
   :id: STK_CM_10501
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject subscribes to an event of a service interface, but there exists no :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the subscribing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the subscribed event in the role `ComEventGrant.serviceDeployment`_,

   then Communication Management shall drop the subscription request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10501
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on providing field notifiers
   :id: STK_CM_10502
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject sends a field notifier, but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the field notifier.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10502
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on providing field setters
   :id: STK_CM_10503
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the execution of a set method of a field provided by a remote subject is requested, but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to `FieldAccessEnum.setter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10503
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on providing field getters
   :id: STK_CM_10504
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the execution of a get method of a field provided by a remote subject is requested, but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to `FieldAccessEnum.getter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10504
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on consuming field notifiers
   :id: STK_CM_10505
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject subscribes to a field notifier , but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - references the subscribing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the the subscription request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10505
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on calling field setters
   :id: STK_CM_10506
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject requests the execution of a set method of a field, but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to `FieldAccessEnum.setter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the requesting remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10506
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on calling field getters
   :id: STK_CM_10507
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject requests the execution of a get method of a field, but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to `FieldAccessEnum.getter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the requesting remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10507
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on providing triggers
   :id: STK_CM_10540
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject provides a `ServiceInterface.trigger`_ of a service interface, but there exists no :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` in the role `ComEventGrant.serviceDeployment`_ that in turn references the provided `ServiceEventDeployment.trigger`_.

   then Communication Management shall drop the provided trigger.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10540
      
      <Verification criteria text>
   
.. stake_req:: Remote access control on consuming triggers
   :id: STK_CM_10541
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a remote subject subscribes to an `ServiceInterface.trigger`_ of a service interface, but there exists no :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the subscribing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role `ComGrant.serviceInstance`_ and
   - references the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` in the role `ComEventGrant.serviceDeployment`_ that in turn references the subscribed `ServiceEventDeployment.trigger`_.

   then Communication Management shall drop the subscription request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10541
      
      <Verification criteria text>
   

Secure Communication
--------------------

Communication in Adaptive Platform can be transported via TCP and UDP. Therefore different security mechanisms have to be available to secure the communication. Thefollowing security protocols are currently supported:

- TLS 1.2 (see [RFC5246])
- DTLS 1.2 (see [RFC6347])
- SecOC
- IPSec
- DDS Security

The configuration of SecOc and TLS security protocols has a dependency on the network binding:

- For SOME/IP network binding AUTOSAR allows the configuration of secure communication for a ServiceInterface by configuring either :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` meta-class or :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` meta-class . Both are specialization of :ref:`SecureComProps<ARMetaClass_SecureComProps>` class that is referenced by :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>`. In the case of SecOc additionally :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` needs to be defined and it determines the configuration settings for the individual ServiceInterface elements. When :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` is configured, all the service interface elements are secured and :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` is not used.
- For Signal based network binding, only SecOc configuration is possible, and the configuration is determined by :ref:`SecureCommunicationAuthenticationProps<ARMetaClass_SecureCommunicationAuthenticationProps>` of a SecuredIPdu referenced by the PduTriggering. :ref:`SecureComProps<ARMetaClass_SecureComProps>` is not used in the context of signal-based network binding.
- For DDS Network binding, DDS Transport Security over TCP (TLS), DDS Transport Security over UDP (DTLS) and DDS Security `DOC_DDS_2d_SECURITY`_ (as transport-independent security) are valid, independent and mutually exclusive choices for securing underlying DDS communications.

The configuration of Ipsec (IPSecConfig) in aggregated by a NetworkEndpoint therefore it is independent of the network binding.

SOME/IP supports one-to-many (unicast) and many-to-many (multicast) communication paradigms. These paradigms may switch at runtime for events (see `SomeipProvidedEventGroup.multicastThreshold`_\ ).

It is therefore important to be aware of the limitations of the secure channel approach:

- **Confidentiality of events**
  
  If events are transported using UDP and may be sent using multicast, they cannot be guaranteed confidential due to the fact that only SecOC can be used to secure multicast communication and SecOC does not offer confidentiality. This restriction does not apply to DDS Security.


Creation and use of secure channels
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^


SOME/IP and DDS network binding
"""""""""""""""""""""""""""""""

.. stake_req:: Secure UDP and TCP channel creation for TLS, DTLS and SecOC
   :id: STK_CM_90101
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management software shall create secure UDP channels according to the input for all :ref:`SecureComProps<ARMetaClass_SecureComProps>` referenced by :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_. The Communication Management software shall create secure TCP channels according to the input for all :ref:`SecureComProps<ARMetaClass_SecureComProps>` referenced by :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_. Secure channels may be shared by multiple :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`\ s by multiplexing the communication, i.e. by referencing the same :ref:`SecureComProps<ARMetaClass_SecureComProps>` in the same role.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90101
      
      <Verification criteria text>
   
.. stake_req:: Using secure TLS, DTLS and SecOC channels
   :id: STK_CM_90102
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   All communication triggered by a *Skeleton* or *Proxy* shall be sent via the respective secure channel according to the configuration input. In the configuration the appropriate secure channel is identified by examining the references to :ref:`SecureComProps<ARMetaClass_SecureComProps>` of :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` for the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` that is mapped to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` of a :ref:`Machine<ARMetaClass_Machine>` by this :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>`.
   
   (`RS_SEC_04001`_, `RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90102
      
      <Verification criteria text>
   
The actual secure channel to be created is determined by the concrete sub-class of the :ref:`SecureComProps<ARMetaClass_SecureComProps>` base-class.

.. stake_req:: Secure TLS and DTLS channel creation in the DDS Network Binding
   :id: STK_CM_90201
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   Secure channels shall be created as specified in [:need:`STK_CM_90101`].
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90201
      
      <Verification criteria text>
   
.. stake_req:: Using TLS and DTLS secure channels in the DDS Network Binding
   :id: STK_CM_90202
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   Secure channels shall be used as specified in [:need:`STK_CM_90102`].
   
   (`RS_SEC_04001`_, `RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90202
      
      <Verification criteria text>
   

Raw data streaming
""""""""""""""""""

.. stake_req:: Secure UDP and TCP channel creation for TLS and DTLS
   :id: STK_CM_90211
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Management software shall create secure UDP and TCP channels according to the input for all :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` as part of the :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90211
      
      <Verification criteria text>
   
.. stake_req:: Using secure TLS, DTLS channels
   :id: STK_CM_90212
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   All communication triggered by a *RawDataStream* shall be sent via the respective secure channel according to the input. The appropriate secure channel is defined in the :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` as part of the :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>` that is mapped to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>`.
   
   (`RS_SEC_04001`_, `RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90212
      
      <Verification criteria text>
   

(D)TLS
^^^^^^

A (D)TLS secure channel may provide authenticity, integrity and confidentiality which may be used on combination with SOME/IP and DDS network binding as well as with raw data streaming.

The TLS and DTLS implementation should support the following cipher suites:

- *TLS_PSK_WITH_NULL_SHA256* for authentic communication (see [RFC5487])
- *TLS_PSK_WITH_AES_128_GCM_SHA256* for confidential communication (see [RFC5487])


.. _sec_3a_SecureCommSomeIp:

SOME/IP Network binding
"""""""""""""""""""""""

.. stake_req:: TLS secure channel for ServiceInterface content using reliable transport
   :id: STK_CM_90103
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A TLS secure channel shall be created and used if a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>`. All content of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` that is referenced by the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` that in turn is referenced by the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` that is configured for transmission over \`\`tcp'' in the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` is selected for transmission over the TLS secured channel.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90103
      
      <Verification criteria text>
   
.. stake_req:: DTLS secure channel for ServiceInterface content using unreliable transport
   :id: STK_CM_90104
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A DTLS secure channel shall be created and used if a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>`. All content of the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` that is referenced by the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` that in turn is referenced by the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` that is configured for transmission over \`\`udp'' in the :ref:`ServiceInterfaceDeployment<ARMetaClass_ServiceInterfaceDeployment>` is selected for transmission over the TLS secured channel.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90104
      
      <Verification criteria text>
   
.. stake_req:: TLS server role of a Skeleton
   :id: STK_CM_90121
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The TLS secure channel shall be associated with the respective `Skeleton`_ and the implementation shall act as a TLS server, if the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` referenced in
   
   - [:need:`STK_CM_90103`]
   - [:need:`STK_CM_90104`]

   is a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>`.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90121
      
      <Verification criteria text>
   
According to the constraints [3485] and [3486] a `Proxy`_ and `Skeleton`_ cannot be bound to the identical local endpoint (IP address and port). Hence, a local endpoint can either act as a TLS client or as a TLS server exclusively. However, if multiple `Proxy`_ are bound to the same endpoint, their common channel shall be shared in the middleware. Likewise, if multiple `Skeleton`_ are bound to the same endpoint, their common channel shall be shared in the middleware.

.. stake_req:: Behavior of a creating ServiceProxy over TLS or DTLS
   :id: STK_CM_90119
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The instantiation according to [:need:`STK_CM_00131`] shall trigger the asynchronous handshake.
   
   (`RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90119
      
      <Verification criteria text>
   
.. stake_req:: Behavior of a ServiceProxy over TLS before successful completion of the handshake
   :id: STK_CM_90111
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The communication channel is ready as soon as the TLS handshake is completed.
   
   Therefore, the future returned by the following methods shall only be satisfied after the handshake has finished and once the communication was successful:
   
   - the function call operator (\ *operator()*\ ) of the respective *Method* class (see [:need:`STK_CM_00196`])
   - the *Set()* method of the respective *Field* class (see [:need:`STK_CM_00113`])
   - the *Get()* method of the respective *Field* class (see [:need:`STK_CM_00112`])

   If the handshake fails, the error code *ComErrc::kPeerIsUnreachable* shall be returned in the *Future* of the respective methods (operator(), Set(), Get()). The error shall be logged.
   
   (`RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90111
      
      <Verification criteria text>
   
.. stake_req:: Behavior of a ServiceProxy over DTLS before successful completion of the handshake
   :id: STK_CM_90112
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The communication channel is ready as soon as the DTLS handshake is completed. Before completion the middleware shall drop all requests as if the remote peer is unreachable.
   
   (`RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90112
      
      <Verification criteria text>
   
The rationale for choosing different behavior in [:need:`STK_CM_90111`] and [:need:`STK_CM_90112`] is to reflect the nature of the underlying transport. E.g. plain UDP would also silently discard packets that cannot be sent, where TCP would report an error.

.. stake_req:: Behavior of a ServiceSkeleton over TLS before successful completion of the handshake
   :id: STK_CM_90113
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The communication channel is ready as soon as the TLS handshake is completed. Therefore, [:need:`STK_CM_10287`] and [:need:`STK_CM_10319`] shall be extended to checking whether the TLS handshake did successfully finish.
   
   Therefore, as if the proxy was not connected, the invocation of the following methods shall not result in sending any data:
   
   - the *Send()* method of the respective *Event* class (see [:need:`STK_CM_00162`])
   - the *Send()* method of the respective *Trigger* class (see [:need:`STK_CM_00721`])
   - the *Update()* method of the respective *Field* class (see [:need:`STK_CM_00119`])

   (`RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90113
      
      <Verification criteria text>
   
.. stake_req:: Behavior of a ServiceSkeleton over DTLS before successful completion of the handshake
   :id: STK_CM_90114
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The communication channel is ready as soon as the TLS handshake is completed. Therefore, [:need:`STK_CM_10287`] and [:need:`STK_CM_10319`] shall be extended to checking whether the TLS handshake did successfully finish.
   
   Therefore, as if the proxy was not connected, the invocation of the following methods shall not result in sending any data:
   
   - the *Send()* method of the respective *Event* class (see [:need:`STK_CM_00162`])
   - the *Send()* method of the respective *Trigger* class (see [:need:`STK_CM_00721`])
   - the *Update()* method of the respective *Field* class (see [:need:`STK_CM_00119`])

   (`RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90114
      
      <Verification criteria text>
   

DDS Network Binding (secure transports)
"""""""""""""""""""""""""""""""""""""""

DDS is built upon the Real-Time Publish-Subscribe (RTPS) wire protocol, which allows different implementations of the standard to interoperate at the wire level. The DDS-RTPS specification `DOC_DDS_2d_RTPS`_ defines the wire protocol using a Model Driven Architecture; i.e., in terms of a Platform-Independent Model (PIM), which can be mapped to Platform Specific Models (PSM) targeting different transport protocols. In particular, `DOC_DDS_2d_RTPS`_ defines a UDP PSM, and different DDS vendors have implemented TCP PSMs\ [#d1e65228]_, and Shared Memory PSMs for Inter-Process Communication (IPC).

For consistency with the secure channel modeling and secure communication mechanisms specified in :ref:`SOME/IP Network binding<sec_3a_SecureCommSomeIp>`, this section defines support for communication over the following security protocols:

- DTLS, for secure communication over UDP.
- TLS, for secure communication over TCP.
- IPSec, for secure communication over IP.

.. stake_req:: TLS secure channel for methods using reliable transport
   :id: STK_CM_90203
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   A TLS secure channel shall be created and used if:
   
   - a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and a *method* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secure channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *method* is configured for transmission over \`\`tcp'' by `DdsServiceInterfaceDeployment.transportProtocol`_ in the associated :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.

   The DataReaders and DataWriters associated with the *method* shall be configured to operate over TLS.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90203
      
      <Verification criteria text>
   
.. stake_req:: DTLS secure channel for methods using unreliable transport
   :id: STK_CM_90204
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   A DTLS secure channel shall be created and used if:
   
   - a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and a *method* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *method* is configured for transmission over \`\`udp'' by `DdsServiceInterfaceDeployment.transportProtocol`_ in the associated :ref:`DdsServiceInterfaceDeployment<ARMetaClass_DdsServiceInterfaceDeployment>`.

   The DataReaders and DataWriters associated with the *method* shall be configured to operate over DTLS.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90204
      
      <Verification criteria text>
   
.. stake_req:: TLS secure channel for events using reliable transport
   :id: STK_CM_90205
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   A TLS secure channel shall be created and used if:
   
   - A :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and an *event* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *event* is configured for transmission over \`\`tcp'' by `DdsEventDeployment.transportProtocol`_ in the associated :ref:`DdsEventDeployment<ARMetaClass_DdsEventDeployment>`.

   The DataReaders and DataWriters associated with the *event* shall be configured to operate over TLS.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90205
      
      <Verification criteria text>
   
.. stake_req:: DTLS secure channel for events using unreliable transport
   :id: STK_CM_90206
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   A DTLS secure channel shall be created and used if:
   
   - a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and an *event* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *event* is configured for transmission over \`\`udp'' by `DdsEventDeployment.transportProtocol`_ in the associated :ref:`DdsEventDeployment<ARMetaClass_DdsEventDeployment>`.

   The DataReaders and DataWriters associated with the *event* shall be configured to operate over DTLS.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90206
      
      <Verification criteria text>
   
.. stake_req:: TLS secure channel for fields
   :id: STK_CM_90207
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   The requirements [:need:`STK_CM_90203`], [:need:`STK_CM_90204`], [:need:`STK_CM_90205`] and [:need:`STK_CM_90206`] apply to fields in the same manner, since fields are a composition of *methods* and *events*.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90207
      
      <Verification criteria text>
   
.. stake_req:: IPsec secure channel between communication nodes and Transport of Service communication over an IPsec security association
   :id: STK_CM_90209
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   An IPsec secure channel shall be created and used according to the requirements and constraints specified in [:need:`STK_CM_90117`] and [:need:`STK_CM_90118`].
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90209
      
      <Verification criteria text>
   

.. _sec_3a_SecureCommRawDataStreaming:

Raw Data Streaming
""""""""""""""""""

Raw Data Stream communication can be transported via TCP and UDP. Therefore different security mechanism have to be available to secure the stream communication. The following security protocols are currently supported:

- TLS
- DTLS
- IPSec

.. stake_req:: TLS secure channel for raw data streams using reliable transport
   :id: STK_CM_90213
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A TLS secure channel shall be created and used if
   
   - a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is part of a :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>` and is configured for transmission over \`\`tcp'' by assigning a `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_ in the :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90213
      
      <Verification criteria text>
   
.. stake_req:: DTLS secure channel for methods using unreliable transport
   :id: STK_CM_90214
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A DTLS secure channel shall be created and used if:
   
   - a :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>` instance is part of a :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>` and is configured for transmission over \`\`udp'' by assigning a `EthernetRawDataStreamLocalEndpointConfig.localUdpPort`_ in the :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90214
      
      <Verification criteria text>
   
.. stake_req:: IPsec secure channel between communication nodes and Transport of Raw Data Stream communication over an IPsec security association
   :id: STK_CM_90215
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   An IPsec secure channel shall be created and used according to the requirements and constraints specified in [:need:`STK_CM_90117`] and [:need:`STK_CM_90118`], but applying the :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>` to map to the :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>`.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90215
      
      <Verification criteria text>
   

.. _chap_3a_SecOC__e9badc76:

SecOC
^^^^^

The Secure Onboard Communication (SecOC) feature is embedded into the Adaptive Communication Management. The behavioral aspects of the SecOC protocol are specified in the *PRS_SecOcProtocolSpecification*.

One major goal is to achieve interoperability with the AUTOSAR Classic Platform *SecOC* functionality. This is especially applicable to the usage of *UDP multicast* messages (where SecOC is currently the only protocol supported) and secured signal-based communication with AUTOSAR Classic Platform through the signal-based network binding.

The SecOC secure channel may provide authenticity and integrity.

.. _`SecOC embedded in the Adaptive Communication Management`:

.. figure:: img/SecOC_Architecture.png
   
   SecOC embedded in the Adaptive Communication Management
   
In order to achieve interoperability with the AUTOSAR Classic Platform the SecOC should be applied identically also in Adaptive Communication Management. The authentication information comprises of an Authenticator (e.g. Message Authentication Code) and optionally a Freshness Value.

The SOME/IP Message Header as shown in figure `SOME/IP header structure`_ divided into two parts: Part I containing the Message ID and the Length and Part II containing Request ID, Protocol Version, Interface Version, Message Type and Return Code(SOME/IP Protocol Specification `DOC_PRS_2d_SOMEIPProtocol`_\ ).

.. _`SOME/IP header structure`:

.. figure:: img/SOME-IP-Header.png
   
   SOME/IP header structure
   
In figure `Payload covered by SecOC and SOME/IP transport`_ the handling of the SOME/IP payload, the SecOC part, and the SOME/IP Message Header are illustrated. This setup is defined by the AUTOSAR Classic platform. In order to achieve interoperability the Communication Management shall implement an identical behavior. It is essential that the Part I of the SOME/IP Message header is NOT covered by the SecOC calculation.

To keep the interoperability with the AUTOSAR Classic Platform and provide the optional Freshness Value Management functionality the Adaptive Communication Management will rely on a pluggable Freshness Value Management Library.

.. _`Freshness Value Management Pluggable Library`:

.. figure:: img/FVM-Library.png
   
   Freshness Value Management Pluggable Library
   
This library will provide the Freshness Value Management API comprising the replica of the AUTOSAR Classic Platform *FreshnessManagement* Client Server Interface and corresponding functions of the *Callout Definitions*.


SOME/IP network binding
"""""""""""""""""""""""

.. _`Payload covered by SecOC and SOME/IP transport`:

.. figure:: img/SecOC_PayloadStructure.png
   
   Payload covered by SecOC and SOME/IP transport
   
.. stake_req:: SecOC secure channel for methods using reliable transport
   :id: STK_CM_90108
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A SecOC secure channel shall be created and used if:
   
   - A :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and a *method* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *method* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is configured for transmission over \`\`tcp'' by `SomeipMethodDeployment.transportProtocol`_ in the associated :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90108
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure channel for methods using unreliable transport
   :id: STK_CM_90115
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A SecOC secure channel shall be created and used if:
   
   - A :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and a *method* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *method* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is configured for transmission over \`\`udp'' by `SomeipMethodDeployment.transportProtocol`_ in the associated :ref:`SomeipMethodDeployment<ARMetaClass_SomeipMethodDeployment>`.

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90115
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure channel for events and triggers using reliable transport
   :id: STK_CM_90109
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90109
   :securityrelevant: False
   
   A SecOC secure channel shall be created and used if:
   
   - A :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForTcp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and an *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is configured for transmission over \`\`tcp'' by `SomeipEventDeployment.transportProtocol`_ in the associated :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.

   (`RS_SEC_04001`_)

   .. note:: SecOC secure channel for events is supported, triggers are not supported.
   
   .. verify:: Events and triggers are transmitted correctly over secured channel using tcp
      :id: VC_STK_CM_90109
      
      Events and triggers are transmitted over secured channel correctly via secureComPropsForTcp.
   
.. stake_req:: SecOC secure channel for events and triggers using unreliable transport
   :id: STK_CM_90116
   :status: accepted
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_90116
   :securityrelevant: False
   
   A SecOC secure channel shall be created and used if:
   
   - A :ref:`SecOcSecureComProps<ARMetaClass_SecOcSecureComProps>` instance is referenced in the role `ServiceInstanceToMachineMapping.secureComPropsForUdp`_ by a :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` and an *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is selected for transmission over the secured channel by the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` and this *event* or *trigger* of the :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is configured for transmission over \`\`udp'' by `SomeipEventDeployment.transportProtocol`_ in the associated :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.

   (`RS_SEC_04001`_)

   .. note:: SecOC secure channel for events is supported, triggers are not supported.
   
   .. verify:: Events and triggers are transmitted correctly over secured channel using udp
      :id: VC_STK_CM_90116
      
      Events and triggers are transmitted over secured channel correctly via secureComPropsForUdp.
   
.. stake_req:: SecOC secure channel for fields
   :id: STK_CM_90110
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The requirements [:need:`STK_CM_90108`], [:need:`STK_CM_90109`], [:need:`STK_CM_90115`], [:need:`STK_CM_90116`] apply to fields in the same manner, since fields are a composition of *methods* and *events*.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90110
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure channel behavior
   :id: STK_CM_11271
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Whenever a *SecOC* secure channel interaction is detected (based on the configuration options of [:need:`STK_CM_90108`], [:need:`STK_CM_90115`], [:need:`STK_CM_90109`], [:need:`STK_CM_90116`], and [:need:`STK_CM_90110`]) the *SecOC* functionality shall be applied according to:
   
   - sending according to [:need:`STK_CM_11272`], [:need:`STK_CM_11274`]
   - reception according to [:need:`STK_CM_11273`], [:need:`STK_CM_11275`]

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11271
      
      <Verification criteria text>
   
.. stake_req:: Lifecycle management of FVM
   :id: STK_CM_11272
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The lifecycle of an *SecOC FreshnessValueManager* implementation shall be managed by ara::com.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11272
      
      <Verification criteria text>
   
.. stake_req:: Initialization of the FVM
   :id: STK_CM_11273
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   - Initializing of the *SecOC FreshnessValueManager* implementation by calling *Freshness Value Mananement Library API* `STK_CM_11290.ara::com::secoc::FVM::Initialize`_.

   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11273
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure channel sending
   :id: STK_CM_11274
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a message is configured to be *SecOC* sent, the message shall be secured according to  `DOC_PRS_2d_SecOcProtocol`_ and following steps shall be performed:
   
   - the message shall be handled as Authentic message by the Communication Management
   - the message Authentication shall be performed in the order of operations after the E2E protection calculations
   - if the :ref:`ServiceInterfaceElementSecureComConfig<ARMetaClass_ServiceInterfaceElementSecureComConfig>` has an attribute `ServiceInterfaceElementSecureComConfig.freshnessValueId`_ defined, the Communication Management shall call the *Freshness Value Mananement Library API* `STK_CM_11289.ara::com::secoc::FVM::GetTxFreshness`_ with the `ServiceInterfaceElementSecureComConfig.freshnessValueId`_
   - calculate the MAC using the Authentic message ([PRS_SecOc_00200] see `DOC_PRS_2d_SecOcProtocol`_\ ), (optionally the Freshness Value), and the `ServiceInterfaceElementSecureComConfig.dataId`_
   - if the attribute `SecOcSecureComProps.authInfoTxLength`_ is defined, the *Authenticator* ([PRS_SecOc_00210] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be truncated
   - if the attribute `SecOcSecureComProps.freshnessValueTxLength`_ is defined, the *Freshness Value* shall be truncated ([PRS_SecOc_00201] see `DOC_PRS_2d_SecOcProtocol`_\ )
   - combine the Authentic message, (truncated) *Freshness Value*, and (truncated) *Authenticator* ([PRS_SecOc_00211] see `DOC_PRS_2d_SecOcProtocol`_\ )
   - continue in the Communication Management with the send processing

   The details for the construction of secure message are described in: [PRS_SecOc_00103, PRS_SecOc_00105, PRS_SecOc_00200, PRS_SecOc_00207, PRS_SecOc_00208, PRS_SecOc_00209, PRS_SecOc_00210, PRS_SecOc_00211, PRS_SecOc_00212] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11274
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure message build attempts
   :id: STK_CM_11275
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For every message to be send and secured with *SecOC* `DOC_PRS_2d_SecOcProtocol`_ an *Authentication Build Counter*\ ([PRS_SecOc_00202] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be maintained:
   
   - the *Authentication Build Counter* shall be set to 0 if the operation was successful.
   - if the query of the freshness value `STK_CM_11289.ara::com::secoc::FVM::GetTxFreshness`_ return a recoverable error `ara::com::secoc::SecOcFvmErrc.kFVNotAvailable`_, or an error occurs during calculation of the *Authenticator*, the *Authentication Build Counter* is incremented and the process of securing the message will be retried in an implementation specific manner.
   - if the *Authentication Build Counter* has reached the *SecOC* implementation specific threshold *SecOCAuthenticationBuildAttempts*\ ([PRS_SecOc_00206] see `DOC_PRS_2d_SecOcProtocol`_\ ), the message shall be discarded and the incident shall be logged (if logging is enabled for the ara::com implementation).

   The process is described in: [PRS_SecOc_00201, PRS_SecOc_00202, PRS_SecOc_00203, PRS_SecOc_00204, PRS_SecOc_00205, PRS_SecOc_00206] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11275
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure channel reception
   :id: STK_CM_11276
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a message is configured to be *SecOC* received then the message shall be verified according to  `DOC_PRS_2d_SecOcProtocol`_ and following steps shall be performed:
   
   - the message shall be handled as Secured message by the Communication Management
   - if the attribute `SecOcSecureComProps.freshnessValueTxLength`_ is defined, the *Freshness Value* will be calculated by calling the *Freshness Value Mananement Library API* `STK_CM_11288.ara::com::secoc::FVM::GetRxFreshness`_ with :ref:`STK_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCFreshnessValueID<ARCppParam_STK_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCFreshnessValueID>` equals to defined `ServiceInterfaceElementSecureComConfig.freshnessValueId`_ and with the :ref:`STK_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCTruncatedFreshnessValue<ARCppParam_STK_CM_11288.ara::com::secoc::FVM::GetRxFreshness.SecOCTruncatedFreshnessValue>` equals to the extracted *Truncated Freshness Value*\ ([PRS_SecOc_00317] see `DOC_PRS_2d_SecOcProtocol`_\ ) from the Secured message, otherwise the *Freshness Value*\ ([PRS_SecOc_00316] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be extracted from the Secured message itself
   - if the attribute `SecOcSecureComProps.authInfoTxLength`_ is defined, the *Truncated Authenticator*\ ([PRS_SecOc_00315] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be extracted from the Secured message, otherwise the *Authenticator*\ ([PRS_SecOc_00317] see `DOC_PRS_2d_SecOcProtocol`_\ ) shall be extracted from the Secured message
   - verify the message by calculating the MAC using the Secured message, optionally the *Freshness Value*\ ([PRS_SecOc_00300], and comparing the result with received *Truncated Authenticator*\ ([PRS_SecOc_00315] and continue in the Communication Management with the receive processing
   - the message authentication procedure is done before E2E checks

   The details for the verification of secure message are described in: [PRS_SecOc_00103, PRS_SecOc_00300, PRS_SecOc_00313, PRS_SecOc_00314, PRS_SecOc_00315, PRS_SecOc_00316, PRS_SecOc_00317, PRS_SecOc_00318, PRS_SecOc_00319, PRS_SecOc_00330] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11276
      
      <Verification criteria text>
   
.. stake_req:: SecOC secure message verification attempts
   :id: STK_CM_11277
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For every message received and secured with SecOc, an *Authentication Build Counter*\ ([PRS_SecOc_00301] shall be maintained:
   
   - the *Authentication Build Counter* shall be set to 0 if the operation was successful.
   - if the query of the freshness value *Freshness Value Mananement Library API* `STK_CM_11288.ara::com::secoc::FVM::GetRxFreshness`_ returns a recoverable error `ara::com::secoc::SecOcFvmErrc.kFVNotAvailable`_, or an error occurs during calculation of the *Authenticator*, the *Authentication Build Counter* shall be incremented and the process of message verification will be retried in an implementation specific manner.
   - if the counter has reached an implementation specific threshold *SecOCAuthVerifyAttempts*\ ([PRS_SecOc_00307] see `DOC_PRS_2d_SecOcProtocol`_\ ), the message shall be discarded and the incident shall be logged (if logging is enabled for the ara::com implementation).
   - if the calculation of the *Authenticator*\ ([PRS_SecOc_00315] was successful but the verification failed for the *SecOC* implementation specific threshold *SecOCAuthVerifyAttempts*\ ([PRS_SecOc_00306] see `DOC_PRS_2d_SecOcProtocol`_\ ), the message shall be discarded and the incident shall be logged (if logging is enabled for the ara::com implementation).

   The process is described in: [PRS_SecOc_00301, PRS_00302, PRS_00303, PRS_00304, PRS_00305, PRS_00306, PRS_00307, PRS_00308, PRS_00309, PRS_00310, PRS_00311, PRS_00312] (see `DOC_PRS_2d_SecOcProtocol`_\ )
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11277
      
      <Verification criteria text>
   
The *SecOC* `VerificationStatus`_ service is used to propagate the status of each verification attempt from the *SecOC* to an application. It can be used to continuously monitor the number of failed verification attempts and would allow setting up a security management system/intrusion detection system that is able to detect an attack flood and react with adequate dynamic countermeasures.

.. stake_req:: SecOC verification results
   :id: STK_CM_11278
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_11278_1
   :securityrelevant: False
   
   Communication Management shall make each verification result (\ ``VerificationStatusResult``\ ) accessible via the `VerificationStatus`_ service.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11278
      
      Check that VerificationStatusResult is accessible on each SecOC event received by the gateway.
   
.. stake_req:: SecOc override the verification result
   :id: STK_CM_11279
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_11279_1
   :securityrelevant: False
   
   Communication Management shall allow the configuration of *SecOC* behavior via the `VerificationStatusConfigurationByDataId.VerifyStatusOverride`_ or `VerificationStatusConfigurationByFreshnessId.VerifyStatusOverride`_ methods. The overwrite options are defined by ``OverrideStatus``. The configuration is available per `VerificationStatusConfigurationByDataId.VerifyStatusOverride.dataID`_ in the case of `VerificationStatusConfigurationByDataId`_ service or per `VerificationStatusConfigurationByFreshnessId.VerifyStatusOverride.freshnessID`_ in the case of `VerificationStatusConfigurationByFreshnessId`_ service.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11279
      
      Check that VerifyStatusOverride configurations are applied on each SecOC event received by the gateway.
   

Signal based network binding
""""""""""""""""""""""""""""

The SOME/IP Message Header as shown in figure `SOME/IP header structure`_ is divided into two parts: Part I containing the Message ID and the Length and Part II containing Request ID, Protocol Version, Interface Version, Message Type and Return Code (SOME/IP Protocol Specification `DOC_PRS_2d_SOMEIPProtocol`_\ ).

In case of signal-service-translation only a partial header is used, namely the Part I. In figure `Payload covered by SecOC and Signal2Service transport`_ the handling of the Header Part I, the signal based payload, and the SecOC part is illustrated.

.. _`Payload covered by SecOC and Signal2Service transport`:

.. figure:: img/SecOC_SignalBasedPayloadStructure.png
   
   Payload covered by SecOC and Signal2Service transport
   
.. stake_req:: STK_CM_11346
   :id: STK_CM_11346
   :status: verified
   :safety_level: QM
   :satisfied_by: SWS_CM_EXT_11346_1
   :securityrelevant: False
   
   If the :ref:`ISignalTriggering<ARMetaClass_ISignalTriggering>` is used in a signal-service-translation (the attribute :ref:`SomeipEventDeployment<ARMetaClass_SomeipEventDeployment>`.\ `SomeipEventDeployment.serializer`_ equals `SerializationTechnologyEnum.signalBased`_\ ), CM shall check if the :ref:`PduTriggering<ARMetaClass_PduTriggering>` of this :ref:`ISignalIPdu<ARMetaClass_ISignalIPdu>` is referenced by a :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` and use the :ref:`SecureCommunicationAuthenticationProps<ARMetaClass_SecureCommunicationAuthenticationProps>`, :ref:`SecureCommunicationFreshnessProps<ARMetaClass_SecureCommunicationFreshnessProps>` and :ref:`SecureCommunicationProps<ARMetaClass_SecureCommunicationProps>` of the :ref:`SecuredIPdu<ARMetaClass_SecuredIPdu>` as configuration of SecOc.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11346
      
      Configure an S2S Event with SecOC and check that coummunication is working between two applications on different machines. 
      If the SecOC MAC is wrong on the receiving side, the event should be dropped.
   
As described in ``Security``  chapter of `DOC_TPS_2d_ManifestSpecification`_, in the context of signal-based communication, SecOC is highly embedded into the Classic platform architecture the signal-service translation approach on security is to use the same architecture for its specification.

The input for signal based SecOC configuration is shown in figure `Input for for signal based SecOC configuration`_:

.. _`Input for for signal based SecOC configuration`:

.. figure:: img/AR_MetaModel_DOC_SecuredIPdu.png
   
   Input for for signal based SecOC configuration
   

IPsec
^^^^^

IPsec provides cryptographic protection for IP datagrams in IPv4 and IPv6 network packets.

.. stake_req:: IPsec secure channel between communication nodes
   :id: STK_CM_90117
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   An IPsec secure channel shall be created and used if an :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` is mapped by :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` to an :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` that points with the `EthernetCommunicationConnector.unicastNetworkEndpoint`_ to a :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that aggregates an :ref:`IPSecConfig<ARMetaClass_IPSecConfig>`. The :ref:`IPSecRule<ARMetaClass_IPSecRule>`\ s in the :ref:`IPSecConfig<ARMetaClass_IPSecConfig>` define security associations between the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that aggregates this :ref:`IPSecConfig<ARMetaClass_IPSecConfig>` and remote nodes that are defined by the referenced `IPSecRule.remoteIpAddress`_.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90117
      
      <Verification criteria text>
   
.. stake_req:: Transport of Service communication over an IPsec security association
   :id: STK_CM_90118
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If a communication connection is established between a Service Provider and Service Requester and the configured transport layer connection matches the defined security association then the IP packets exchanged between the Service Provider and Service Requester will be protected by IPsec.
   
   In other words it means that if the IPsec security association defined by
   
   - the local Address (IP Address defined by the `NetworkEndpoint.networkEndpointAddress`_, Port and Protocol defined by `IPSecRule.localPortRangeStart`_ and `IPSecRule.localPortRangeEnd`_
   - the remote Address (IP Address defined by the `IPSecRule.remoteIpAddress`_, Port and Protocol defined by `IPSecRule.remotePortRangeStart`_ or `IPSecRule.remotePortRangeEnd`_\ )

   equals the settings defined by
   
   - the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` for the :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` and
   - the :ref:`ServiceInstanceToMachineMapping<ARMetaClass_ServiceInstanceToMachineMapping>` for the :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` and
   - this network connection is established

   then the IP packets between the two nodes will be protected according to the configuration that is also defined in the :ref:`IPSecRule<ARMetaClass_IPSecRule>`.
   
   (`RS_SEC_04001`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90118
      
      <Verification criteria text>
   

DDS Security
^^^^^^^^^^^^

DDS Security, as defined in `DOC_DDS_2d_SECURITY`_, is a complementary standard to DDS, providing transport-independent security measures (authentication, secrecy, non-repudiation, integrity, access control and logging) without requiring changes to application logic.

Mapping DDS Service Interface and Instance Deployment models, as well as IAM Communications Grant models, to DDS QoS policies, and DDS Security certificate, governance and permission files is defined by `DOC_TR_2d_DDSSecurityIntegration`_.

.. stake_req:: Enforcement of IAM grants through DDS Security
   :id: STK_CM_90218
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Adaptive Applications providing or requiring Service Interface Instances through the DDS Network Binding shall enforce, when provided, deployed DDS Security policies.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90218
      
      <Verification criteria text>
   
