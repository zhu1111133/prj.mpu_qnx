Security
========

In the following chapter the behavior according to the meta-model of access control and secure communication shall be
described.


IAM
---

Access control for Communication Management allows to restrict the instances and elements of services that a local
application or a *remote subject* (e.g., a remote ECU) may request to access. Having access control in place reduces
the potential damage that a compromised application (in case of local IAM) or a compromised ECU (in case of remote IAM)
can cause.

Figure `Local and Remote Identity and Access Management`_ demonstrates an example scenario where local IAM and remote
IAM can take place. Upon a method call from a service, the client's request will be checked by the local IAM to ensure
that the application is issuing a legitimate request based on its configured access rights. After successful
authorization, the request will be forwarded to the machine where the service is running. When the request arrives at
the recipient machine, the remote IAM takes place and a check will be performed to verify if such a request coming from
the given sender ECU was envisioned.

.. _`Local and Remote Identity and Access Management`:

.. figure:: img/IAM.png
   
   Local and Remote Identity and Access Management
   
The following assumptions have to be held true to realize access control:

#. Communication between two applications has to be realized by using ara::com interfaces Communication Management to
   enable access control.
#. Process separation as defined in SWS IdentityAndAccessManagement `DOC_SWS_2d_IdentityAndAccessManagement`_.

All access permissions for Communication Management are modeled using :ref:`ComGrant<ARMetaClass_ComGrant>` model
elements. A :ref:`ComGrant<ARMetaClass_ComGrant>` can be used to model access permissions that either apply to a
*Machine*-local :ref:`Process<ARMetaClass_Process>` or to a remote subject, i.e., either a local Process or a remote
entity can be the *subject* of the access control policy: If a :ref:`ComGrant<ARMetaClass_ComGrant>` references an
:ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>` in the role `ComGrant.remoteSubject`_, then the
subjects of the :ref:`ComGrant<ARMetaClass_ComGrant>` are all remote entities that can be identified using the
information specified in the referenced :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`. If a
:ref:`ComGrant<ARMetaClass_ComGrant>` does not reference any `ComGrant.remoteSubject`_, then the subjects of the
:ref:`ComGrant<ARMetaClass_ComGrant>` are all :ref:`Process<ARMetaClass_Process>`\ es referenced in the role
`ServiceInstanceToPortPrototypeMapping.process`_ by
:ref:`ServiceInstanceToPortPrototypeMapping<ARMetaClass_ServiceInstanceToPortPrototypeMapping>`\ s which reference an
:ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` in the role
`ServiceInstanceToPortPrototypeMapping.serviceInstance`_ that is referenced by the
:ref:`ComGrant<ARMetaClass_ComGrant>` in the role `ComGrant.serviceInstance`_.

Local access control and remote access control may be enforced independently from each other.


Configuration of Access Control
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

While Identity and Access Management (IAM) serves as an umbrella for access control on the *Adaptive Platform*, the
enforcement of access control is implemented in different functional clusters such as CM. If no IAM Functional Cluster
is instantiated on a *Machine*, then no enforcement of access control by CM is expected.

.. sw_req:: IAM Module Instantiation
   :id: SWS_CM_10492
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_IAM, PUB_IAM_INSTANCE, PUB_IAM_INIT
   
   If no :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is defined on the Machine, PDP module(SB_LIB_ARA_IAM) shall perform no
   access control, i.e., no access to any service shall be restricted because of missing
   :ref:`ComGrant<ARMetaClass_ComGrant>`\ s.
   
   (`RS_IAM_00002`_)
   
   .. verify:: IAM Instantiation
      :id: VC_SWS_CM_10492
      
      If IAM Module Instantiation is not defined on Machine no access control is enabled and access granted based on valid Grants.
   
Depending on the architecture and the security model, all local :ref:`Process<ARMetaClass_Process>`\ es might be
trusted, thus not requiring local access control. Furthermore, it is possible that all remote ECUs are trusted, e.g.,
because access control is already performed locally. For these cases, there are two configuration options to enable
remote access control and local access control independently.

.. sw_req:: Local Access Control Activation
   :id: SWS_CM_10493
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_IAM, PUB_IAM_INSTANCE, PUB_IAM_INIT, PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST
   
   If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\
   `IamModuleInstantiation.localComAccessControlEnabled`_ is defined on the Machine and is set to false, PDP module(SB_LIB_ARA_IAM) shall perform no local access
   control, i.e., no access to any service from a local :ref:`Process<ARMetaClass_Process>` shall be restricted because of
   missing :ref:`ComGrant<ARMetaClass_ComGrant>`\ s. If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`
   is defined on the Machine and :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\
   `IamModuleInstantiation.localComAccessControlEnabled`_ is not defined or is set to true,  PDP module(SB_LIB_ARA_IAM) shall perform local access
   control.
   
   (`RS_IAM_00002`_)
   
   .. verify:: Local Access Control Activation
      :id: VC_SWS_CM_10493
      
     If IAM Module Instantiation is defined on Machine  and IamModuleInstantiation.localComAccessControlEnabled
     is set to false then no access control is not enabled and request are allowed without checking grants.
     If IAM Module Instantiation is  defined on Machine and  IamModuleInstantiation.localComAccessControlEnabled
     is set to true then access control is enabled and access granted based on valid Grants.
     If IAM Module Instantiation is  defined on Machine IamModuleInstantiation.localComAccessControlEnabled
     is not defined then access control is enabled and access granted based on valid Grants.
   
.. sw_req:: Remote Access Control Activation
   :id: SWS_CM_10494
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_IAM, PUB_IAM_INSTANCE, PUB_IAM_INIT
   
   If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\
   `IamModuleInstantiation.remoteAccessControlEnabled`_ is defined and is set to false, CM shall perform no remote access
   control, i.e., no access to any service from a remote subject shall be restricted because of missing
   :ref:`ComGrant<ARMetaClass_ComGrant>`\ s. If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` is
   defined on the Machine and :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\
   `IamModuleInstantiation.remoteAccessControlEnabled`_ is not defined or is set to true, CM shall perform remote access
   control.
   
   (`RS_IAM_00002`_)
   
   .. verify:: Remote Access Control Activation
      :id: VC_SWS_CM_10494
      
      Check if Remote Access Control is performed or not

.. sw_req:: IsGrantedRequiredComponent method
   :id: SWS_CM_10605
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_IAM_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_REQUIREDCOMPONENT_CHECK, DD_IAM_REQUEST_HANDLING

   A method shall be provided to verify the grants for a component. The following method specification shall be used:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | IsGrantedRequiredComponent                                                 |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | ara::iam                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to verify grants for a component.     |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | false                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **uid**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The unique identifier of the subject.                  |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint64_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **serviceId**                                                              |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the service.                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **instanceId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the instance.                        |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint32_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **componentId**                                                            |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the component.                       |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | true if the subject has grants to access the component                     |
   |                   +----------------------------------------------------------------------------+
   |                   | false otherwise.                                                           |
   +-------------------+----------------------------------------------------------------------------+

   .. verify:: Access to components
      :id: VC_SWS_CM_10605

      Grants for a component(Method, Field, Events) is verified using above API and access granted only if  valid grants exists.

.. sw_req:: IsGrantedOfferService method
   :id: SWS_CM_10606
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_IAM_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK, DD_IAM_REQUEST_HANDLING
   
   A method shall be provided to verify the grants for a service instance offer. The following method specification shall be used:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | IsGrantedOfferService                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | ara::iam                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to verify grants for the offer of a   |
   |                   | service instance.                                                          |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | false                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **uid**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The unique identifier of the subject.                  |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint64_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **serviceId**                                                              |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the service.                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **instanceId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the instance.                        |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint32_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | true if the subject has grants to offer the service instance               |
   |                   +----------------------------------------------------------------------------+
   |                   | false otherwise.                                                           |
   +-------------------+----------------------------------------------------------------------------+

   .. verify:: Check OfferService
      :id: VC_SWS_CM_10606

      Grants for offering service is verified using above API and access granted only if  valid grants exists.

.. sw_req:: IsGrantedFindService method
   :id: SWS_CM_10607
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_IAM_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_FINDSERVICE_CHECK, DD_IAM_REQUEST_HANDLING
   
   A method shall be provided to verify the grants for the usage of a service instance. The following method specification shall be used:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | IsGrantedFindService                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | ara::iam                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to verify grants for the usage of a   |
   |                   | service instance.                                                          |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | false                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **uid**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The unique identifier of the calling process (subject).|
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint64_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **serviceId**                                                              |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the service.                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint16_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **instanceId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Description       | The identifier of the instance.                        |
   |                   +-------------------+--------------------------------------------------------+
   |                   | Type              | const uint32_t                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | true if the subject has grants for the usage of the service instance       |
   |                   +----------------------------------------------------------------------------+
   |                   | false otherwise.                                                           |
   +-------------------+----------------------------------------------------------------------------+

   .. verify:: Check FindService
      :id: VC_SWS_CM_10607

      Grants for find service is verified using above API and access granted only if  valid grants exists.

.. sw_req:: Restrictions on sending triggers
   :id: SWS_CM_10538
   :status: new/changed
   :safety_level: QM
   
   Sending a trigger by an application shall be enabled depending on the existence of
   :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` without a reference `ComGrant.remoteSubject`_. In case of a
   :ref:`Trigger<ARMetaClass_Trigger>` the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` references the
   :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` that in turn references the
   `ServiceEventDeployment.trigger`_. From a temporal perspective the enforcement of intent shall take place after the
   invocation of the following method:
   
   - the *Send()* method of the respective *Trigger* class (see [:need:`SWS_CM_00721`])

   A failure of the *Grant* enforcement (i.e., the triggering of a trigger without appropriate intent modeling) shall
   cause the trigger to be dropped silently.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10538
      
      <Verification criteria text>
   
.. sw_req:: Restrictions on receiving triggers
   :id: SWS_CM_10539
   :status: new/changed
   :safety_level: QM
   
   Receiving a trigger shall be enabled depending on the existence of :ref:`ComEventGrant<ARMetaClass_ComEventGrant>`
   without a reference `ComGrant.remoteSubject`_. In case of a :ref:`Trigger<ARMetaClass_Trigger>` the
   :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` references the
   :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` that in turn references the
   `ServiceEventDeployment.trigger`_. From a temporal perspective the enforcement of the intent shall take place after the
   invocation of the following method:
   
   - the *Subscribe()* method of the respective *Trigger* class (see [:need:`SWS_CM_00723`])

   A failure of the *Grant* enforcement (i.e., the subscription to a trigger without appropriate intent modeling) shall
   cause the subscription to the trigger to be dropped silently.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10539
      
      <Verification criteria text>
   

.. sw_req:: Restrictions on using RawDataStreams
   :id: SWS_CM_90007
   :status: new/changed
   :safety_level: QM
   
   Using a RawDataStream instance shall be enabled depending on the presence of a
   :ref:`RawDataStreamGrant<ARMetaClass_RawDataStreamGrant>`. From a temporal perspective the enforcement of the intent
   shall take place after the invocation of the following method:
   
   - the *Connect()* method of the respective *RawDataStream* class (see [:need:`SWS_CM_10484`])

   If the software tries to access a field/event/method in the absence of a *Grant* that controls access to the
   field/even/method then the error code *ComErrc::kGrantEnforcementError* shall be returned in the Result of the
   Connect() function. The error shall be logged.
   
   (`RS_IAM_00006`_, `RS_IAM_00007`_, `RS_IAM_00010`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_90007
      
      <Verification criteria text>
   
Note:

In case of [:need:`SWS_CM_90002`] and [:need:`SWS_CM_90003`] dropping data, the application will not be notified.

A logging facility for security events is currently not defined in the AUTOSAR Adaptive Platform. Logging violations of
access restrictions according to [:need:`SWS_CM_90001`], [:need:`SWS_CM_90002`], [:need:`SWS_CM_90003`],
[:need:`SWS_CM_90005`] and [:need:`SWS_CM_90006`] is up to the implementation or specific ECU projects.


Remote Access Control
^^^^^^^^^^^^^^^^^^^^^

In order to enforce access control on remote entities, the requesting entity first has to be authenticated, i.e., the
identity of the *remote subject* has to be established. Then, it has to be decided whether the access is allowed
according to the modeled grants.

There are currently three ways to authenticate a remote subject:

- **TLS:** If the remote subject is connected via (D)TLS secure communication, properties of this TLS connection and the
  used certificates can be used for authenticating the remote subject.
- **IPsec:** If IPsec is used to establish secure communication, IP related information specified for IPsec configuration
  can be used for authenticating the remote subject.
- **IP:** If IP based communication is used and the authenticity of communication partners can be guaranteed by, e.g.,
  the operational environment, IP related information can be used for authenticating the remote subject.

Please note that while *SecOC* can also provide authenticity of a communication partner, it is not used in this
section, because the existing association between *SecOC* keys and DataIDs already provides a fine grained access
control mechanism directly on the level of secure communication and thus additionally applying IAM would not yield any
benefit.

.. sw_req:: TLS-based Authentication
   :id: SWS_CM_10495
   :status: new/changed
   :safety_level: QM
   
   Communication Management shall associate remote subjects communicating via an established (D)TLS connection to a
   :ref:`TlsIamRemoteSubject<ARMetaClass_TlsIamRemoteSubject>` according to [TPS_MANI_TlsRemotePeer].
   
   (`RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10495
      
      <Verification criteria text>
   
.. sw_req:: IP and IPsec-based Authentication
   :id: SWS_CM_10496
   :status: new/changed
   :safety_level: QM
   
   Communication Management shall associate remote subjects communicating via IP to an
   :ref:`IPSecIamRemoteSubject<ARMetaClass_IPSecIamRemoteSubject>` or an
   :ref:`IpIamRemoteSubject<ARMetaClass_IpIamRemoteSubject>` according to [TPS_MANI_IPsecRemotePeer] and
   [TPS_MANI_IPGeneralRemotePeer].
   
   (`RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10496
      
      <Verification criteria text>
   
Please note that IPsec is usually handled by the OS and may therefore be transparent to Communication Management.
Therefore, authentication of IPsec secured connections relies on tuples of IP addresses, protocols, and ports only.

.. sw_req:: Authentication Failure
   :id: SWS_CM_10497
   :status: new/changed
   :safety_level: QM
   
   If :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\
   `IamModuleInstantiation.remoteAccessControlEnabled`_ is set to true and a remote subject cannot be authenticated,
   Communication Management shall silently drop all messages from this remote subject.
   
   (`RS_SEC_04003`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10497
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on executing methods
   :id: SWS_CM_10498
   :status: new/changed
   :safety_level: QM
   
   If a remote subject requests the execution of a method of a service interface, but there exists no
   :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` that
   
   - references the requesting remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the requested method in the role `ComMethodGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10498
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on providing methods
   :id: SWS_CM_10499
   :status: new/changed
   :safety_level: QM
   
   If the execution of a method of a service interface provided by a remote subject is requested, but there exists no
   :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the requested method in the role `ComMethodGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10499
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on providing events
   :id: SWS_CM_10500
   :status: new/changed
   :safety_level: QM
   
   If a remote subject provides an event of a service interface, but there exists no
   :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the provided event in the role `ComEventGrant.serviceDeployment`_,

   then Communication Management shall drop the provided event.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10500
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on consuming events
   :id: SWS_CM_10501
   :status: new/changed
   :safety_level: QM
   
   If a remote subject subscribes to an event of a service interface, but there exists no
   :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the subscribing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the subscribed event in the role `ComEventGrant.serviceDeployment`_,

   then Communication Management shall drop the subscription request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10501
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on providing field notifiers
   :id: SWS_CM_10502
   :status: new/changed
   :safety_level: QM
   
   If a remote subject sends a field notifier, but there exists no :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the field notifier.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10502
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on providing field setters
   :id: SWS_CM_10503
   :status: new/changed
   :safety_level: QM
   
   If the execution of a set method of a field provided by a remote subject is requested, but there exists no
   :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to
     `FieldAccessEnum.setter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10503
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on providing field getters
   :id: SWS_CM_10504
   :status: new/changed
   :safety_level: QM
   
   If the execution of a get method of a field provided by a remote subject is requested, but there exists no
   :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to
     `FieldAccessEnum.getter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10504
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on consuming field notifiers
   :id: SWS_CM_10505
   :status: new/changed
   :safety_level: QM
   
   If a remote subject subscribes to a field notifier , but there exists no
   :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - references the subscribing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the the subscription request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10505
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on calling field setters
   :id: SWS_CM_10506
   :status: new/changed
   :safety_level: QM
   
   If a remote subject requests the execution of a set method of a field, but there exists no
   :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to
     `FieldAccessEnum.setter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the requesting remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10506
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on calling field getters
   :id: SWS_CM_10507
   :status: new/changed
   :safety_level: QM
   
   If a remote subject requests the execution of a get method of a field, but there exists no
   :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` that
   
   - has the parameter :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ set to
     `FieldAccessEnum.getter`_ or `FieldAccessEnum.getterSetter`_ and
   - references the requesting remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the event in the role `ComFieldGrant.serviceDeployment`_,

   then Communication Management shall drop the request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10507
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on providing triggers
   :id: SWS_CM_10540
   :status: new/changed
   :safety_level: QM
   
   If a remote subject provides a `ServiceInterface.trigger`_ of a service interface, but there exists no
   :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the providing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` in the role
     `ComEventGrant.serviceDeployment`_ that in turn references the provided `ServiceEventDeployment.trigger`_.

   then Communication Management shall drop the provided trigger.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10540
      
      <Verification criteria text>
   
.. sw_req:: Remote access control on consuming triggers
   :id: SWS_CM_10541
   :status: new/changed
   :safety_level: QM
   
   If a remote subject subscribes to an `ServiceInterface.trigger`_ of a service interface, but there exists no
   :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` that
   
   - references the subscribing remote subject in the role `ComGrant.remoteSubject`_ and
   - references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role
     `ComGrant.serviceInstance`_ and
   - references the :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` in the role
     `ComEventGrant.serviceDeployment`_ that in turn references the subscribed `ServiceEventDeployment.trigger`_.

   then Communication Management shall drop the subscription request.
   
   (`RS_IAM_00001`_, `RS_IAM_00002`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_10541
      
      <Verification criteria text>
   

