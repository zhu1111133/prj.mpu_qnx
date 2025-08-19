.. _sec_3a_DiagnosticServer:

Diagnostic Server
=================

The AUTOSAR adaptive platform is able to be extended with new software packages without re-flashing the entire ECU. The
individual software packages are described by `SoftwareCluster`_\ s. To support the current approaches of diagnostic
management (like software updates), each :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` has its own
SoftwareCluster.diagnosticAddresses. For details on the semantics and precise configuration of
:ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>`\ s, see `DOC_TPS_2d_ManifestSpecification`_.

`DM`_ is intended to support an own `Diagnostic Server instance`_ per installed
:ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>`. All `Diagnostic Server instance`_ share the same UDS
TransportLayer (see Figure `Component view on Diagnostic Management`_\ ) and each Diagnostic Server manages its own
resources.

.. sw_req:: Instantiation of Diagnostic Server
   :id: SWS_DM_00420
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   `DM`_ shall instantiate an independent Diagnostic Server per configured
   :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` which references a
   :ref:`DiagnosticContributionSet<ARMetaClass_DiagnosticContributionSet>` in the role of
   `SoftwareCluster.diagnosticExtract`_ with dedicated resources and functionality configured by this
   :ref:`DiagnosticContributionSet<ARMetaClass_DiagnosticContributionSet>`.

   (`RS_Diag_04216`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00420

      Verify if
      1) a SoftwareCluster is instanciated per DiagnosticContributionSet

Details on required configuration items are described in section `Required Configuration`_.

This chapter focuses on requirements concerning a single Diagnostic Server, hence we assume that

- requests from Diagnostic Clients are already dispatched towards this Diagnostic Server according to
  [:need:`SWS_DM_00390`] and [:need:`SWS_DM_00391`],
- `DEXT`_ configuration elements used in a requirement are meant to be part of the
  :ref:`DiagnosticContributionSet<ARMetaClass_DiagnosticContributionSet>` associated to the Diagnostic Server according
  to [:need:`SWS_DM_00420`].

In particular, we note that requests addressing different `SoftwareCluster`_\ s shall be processed independently by the
respective Diagnostic Servers.


.. _chap_3a_Diatic_Comion_Manent__c6a42cc7:

Diagnostic Communication Management
-----------------------------------

A central element in the handling of diagnostic communication is the term `Diagnostic Conversation`_, which is
described in section `Diagnostic Conversations`_. A UDS request is always processed in the context of a Diagnostic
Conversation. A single Diagnostic Server can handle multiple Diagnostic Conversations in parallel.


Diagnostic Conversations
^^^^^^^^^^^^^^^^^^^^^^^^

A `Diagnostic Conversation`_ depicts a conversation between a distinct `Diagnostic Client`_ and a `Diagnostic Server
instance`_. In contrast to `CP`_, on `AP`_ the details of connections between `Diagnostic Client`_ and `Diagnostic
Server instance`_ are not statically configured, but a `Diagnostic Conversation`_ is dynamically allocated during
run-time of the `Diagnostic Server instance`_.

For an incoming UDS request, the `Diagnostic Server instance`_ is identified via the `target address`_ of the UDS
request (see [:need:`SWS_DM_00390`], [:need:`SWS_DM_00391`]), whereas the identification of the `Diagnostic Client`_ is
transport layer specific.

.. sw_req:: Identification of a Diagnostic Client
   :id: SWS_DM_00421
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall identify a `Diagnostic Client`_ by means of the tuple of
   :ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.sourceAddr<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.sourceAddr>`
   and
   :ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId>`
   provided by the TP Layer on call of `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_,
   see [:need:`SWS_DM_00347`].

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00421

      Verify if
      1)A Diagnostic Client is identified by the Diagnostic Server using a tuple of source_addr and global_channel_id that is provided by the TP layer when IndicateMessage is called

.. sw_req:: Each Diagnostic Conversation has its own session resources
   :id: SWS_DM_00046
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall provide each `Diagnostic Conversation`_ with its own and independently managed
   diagnostic session, which can be any valid UDS session type.

   (`RS_Diag_04119`_, `RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00046

      Verify if:
      1) each Diagnostic conversation is provided with its own independently managed diagnostic session , which can be any valid UDS session type, by the Diagnostic server.

.. sw_req:: Each Diagnostic Conversation has its own security-level resources
   :id: SWS_DM_00047
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall provide each `Diagnostic Conversation`_ with its own and independently managed
   security-level.

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00047

      Verify if
      1) each Diagnostic Conversation is provided with its own and independently managed security-level by the Diagnostic Server


Parallel Client Handling
""""""""""""""""""""""""

The `DM`_ is capable of parallel processing of client requests, as long as all clients are in the default session. If
one client switches to a non-default session, the `DM`_ will process only diagnostic requests from the conversation of
that tester which has requested the non-default session. The `DM`_ itself distinguishes between two kinds of parallel
processing in default session: Fully parallel processing and sequential processing, where a concurrent access can be
denied with an `NRC`_ '0x21 (busyRepeatRequest)' or an internal wait. In full parallel processing all application
functions called from the `DM`_ would require a full reentrancy capability. Re-entrant software development is often by
far more complex than non-reentrant software. The `DM`_ respects this situation and leaves it up to the application
software developer to decide if a given application can be called re-entrant. A vehicle manufacturer may require that
certain applications are supporting re-entrant functionality. The `DM`_ needs to evaluate the information of supported
re-entrancy and behave accordingly. All required 'ara::diag' ports have a constructor parameter to tell the `DM`_ if a
certain port allows re-entrant calls or not.

   - **Pseudo Parallel Mode**
      In pseudo parallel mode, the `DM`_ is capable of parallel processing of client requests, as long as all clients are in
      the default session. If one client switches to a non-default session, the `DM`_ will process only diagnostic requests
      from the conversation of that tester which has requested the non-default session. The `DM`_ itself distinguishes
      between two kinds of parallel processing in default session: Fully parallel processing and sequential processing, where
      a concurrent access can be denied with an `NRC`_ '0x21 (busyRepeatRequest)' or an internal wait. In full parallel
      processing all application functions called from the `DM`_ would require a full reentrancy capability. Re-entrant
      software development is often by far more complex than non-reentrant software. The `DM`_ respects this situation and
      leaves it up to the application software developer to decide if a given application can be called re-entrant. A vehicle
      manufacturer may require that certain applications are supporting re-entrant functionality. The `DM`_ needs to evaluate
      the information of supported re-entrancy and behave accordingly. All required 'ara::diag' ports have a constructor
      parameter to tell the `DM`_ if a certain port allows re-entrant calls or not.


.. sw_req:: Re-entrant ara::diag interface calls for service processing
   :id: SWS_DM_00940
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The DM shall only call a method on an interface for service processing in a re-entrant way, if the DM is

   - in default session and
   - multiple conversation requests are being processed simultaneously and
   - the requested diagnostic service requires that the `DM`_ is calling the same required port for different clients and
   - the interface constructor parameter typed by `ara::diag::ReentrancyType`_ and
   - the value of this parameter is set to `ara::diag::ReentrancyType.kFully`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00940

      Verify if
      1) re-entrant ara::diag interface calls are processed properly (only in default session, constructur enables reentrancy)

In any other case, the DM will not call a method re-entrant and behave according to ISO 14229-1. There are various ways
how a `DM`_ can handle concurrent requests to the same resource. It is implementation specific, which solution is
chosen. One of the options is to return an `NRC`_ '0x21 (busyRepeatRequest)', but also other means such as delaying the
request might be used. The `DM`_ does explicitly provide the possibility to implement project specific solutions to
meet the vehicle manufacturers diagnostic requirements.

.. sw_req:: Re-entrant ara::diag interface calls for DID read processing
   :id: SWS_DM_00941
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall only call a read `DID`_ processing method on an interface for service processing in a re-entrant way if
   it is:

   - in default session and
   - multiple conversation requests are being processed simultaneously and
   - the requested diagnostic service requires that the `DM`_ is calling methods on class
     `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ or
     `ara::diag::GenericDataIdentifier`_ and the same required port for different clients and
   - the interface constructor has the parameter `ara::diag::DataIdentifierReentrancyType`_ and
   - the value of read is set to `ara::diag::ReentrancyType.kFully`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00941

      Verify if
      1) re-entrant ara::diag interface calls for DID read are processed properly (only in default session, DataIdentifier constructur for read enables reentrancy)

.. sw_req:: Re-entrant ara::diag interface calls for DID write processing
   :id: SWS_DM_00942
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall only call a write `DID`_ processing method on an interface for service processing in a re-entrant way
   if it is:

   - in default session and
   - multiple conversation requests are being processed simultaneously and
   - the requested diagnostic service requires that the `DM`_ is calling methods on class
     `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ or
     `ara::diag::GenericDataIdentifier`_ and the same required port for different clients and
   - the interface constructor has the parameter `ara::diag::DataIdentifierReentrancyType`_ and
   - the value of write is set to `ara::diag::ReentrancyType.kFully`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00942

      Verify if
      1) re-entrant ara::diag interface calls for DID write are processed properly (only in default session, DataIdentifier constructur for write enables reentrancy)

.. sw_req:: Re-entrant ara::diag interface calls for DID read and write processing
   :id: SWS_DM_00943
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall only call a write and read `DID`_ processing method on an interface for service processing in a
   re-entrant way if it is:

   - in default session and
   - multiple conversation requests are being processed simultaneously and
   - the requested diagnostic service requires that the `DM`_ is calling methods on class
     `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ or
     `ara::diag::GenericDataIdentifier`_ and the same required port for different clients and
   - the interface constructor has the parameter `ara::diag::DataIdentifierReentrancyType`_ and
   - the value `ara::diag::DataIdentifierReentrancyType.readWrite`_ is set to `ara::diag::ReentrancyType.kFully`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00943

      Verify if
      1) re-entrant ara::diag interface calls for DID read and write are processed properly (only in default session, DataIdentifier constructur for read/write enables reentrancy)

.. sw_req:: Validity of re-entrant ara::diag interface calls for DID processing
   :id: SWS_DM_00944
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is requested to perform a parallel call to a `DID`_ interface according to [:need:`SWS_DM_00941`],
   [:need:`SWS_DM_00942`] or [:need:`SWS_DM_00943`] and the conditions for the parallel call are not fulfilled, the `DM`_
   shall not call any method on that interface until any other call from the `DM`_ has returned.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00944

      Verify if
      1) the re-entrant conditions are not fulfilled, that the DM not call any method until the active diagnotic request is processed

Note: The term "pseudo parallel concept" is already defined in ISO 14229-1, Annex J, and this possibility is explicitly
limited to `OBD`_ in parallel with `UDS`_ protocol. The "pseudo parallel mode" allows other protocol combination can be
processed in parallel. Particularly the use case of parallel processing of two or more `UDS`_ protocol requests.


Life-cycle of a Diagnostic Conversation
"""""""""""""""""""""""""""""""""""""""

The life-cycle of a `Diagnostic Conversation`_ starts with the first reception of a UDS request from the given
`Diagnostic Client`_ to the `Diagnostic Server instance`_ and ends either if it is canceled (see section `Cancellation
of a Diagnostic Conversation`_\ ) or if **all** of the following conditions are satisfied:

- UDS request processing is finished by either

  - sending positive or final negative response and processing
    `SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation`_ call from TP-layer according to
    [:need:`SWS_DM_00350`],
  - suppressing positive response according to [:need:`SWS_DM_00365`],
  - suppressing negative response according to [:need:`SWS_DM_00862`].
  - suppressing any response according to [:need:`SWS_DM_00860`].

- associated Session is the Default Session.

Note: A `Diagnostic Conversation`_ in Non-Default Session is kept alive, as long as no Session time-out occurred. In
this case, possibly multiple UDS requests are processed within this Lifecycle.


Diagnostic Conversation Service Interface
"""""""""""""""""""""""""""""""""""""""""

In some cases, the current state of a `Diagnostic Conversation`_ needs to be known by some Adaptive Applications. For
this purpose, the `Diagnostic Server instance`_ provides instances of the Service Interface `ara::diag::Conversation`_.

.. sw_req:: Instantiation of Diagnostic Conversation Interface
   :id: SWS_DM_00840
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall provide as many instances of `ara::diag::Conversation`_ class
   ([:need:`SWS_DM_00693`])as the number of potential parallel `Diagnostic Client`_ is configured by
   `DoIpNetworkConfiguration.maxTesterConnections`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00840

      Verify if
      1) the Diagnostic Server provides as many instances of the Service Interface DiagnosticConversation as the number of potential parallel Diagnostic Clients which is configured

.. sw_req:: Assignment of Diagnostic Conversation to Service Instances
   :id: SWS_DM_00841
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On establishment of a new `Diagnostic Conversation`_, the `Diagnostic Server instance`_ shall assign this `Diagnostic
   Conversation`_ to an inactive `ara::diag::Conversation`_ class Instance, i.e. the field value of
   `ara::diag::ActivityStatusType`_ is set to `ara::diag::ActivityStatusType.kInactive`_. After assignment, the fields of
   the `ara::diag::Conversation`_ class Instance shall be updated according to the state of the given `Diagnostic
   Conversation`_, i.e.,

   - `ara::diag::ActivityStatusType`_ set to `ara::diag::ActivityStatusType.kActive`_,
   - `ara::diag::Conversation::ConversationIdentifierType`_ matching the values of
     `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ call, that initiated the creation of
     this `Diagnostic Conversation`_ (see [:need:`SWS_DM_00347`]),
   - a call to `SWS_DM_00696.ara::diag::Conversation::GetDiagnosticSession`_ will return the Diagnostic Session of this
     `Diagnostic Conversation`_,
   - a call to `SWS_DM_00698.ara::diag::Conversation::GetDiagnosticSecurityLevel`_ will return the Diagnostic Security Level
     of this `Diagnostic Conversation`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00841

      Verify if:

      1)On establishment of a new Diagnostic Conversation, the Diagnostic Server assigns the Diagnostic Conversation to an inactive DiagnosticConversation Service Instance, i.e. the the field value of DiagnosticConversation.ActivityStatus is set to kInactive.

      2) After assignment, the fields of the DiagnosticConversation Service Instance is updated according to the state of the given Diagnostic Conversation, i.e.,

       a) DiagnosticConversation.ActivityStatus set to kActive,

       b) DiagnosticConversation.Identifier matching the values of IndicateMessage call that initiated the creation of this Diagnostic Conversation

       c) DiagnosticConversation.DiagnosticSession matching the Diagnostic Session of this Diagnostic Conversation,

       d) DiagnosticConversation.DiagnosticSecurityLevel matching the Diagnostic Security Level of this Diagnostic Conversation.

.. sw_req:: Updating DiagnosticConversation Service Instance fields
   :id: SWS_DM_00844
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   During the life-cycle of a `Diagnostic Conversation`_, the `Diagnostic Server instance`_ shall update the fields of the
   assigned `ara::diag::Conversation`_ class instance according to any change of the state of the `Diagnostic
   Conversation`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00844

      Verify if
      1) during the life-cycle of a Diagnostic Conversation, the Diagnostic Server updates the fields of the assigned DiagnosticConversation according to any change of the state of the Diagnostic Conversation

.. sw_req:: Reset Service Instance fields on end of Diagnostic Conversation
   :id: SWS_DM_00843
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the life-cycle of a `Diagnostic Conversation`_ ends, the `Diagnostic Server instance`_ shall reset

   - the session reported with `SWS_DM_00696.ara::diag::Conversation::GetDiagnosticSession`_ to
     `ara::diag::SessionControlType.kDefaultSession`_
   - the security level reported with `SWS_DM_00698.ara::diag::Conversation::GetDiagnosticSecurityLevel`_ to
     `ara::diag::SecurityLevelType.kLocked`_

   of the assigned `ara::diag::Conversation`_ class instance.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00843

      Verify if:
      1) the Diagnostic Server resets the field values of the assigned DiagnosticConversation Service Instance to its predefined initial values, when the life-cycle of a Diagnostic Conversation ends

Besides the described informative character of the `ara::diag::Conversation`_ class Interface, it also provides methods
for interaction with the state of a `Diagnostic Conversation`_.

.. sw_req:: Default session change trigger from AAs
   :id: SWS_DM_00842
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If `SWS_DM_00701.ara::diag::Conversation::ResetToDefaultSession`_ method is called, the `Diagnostic Server instance`_
   shall complete the latest ongoing request and then switch the Diagnostic Session of this `Diagnostic Conversation`_ to
   Default Session.

   (`RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00842

      Verify if:
      1) the Diagnostic Server completes the latest ongoing request and then switches the Diagnostic Session of this Diagnostic Conversation to Default Session, when diag::Conversation::ResetToDefaultSession is called on a DiagnosticConversation Service Instance with assigned Diagnostic Conversation,


Assignment of UDS requests to Diagnostic Conversations
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

A UDS request is always processed within the context of a `Diagnostic Conversation`_. On reception, the `Diagnostic
Server instance`_ has to choose from the following three options:

- assign the UDS request to an existing `Diagnostic Conversation`_,
- establish a new `Diagnostic Conversation`_ and assign the UDS request to this `Diagnostic Conversation`_,
- reject the UDS request.

The evaluation which option to choose involves several steps that are summarized in Figure `UDS request assignment to a
Diagnostic Conversation and Prioritization`_. The following requirements provide the details.

.. _`UDS request assignment to a Diagnostic Conversation and Prioritization`:

.. figure:: img/RequestToDiagnosticConversationAssignment.png

   UDS request assignment to a Diagnostic Conversation and Prioritization

.. sw_req:: Procedure to assign UDS requests to Diagnostic Conversations
   :id: SWS_DM_00425
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall handle a newly received UDS request as specified in Figure `UDS request
   assignment to a Diagnostic Conversation and Prioritization`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00425

      Verify if:
      1) the Diagnostic Server handles a new received UDS request along the given figure

.. sw_req:: Assigning a UDS request to an existing Diagnostic Conversation
   :id: SWS_DM_00426
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   If a UDS request is received and there already exists a Diagnostic Conversation associated to the transmitting
   Diagnostic Client, then the `Diagnostic Server instance`_ shall assign this UDS request to the same `Diagnostic
   Conversation`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00426

      Verify if:
      1) the Diagnostic Server uses an existing diagnostic conversation, when the diagnostic client already transmitted UDS requests before.

Note that the assignment of a UDS request to a Diagnostic Conversation does not necessarily mean that the UDS request
is actually processed, see [:need:`SWS_DM_00433`].


Prioritization
""""""""""""""

If the `Diagnostic Server instance`_ lacks resources for new Diagnostic Conversations, a prioritization of the
requested Diagnostic Conversation against existing Diagnostic Conversations shall take place. For a `Diagnostic Server
instance`_ , prioritization is required in case of an existing Diagnostic Conversation in non-default session.

.. sw_req:: Priority of a Diagnostic Conversation
   :id: SWS_DM_00427
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine
   :reject_reason: Priority Check is implemented at DoIP Layer for wave3

   The `Diagnostic Server instance`_ shall take as the priority of a `Diagnostic Conversation`_ the respective value
   provided by `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ that established the
   `Diagnostic Conversation`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00427

      Verify if:
      1) the Diagnostic Server takes the priority, given by the transport layer, as priority of the diagnostic conversation.

.. sw_req:: Treatment of priority values
   :id: SWS_DM_00428
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine
   :reject_reason: Priority Check is implemented at DoIP Layer for wave3

   The `Diagnostic Server instance`_ shall consider a lower value as higher priority and vice versa. In particular,
   priority value 0 represents highest priority.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00428

      Verify if:
      1) the Diagnostic Server treats lower priority values as of higher priority

.. sw_req:: Prioritization in active non-default session
   :id: SWS_DM_00429
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine
   :reject_reason: Priority Check is implemented at DoIP Layer for wave3

   If a `Diagnostic Conversation`_ is in non-default session, the Diagnostic Server shall compare the priority of the
   requested `Diagnostic Conversation`_ against the priority of the given `Diagnostic Conversation`_ in non-default
   session. If the priority of the requested `Diagnostic Conversation`_ is higher than the priority of the `Diagnostic
   Conversation`_ in non-default Session, the `Diagnostic Server instance`_ shall replace the `Diagnostic Conversation`_
   in non- default session by the requested `Diagnostic Conversation`_ according to [:need:`SWS_DM_00431`] and assign the
   UDS request to the newly established `Diagnostic Conversation`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00429

      Verify if:
      1) the Diagnostic Server replaces a diagnostic conversation in non-default session only with a diagnostic conversation of higher priority

.. sw_req:: Prioritization against all Diagnostic Conversations in active default session
   :id: SWS_DM_00430
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   On prioritization, the `Diagnostic Server instance`_ shall compare the priority of the requested `Diagnostic
   Conversation`_ against the priorities of the existing Diagnostic Conversations:

   - If all priorities of the existing `Diagnostic Conversation`_\ s are higher or equal to the priority of the requested
     `Diagnostic Conversation`_, the `Diagnostic Server instance`_ shall refuse the UDS request according to
     [:need:`SWS_DM_00049`] and [:need:`SWS_DM_00290`].
   - If some priority of the existing `Diagnostic Conversation`_\ s is lower than the priority of the requested `Diagnostic
     Conversation`_, the `Diagnostic Server instance`_ shall replace the `Diagnostic Conversation`_ of lowest priority by
     the requested `Diagnostic Conversation`_ according to [:need:`SWS_DM_00431`] and assign the UDS request to the newly
     established `Diagnostic Conversation`_.

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00430

      Verify if:
      1) in case all diagnostic conversations are occupied the Diagnostic Server compares the priority of the requested diagnostic conversation against all the existing diagnostic conversations
      2) in case all the existing diagnostic conversations are of higher / equal priority the UDS request gets rejected
      3) in case on existing diagnostic conversations are of lower priority, than the one with the lowest prio (preferred one in default session) gets replaced


Replacement of Diagnostic Conversations and initial values
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Replacement of Diagnostic Conversations
   :id: SWS_DM_00431
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine
   :reject_reason: Priority Check is implemented at DoIP Layer for wave3

   On replacement of a given `Diagnostic Conversation`_ by a requested `Diagnostic Conversation`_, the `Diagnostic Server
   instance`_ shall cancel the given `Diagnostic Conversation`_ according to [:need:`SWS_DM_00482`] and establish a new
   `Diagnostic Conversation`_ as requested.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00431

      Verify if:
      1) the Diagnostic Server is cancelling the diagnostic conversation, which gets replaced

.. sw_req:: Initial values for Diagnostic Conversation
   :id: SWS_DM_00856
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_security, SC_dia_coreplugin_engine


   For a newly established Diagnostic Conversation, the `Diagnostic Server instance`_ shall use the following initial
   values:

   - Session set to Default Session (\ `ara::diag::SessionControlType.kDefaultSession`_\ ), which is synonymous with
     returning an according `ara::diag::SessionControlType`_ when
     `SWS_DM_00696.ara::diag::Conversation::GetDiagnosticSession`_ is called and
   - Security Level set to status Locked (\ `ara::diag::SecurityLevelType.kLocked`_\ ), which is synonymous with returning
     an according `ara::diag::SecurityLevelType`_ when `SWS_DM_00698.ara::diag::Conversation::GetDiagnosticSecurityLevel`_
     is called .

   (`RS_Diag_04166`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00856

      Verify if
      1) DM init the conversation properly with session set to DefaultSession and Security Level set to Locked status


Refusal of incoming diagnostic request
""""""""""""""""""""""""""""""""""""""

.. sw_req:: Refusal of diagnostic request due to busy Diagnostic Conversation
   :id: SWS_DM_00433
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip

   If a UDS request is assigned to a `Diagnostic Conversation`_ that has not finished processing of a formerly assigned
   UDS request, then the `Diagnostic Server instance`_ shall ignore the new UDS request according to
   [:need:`SWS_DM_00386`].

   (`RS_Diag_04020`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00433

      Verify if
      1) DM returns a NACK 0x8 on DoIP in case the diagnostic client sends next request (physical or functional addressed) while the previous request (physical or functional addressed) is not fully processed.

      2) DM returns a positive ACK on DoIP in case the diagnostic client sends a functionally addressed TesterPresent request with SPRMIB= True (0x3E 0x80) while the previous request (physical or functional addressed) is not fully processed.


.. sw_req:: Refusal of diagnostic request due to prioritization with BusyRepeatRequest
   :id: SWS_DM_00049
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine
   :reject_reason: Priority Check is implemented at DoIP Layer for wave3


   If prioritization demands refusal of an incoming UDS request and the configuration parameter
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.responseOnSecondDeclinedRequest`_ is TRUE, the `Diagnostic Server instance`_ shall accept this
   request according to [:need:`SWS_DM_00385`] without further processing and a negative response with NRC 0x21
   (BusyRepeatRequest) shall be issued for this request.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00049

      Verify if:
      1) the Diagnostic Server gives a negative response with NRC 0x21 in case an UDS request is rejected and the parameter DiagnosticCommonProps.responseOnSecondDeclinedRequest is set to TRUE

.. sw_req:: Refusal of diagnostic request due to prioritization without response
   :id: SWS_DM_00290
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   If prioritization demands refusal of an incoming UDS request and the configuration parameter
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.responseOnSecondDeclinedRequest`_ is FALSE, the `Diagnostic Server instance`_ shall ignore this
   request according to [:need:`SWS_DM_00386`] without further processing and no response shall be issued.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00290

      Verify if:
      1) the Diagnostic Server gives no response in case an UDS request is rejected and the parameter DiagnosticCommonProps.responseOnSecondDeclinedRequest is set to FALSE


Handling Authentication State and DynamicAccessLists
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

This chapter describes the interfaces available to the application for handling of the Authentication States of the
Diagnostic Clients and their corresponding DynamicAccessLists. The parts specified in this chapter are independent of
the parts specified for the UDS Service Authentication (0x29), and may be used also with custom methods for
authentication of clients.


ExternalAuthentication
""""""""""""""""""""""

In AUTOSAR Adaptive, a major part of the client authentication process is handled in the Application. It is therefore
necessary for the application to convey the Authentication state to the `Diagnostic Server instance`_ of the `DM`_.
Since the `Diagnostic Server instance`_ must handle the Authentication States and Roles independently for each
`Diagnostic Client`_, the Application must first receive a ClientAuthentication instance from the `DM`_. This can be
done using the class `ara::diag::ExternalAuthentication`_.

.. sw_req:: Get ClientAuthentication Instance
   :id: SWS_DM_01202
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_udsservices

   If the application calls any of the overloaded methods `SWS_DM_01199.ara::diag::ExternalAuthentication::Get`_ of the
   class `ara::diag::ExternalAuthentication`_, the Diagnostic Manager shall return an instance of the
   `ara::diag::ClientAuthentication`_ class that is handling the Authentication State of the passed metaInfo or Diagnostic
   Client Address.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01202

      Verify if
      1) the instance of ara::diag::ClientAuthentication returned by the function can be used to set / get the Authentication State of the tester that made the request.

.. sw_req:: GetAll ClientAuthentication Instance
   :id: SWS_DM_01203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_udsservices

   If the application calls the method `SWS_DM_01201.ara::diag::ExternalAuthentication::GetAll`_ of the class
   `ara::diag::ExternalAuthentication`_, the `Diagnostic Server instance`_ shall return all the existing instances of the
   `ara::diag::ClientAuthentication`_ class.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01203

      Verify if
      1) the number of instances returned by the function matches the configuration in the SoftwareClusterDiagnosticProps.externalAuthentication.


ClientAuthentication
""""""""""""""""""""

Once the Application has received an instance of the `ara::diag::ClientAuthentication`_ class, it may pass the
Authentication State and Authentication Roles to the Diagnostic Manager using this instance. The `Diagnostic Server
instance`_ maintains the Authentication State and Authentication Role for each `Diagnostic Conversation`_.

.. sw_req:: Default Authentication Role
   :id: SWS_DM_01204
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The DiagnosticAuthRole(s) with attribute \`\`isDefault'' set to TRUE shall be considered by the `Diagnostic Server
   instance`_ as the Default Authentication Role(s) of clients in the Authentication State
   `ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01204

      1) Execution of a service for which configured roles has attribute \`\`isDefault'' set to TRUE shall be successful with current authentication state of Client being ara::diag::ClientAuthentication::DiagAuthState::kDeAuthenticated.

.. sw_req:: Default Authentication State
   :id: SWS_DM_01205
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On startup, the default Authentication state for a client shall be
   \``ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_'.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01205

      1) On call to ClientAuthentication::GetSate after startup, DM returns Authentication state as DiagnosticAuthState.kDeAuthenticated of the client.

.. sw_req:: Set AuthenticationRole
   :id: SWS_DM_01206
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the application calls the `SWS_DM_01142.ara::diag::ClientAuthentication::Authenticate`_ method of the class
   `ara::diag::ClientAuthentication`_, the `Diagnostic Server instance`_ shall set the Authentication State of the
   `ara::diag::ClientAuthentication`_ instance to `ara::diag::ClientAuthentication::DiagnosticAuthState.kAuthenticated`_
   and the Authentication Role of the `ara::diag::ClientAuthentication`_ instance to the user role(s) that are passed in
   the method call. The Diagnostic Server Instance shall return an instance of the
   `ara::diag::ClientAuthenticationHandle`_ to the application.

   (`RS_Diag_04240`_)

   .. verify:: Verify setting of authentication role(s) on client with valid roles.
      :id: VC_SWS_DM_01206_1

      1) on call to ara::diag::ClientAuthentication::Authenticate with valid roles(s), the DM sets the authentication state of the ara::diag::ClientAuthentication instance to ara::diag::ClientAuthentication::DiagnosticAuthState.kAuthenticated state,
      2) after call to ara::diag::ClientAuthentication::Authenticate with a certain role, a service which is not accessible without this role is now successful.
      3) the DM returns the ara::diag::ClientAuthenticationHandle to the application.

   .. verify:: Verify setting of authentication role(s) on client with invalid roles.
      :id: VC_SWS_DM_01206_2

      1)  On call to ara::diag::ClientAuthentication::Authenticate with invalid roles(s) i.e a role not configured in DEXT, DM does not authenticate the client.

.. sw_req:: Get Authentication State
   :id: SWS_DM_01207
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the application calls the `SWS_DM_01143.ara::diag::ClientAuthentication::GetState`_ method of the class
   `ara::diag::ClientAuthentication`_, the `Diagnostic Server instance`_ shall return the current Authentication State of
   the Client.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01207

      Verify if
      1) on call to ara::diag::ClientAuthentication::GetState, the DM returns current authentication state of the client to the application.

.. sw_req:: Authentication State Change Notifier
   :id: SWS_DM_01208
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the application calls the method `SWS_DM_01144.ara::diag::ClientAuthentication::SetNotifier`_ of the class
   `ara::diag::ClientAuthentication`_, the `Diagnostic Server instance`_ shall call the passed notifier-function whenever
   there is a change in the Authentication State of the client.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01208

      Verify if
      1) the DM calls the notifier function passed via ara::diag::ClientAuthentication::SetNotifier method, whenever there is changes in the authentication state of the client.

.. sw_req:: Temporarily change Default Roles
   :id: SWS_DM_01209
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the client is in `ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_ state and the application
   calls the method `SWS_DM_01141.ara::diag::ClientAuthentication::OverrideDefaultRoles`_ of the class
   `ara::diag::ClientAuthentication`_, the `Diagnostic Server instance`_ shall change the default roles of the client to
   the passed \`defaultRoles' for a time period passed in the parameter \`timeout'. On successful execution of this
   method, the `Diagnostic Server instance`_ shall return an instance of the `ara::diag::ClientAuthenticationHandle`_ to
   the application.

   (`RS_Diag_04239`_)

   .. verify:: Verify OverrideDefaultRoles with valid parameters
      :id: VC_SWS_DM_01209_1

      Verify if
      1) after call to ara::diag::ClientAuthentication::OverrideDefaultRoles with a certain role, a service which is not accessible without this role is now successful.
      2) after call to ara::diag::ClientAuthentication::OverrideDefaultRoles with a certain role and waiting for the timeout to expire, a service which is not accessible without this role is no more successful.
      3) the DM returns the ara::diag::ClientAuthenticationHandle to the application.

   .. verify:: Verify OverrideDefaultRoles with invalid roles
      :id: VC_SWS_DM_01209_2

      Verify if
      1) after call to ara::diag::ClientAuthentication::OverrideDefaultRoles with a role not defined in DEXT, DM returns an error.


.. sw_req:: DeAuthenticate due to client inactivity
   :id: SWS_DM_01210
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   In Default Session, if a client is in `ara::diag::ClientAuthentication::DiagnosticAuthState.kAuthenticated`_ state, and
   no diagnostic request is received from the client for a time period
   :ref:`DiagnosticAuthentication<ARMetaClass_DiagnosticAuthentication>`.\
   `DiagnosticAuthentication.authenticationTimeout`_, the `Diagnostic Server instance`_ shall set the Authentication State
   of the client to `ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01210

      1) after client is in Authenticated state, wait for DiagnosticAuthentication.authenticationTimeout to expire.
      2) call to ara::diag::ClientAuthentication::GetSate shall return DiagnosticAuthState.kDeAuthenticated state.

.. sw_req:: Transition to DeAuthenticated state on S3server timeout
   :id: SWS_DM_01211
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On an S3 Server timeout, the `Diagnostic Server instance`_ shall reset the Authentication State of all clients to
   `ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01211

      1) after client is in Authenticated state ,wait for S3 Server timer to expire.
      2) call to ara::diag::ClientAuthentication::GetSate shall return DiagnosticAuthState.kDeAuthenticated state.

.. sw_req:: Transition from Authenticated to DeAuthenticated State
   :id: SWS_DM_01212
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the Authentication State of a Client changes from
   `ara::diag::ClientAuthentication::DiagnosticAuthState.kAuthenticated`_ to
   `ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_, the `Diagnostic Server instance`_ shall

   - set the Authentication Role of the Client to the default roles as defined in [:need:`SWS_DM_01204`]
   - clear all DynamicAccessList entries associated with the Client

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01212

      1) after client is in Authenticated state ,wait for DiagnosticAuthentication.authenticationTimeout to expire.
      2) call to ara::diag::ClientAuthentication::GetSate shall return DiagnosticAuthState.kDeAuthenticated state.
      3) only services for which configured roles has attribute \`\`isDefault'' set to TRUE, service shall be successful


ClientAuthenticationHandle
""""""""""""""""""""""""""

A `ara::diag::ClientAuthenticationHandle`_ instance is provided to the application by the `Diagnostic Server
instance`_, when either an `SWS_DM_01141.ara::diag::ClientAuthentication::OverrideDefaultRoles`_ method or an
`SWS_DM_01142.ara::diag::ClientAuthentication::Authenticate`_ method is successfully completed.

The Diagnostic Manager maintains a \`\`DynamicAccessList'' for every client that is authenticated. The
DynamicAccessList may provide additional access of Diagnostic Resources to an authenticated client apart from the
configurations described in the Diagnostic Extract. The DynamicAccessList and the Authentication Status may be
controlled by the application using the `ara::diag::ClientAuthenticationHandle`_.

.. sw_req:: Set DynamicAccessList
   :id: SWS_DM_01213
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the application calls the `SWS_DM_01153.ara::diag::ClientAuthenticationHandle::Set`_ method of the class
   `ara::diag::ClientAuthenticationHandle`_, the `Diagnostic Server instance`_ shall replace the DynamicAccessList of the
   authenticated client with the DynamicAccessList passed by the application.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01213

      Verify that when the ara::diag::ClientAuthenticationHandle::Set method is called, the Diagnostic Server instance successfully replaces the authenticated client's DynamicAccessList with the new DynamicAccessList provided by the application.
      This should be confirmed by comparing the DynamicAccessList content before and after the method execution.

.. sw_req:: Default DynamicAccessList
   :id: SWS_DM_01214
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On startup, the DynamicAccessList of all clients shall be empty.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01214

      Verify that upon startup, the DynamicAccessList for all clients is empty by inspecting the initial state of the DynamicAccessList for each client before any operations are performed.

.. sw_req:: Extend the DynamicAccessList
   :id: SWS_DM_01215
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the application calls the `SWS_DM_01152.ara::diag::ClientAuthenticationHandle::Append`_ method of the class
   `ara::diag::ClientAuthenticationHandle`_, the `Diagnostic Server instance`_ shall extend the DynamicAccessList of the
   authenticated client with the DynamicAccessList passed by the application.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01215

      <Verification criteria text>

.. sw_req:: Revoke an authentication
   :id: SWS_DM_01216
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the application calls the `SWS_DM_01154.ara::diag::ClientAuthenticationHandle::Revoke`_ method of the class
   `ara::diag::ClientAuthenticationHandle`_, the `Diagnostic Server instance`_ shall set the Authentication State of the
   client to \``ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated`_'.

   (`RS_Diag_04240`_)

   .. verify:: Revoke an Authentication
      :id: VC_SWS_DM_01216_1

      Verify that after the call to the Revoke method, the Authentication State of the client is set to ara::diag::ClientAuthentication::DiagnosticAuthState.kDeAuthenticated.

   .. verify:: Revoke an Overriden default roles
      :id: VC_SWS_DM_01216_2

      Verify that call to the Revoke method clears any overriden default roles.

.. sw_req:: Refresh timeouts
   :id: SWS_DM_01217
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If an application calls the method `SWS_DM_01155.ara::diag::ClientAuthenticationHandle::Refresh`_ of the class
   `ara::diag::ClientAuthenticationHandle`_, the `Diagnostic Server instance`_ shall perform one of the following:

   - If the `ara::diag::ClientAuthenticationHandle`_ was returned by the
     `SWS_DM_01141.ara::diag::ClientAuthentication::OverrideDefaultRoles`_ method, refresh the time period for which the
     OverrideDefaultRoles is valid. Refer [:need:`SWS_DM_01209`].
   - If the `ara::diag::ClientAuthenticationHandle`_ was returned by the
     `SWS_DM_01142.ara::diag::ClientAuthentication::Authenticate`_ method, refresh the client inactivity time period. Refer
     [:need:`SWS_DM_01210`].

   (`RS_Diag_04240`_)

   .. verify:: Verification of ClientAuthenticationHandle Refresh Behavior (handle returned by ara::diag::ClientAuthentication::OverrideDefaultRoles)
      :id: VC_SWS_DM_01217_01

      Verify that when an application calls the method `SWS_DM_01155.ara::diag::ClientAuthenticationHandle::Refresh`_ of the class
      `ara::diag::ClientAuthenticationHandle`_ returned by the `SWS_DM_01141.ara::diag::ClientAuthentication::OverrideDefaultRoles`_ method,
      the time period for which the OverrideDefaultRoles is valid gets refreshed.


   .. verify:: Verification of ClientAuthenticationHandle Refresh Behavior (handle returned by ara::diag::ClientAuthentication::Authentication)
      :id: VC_SWS_DM_01217_02

      Verify that when an application calls the method SWS_DM_01155.ara::diag::ClientAuthenticationHandle::Refresh`_ of the class
      `ara::diag::ClientAuthenticationHandle`_ returned by the `SWS_DM_01142.ara::diag::ClientAuthentication::Authenticate`_ method,
      the client inactivity time period is refreshed ( as described in :need:`SWS_DM_01210`).



DynamicAccessList Creation and Update
"""""""""""""""""""""""""""""""""""""

The Diagnostic Manager provides an interface to allow the application to build a DynamicAccessList. The
DynamicAccessList is a series of diagnostic request patterns that provide additional access of diagnostic resources to
an authenticated client. The DynamicAccessList may be created by the application using the C++ methods described in
this chapter.

.. sw_req:: Building a new DynamicAccessList
   :id: SWS_DM_01218
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If any of the overloads of the method `SWS_DM_01164.ara::diag::DiagnosticServiceDynamicAccessList::MakeServiceBuilder`_
   of the class `ara::diag::DiagnosticServiceDynamicAccessList`_ is called by the application, the `Diagnostic Server
   instance`_ shall create a new DynamicAccessList beginning with the single-byte or byte-string pattern passed by the
   application. The `Diagnostic Server instance`_ shall return an instance of the class
   `ara::diag::DynamicAccessListDiagServiceBuilder`_ to the application.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01218

      Verify that when any overload of the ara::diag::DiagnosticServiceDynamicAccessList::MakeServiceBuilder method is called, the Diagnostic Server instance
      creates a new DynamicAccessList starting with the provided single-byte or byte-string pattern, and returns an instance of ara::diag::DynamicAccessListDiagServiceBuilder to the application.

.. sw_req:: Adding patterns to a DynamicAccessList
   :id: SWS_DM_01219
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If any of the overloads of the method `SWS_DM_01175.ara::diag::DynamicAccessListDiagServiceBuilder::Add`_ of the class
   `ara::diag::DynamicAccessListDiagServiceBuilder`_ are called by the application, the `Diagnostic Server instance`_
   shall add the requested pattern to the DynamicAccessList of the client and return an instance of the same
   `ara::diag::DynamicAccessListDiagServiceBuilder`_ object to the application.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01219

      Verify that when any overload of the ara::diag::DynamicAccessListDiagServiceBuilder::Add method is invoked, the Diagnostic Server instance
      adds the specified pattern to the client's DynamicAccessList and returns an instance of the same ara::diag::DynamicAccessListDiagServiceBuilder object to the application.

The returned instance of the same object may be used by the application to further add patterns to the
DynamicAccessList.

.. sw_req:: Adding wildcards to a DynamicAccessList
   :id: SWS_DM_01220
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the method `SWS_DM_01178.ara::diag::DynamicAccessListDiagServiceBuilder::Any`_ of the class
   `ara::diag::DynamicAccessListDiagServiceBuilder`_ is called by the application, the `Diagnostic Server instance`_ shall
   add the passed number of bytes to the DynamicAccessList, but shall not consider them during pattern matching.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01220

      <Verification criteria text>

For Example, 22F1XX could be used in the pattern to add all ReadDataByIdentifier Requests for DIDs beginning with 0xF1
to the DynamicAccessList.

.. sw_req:: End patterns of a DynamicAccessList
   :id: SWS_DM_01221
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If any of the overloads of the method `SWS_DM_01179.ara::diag::DynamicAccessListDiagServiceBuilder::EndsWith`_ of the
   class `ara::diag::DynamicAccessListDiagServiceBuilder`_ are called by the application, the `Diagnostic Server
   instance`_ shall add the requested pattern to the end of the DynamicAccessList.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01221

      <Verification criteria text>

.. sw_req:: Finalize a DynamicAccessList
   :id: SWS_DM_01222
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method `SWS_DM_01181.ara::diag::DynamicAccessListDiagServiceBuilder::Build`_ of the class
   `ara::diag::DynamicAccessListDiagServiceBuilder`_ is called by the application, the `Diagnostic Server instance`_ shall
   finalize the DynamicAccessList.

   (`RS_Diag_04240`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01222

      Verify that when the ara::diag::DynamicAccessListDiagServiceBuilder::Build method is called, the Diagnostic Server instance successfully finalizes the DynamicAccessList.

After successful execution of this method, the application may use the created DynamicAccessList as described in
[:need:`SWS_DM_01213`].


Diagnostic Service Authentication checks
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The UDS service Authentication (0x29) is used by the `ECU`_ as a means to identify the client and provide the relevant
access to diagnostic resources, based on the client's \`role'. Depending on the authenticated role and the access-list,
a dynamic set of diagnostic services is available to the client. The `Diagnostic Server instance`_ verifies if a
received diagnostic service is accessible to the client or not.

.. sw_req:: Diagnostic service role verification
   :id: SWS_DM_01223
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   The `Diagnostic Server instance`_ shall check if a diagnostic service execution is permitted in the current
   Authentication State and Authentication Role (Refer [:need:`SWS_DM_01206`]). The roles that are allowed to execute the
   diagnostic services are configured with the parameter
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.DiagnosticAccessPermission.DiagnosticAuthRole.
   The `Diagnostic Server instance`_ shall perform the following checks in the order given below. If a check grants access
   to a service, the remaining checks are skipped and the service is processed by the `Diagnostic Server instance`_.

   - Checks on service ID level
   - Checks on service ID and sub-function level
   - Checks for services with one or multiple DIDs
   - Check on dynamically defined DIDs
   - Checks on service 0x31 per sub-function
   - Checks on service 0x19 parameter MemorySelection

   (`RS_Diag_04233`_)

   .. verify:: Authentication State and Role Verification
      :id: VC_SWS_DM_01223_01

      Verify that the Diagnostic Server instance checks whether a diagnostic service execution is permitted in the current Authentication State and Authentication Role.
      The system should only permit execution if it matches the conditions defined in [SWS_DM_01206].

   .. verify:: Diagnostic Access Permission Verification
      :id: VC_SWS_DM_01223_02

      Verify that the system utilizes the configured roles in the DiagnosticAccessPermission.DiagnosticAuthRole parameter, use the system configuration to perform test cases with different DiagnosticAuthRoles.
      The system should only grant access to roles that are defined in the configuration.

   .. verify:: Service ID Level Check Verification
      :id: VC_SWS_DM_01223_03

      Verify that the Diagnostic Server instance correctly checks if a diagnostic service execution is permitted at the Service ID level.
      The Diagnostic Server instance should allow execution if the service ID level check grants access.

   .. verify:: Service ID and Sub-Function Level Check Verification
      :id: VC_SWS_DM_01223_04

      Verify that the Diagnostic Server instance correctly checks if a diagnostic service execution is permitted at both the Service ID and sub-function levels.
      The Diagnostic Server instance should allow execution if the service ID and sub-function level check grants access.

   .. verify:: Services with One or Multiple DIDs Check Verification
      :id: VC_SWS_DM_01223_05

      Verify that the Diagnostic Server instance correctly checks if a diagnostic service execution with one or multiple DIDs is permitted.
      The Diagnostic Server instance should allow execution if the check for services with one or multiple DIDs grants access.

   .. verify:: Dynamically Defined DIDs Check Verification
      :id: VC_SWS_DM_01223_06

      Verify that the Diagnostic Server instance correctly checks if a diagnostic service execution with dynamically defined DIDs is permitted.
      The Diagnostic Server instance should allow execution if the check for dynamically defined DIDs grants access.

   .. verify:: Service 0x31 per Sub-Function Check Verification
      :id: VC_SWS_DM_01223_07

      Verify that the Diagnostic Server instance correctly checks if a diagnostic service execution for service 0x31 per sub-function is permitted.
      The Diagnostic Server instance should allow execution if the check for service 0x31 per sub-function grants access.

   .. verify:: Service 0x19 MemorySelection Parameter Check Verification
      :id: VC_SWS_DM_01223_08

      Verify that the Diagnostic Server instance correctly checks if a diagnostic service execution for service 0x19 parameter MemorySelection is permitted.
      The Diagnostic Server instance should allow execution if the check for service 0x19 parameter MemorySelection grants access.


.. sw_req:: Diagnostic service dynamic access-rights verification
   :id: SWS_DM_01224
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the check in [:need:`SWS_DM_01223`] is unsuccessful, the `Diagnostic Server instance`_ shall additionally check if
   the requested Diagnostic Service is allowed by the client DynamicAccessList (Refer [:need:`SWS_DM_01213`]).

   (`RS_Diag_04233`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01224

      Verify that if the check in SWS_DM_01223 fails, the Diagnostic Server instance additionally checks if the requested Diagnostic Service is permitted by the
      client's DynamicAccessList, as specified in SWS_DM_01213.

.. sw_req:: Response behavior of services without access rights
   :id: SWS_DM_01225
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   If the service execution verification fails due to a failed check in scope of [:need:`SWS_DM_01223`] and
   [:need:`SWS_DM_01224`], the `Diagnostic Server instance`_ shall send a negative Response with `NRC`_ \`0x34
   (authenticationRequired)' and stop the service processing.

   (`RS_Diag_04233`_)

   .. verify:: NRC 0x34 Response Verification
      :id: VC_SWS_DM_01225_01

      Verify that a service execution failure (due to SWS_DM_01223 and SWS_DM_01224) results in a negative response with NRC 0x34 (authenticationRequired) from the Diagnostic Server instance.

   .. verify:: Service Processing Stop Verification
      :id: VC_SWS_DM_01225_02

      Verify that if the Diagnostic Server Instance returns the NRC code ``0x34`` to the tester, then the service is not executed (for instance, the ``ara::diag`` API function is not called).


UDS request Validation/Verification
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Validation Steps and Order
   :id: SWS_DM_00096
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall execute the request validation, negative response code determination and
   processing according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_, `RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00096

      Verify if
      1)the Diagnostic Server executes the request validation, negative response code determination and processing according to ISO 14229 spec figure 5

ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ describes a common processing for all requests in \`\`Figure 5 -- General
server response behavior''. There are further optional `SID`_ specific processing sequences. This document describes
the `Diagnostic Server instance`_ behavior for certain types of checks:

- **manufacturer specific failure detected?** Decision by applying manufacturer specific checks according to
  section `Manufacturer and Supplier Permission Checks and Confirmation`_
- **SID supported?** Decision according to section `Supported service checks`_
- **SID supported in active session?** Decision according to section `Session and Security Checks`_
- **SID security check o.k.?** Decision according to section `Session and Security Checks`_
- **supplier-specific failure detected?** Decision by applying supplier-specific checks according to
  section `Manufacturer and Supplier Permission Checks and Confirmation`_

.. sw_req:: Abort on failed verification step
   :id: SWS_DM_00097
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   Whenever one of the verification steps fails, further processing of the request shall be aborted and a negative
   response shall be sent back.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00097

      Verify if
      1) further processing of a request is aborted and a negative response is sent back, whenever one of the verification steps fails,

The negative response code to be used will be defined in each step described in the following sections.


UDS request format checks
"""""""""""""""""""""""""

.. sw_req:: UDS message checks
   :id: SWS_DM_00098
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether the diagnostic request is syntactically correct. I.e. whether it
   conforms to ISO 14229-1 message format specification. If it does not conform, the Verification shall be considered as
   failed and the negative response code shall be 0x13 (\ *incorrectMessageLengthOrInvalidFormat*\ ).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00098

      Verify if
      1) the Diagnostic Server checks, whether the diagnostic request is syntactically correct. I.e. whether it conforms to ISO 14229-1 message format specification.

      2) the Verification is considered as failed and the negative response code is 0x13 (incorrectMessageLengthOrInvalidFormat) , when it does not conform to case 1


Supported service checks
""""""""""""""""""""""""

.. sw_req:: Supported Service SID level checks
   :id: SWS_DM_00099
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether there is a configured internal or external service processor for
   the incoming diagnostic request. If there is no service processor on `SID`_ level, the Verification shall be considered
   as failed and the negative response code shall be 0x11 (\ *serviceNotSupported*\ ).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00099

      Verify if
      1) the Diagnostic Server checks, whether there is a configured internal or external service processor for the incoming diagnostic request.

      2) the Verification is considered as failed and the negative response code is 0x11 (serviceNotSupported), when there is no service processor on SID level

.. sw_req:: Supported Service subfunction level checks
   :id: SWS_DM_00100
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether there is a configured internal or external service processor for
   the incoming diagnostic request. If there exists a service processor on `SID`_ level, but not for the subfunction of
   the request, the Verification shall be considered as failed and the negative response code shall be 0x12 (\
   *subFunctionNotSupported*\ ).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00100

      Verify if
      1) the Diagnostic Server checks, whether there is a configured internal or external service processor for the incoming diagnostic request.

      2 ) the Verification is considered as failed and the negative response code is 0x12 (subFunctionNotSupported), when there exists a service processor on SID level, but not for the subfunction of the request


Session and Security Checks
"""""""""""""""""""""""""""

.. sw_req:: Session Access SID level Permission
   :id: SWS_DM_00101
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether the service processor (\
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`\ ), which is assigned to handle the service has
   the permission to process the service in the current Diagnostic Session according to its
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.\
   `DiagnosticAccessPermission.diagnosticSession`_. If
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>` has no access permissions in the current
   Diagnostic Session and:

   - either the `SID`_ of the service has no subfunction
   - or all other sub-functions also have no access permissions in the current Diagnostic Session,

   the Verification shall be considered as failed and the negative response code shall be 0x7F (\
   *serviceNotSupportedInActiveSession*\ ).

   (`RS_Diag_04203`_, `RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00101

      Verify if
      1) the Diagnostic Server checks whether the service processor (DiagnosticServiceInstance), which is assigned to handle the service has the permission to process the service in the current Diagnostic Session according to its DiagnosticAccessPermission.DiagnosticAccessPermission.diagnosticSession.

      2) the Verification is considered as failed and the negative response code is 0x7F (serviceNotSupportedInActiveSession), when DiagnosticServiceInstance has no access permissions in the current Diagnostic Session and:

       a) when either the SID of the service has no subfunction

       b) or when all other sub-functions also have no access permissions in the current Diagnostic Session

.. sw_req:: Session Access subfunction level Permission
   :id: SWS_DM_00102
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether the service processor (\
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`\ ), which is assigned to handle the service has
   the permission to process the service in the current Diagnostic Session according to its
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.\
   `DiagnosticAccessPermission.diagnosticSession`_. If
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>` has no access permissions in the current
   Diagnostic Session and:

   - the `SID`_ of the service has subfunctions
   - and at least one other sub-functions has access permissions in the current Diagnostic Session,

   the Verification shall be considered as failed and the negative response code shall be 0x7E (\
   *subFunctionNotSupportedInActiveSession*\ ).

   (`RS_Diag_04203`_, `RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00102

      Verify if
      1) the Diagnostic Server checks, whether the service processor (DiagnosticServiceInstance), which is assigned to handle the service has the permission to process the service in the current Diagnostic Session according to its DiagnosticAccessPermission.DiagnosticAccessPermission.diagnosticSession.

      2) the Verification is considered as failed and the negative response code is 0x7E (subFunctionNotSupportedInActiveSession), when DiagnosticServiceInstance has no access permissions in the current Diagnostic Session and:

       a) when the SID of the service has subfunctions

       b) and at least one other sub-functions has access permissions in the current Diagnostic Session,

.. sw_req:: Security Access level Permission
   :id: SWS_DM_00103
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether the service processor (\
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`\ ), which is assigned to handle the service has
   the permission to process the service in the current Security-Level according to its
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.\
   `DiagnosticAccessPermission.securityLevel`_. If :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`
   has no access permissions in the current Security-Level, the Verification shall be considered as failed and the
   negative response code shall be 0x33 (\ *securityAccessDenied*\ ).

   (`RS_Diag_04203`_, `RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00103

      Verify if
      1) the Diagnostic Server checks, whether the service processor (DiagnosticServiceInstance), which is assigned to handle the service has the permission to process the service in the current Security-Level according to its DiagnosticAccessPermission.DiagnosticAccessPermission.securityLevel.

      2) the Verification is considered as failed and the negative response code is 0x33 (securityAccessDenied), when DiagnosticServiceInstance has no access permissions in the current Security-Level

.. sw_req:: Security Access subfunction level Permission
   :id: SWS_DM_00450
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall check, whether the service processor (\
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`\ ), which is assigned to handle the service has
   the permission to process the service in the current Security Level according to its
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.\
   `DiagnosticAccessPermission.securityLevel`_. If :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`
   has no access permissions in the current Security Level and:

   - the `SID`_ of the service has subfunctions
   - and at least one other sub-functions has access permissions in the current Security Level,

   the Verification shall be considered as failed and the negative response code shall be 0x33 (\ *securityAccessDenied*\
   ).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00450

      Verify if
      1) the Diagnostic Server checks, whether the service processor (DiagnosticServiceInstance), which is assigned to handle the service has the permission to process the service in the current Security-Level according to its DiagnosticAccessPermission.DiagnosticAccessPermission.securityLevel.

      2) the Verification is considered as failed and the negative response code is 0x33 (securityAccessDenied), when DiagnosticServiceInstance has no access permissions in the current Security-Level


Manufacturer and Supplier Permission Checks and Confirmation
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Signature of Manufacturer Permission Check Method
   :id: SWS_DM_00857
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call `SWS_DM_00774.ara::diag::ServiceValidation::Validate`_, according to its
   modeled instance given by [TPS_MANI_01311] on each received request message. In case a call returned an error, the
   Verification shall be considered as failed and the negative response code shall be equal to the value of the error code
   according to [:need:`SWS_DM_00547`].

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00857

      Verify that
      1) diag::ServiceValidation::Validate() is called on each received request message for the manufacturer check

      2) the verification is considered as failed, if the function returns an error

      3) a negative response is given with the value of the error in case an error is reported, which is not equal to kNoProcessingNoResponse,

      4) no response is given and no request is processed in case the error is set to kNoProcessingNoResponse

      5) allowed NRCs can be used, i.e. vehicle manufacturer or customer specific NRCs
      Remark: Vehicle manufacturer specific NRC range as per ISO 14229-1:2013 is [0xF0 – 0xFE].

.. sw_req:: Signature of Supplier Permission Check Method
   :id: SWS_DM_00858
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call `SWS_DM_00774.ara::diag::ServiceValidation::Validate`_, according to its
   modeled instance given by [TPS_MANI_01312] on each received request message. In case a call returned an error, the
   Verification shall be considered as failed and the negative response code shall be equal to the value of the error code
   according to [:need:`SWS_DM_00547`].

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00858

      Verify that
      1) diag::ServiceValidation::Validate() is called on each received request message for the supplier check

      2) the verification is considered as failed, if the function returns an error

      3) a negative response is given with the value of the error in case an error is reported, which is not equal to kNoProcessingNoResponse,

      4) no response is given and no request is processed in case the error is set to kNoProcessingNoResponse

      5) allowed NRCs can be used, i.e. vehicle manufacturer or customer specific NRCs
      Remark: Vehicle manufacturer specific NRC range as per ISO 14229-1:2013 is [0xF0 – 0xFE].

.. sw_req:: Confirmation of service processing
   :id: SWS_DM_00859
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call the method `SWS_DM_00775.ara::diag::ServiceValidation::Confirmation`_ on
   every service instances for which `SWS_DM_00774.ara::diag::ServiceValidation::Validate`_ was called. If message
   handling results in sending a positive or negative response, the
   `SWS_DM_00775.ara::diag::ServiceValidation::Confirmation`_ call shall be deferred after reception of
   `SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation`_. In any other case, it shall be
   the last step of request processing.

   (`RS_Diag_04019`_, `RS_Diag_04172`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00859

      Verify that
      1) diag::ServiceValidation::Confirmation() is called for every service instances for which diag::ServiceValidation::Validate() was called

      2) this call is deferred after reception of TransmitConfirmation, if message handling results in sending a positive or negative response

      3) this call is the last step of request processing in any other case

.. sw_req:: No service processing
   :id: SWS_DM_00860
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If Manufacturer- or Supplier Permission Check (according to [:need:`SWS_DM_00857`] or [:need:`SWS_DM_00858`]) returns
   the error code `ara::diag::DiagUdsNrcErrc.kNoProcessingNoResponse`_, the `Diagnostic Server instance`_ shall call
   without any service processing the `SWS_DM_00775.ara::diag::ServiceValidation::Confirmation`_ with
   `ara::diag::ConfirmationStatusType`_ status parameter set to
   `ara::diag::ConfirmationStatusType.kNoProcessingNoResponse`_ and do no response message.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00860

      Verify that
      1) the function diag::ServiceValidation::Confirmation() is called without any service processing, if Manufacturer- or Supplier Permission Check return kNoProcessingNoResponse

      2) in that case no response message is sent


Condition checks
""""""""""""""""

In some cases, diagnostic functionality shall only be executed if the vehicle is in a certain state. An example is the
condition that the vehicle is stopped (vehicle speed equals 0).

.. sw_req:: Configurable environment condition checks
   :id: SWS_DM_00111
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall perform a condition check when the ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_ mentions a service specific "Condition check" in the defined `NRC`_ handling for a
   given diagnostic service. The `Diagnostic Server instance`_ shall send the configured `NRC`_ value (see
   [:need:`SWS_DM_00289`]) if the condition is not fulfilled.

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00111

      <Verification criteria text>

.. sw_req:: Condition check definition
   :id: SWS_DM_00112
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall execute a condition check according to [:need:`SWS_DM_00111`] by the presence
   of a :ref:`DiagnosticEnvironmentalCondition<ARMetaClass_DiagnosticEnvironmentalCondition>` referenced in the role
   `DiagnosticAccessPermission.environmentalCondition`_ by the processed
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`.

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00112

      <Verification criteria text>

.. sw_req:: Configurable environmental condition check execution
   :id: SWS_DM_00286
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall execute an environmental condition check before executing the requested service
   if defined. (see :ref:`DiagnosticEnvironmentalCondition<ARMetaClass_DiagnosticEnvironmentalCondition>` element from
   DEXT `DOC_TPS_2d_DiagnosticExtractTemplate`_\ ).

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00286

      <Verification criteria text>

.. sw_req:: Configurable environmental condition check criteria
   :id: SWS_DM_00287
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The environmental condition check shall be done by evaluation of the configured
   :ref:`DiagnosticEnvConditionFormula<ARMetaClass_DiagnosticEnvConditionFormula>`.

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00287

      <Verification criteria text>

The :ref:`DiagnosticEnvConditionFormula<ARMetaClass_DiagnosticEnvConditionFormula>` may reference a
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` by a
:ref:`DiagnosticEnvDataCondition<ARMetaClass_DiagnosticEnvDataCondition>` with a logical operator given as
:ref:`DiagnosticEnvCompareCondition<ARMetaClass_DiagnosticEnvCompareCondition>`.

.. sw_req:: Configurable environmental condition check evaluates to TRUE
   :id: SWS_DM_00288
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the computation of the :ref:`DiagnosticEnvConditionFormula<ARMetaClass_DiagnosticEnvConditionFormula>` evaluated to
   *TRUE*, the `Diagnostic Server instance`_ shall execute the requested service.

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00288

      <Verification criteria text>

.. sw_req:: Behavior of failed data element retrieval
   :id: SWS_DM_00970
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the retrieval of the `DiagnosticEnvDataCondition.dataElement`_ failed due to an external processor has an error of
   `ara::diag::DiagUdsNrcErrorDomain`_, the `DM`_ shall treat the
   :ref:`DiagnosticEnvConditionFormulaPart<ARMetaClass_DiagnosticEnvConditionFormulaPart>` as condition not fulfilled and
   trigger a Log and Trace message.

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00970

      <Verification criteria text>

.. sw_req:: Configurable environmental condition check evaluates to FALSE
   :id: SWS_DM_00289
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall send the `NRC`_ defined in `DiagnosticEnvConditionFormula.nrcValue`_, if the
   computation of the :ref:`DiagnosticEnvConditionFormula<ARMetaClass_DiagnosticEnvConditionFormula>` evaluated to
   *FALSE*. If `DiagnosticEnvConditionFormula.nrcValue`_ does not define a `NRC`_, the `Diagnostic Server instance`_ shall
   send NRC 0x22 (\ *ConditionsNotCorrect*\ ).

   (`RS_Diag_04199`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00289

      <Verification criteria text>


UDS response handling
^^^^^^^^^^^^^^^^^^^^^


Positive and negative responses
"""""""""""""""""""""""""""""""

.. sw_req:: Positive response processing
   :id: SWS_DM_00376
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If an external service processor did not raise an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the
   `Diagnostic Server instance`_ shall return a positive response.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00376

      1) Verify that a positive response is sent when external service processor produces no ApplicationError

.. sw_req:: Negative response processing
   :id: SWS_DM_00861
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the external processor raised an error according to [:need:`SWS_DM_00547`], the `Diagnostic Server instance`_ shall
   return a negative response with the value of the error code. For details see ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_; chapter 10.2.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00861

      1) Verify that a negative response with error code is returned , when the external service processor raises an error


Suppression of responses
""""""""""""""""""""""""

.. sw_req:: Suppression of positive response in accordance to ISO 14229-1ISO_2d_14229_2d_1_2d_2013
   :id: SWS_DM_00365
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   In the case that the "*suppressPosRspMsgIndicationBit*" is set in the request, the `Diagnostic Server instance`_ shall
   suppress the positive response.

   (`RS_Diag_04020`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00365

      1) The behavior of I"suppressPosRspMsgIndicationBit" (SPRBit) should be handled as per ISO 14229-1 Spec

      2) Refer Table 4 and 5 in ISO_14229 spec for the different scenarios with SPRBit

      3) Verify that no positive response is obtained when SPR Bit is set for the service requests

.. sw_req:: Suppression of negative response for functional requests in accordance to ISO 14229-1ISO_2d_14229_2d_1_2d_2013
   :id: SWS_DM_00862
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   If the external processor raised an error according to [:need:`SWS_DM_00547`], the `Diagnostic Server instance`_ shall
   suppress a negative response for the following error codes:

   - `ara::diag::DiagUdsNrcErrc.kServiceNotSupported`_,
   - `ara::diag::DiagUdsNrcErrc.kSubfunctionNotSupported`_,
   - `ara::diag::DiagUdsNrcErrc.kRequestOutOfRange`_,
   - `ara::diag::DiagUdsNrcErrc.kServiceNotSupportedInActiveSession`_ or
   - `ara::diag::DiagUdsNrcErrc.kSubFunctionNotSupportedInActiveSession`_

   and the request is functional addressed.

   (`RS_Diag_04020`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00862

      1) When a service request is functionally addressed and the external processor raises an Application Error then verify that the negative reponses for the following error codes are suppressed:

      - kServiceNotSupported,
      - kSubfunctionNotSupported,
      - kRequestOutOfRange,
      - kServiceNotSupportedInActiveSession or
      - kSubFunctionNotSupportedInActiveSession


Sending busy Responses
""""""""""""""""""""""

.. sw_req:: Sending busy responses
   :id: SWS_DM_00368
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_props

   If the `Diagnostic Server instance`_ is able to perform a diagnostic service, but needs additional time to finish the
   task and prepare the response, then the `Diagnostic Server instance`_ shall send a negative response with NRC 0x78 (\
   *requestCorrectlyReceived-ResponsePending*\ ) when reaching the response time (\
   `DiagnosticSession.p2ServerMax`_/`DiagnosticSession.p2StarServerMax`_\ ).

   (`RS_Diag_04016`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00368

      Verify if
      1) A negative response with NRC 0x78 is sent when the maximum response time (DiagnosticSession.p2ServerMax/DiagnosticSession.p2StarServerMax), when the Diagnostic Server is able to perform a diagnostic service, but needs additional time to finish the task and prepare the response

.. sw_req:: Maximum number of busy responses
   :id: SWS_DM_00369
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_props

   If the number of negative responses for a requested diagnostic request reaches the value defined in the configuration
   parameter `DiagnosticCommonProps.maxNumberOfRequestCorrectlyReceivedResponsePending`_, the `Diagnostic Server
   instance`_ module shall cancel the processing of the active diagnostic internal or external request processing,
   according to [:need:`SWS_DM_00277`], [:need:`SWS_DM_00278`] and send a negative response with NRC 0x10 (\
   *generalReject*\ ).

   (`RS_Diag_04016`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00369

      Verify if

      1) the Diagnostic Server cancels the processing of an active diagnostic request when the number of negative responses for a requested diagnostic request reaches the value of the defined Max value (DiagnosticCommonProps.maxNumberOfRequestCorrectlyReceivedResponsePending).


      2) a negative repsonse with NRC 0x10 is obtained after case 1.

      3) There is no limit to the number of NRC 0x78 responses, when the DiagnosticCommonProps.maxNumberOfRequestCorrectlyReceivedResponsePending is configured with the value 0xFF


Keep track of active non-default sessions
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Support for S3 timer
   :id: SWS_DM_00380
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall provide support for S3\ :sub:`Server` (session timeout) with a fixed value of 5
   seconds. The timer handling shall be implemented according to ISO 14229-2\ `DOC_ISO_2d_14229_2d_2_2d_2013`_.

   (`RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00380

      Verify if
      1) the Diagnostic Server provides supports for S3 (session timeout) with a fixed value of 5 seconds.

      2)the timer handling is implemented according to ISO 14229-2ISO_2d_14229_2d_2_2d_2013.

.. sw_req:: Session timeout
   :id: SWS_DM_00381
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   Whenever a non-default session is active and when the session timeout (S3\ :sub:`Server`\ ) is reached without
   receiving any diagnostic request, the `Diagnostic Server instance`_ shall reset to the default session state.
   `Diagnostic Server instance`_ internal states for service processing shall be reset according to ISO 14229-2\
   `DOC_ISO_2d_14229_2d_2_2d_2013`_.

   (`RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00381

      Verify if
      1) the Diagnostic Server resets to the default session state., Whenever a non-default session is active and when the session timeout (S3) is reached without receiving any diagnostic request,

      2) Diagnostic Server internal states for service processing is reset according to ISO 14229-2ISO_2d_14229_2d_2_2d_2013.

.. sw_req:: Session timeout start
   :id: SWS_DM_00382
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   The session timeout timer (S3\ :sub:`server`\ ) shall be started on

   - Completion of any final response message or an error indication during sending of the response ([:need:`SWS_DM_00312`])
   - Completion of the requested action in case no response message (positive and negative) is required / allowed.
   - In case of an error during the reception of a multi-frame request message ([:need:`SWS_DM_00310`])

   Start of S3\ :sub:`Server` means reset the timer and start counting from the beginning.

   (`RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00382

      Verify if
      1) the session timeout timer (S3) is started on:

      (Start of S3 means reset the timer and start counting from the beginning)

       a) Completion of any final response message or an error indication during sending of the response (/TransmitConfirmation)

       b) Completion of the requested action in case no response message (positive and negative) is required / allowed.

       c) In case of an error during the reception of a multi-frame request message (/ NotifyMessageFailure)

.. sw_req:: Session timeout stop
   :id: SWS_DM_00383
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   The session timeout timer (S3\ :sub:`Server`\ ) shall be stopped when the reception of an `UDS`_ message was indicated
   ([:need:`SWS_DM_00309`]).

   (`RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00383

      Verify if
      1) the session timeout timer (S3) is stopped when the reception of an UDS message was indicated (/IndicateMessage)

.. sw_req:: Re-enabling on transition to default session
   :id: SWS_DM_00812
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine, SC_dia_coreplugin_dem_srvhdl

   If `DTC`_ setting is disabled and `DM`_ is transitioning into default session, then `DM`_ shall enable the `DTC`_
   setting again.

   (`RS_Diag_04006`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00812

      Verify if
      1) the DM transits into default session and the DTC setting is disabled, that the DM enable the DTC setting

ï»¿


UDS service processing
^^^^^^^^^^^^^^^^^^^^^^

This chapter describes the `UDS`_ service processing behavior of the `Diagnostic Server instance`_.

.. sw_req:: Availability of diagnostic service processors
   :id: SWS_DM_00127
   :status: rejected
   :reject_reason: handled with the requirements of the UDS service chapters
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall provide a service processor on SID level for all services by existence of a
   :ref:`DiagnosticServiceClass<ARMetaClass_DiagnosticServiceClass>` referenced by a
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>`.\ `DiagnosticServiceInstance.serviceClass`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00127

      not relevant as rejected


Supported `UDS`_ Services
"""""""""""""""""""""""""

The `Diagnostic Server instance`_ shall support the following listed `UDS`_ services:


.. _tab_3a_UDS_SRVS:

   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | **SID** | **Service**                | **Support Type**        | **Reference**                                 |
   +=========+============================+=========================+===============================================+
   | 0x10    | DiagnosticSessionControl   | Internally              | `Service 0x10 -- DiagnosticSessionControl`_   |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x11    | ECUReset                   | Externally              | `Service 0x11 -- ECUReset`_                   |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x14    | ClearDiagnosticInformation | Internally              | `Service 0x14 -- ClearDiagnosticInformation`_ |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x19    | ReadDTCInformation         | Internally              | `Service 0x19 -- ReadDTCInformation`_         |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x22    | ReadDataByIdentifier       | Internally & Externally | `Service 0x22 -- ReadDataByIdentifier`_       |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x27    | SecurityAccess             | Internally & Externally | `Service 0x27 -- SecurityAccess`_             |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x28    | CommunicationControl       | Externally              | `Service 0x28 -- CommunicationControl`_       |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x2E    | WriteDataByIdentifier      | Externally              | `Service 0x2E -- WriteDataByIdentifier`_      |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x31    | RoutineControl             | Externally              | `Service 0x31 -- RoutineControl`_             |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x34    | RequestDownload            | Externally              | `Service 0x34 -- RequestDownload`_            |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x35    | RequestUpload              | Externally              | `Service 0x35 -- RequestUpload`_              |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x36    | TransferData               | Externally              | `Service 0x36 -- TransferData`_               |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x37    | RequestTransferExit        | Externally              | `Service 0x37 -- RequestTransferExit`_        |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x3E    | TesterPresent              | Internally              | `Service 0x3E -- TesterPresent`_              |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x85    | ControlDTCSetting          | Internally              | `Service 0x85 -- ControlDTCSetting`_          |
   +---------+----------------------------+-------------------------+-----------------------------------------------+
   | 0x86    | ResponseOnEvent            | Internally              | `Service 0x86 -- ResponseOnEvent`_            |
   +---------+----------------------------+-------------------------+-----------------------------------------------+

Note:

- `UDS`_ services which are not supported by `DM`_, are documented in the section `Known Limitations`_.
- Support Type `Internally`_ means, that the service with the given `SID`_ can be completely processed internally within
  the `Diagnostic Server instance`_ without relying on external functionality - typically in form of an `AA`_. Support
  Type `Externally`_ means, that the `Diagnostic Server instance`_ needs to call an external function, to be able to
  process the service with the given `SID`_. The mixed support Type "Internally & Externally" means, that for the service
  with the given `SID`_ partially calls to an external function have to be done, but it partially could be also handled
  internally.


Common service processing items
"""""""""""""""""""""""""""""""

This chapter contains rules for service processors, shared among multiple services.

Memory related `UDS`_ services (such as 0x34 RequestDownload) use the request parameter
addressAndLengthFormatIdentifier to identify the number of bytes transmitted on the bus for memory address and size.
Regardless of the wire representation of address and length information, within the `Diagnostic Server instance`_ and
external service processors all addresses and data length information are mapped to a uint64 datatype.

.. sw_req:: Supported addressAndLengthFormatIdentifier
   :id: SWS_DM_00129
   :status: rejected
   :reject_reason: decision was taken, that the addressAndLengthFormatIdentifier to be verified by the application and not the DM
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall support for each nibble of the addressAndLengthFormatIdentifier a value between
   1 and 8.

   (`RS_Diag_04120`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00129

      <Verification criteria text>

.. sw_req:: Not supported addressAndLengthFormatIdentifier
   :id: SWS_DM_00130
   :status: rejected
   :reject_reason: decision was taken, that the addressAndLengthFormatIdentifier to be verified by the application and not the DM
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall send the negative response 0x31 (requestOutOfRange), if an
   addressAndLengthFormatIdentifier with a value outside the range between 1 and 8 is received.

   (`RS_Diag_04120`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00130

      <Verification criteria text>


Service 0x10 -- DiagnosticSessionControl
""""""""""""""""""""""""""""""""""""""""

The `UDS`_ service *DiagnosticSessionControl* is used to enable different diagnostic sessions in the server.

.. sw_req:: Support of UDS service DiagnosticSessionControl
   :id: SWS_DM_00226
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall provide the `UDS`_ service 0x10 DiagnosticSessionControl according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04198`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00226

      Verify:
      1) One diagnostic session active in a server

      2) On power up the default
      diagnostic session is started and will keep running if no other diagnostic session is started, as long as the server is powered

      3) Refer ISO_14229 doc Chapter 9.2

      3) Refer State diagram Figure 7

      4) Table 23 — Services allowed during default and non-default diagnostic session

      5)Table 25 — Request message sub-function parameter definition

      6) Refer Table 30 — Supported negative response codes

.. sw_req:: Check for supported sessions
   :id: SWS_DM_00227
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   If the Subfunction addressed by the DiagnosticSessionControl according to [:need:`SWS_DM_00226`] is not supported by
   the configuration, i.e., there is no :ref:`DiagnosticSession<ARMetaClass_DiagnosticSession>` configured with
   `DiagnosticSession.id`_ matching the requested Subfunction value, the `Diagnostic Server instance`_ shall return a
   `NRC`_ 0x12 (\ *SubfunctionNotSupported*\ ).

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00227

      Verify
      1) If a NRC 0x12 is returned when the Subfunction addressed by the DiagnosticSessionControl according to is not supported by the configuration, i.e., there is no DiagnosticSession configured with DiagnosticSession.id matching the requested Subfunction value

In the context of parallel clients, a DiagnosticSessionControl may lead to negative responses even for supported
Subfunctions with positive permission checks.

.. sw_req:: Switch to requested Diagnostic Session
   :id: SWS_DM_00228
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine

   On positive evaluation of a DiagnosticSessionControl request, the `Diagnostic Server instance`_ shall send the positive
   response message. After the response message is sent, the Diagnostic Server shall internally switch to the
   :ref:`DiagnosticSession<ARMetaClass_DiagnosticSession>` with `DiagnosticSession.id`_ matching the requested Subfunction
   value, and shall set new timing parameters according to the associated parameters `DiagnosticSession.p2ServerMax`_ and
   `DiagnosticSession.p2StarServerMax`_.

   (`RS_Diag_04198`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00228

      Verify
      1) If on positive evaluation of a DiagnosticSessionControl request, the Diagnostic Server switches to the internal representation of Diagnostic Sessions to DiagnosticSession with DiagnosticSession.id matching the requested Subfunction value

.. sw_req:: Notification about session change
   :id: SWS_DM_00845
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ did successfully change the session of a conversation, it shall update the
   diagnostic session of the according `ara::diag::Conversation`_ class instance internally.

   (`RS_Diag_04208`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00845

      Verify
      1) If the diagnostic session of the ara::diag:Conversation class instance is updated accordingly, when the Diagnostic Server successfully changes the session of a conversation


Service 0x11 -- ECUReset
""""""""""""""""""""""""

The term ECUReset originates in the Classic Platform world and ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_. Regarding
the Adaptive Platform, an ECUReset does not necessarily affect the whole ECU or machine, but must be interpreted in the
context of the diagnostic address entity it targets, e. g. a platform or application level `SoftwareCluster`_. Because
the service name ECUReset is well known in diagnostics, it was decided to keep using the term throughout the affected
Adaptive Platform specifications.

.. sw_req:: Support of UDS service ECUReset
   :id: SWS_DM_00234
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_ecureset, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall provide the `UDS`_ service 0x11 *ECU* Reset according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00234

      Verify if
      1) the Diagnostic Server provides the UDS service 0x11 ECUReset according to ISO 14229-1ISO_2d_14229_2d_1_2d_2013 spec

.. sw_req:: ECUReset service processing
   :id: SWS_DM_00235
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_ecureset, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call the method `SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset`_ of the
   `ara::diag::EcuResetRequest`_ class instance to process an *ECU* Reset.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00235

      Verify if
      1) the Diagnostic Server calls the method RequestRestart.RequestRestart of the interface RequestRestart to process an ECU-Reset.

      2) the RequestRestart.RequestRestart.RestartType parameter is set according to the value of the DiagnosticEcuReset.Identifiable.category.

      3) The RequestRestart.RequestRestart.ExecutionType parameter is set

      a) in case the parameter DiagnosticEcuResetClass.DiagnosticEcuResetClass.respondToReset is either not present or present and set to DiagnosticResponseToEcuResetEnum.DiagnosticResponseToEcuResetEnum.respondBeforeReset to: kImmediate

      b) In case the parameter DiagnosticEcuResetClass.DiagnosticEcuResetClass.respondToReset is present and set to DiagnosticResponseToEcuResetEnum.DiagnosticResponseToEcuResetEnum.respondAfterReset to: kDefered

.. sw_req:: ECUReset ara::diag::ResetRequestType check
   :id: SWS_DM_01018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The sub-function value shall be checked against the value of the
   :ref:`DiagnosticEcuReset<ARMetaClass_DiagnosticEcuReset>`. `Identifiable.category`_ and passed in
   :ref:`SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset.resetType<ARCppParam_SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset.resetType>`
   parameter.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01018

      Verify if
      1) the Diagnostic Server checks the subfunction value against the category configuration and passed into the resetType parameter

.. sw_req:: Custom ara::diag::ResetRequestType processing
   :id: SWS_DM_01019
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the
   :ref:`SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset.resetType<ARCppParam_SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset.resetType>`
   is set to `ara::diag::ResetRequestType.kCustomReset`_, the
   :ref:`SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset.id<ARCppParam_SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset.id>`
   shall be equal to the customer reset value of the request.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01019

      Verify if
      1) the Diagnostic Server sets the resetTpye parameter to kCustomReset and passes the received subfunction in the id parameter

.. sw_req:: EnableRapidPowerShutdown processing
   :id: SWS_DM_01020
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If EnableRapidPowerShutdown request is received, the `DM`_ shall trigger a call of
   `SWS_DM_01012.ara::diag::EcuResetRequest::EnableRapidShutdown`_ with
   :ref:`SWS_DM_01012.ara::diag::EcuResetRequest::EnableRapidShutdown.enable<ARCppParam_SWS_DM_01012.ara::diag::EcuResetRequest::EnableRapidShutdown.enable>`
   set to TRUE.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01020

      Verify if
      1) the Diagnostic Server calls the ara::diag:EcuResetRequest:EnableRapidShutdown with enable set to TRUE in case the subfunction received is equal to enableRapidPowerShutDown

.. sw_req:: EnableRapidPowerShutdown Positive Response
   :id: SWS_DM_01092
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If a positive response for subfunction 'EnableRapidPowerShutdown' shall be sent, the `DM`_ shall put the configured
   value of :ref:`SoftwareClusterDiagnosticProps<ARMetaClass_SoftwareClusterDiagnosticProps>`.\
   `SoftwareClusterDiagnosticProps.powerDownTime`_ in its positive response.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01092

      Verify if
      1) the positive response holds the configured value of powerDownTime

.. sw_req:: DisableRapidPowerShutdown processing
   :id: SWS_DM_01021
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If DisableRapidPowerShutdown request is received, the `DM`_ shall trigger a call of
   `SWS_DM_01012.ara::diag::EcuResetRequest::EnableRapidShutdown`_ with
   :ref:`SWS_DM_01012.ara::diag::EcuResetRequest::EnableRapidShutdown.enable<ARCppParam_SWS_DM_01012.ara::diag::EcuResetRequest::EnableRapidShutdown.enable>`
   set to FALSE.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01021

      Verify if
      1) the Diagnostic Server calls the ara::diag:EcuResetRequest:EnableRapidShutdown with enable set to FALSE in case the subfunction received is equal to disableRapidPowerShutDown

.. sw_req:: EcuReset positive response processing before reset
   :id: SWS_DM_00268
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_ecureset, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the external processor did NOT raise an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the `Diagnostic
   Server instance`_ shall return a positive response before the actual reset, in case the parameter
   :ref:`DiagnosticEcuResetClass<ARMetaClass_DiagnosticEcuResetClass>`.\ `DiagnosticEcuResetClass.respondToReset`_ is
   either not present or present and set to
   :ref:`DiagnosticResponseToEcuResetEnum<ARMetaClass_DiagnosticResponseToEcuResetEnum>`.\
   `DiagnosticResponseToEcuResetEnum.respondBeforeReset`_.

   (`RS_Diag_04019`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00268

      Verify if
      1) the Diagnostic Server returns a positive response before the actual reset, in case the parameter DiagnosticEcuResetClass.DiagnosticEcuResetClass.respondToReset is either not present or present and set to DiagnosticResponseToEcuResetEnum.DiagnosticResponseToEcuResetEnum.respondBeforeReset , when the external processor did NOT raise an ApplicationError

.. sw_req:: Calling ExecuteReset() if positive response shall be sent before reset
   :id: SWS_DM_01023
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the parameter :ref:`DiagnosticEcuResetClass<ARMetaClass_DiagnosticEcuResetClass>`.\
   `DiagnosticEcuResetClass.respondToReset`_ is either not present or present and set to
   `DiagnosticResponseToEcuResetEnum.respondBeforeReset`_ and the Diagnostic Server instance has sent the positive
   response according to [:need:`SWS_DM_00268`], the Diagnostic Server instance shall call
   `SWS_DM_01014.ara::diag::EcuResetRequest::ExecuteReset`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01023

      Verify if
      1) the Diagnostic Server calls ara::diag::EcuResetRequest::ExecuteReset after the positive response is sent

.. sw_req:: EcuReset positive response processing after reset
   :id: SWS_DM_00360
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the external processor did NOT raise an :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the `Diagnostic
   Server instance`_ shall return a positive response after the actual reset, if
   `SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment`_ is called (which could
   also happen after a restart of `DM`_ itself), in case the parameter
   :ref:`DiagnosticEcuResetClass<ARMetaClass_DiagnosticEcuResetClass>`.\ `DiagnosticEcuResetClass.respondToReset`_ is
   present and set to :ref:`DiagnosticResponseToEcuResetEnum<ARMetaClass_DiagnosticResponseToEcuResetEnum>`.\
   `DiagnosticResponseToEcuResetEnum.respondAfterReset`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00360

      Verify if
      1) the Diagnostic Server returns a positive response after the actual reset when

      a) NotifyReestablishment method (see ) is called (which could also happen after a restart of DM itself), in case the parameter DiagnosticEcuResetClass.DiagnosticEcuResetClass.respondToReset is present and set to DiagnosticResponseToEcuResetEnum.DiagnosticResponseToEcuResetEnum.respondAfterReset,

      b) and when the external processor did NOT raise an ApplicationError

Note: The information, that the reset shall be transmitted after the
`SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment`_ method is called can be
stored by a flag in non-volatile memory.

.. sw_req:: Calling ExecuteReset() if positive response shall be sent after reset
   :id: SWS_DM_01090
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the parameter :ref:`DiagnosticEcuResetClass<ARMetaClass_DiagnosticEcuResetClass>`.\
   `DiagnosticEcuResetClass.respondToReset`_ is set to `DiagnosticResponseToEcuResetEnum.respondAfterReset`_, the
   Diagnostic Server instance shall directly call `SWS_DM_01014.ara::diag::EcuResetRequest::ExecuteReset`_ without sending
   the positive response according to [:need:`SWS_DM_00268`].

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01090

      <Verification criteria text>

Note: Sending the positive response after the reset is handled by [:need:`SWS_DM_00360`].

.. sw_req:: Maximum time frame to trigger ExecuteReset()
   :id: SWS_DM_01091
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The Diagnostic Server instance shall call `SWS_DM_01014.ara::diag::EcuResetRequest::ExecuteReset`_ within
   `DiagnosticSession.p2StarServerMax`_ after calling `SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01091

      Verify if
      1) the Diagnostic Server calls ara::diag::EcuResetRequest::ExecuteReset within p2StarServerMax after   ara::diag::EcuResetRequest::ExecuteReset af

.. sw_req:: EcuReset application error processing
   :id: SWS_DM_00361
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_ecureset, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If `SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset`_ raised any of the `ara::diag::DiagErrc`_\ s of the
   `ara::diag::DiagErrorDomain`_, the `Diagnostic Server instance`_ shall return a negative response with the value 0x22
   (\ *conditionsNotCorrect*\ ).

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00361

      Verify if
      1) the Diagnostic Server returns a negative response with the value 0x22, when IRequestRestart.RequestRestart raised an ApplicationError contained in the ApplicationErrorSet RequestRestart,

.. sw_req:: Reaction on Unsupported Subfunction
   :id: SWS_DM_00269
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall send a negative response 0x12 (\ *SubfunctionNotSupported*\ ), if the requested
   subfunction value is neither in configured range of default subfunction values (requestType, see ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_\ ) nor in range of the configured
   :ref:`DiagnosticEcuReset<ARMetaClass_DiagnosticEcuReset>`.\ `DiagnosticEcuReset.customSubFunctionNumber`_ in the ECU.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00269

      Verify if
      1) the Diagnostic Server sends a negative response 0x12 (SubfunctionNotSupported), when
      a) the requested subfunction value is neither in configured range of default subfunction values (requestType, see ISO 14229-1ISO_2d_14229_2d_1_2d_2013)

      b) nor in range of the configured DiagnosticEcuReset.DiagnosticEcuReset.customSubFunctionNumber in the ECU.

.. sw_req:: Block requests after SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset called
   :id: SWS_DM_01022
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   In its reset preparation phase, initiated with a `SWS_DM_01013.ara::diag::EcuResetRequest::RequestReset`_ call, the
   `DM`_ shall block all incoming `UDS`_ requests.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01022

      Verify if
      1) the Diagnostic Server blocks all incoming UDS requests after the call to ara::diag::EcuResetRequest::RequestReset is given


Service 0x14 -- ClearDiagnosticInformation
""""""""""""""""""""""""""""""""""""""""""

The `UDS`_ service *ClearDiagnosticInformation* is used to clear the ECUs fault memory.

.. sw_req:: Support of UDS service ClearDiagnosticInformation
   :id: SWS_DM_00090
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   The `Diagnostic Server instance`_ shall provide the `UDS`_ service 0x14 ClearDiagnosticInformation according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04180`_, `RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00090

      Verify if
      1)
      the Diagnostic Server provides the UDS service 0x14 ClearDiagnosticInformation according to ISO 14229 spec

      2) Table 250 from ISO spec for Request message definition is satisfied

      3) Table 252 from ISO spec for positive message definition is satisfied

      4) Table 253 from ISO spec for supported NRCs and Figure 23 for NRC Handling is satisfied

.. sw_req:: Evaluation of ClearDiagnosticInformation parameters
   :id: SWS_DM_00091
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall determine the `DTC group`_ or single `DTC`_ to clear from the \`groupOfDTC'
   parameter of the `UDS`_ request.

   (`RS_Diag_04180`_, `RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00091

      Verify if
      1)
      the Diagnostic Server determines the DTC group or single DTC to clear from the \`groupOfDTC' parameter of the UDS request.

.. sw_req:: Parameter range check for groupOfDTC request parameter
   :id: SWS_DM_00092
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall reply with an `NRC`_ 0x31 (\ *RequestOutOfRange*\ ) if the requested
   \`groupOfDTC' has no matching configured DTC group according to [:need:`SWS_DM_00064`] or configured DTC by
   :ref:`DiagnosticTroubleCodeUds<ARMetaClass_DiagnosticTroubleCodeUds>`.\ `DiagnosticTroubleCodeUds.udsDtcValue`_.

   (`RS_Diag_04180`_, `RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00092

      Verify if
      1) the Diagnostic Server replies with an NRC 0x31 (RequestOutOfRange) when the requested \`groupOfDTC' has no matching configured DTC group according to or configured DTC by DiagnosticTroubleCodeUds.DiagnosticTroubleCodeUds.udsDtcValue

.. sw_req:: Positive response for UDS service 0x14
   :id: SWS_DM_00113
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl

   If the `Diagnostic Server instance`_ has cleared the requested \`groupOfDTC', the `Diagnostic Server instance`_ shall
   send a positive response.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00113

      Verify if
      1) the Diagnostic Server sends a positive response, when Diagnostic Server has cleared the requested \`groupOfDTC',

The DTC clearing behavior is described in detail in section `Clearing DTC`_. It consists of resetting the DTC status
and deleting snapshot records and extended data records.

.. sw_req:: Limitation to one simultaneous DTC clear operation
   :id: SWS_DM_00114
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If a DTC clear operation is already in progress, the `Diagnostic Server instance`_ shall deny an `UDS`_ request 0x14
   and send a negative response 0x22 (\ *conditionsNotCorrect*\ ).

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00114

      Verify if
      1) the Diagnostic Server denies an UDS request 0x14 and sends a negative response 0x22 (conditionsNotCorrect), when a DTC clear operation is already in progress,

.. sw_req:: Memory error handling while clearing DTCs
   :id: SWS_DM_00115
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl

   The `Diagnostic Server instance`_ shall return a negative response `NRC`_ 0x72 (\ *generalProgrammingFailure*\ ) if it
   encounters an error in the non-volatile memory while clearing the DTCs.

   (`RS_Diag_04180`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00115

      Verify if
      1) the Diagnostic Server returns a negative response NRC 0x72 (generalProgrammingFailure) , when it encounters an error in the non-volatile memory while clearing the DTCs.

The definition of a failure of the non-volatile memory is hardware and project specific. In general if the clear DTC
operation could not delete the `snapshot record`_, `extended data record`_ and if it could not reset the `UDS DTC
status byte`_ because the underlying storage system reported and error, a non-volatile memory error can be assumed.

.. sw_req:: UDS response behavior on not allowed clear operations
   :id: SWS_DM_00122
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If a DTC clear operation is requested and the DTC clear operation shall clear a DTC with a forbidden clear allowance
   according to [:need:`SWS_DM_00896`], the `Diagnostic Server instance`_ shall send a negative response 0x22 (\
   *conditionsNotCorrect*\ ) in the following situations:

   - it was requested to clear a single DTC and the DTC could not be cleared according to [:need:`SWS_DM_00896`]
   - it was requested to clear a DTC group and all the DTCs of the DTC group could not be cleared according to
     [:need:`SWS_DM_00896`]

     (This doesn't apply when one or more DTC are allowed to be cleared.)

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00122

      Verify if
      1) the Diagnostic Server sends a negative response 0x22 (conditionsNotCorrect) , when a DTC clear operation is requested and the DTC clear operation clears a DTC with a forbidden clear allowance , in the following situations:

       a) it was requested to clear a single DTC and the DTC could not be cleared

       b) it was requested to clear a DTC group and all the DTCs of the DTC group could not be cleared
       (This doesn't apply when one or more DTC are allowed to be cleared.)

.. sw_req:: Allow only to clear GroupOfAllDTCs
   :id: SWS_DM_00159
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_plugin_persistence

   If the configuration
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.DiagnosticCommonProps.clearDtcLimitation is set to
   `DiagnosticClearDtcLimitationEnum.clearAllDtcs`_, the `Diagnostic Server instance`_ shall only allow to clear all DTCs
   via the `GroupOfAllDTC`_ as defined in [:need:`SWS_DM_00065`]. In case a different value is given in groupOfDTC request
   parameter, the `Diagnostic Server instance`_ shall return a negative response 0x31 (\ *RequestOutOfRange*\ ).

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00159

      Verify if
      1) the Diagnostic Server allows to clear all DTCs via the GroupOfAllDTC only when the configuration DiagnosticCommonProps.DiagnosticCommonProps.clearDtcLimitation is set to DiagnosticClearDtcLimitationEnum.clearAllDtcs,

      2) In case a different value is given in groupOfDTC request parameter, the Diagnostic Server should return a negative response 0x31 (RequestOutOfRange)

.. sw_req:: Allow to clear single DTCs
   :id: SWS_DM_00160
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the configuration
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.DiagnosticCommonProps.clearDtcLimitation is set to
   `DiagnosticClearDtcLimitationEnum.allSupportedDtcs`_, the `Diagnostic Server instance`_ shall allow to clear single
   DTCs or DTCGroups. [:need:`SWS_DM_00092`] defines the possible and refused values.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00160

      Verify if
      1) the Diagnostic Server allows to clear single DTCs or DTCGroups which defines the possible and refused values, when the configuration DiagnosticCommonProps.DiagnosticCommonProps.clearDtcLimitation is set to DiagnosticClearDtcLimitationEnum.allSupportedDtcs,

.. sw_req:: Point in time for positive response for ClearDTC
   :id: SWS_DM_00162
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl

   The `Diagnostic Server instance`_ shall send a positive response for a ClearDiagnosticInformation service after all
   memory is cleared in the server. This is regardless how the `Diagnostic Server instance`_ memory is organized
   (splitted, volatile, non-volatile).

   (`RS_Diag_04180`_, `RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00162

      Verify if
      1) the Diagnostic Server sends a positive response for a ClearDiagnosticInformation service after all memory is cleared in the server.

      2) case 1 is regardless how the Diagnostic Server memory is organized (splitted, volatile, non-volatile)

.. sw_req:: Definition of a inhibited clear operation on single DTC
   :id: SWS_DM_00163
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If it is requested to clear a single DTC and a :ref:`DiagnosticClearCondition<ARMetaClass_DiagnosticClearCondition>`
   referenced from this DTC (via
   :ref:`DiagnosticTroubleCodeUdsToClearConditionGroupMapping<ARMetaClass_DiagnosticTroubleCodeUdsToClearConditionGroupMapping>`\
   ) is not fulfilled, the `Diagnostic Server instance`_ shall send a negative response 0x22 (\ *conditionsNotCorrect*\ ).

   (`RS_Diag_04180`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00163

      Verify if
      1) the Diagnostic Server sends a negative response 0x22 (conditionsNotCorrect),
      when

      a) it is requested to clear a single DTC and multiple DiagnosticEventToTroubleCodeUdsMapping referencing this DiagnosticEventToTroubleCodeUdsMapping.DiagnosticEventToTroubleCodeUdsMapping.troubleCodeUds and

       b) when one event forbids the clearance of the DTC .

.. sw_req:: Definition of a inhibited clear operation for a group of DTCs
   :id: SWS_DM_00164
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If it is requested to clear a group of DTCs, the `Diagnostic Server instance`_ shall send a negative response 0x22 (\
   *conditionsNotCorrect*\ ) if all DTCs of that group of DTC forbid the clearance according to [:need:`SWS_DM_00163`] or
   [:need:`SWS_DM_00896`].

   (`RS_Diag_04180`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00164

      Verify if
      1) the Diagnostic Server sends a negative response 0x22 (conditionsNotCorrect) when

      a) it is requested to clear a group of DTCs and

      b) all DTCs of that group of DTC forbid the clearance


Clearing user-defined fault memory
""""""""""""""""""""""""""""""""""

According to [:need:`SWS_DM_00090`] the `Diagnostic Server instance`_ implements an ISO 14229-1\
`DOC_ISO_2d_14229_2d_1_2d_2013`_ compatible `UDS`_ service *ClearDiagnosticInformation*.

The upcoming subchapter refers to ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.

The clearance of a `user-defined fault memory`_ has the same behavior as the clearing of the primary fault memory. All
requirements that are provided to clear the primary fault memory also apply to a clear of a user-defined fault memory.

.. sw_req:: Support of a user-defined fault memory clear request
   :id: SWS_DM_00193
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl

   If the `Diagnostic Server instance`_ receives a a `UDS`_ service 0x14 ClearDiagnosticInformation with a length of 5
   bytes, the `Diagnostic Server instance`_ shall interpret this request as a request to clear `user-defined fault
   memory`_.

   (`RS_Diag_04197`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00193

      Verify if
      1) the Diagnostic Server interprets a request which is received as a UDS Service 0x14 with a length of 5 Bytes ,as a request to clear user-defined fault memory

.. sw_req:: Definition of the user-defined fault memory number for ClearDiagnosticInformation
   :id: SWS_DM_00194
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl

   If the `Diagnostic Server instance`_ receives a `UDS`_ request to clear `user-defined fault memory`_ according to
   [:need:`SWS_DM_00193`], the `DM`_ shall get the number of user-defined fault memory to be cleared from the fifth byte
   in the request.

   (`RS_Diag_04197`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00194

      Verify if
      1) the DM gets the number of user-defined fault memory, that is to be cleared from the fifth byte in the request, when the Diagnostic Server receives a UDS request to clear user-defined fault memory

.. sw_req:: Clearing a user-defined memory
   :id: SWS_DM_00195
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl

   If the `Diagnostic Server instance`_ is requested to clear the `user-defined fault memory`_ according to
   [:need:`SWS_DM_00193`] and an
   :ref:`DiagnosticMemoryDestinationUserDefined<ARMetaClass_DiagnosticMemoryDestinationUserDefined>`.\
   `DiagnosticMemoryDestinationUserDefined.memoryId`_ exists with the requested user-defined memory number according to
   [:need:`SWS_DM_00194`], the `Diagnostic Server instance`_ shall clear the requested user-defined fault memory.

   (`RS_Diag_04197`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00195

      Verify if
      1) the Diagnostic Server clears the requested user-defined fault memory, when the Diagnostic Server is requested to clear the user-defined fault memory and an DiagnosticMemoryDestinationUserDefined.DiagnosticMemoryDestinationUserDefined.memoryId exists with the requested user-defined memory number

For details about the fault memory clearing process please also refer to section `Clearing DTC`_.

.. sw_req:: Validation of the requested user-defined memory number
   :id: SWS_DM_00208
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl

   If the `Diagnostic Server instance`_ is requested to clear the user-defined fault memory according to
   [:need:`SWS_DM_00193`] and no
   :ref:`DiagnosticMemoryDestinationUserDefined<ARMetaClass_DiagnosticMemoryDestinationUserDefined>`.\
   `DiagnosticMemoryDestinationUserDefined.memoryId`_ exists with the requested user-defined memory number according to
   [:need:`SWS_DM_00194`], the `Diagnostic Server instance`_ shall return a `NRC`_ 0x31 (\ *RequestOutOfRange*\ ).

   (`RS_Diag_04197`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00208

      Verify if
      1) the Diagnostic Server returns a NRC 0x31 (RequestOutOfRange), when the Diagnostic Server is requested to clear the user-defined fault memory and no DiagnosticMemoryDestinationUserDefined.DiagnosticMemoryDestinationUserDefined.memoryId exists with the requested user-defined memory number


Service 0x19 -- ReadDTCInformation
""""""""""""""""""""""""""""""""""

Some `UDS`_ responses for the Service \`\`0x19 -- ReadDTCInformation'' use the parameter \`\`DTCFormatIdentifier'' as
part of the response PDU. The `Diagnostic Server instance`_ obtains the value used from the global configuration item
:ref:`DiagnosticMemoryDestinationPrimary<ARMetaClass_DiagnosticMemoryDestinationPrimary>`.\
`DiagnosticMemoryDestinationPrimary.typeOfDtcSupported`_. To provide the correct UDS values, the following mapping is
used:

.. sw_req:: Mapping between ISO 14229-1ISO_2d_14229_2d_1_2d_2013 and Autosar Diagnostic Extract Template TPS_2d_DiagnosticExtractTemplate of the DTCFormatIdentifier
   :id: SWS_DM_00062
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If a positive response for service 0x19 with the ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ parameter
   \`\`DTCFormatIdentifier'' is sent, the `Diagnostic Server instance`_ shall derive the value from
   :ref:`DiagnosticMemoryDestinationPrimary<ARMetaClass_DiagnosticMemoryDestinationPrimary>`.\
   `DiagnosticMemoryDestinationPrimary.typeOfDtcSupported`_ applying the following mapping rule:

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00062

      Verify if
      1) the Diagnostic Server returns the correct DTCFormatIdentifier in the response of service 0x19


.. _table_3a_DtcFormat:

   +----------------------------------------------------------+---------------------------+
   | `DiagnosticMemoryDestinationPrimary.typeOfDtcSupported`_ | \`\`DTCFormatIdentifier'' |
   +----------------------------------------------------------+---------------------------+
   | iso11992_4                                               | 0x03                      |
   +----------------------------------------------------------+---------------------------+
   | iso14229_1                                               | 0x01                      |
   +----------------------------------------------------------+---------------------------+
   | saeJ2012_da                                              | 0x00                      |
   +----------------------------------------------------------+---------------------------+

.. sw_req:: Reporting of DTCStatusAvailabilityMask
   :id: SWS_DM_00966
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrte_flatcfg, SC_dia_coreplugin_dem_base

   For all positive response for service 0x19 with `DTCStatusAvailabilityMask`_ in the response, the `DM`_ shall use the
   configured value from `DiagnosticMemoryDestination.dtcStatusAvailabilityMask`_.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00966

      Verify if
      1) the Diagnostic Server uses the configuration value DiagnosticMemoryDestination.dtcStatusAvailabilityMask for all positive responses with a DTCStatusAvailabilityMask


SF 0x01 -- reportNumberOfDTCByStatusMask
""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x01
   :id: SWS_DM_00244
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall support Subfunction 0x01 (reportNumberOfDTCByStatusMask) of the `UDS`_ service
   0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration contains
   a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_NUMBER_OF_DTC_BY_STATUS_MASK'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00244

      Verify if
      1)
      the Diagnostic Server provides the UDS service 0x19 0x01 ReadDTCInformation reportNumberOfDTCByStatusMask according to ISO 14229 spec

      2) Table 256 from ISO spec for Request message definition is satisfied

      3) Table 271 from ISO spec for positive message definition is satisfied

      4) Table 286 from ISO spec for supported NRCs is satisfied

.. sw_req:: Providing rule for DTCFormatIdentifier in positive response ReadDTCInformation.reportNumberOfDTCByStatusMask
   :id: SWS_DM_00061
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   While sending the positive response for ReadDTCInformation.reportNumberOfDTCByStatusMask, the `Diagnostic Server
   instance`_ shall set the response PDU \`\`DTCFormatIdentifier'' according to the mapping of [:need:`SWS_DM_00062`].

   (`RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00061

      Verify if
      1) the Diagnostic Server returns the correct DTCFormatIdentifier in the response of service 0x19 0x01


SF 0x02 -- reportDTCByStatusMask
""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x02
   :id: SWS_DM_00245
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall support Subfunction 0x02 (reportDTCByStatusMask) of the `UDS`_ service 0x19
   ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration contains a
   :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_DTC_BY_STATUS_MASK'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00245

      Verify if
      1)
      the Diagnostic Server provides the UDS service 0x19 0x02 ReadDTCInformation reportDTCByStatusMask according to ISO 14229 spec

      2) Table 256 from ISO spec for Request message definition is satisfied

      3) Table 272 from ISO spec for positive message definition is satisfied

      4) Table 286 from ISO spec for supported NRCs is satisfied


SF 0x04 -- reportDTCSnapshotRecordByDTCNumber
"""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x04
   :id: SWS_DM_00246
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall support Subfunction 0x04 (reportDTCSnapshotRecordByDTCNumber) of the `UDS`_
   service 0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration
   contains a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00246

      Verify if
      1)
      the Diagnostic Server provides the UDS service 0x19 0x04 ReadDTCInformation reportDTCSnapshotRecordByDTCNumber according to ISO 14229 spec

      2) Table 257 from ISO spec for Request message definition is satisfied

      3) Table 274 from ISO spec for positive message definition is satisfied

      4) Table 286 from ISO spec for supported NRCs is satisfied


SF 0x06 -- reportDTCExtDataRecordByDTCNumber
""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x06
   :id: SWS_DM_00370
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall support Subfunction 0x06 (reportDTCExtDataRecordByDTCNumber) of the `UDS`_
   service 0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration
   contains a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00370

      Verify if
      1)
      the Diagnostic Server provides the UDS service 0x19 0x06 ReadDTCInformation reportDTCExtDataRecordByDTCNumber according to ISO 14229 spec

      2) Table 259 from ISO spec for Request message definition is satisfied

      3) Table 276 from ISO spec for positive message definition is satisfied

      4) Table 286 from ISO spec for supported NRCs is satisfied


SF 0x07 -- reportNumberOfDTCBySeverityMaskRecord
""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x07
   :id: SWS_DM_00247
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall support Subfunction 0x07 (reportNumberOfDTCBySeverityMaskRecord) of the `UDS`_
   service 0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration
   contains a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_NUMBER_OF_DTC_BY_SEVERITY_MASK_RECORD'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00247

      Verify if
      1) the Diagnostic Server provides the UDS service 0x19 0x07 ReadDTCInformation reportNumberOfDTCBySeverityMaskRecord according to ISO 14229 spec

.. sw_req:: Providing rule for DTCFormatIdentifier in positive response ReadDTCInformation.reportNumberOfDTCBySeverityMaskRecord
   :id: SWS_DM_00063
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   While sending the positive response for ReadDTCInformation.reportNumberOfDTCBySeverityMaskRecord, the `Diagnostic
   Server instance`_ shall set the response PDU \`\`DTCFormatIdentifier'' according to the mapping of
   [:need:`SWS_DM_00062`].

   (`RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00063

      Verify if
      1) the Diagnostic Server provides the DTCFormatIdentifier properly


SF 0x0A -- reportSupportedDTC
"""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x0A
   :id: SWS_DM_00967
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base

   If a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of category 'REPORT_SUPPORTED_DTCS'
   exists, the `Diagnostic Server instance`_ shall support subfunction 0x0A (reportSupportedDTCs) of the `UDS`_ service
   0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00967

      Verify if
      1) the Diagnostic Server provides the UDS service 0x19 0x0A ReadDTCInformation reportSupportedDTCs according to ISO 14229 spec

.. sw_req:: Reporting of DTCAndStatusRecord parameter
   :id: SWS_DM_00968
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base

   The *DTCAndStatusRecord* parameter according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ as part of the response
   shall consist of pairs of `DTC`_ number and its according `DTC`_ status of all supported `DTC`_ of the `DM`_ primary
   memory with no fixed and specified order.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00968

      Verify if
      1) the Diagnostic Server provides the DTCAndStatusRecord with the content of DTC number and its DTC status for all the supported DTCs


SF 0x14 -- reportDTCFaultDetectionCounter
"""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x14
   :id: SWS_DM_00371
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   The `Diagnostic Server instance`_ shall support Subfunction 0x14 (reportDTCFaultDetectionCounter) of the `UDS`_ service
   0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration contains
   a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_DTC_FAULT_DETECTION_COUNTER'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00371

      Verify if
      1) the Diagnostic Server provides the UDS service 0x19 0x14 ReadDTCInformation reportDTCFaultDetectionCounter according to ISO 14229 spec


SF 0x17 -- reportUserDefMemoryDTCByStatusMask
"""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x17
   :id: SWS_DM_00372
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall support Subfunction 0x17 (reportUserDefMemoryDTCByStatusMask) of the `UDS`_
   service 0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the configuration
   contains a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of `Identifiable.category`_
   'REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00372

      Verify if
      1) the Diagnostic Server provides the UDS service 0x19 0x17 ReadDTCInformation reportUserDefMemoryDTCByStatusMask according to ISO 14229 spec


SF 0x18 -- reportUserDefMemoryDTCSnapshotRecordByDTCNumber
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x18
   :id: SWS_DM_00373
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall support Subfunction 0x18 (reportUserDefMemoryDTCSnapshotRecordByDTCNumber) of
   the `UDS`_ service 0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the
   configuration contains a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of
   `Identifiable.category`_ 'REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00373

      Verify if
      1) the Diagnostic Server provides the UDS service 0x19 0x18 ReadDTCInformation reportUserDefMemoryDTCSnapshotRecordByDTCNumber according to ISO 14229 spec


SF 0x19 -- reportUserDefMemoryDTCExtDataRecordByDTCNumber
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service ReadDTCInformation, Subfunction 0x19
   :id: SWS_DM_00374
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall support Subfunction 0x19 (reportUserDefMemoryDTCExtDataRecordByDTCNumber) of
   the `UDS`_ service 0x19 ReadDTCInformation according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, provided the
   configuration contains a :ref:`DiagnosticReadDTCInformation<ARMetaClass_DiagnosticReadDTCInformation>` of
   `Identifiable.category`_ 'REPORT_USER_DEF_MEMORY_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER'.

   (`RS_Diag_04180`_, `RS_Diag_04157`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00374

      Verify if
      1) the Diagnostic Server provides the UDS service 0x19 0x19 ReadDTCInformation reportUserDefMemoryDTCExtDataRecordByDTCNumber according to ISO 14229 spec


Service 0x22 -- ReadDataByIdentifier
""""""""""""""""""""""""""""""""""""

The processing of a `UDS`_ Service ReadDataByIdentifier (0x22) is described in ISO 14229-1\
`DOC_ISO_2d_14229_2d_1_2d_2013`_, see in particular the evaluation sequence in Figure 15. On processing, the
`Diagnostic Server instance`_ needs to perform various checks. The following requirements determine the relation
between the input data to be checked and the configuration provided to the `Diagnostic Server instance`_ via `DEXT`_
parameters.

.. sw_req:: Realisation of UDS service ReadDataByIdentifier (0x22)
   :id: SWS_DM_00170
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x22 ReadDataByIdentifier according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00170

      Verify if:
      1) A client can request data records values from server using one or more DIDs which are two byte values

      2) The server on receiving ReadDataByIdentifier request, should transmit one positive response with the dataRecord parameters

      3) Refer ISO spec chapter 10.2 ReadDataByIdentifier (0x22) service

      4) Refer Table 142 — Request message definition
      Table 144 — Positive response message definition

      5) Table 146 — Supported negative response codes

      6)Figure 15 — NRC handling for ReadDataByIdentifier service

.. sw_req:: Check requested number of DataIdentifiers
   :id: SWS_DM_00412
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service ReadDataByIdentifier (0x22), the `Diagnostic Server instance`_ shall check the
   number of the requested DataIdentifiers within one message. In case a `UDS`_ Service ReadDataByIdentifier (0x22)
   request contains more DataIdentifiers than defined by `DiagnosticReadDataByIdentifierClass.maxDidToRead`_, the request
   shall be rejected with `NRC`_ (0x31).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00412

      Verify:
      1) If the number of DID requested against the configuration parameter DiagnosticReadDataByIdentifierClass.maxDidToRead is checked on reception of the UDS Service ReadDataByIdentifier (0x22)
      In case of a length violation a NRC 0x13 is expected.

.. sw_req:: Check supported DataIdentifier
   :id: SWS_DM_00409
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service ReadDataByIdentifier (0x22), a requested DataIdentifier shall be considered as
   supported if and only if there exists a :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` with
   `DiagnosticAbstractDataIdentifier.id`_ matching the DataIdentifier and this
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` is referenced by a
   :ref:`DiagnosticReadDataByIdentifier<ARMetaClass_DiagnosticReadDataByIdentifier>`.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00409

      Verify:
      1) If the requested DID on reception of Service (0x22) is considered as supported only when a DiagnosticDataIdentifier with DiagnosticAbstractDataIdentifier.id matching the DID exists and this DiagnosticDataIdentifier is referenced by a DiagnosticReadDataByIdentifier

.. sw_req:: Check supported DataIdentifier in active session
   :id: SWS_DM_00413
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service ReadDataByIdentifier (0x22), a requested DataIdentifier shall be considered as
   supported in active session if and only if the DataIdentifier is supported according to [:need:`SWS_DM_00409`] and the
   :ref:`DiagnosticDataByIdentifier<ARMetaClass_DiagnosticDataByIdentifier>`.\
   `DiagnosticServiceInstance.accessPermission`_ references by its
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.\
   `DiagnosticAccessPermission.diagnosticSession`_ the active diagnostic session in the `DM`_.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00413

      Verify:
      1) If on reception of the UDS Service ReadDataByIdentifier (0x22), a requested DataIdentifier is considered as supported in active session, only when the DataIdentifier is supported according to and when the active session passes the execution permission. Hint: the allowed sessions can be different for read / write operation of a DID.

.. sw_req:: Check supported DataIdentifier on active security level
   :id: SWS_DM_00414
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service ReadDataByIdentifier (0x22), a requested DataIdentifier shall be considered as
   supported on active security level if and only if the DataIdentifier is supported according to [:need:`SWS_DM_00409`]
   and the :ref:`DiagnosticDataByIdentifier<ARMetaClass_DiagnosticDataByIdentifier>`.\
   `DiagnosticServiceInstance.accessPermission`_ references by its
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>`.\ `DiagnosticAccessPermission.securityLevel`_
   the active security level in the `DM`_.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00414

      Verify:
      1) if on reception of the UDS Service ReadDataByIdentifier (0x22), a requested DataIdentifier is considered as supported in active security level, only when the DataIdentifier is supported accordingly and when the active security level passes the execution permission check. Hint: the allowed security levels can be different for read / write operation of a DID.

.. sw_req:: Retrieving data for requested DataIdentifier
   :id: SWS_DM_00570
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of the `UDS`_ Service ReadDataByIdentifier (0x22), the `Diagnostic Server instance`_ shall retrieve the
   mapped data for that DataIdentifier.

   There are various ways how DID data retrieving is modeled. Among them are:

   - received entire DID via ara::diag interface [:need:`SWS_DM_00601`] or [:need:`SWS_DM_00607`]
   - received data for data elements via ara::diag interface [:need:`SWS_DM_00603`]
   - generic `UDS`_ service processing [:need:`SWS_DM_00602`]
   - internal data [:need:`SWS_DM_00393`]

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00570

      Verify
      1) if the data retrieved for a DID is as per configuration

      2) Refer ISO spec chapter 10.2 ReadDataByIdentifier (0x22) service

      Table 145 — Response message data-parameter definition

Note: Also, a :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`'s single
`DiagnosticDataIdentifier.dataElement`_ (referenced by a meta-class
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`\ ) can be accessed from the associated
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>`. Refer to chapters `Supported Diagnostic Mappings`_ and `Reading
Diagnostic Data Identifier`_ for more details.

.. sw_req:: Reaction on ApplicationError
   :id: SWS_DM_00571
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the *ara::core::Result* of external processor has an error of `ara::diag::DiagUdsNrcErrorDomain`_, the `Diagnostic
   Server instance`_ shall return a negative response with the value of the error code.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00571

      Verify
      1) If the UDS NRCs are as per below table from ISO spec

      2) Refer ISO spec chapter 10.2 ReadDataByIdentifier (0x22) service

      Table 146 — Supported negative response codes

Note: If multiple DataIdentifier are requested within one ReadDataByIdentifier request, [:need:`SWS_DM_00571`] might
result in a deviation from ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ in case the `AA`_ raises an
:ref:`ApApplicationError<ARMetaClass_ApApplicationError>` `ara::diag::DiagUdsNrcErrc.kRequestOutOfRange`_ (resulting in
`NRC`_ 0x31). According to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, chapter 10.2, a tester expects to receive
`NRC`_ 0x31 only in case **none** of the requested DataIdentifier are supported. Handling of
:ref:`ApApplicationError<ARMetaClass_ApApplicationError>`\ s as described in [:need:`SWS_DM_00571`] might lead to
`NRC`_ 0x31 on processing one of the requested DataIdentfier without checking the other requested DataIdentifier.


Service 0x27 -- SecurityAccess
""""""""""""""""""""""""""""""

.. sw_req:: Realization of UDS service 0x27 SecurityAccess
   :id: SWS_DM_00236
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x27 SecurityAccess according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_, `RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00236

      Verify
      1) If Security Access UDS service is implemeted as per ISO 14229
      spec

      2) Refer ISO spec chapter 9.4 SecurityAccess (0x27) service

      3) Refer Table 40 — Request message definition - sub-function = requestSeed
      and
      Table 41 — Request message definition - sub-function = sendKey


      4) Table 42 — Request message sub-function parameter definition

      5) Table 44 — Positive response message definition

      6) Table 46 — Supported negative response codes

      7) Verify against Security access state chart - Chapter Annex I

.. sw_req:: Checking Supported Subfunction for RequestSeed
   :id: SWS_DM_00863
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of a request for `UDS`_ Service SecurityAccess (0x27), the `Diagnostic Server instance`_ shall call
   `SWS_DM_00764.ara::diag::SecurityAccess::GetSeed`_ if the requested subfunction value (\ *securityAccessType*\ )
   matches to the value of the instance of :ref:`DiagnosticSecurityAccess<ARMetaClass_DiagnosticSecurityAccess>` with
   `DiagnosticSecurityAccess.requestSeedId`_. The
   :ref:`SWS_DM_00764.ara::diag::SecurityAccess::GetSeed.securityAccessDataRecord<ARCppParam_SWS_DM_00764.ara::diag::SecurityAccess::GetSeed.securityAccessDataRecord>`
   parameter shall be filled with the *securityAccessDataRecord* provided by the tester. If no data is provided by the
   tester, the
   :ref:`SWS_DM_00764.ara::diag::SecurityAccess::GetSeed.securityAccessDataRecord<ARCppParam_SWS_DM_00764.ara::diag::SecurityAccess::GetSeed.securityAccessDataRecord>`
   parameter shall be empty.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00863

      Verify
      1) If on reception of a request for UDS Service SecurityAccess (0x27), the Diagnostic Server calls diag::SecurityAccess::GetSeed if the requested subfunction value (access type) matches to the value of the instance of DiagnosticSecurityAccess with DiagnosticSecurityAccess.requestSeedId


      2) If the security_access_data_record parameter of the diag::SecurityAccess::GetSeed is filled with the securityAccessDataRecord provided by the tester

      3) If the security_access_data_record parameter is empty, when no data is provided by the tester

      Attention: SecurityAccessDataRecord excluded in the system requirement

Note: The static seed mechanism, as specified in ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ - annex I.2 table I.1,
needs to be done by the application with the implementation of `SWS_DM_00764.ara::diag::SecurityAccess::GetSeed`_ and
`SWS_DM_00765.ara::diag::SecurityAccess::CompareKey`_.

.. sw_req:: Length check on UDS Service 0x27 request with Subfunction for RequestSeed
   :id: SWS_DM_00507
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   On reception of a request for `UDS`_ Service SecurityAccess (0x27) with subfunction value matching the
   `DiagnosticSecurityAccess.requestSeedId`_ of a configured
   :ref:`DiagnosticSecurityAccess<ARMetaClass_DiagnosticSecurityAccess>`, the `Diagnostic Server instance`_ shall perform
   the message length check against the optionally configured `DiagnosticSecurityLevel.accessDataRecordSize`_ of the
   related :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>`. A non-present parameter
   `DiagnosticSecurityLevel.accessDataRecordSize`_ results in a check against 0 additional request bytes. If the length
   check fails, the `Diagnostic Server instance`_ shall send `NRC`_ 0x13 (IncorrectMessageLengthOrInvalidFormat).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00507

      Verify
      1) If on reception of a request for UDS Service SecurityAccess (0x27) with subfunction value matching the DiagnosticSecurityAccess.requestSeedId of a configured DiagnosticSecurityAccess, the Diagnostic Server performs the message length check against the optionally configured DiagnosticSecurityLevel.accessDataRecordSize of the related DiagnosticSecurityLevel

      2) If a non-present parameter DiagnosticSecurityLevel.accessDataRecordSize results in a check against 0 additional request bytes

      3) If the Diagnostic Server sends NRC 0x13 (IncorrectMessageLengthOrInvalidFormat), when the length check fails

      Attention: SecurityAccessDataRecord excluded in the system requirement

.. sw_req:: Checking Supported Subfunction for CompareKey
   :id: SWS_DM_00864
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall call `SWS_DM_00765.ara::diag::SecurityAccess::CompareKey`_ when the requested
   subfunction value (\ *securityAccessType*\ ) - 1 (to get the corresponding requestSeed) is similar to the value of
   instance of :ref:`DiagnosticSecurityAccess<ARMetaClass_DiagnosticSecurityAccess>` with
   `DiagnosticSecurityAccess.requestSeedId`_.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00864

      Verify
      1) If the Diagnostic Server calls the diag::SecurityAccess::CompareKey when the requested subfunction value (access type) - 1 (to get the corresponding requestSeed) is similar to the value of instance of DiagnosticSecurityAccess with DiagnosticSecurityAccess.requestSeedId

.. sw_req:: Unsupported Subfunction
   :id: SWS_DM_00363
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   If the requested subfunction value is not configured (no instances of
   :ref:`DiagnosticSecurityAccess<ARMetaClass_DiagnosticSecurityAccess>` with `DiagnosticSecurityAccess.requestSeedId`_,
   as well as the corresponding CompareKey values), a negative response 0x12 (SubfunctionNotSupported) shall be returned.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00363

      Verify
      1) If a negative response 0x12 (SubfunctionNotSupported) is returned. (SubFunction not supported) , when the requested subfunction value is not configured (no instances of DiagnosticSecurityAccess with DiagnosticSecurityAccess.requestSeedId, as well as the corresponding CompareKey values),

.. sw_req:: Notification about security-level change
   :id: SWS_DM_00846
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ did successfully change the security-level of a conversation, it shall update the
   security level of according `ara::diag::Conversation`_ class instance internally. Whether a security level is
   applicable by the :ref:`DiagnosticSecurityAccess<ARMetaClass_DiagnosticSecurityAccess>` is defined by
   `DiagnosticSecurityAccess.securityLevel`_.

   (`RS_Diag_04208`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00846

      Verify
      1) If diag::Conversation DiagnosticSecurityLevel of the according diag::Conversation class is updated, when Diagnostic Server successfully changes the security-level of a conversation. Whether a security level is applicable by the DiagnosticSecurityAccess is defined by DiagnosticSecurityAccess.securityLevel

.. sw_req:: Counting of attempts to change security level
   :id: SWS_DM_00270
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_security

   The `Diagnostic Server instance`_ shall count the number of failed attempts to change a requested security level. The
   Counter shall be reset if the security level change has passed successfully.

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00270

      Verify
      1) If a counter exists that counts the number of failed attempts to change a requested security level

      2) If the counter is reset once the security level change has passed successfully

.. sw_req:: Evaluate the number of failed security level change attempts
   :id: SWS_DM_00271
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall compare the number of failed
   :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>` changes with threshold value
   `DiagnosticSecurityLevel.numFailedSecurityAccess`_ after each failed attempt.

   If the number of failed attempts is below the threshold value `DiagnosticSecurityLevel.numFailedSecurityAccess`_ the
   `Diagnostic Server instance`_ shall send a negative response with `NRC`_ 0x35 (InvalidKey).

   If the number of failed attempts reaches the threshold value `DiagnosticSecurityLevel.numFailedSecurityAccess`_ the
   `Diagnostic Server instance`_ shall start a delay timer configured with value
   `DiagnosticSecurityLevel.securityDelayTime`_ (see [:need:`SWS_DM_00272`]) and send a negative response with `NRC`_ 0x36
   (exceededNumberOfAttempts).

   In both cases a :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>` change must not be done if the
   attempt failed before.

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00271

      Verify
      1) If after every failed attempt, the number of failed DiagnosticSecurityLevel changes is compared with the threshold value DiagnosticSecurityLevel.numFailedSecurityAccess.

      2) When the number of failed attempts is below the threshold value DiagnosticSecurityLevel.numFailedSecurityAccess the Diagnostic Server module shall send a negative response with NRC 0x35 (InvalidKey).

      3) When the number of failed attempts reaches the threshold value DiagnosticSecurityLevel.numFailedSecurityAccess the Diagnostic Server module shall start a delay timer configured with value DiagnosticSecurityLevel.securityDelayTime (see ) and send a negative response with NRC 0x36 (exceededNumberOfAttempts).

      4) If theDiagnosticSecurityLevel change are done only if the attempt is passed before

The delay timer represents the required minimum time between security access attempts, after one time negative response
with `NRC`_ 0x36 (exceededNumberOfAttempts) was sent out.

.. sw_req:: Expiration of the delay timer
   :id: SWS_DM_00272
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   As long as the delay timer (see [:need:`SWS_DM_00271`]) configured with threshold value
   `DiagnosticSecurityLevel.securityDelayTime`_ has not expired, all requests for
   :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>` change with subfunction value (access type)
   requestSeed shall be responded with `NRC`_ 0x37 (requiredTimeDelayNotExpired).



   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00272

      Verify
      1) If all requests for DiagnosticSecurityLevel change with subfunction value (access type) requestSeed is responded with NRC 0x37 (requiredTimeDelayNotExpired), when the delay timer (see ) configured with threshold value DiagnosticSecurityLevel.security DelayTime has not expired

.. sw_req:: Persistent Storage of failed attempts to change security level
   :id: SWS_DM_00478
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall store the number of failed attempts persistently for every security access type
   separately. (see [:need:`SWS_DM_00270`])

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00478

      Verify
      1) If the failed attempts for every security access type is separately stored persistently

.. sw_req:: Blocking Timer for security access on Restart or Power down - power up cycle
   :id: SWS_DM_00479
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_security, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall restart the security delay timer with the higher value of
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.DiagnosticCommonProps.securityDelayTimeOnBoot /
   :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>`.\ `DiagnosticSecurityLevel.securityDelayTime`_ of
   the according :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>` if at least one of the stored numbers
   of failed attempts are greater or equal than the threshold value
   :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>`.
   `DiagnosticSecurityLevel.numFailedSecurityAccess`_. The behavior is equal to the behavior on runtime
   [:need:`SWS_DM_00272`]) In case failed attempts are lower than the threshold value, the handling is equal to the
   behavior on runtime. (see [:need:`SWS_DM_00270`] and [:need:`SWS_DM_00271`])

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00479

      Verify
      1) If the stored numbers of failed attempts are greater or equal than the threshold value DiagnosticSecurityLevel.DiagnosticSecurityLevel.numFailedSecurityAccess, then the server restarts the delay timer with the higher value of DiagnosticCommonProps.DiagnosticCommonProps.securityDelayTimeOnBoot / DiagnosticSecurityLevel.DiagnosticSecurityLevel.securityDelayTime

.. sw_req:: Security Access Blocking Timer
   :id: SWS_DM_00480
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticSecurityAccessClass<ARMetaClass_DiagnosticSecurityAccessClass>`.\
   `DiagnosticSecurityAccessClass.sharedTimer`_ exists and is set to true, a shared delay timer instance and shared value
   :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>`. `DiagnosticSecurityLevel.securityDelayTime`_ shall
   be used for all security levels. As long as the blocking timer is running and not expired, all requests for every
   DiagnosticSecurityLevel change with subfunction value (access type) requestSeed shall be responded with `NRC`_ 0x37
   (requiredTimeDelayNotExpired). (see [:need:`SWS_DM_00272`]) If
   :ref:`DiagnosticSecurityAccessClass<ARMetaClass_DiagnosticSecurityAccessClass>`.\
   `DiagnosticSecurityAccessClass.sharedTimer`_ not exists or is set to false, an independent timer instance and timer
   value shall be used for each security level.

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00480

      Verify
      1) If a shared delay timer instance and shared value DiagnosticSecurityLevel.DiagnosticSecurityLevel.securityDelayTime is used for all security levels,
      when DiagnosticSecurityAccessClass.DiagnosticSecurityAccessClass.sharedTimer exists and is set to true

      2) If a independent timer instance and timer value is used for each security level when DiagnosticSecurityAccessClass.DiagnosticSecurityAccessClass.sharedTimer not exists or is set to false

      3) If all requests for every DiagnosticSecurityLevel change with subfunction value (access type) requestSeed is responded with NRC 0x37 (requiredTimeDelayNotExpired), when the blocking timer is running and not expired. This is applicable when DiagnosticSecurityAccessClass.DiagnosticSecurityAccessClass.sharedTimer exists and is set to true

.. sw_req:: Delay time value for sharedTimer
   :id: SWS_DM_CONSTR_00208
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticSecurityAccessClass<ARMetaClass_DiagnosticSecurityAccessClass>`.\
   `DiagnosticSecurityAccessClass.sharedTimer`_ exists and is set to true, the value
   :ref:`DiagnosticSecurityLevel<ARMetaClass_DiagnosticSecurityLevel>`. `DiagnosticSecurityLevel.securityDelayTime`_ shall
   be identical for all configured security levels.

   (`RS_Diag_04005`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00208

      Verify
      1) If the value DiagnosticSecurityLevel.DiagnosticSecurityLevel.securityDelayTime is identical for all configured security levels, when the DiagnosticSecurityAccessClass.DiagnosticSecurityAccessClass.sharedTimer exists and is set to true


Service 0x28 -- CommunicationControl
""""""""""""""""""""""""""""""""""""

.. sw_req:: Realisation of UDS service 0x28 CommunicationControl
   :id: SWS_DM_00140
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x28 CommunicationControl according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00140

      If Communication Control UDS service is implemented as ISO 14229-3 , refer to Chapter 9.5

      1. Refer Table 53 — Request message definition
      2. Refer Table 54 — Request message sub-function parameter definition
      3. Refer Table 55 — Request message data-parameter definition
      4. Refer Table 56 — Positive response message definition
      5. Refer Table 57 — Response message data-parameter definition
      6. Refer Table 58 — Supported negative response codes
      7. Refer Table 59 — CommunicationControl request message flow example
      8. Refer Table 60 — CommunicationControl positive response message flow example
      9. Refer Table 61 — CommunicationControl request message flow example
      10. Refer Table 62 — CommunicationControl positive response message flow example
      11. Refer Table 63 — CommunicationControl request message flow example
      12. Refer Table 64 — CommunicationControl positive response message flow example
      13. Verify against Anexure B of ISO-14229-3

.. sw_req:: Reaction on Unsupported Subfunction
   :id: SWS_DM_00252
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall check, whether the Subfunction addressed by the CommunicationControl is
   supported by an existing :ref:`DiagnosticComControl<ARMetaClass_DiagnosticComControl>`.\ `Identifiable.category`_ in
   the configuration and allow further processing. If the Subfunction addressed by the CommunicationControl is not
   supported by an existing :ref:`DiagnosticComControl<ARMetaClass_DiagnosticComControl>`.\ `Identifiable.category`_ in
   the configuration a negative response 0x12 (SubfunctionNotSupported) shall be returned.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00252

      Verify
      1) If a negative response 0x12 (SubfunctionNotSupported) is returned. (SubFunction not supported) , when the requested subfunction value is not configured (no according DiagnosticComControl.category),

.. sw_req:: Communication control service processing
   :id: SWS_DM_00865
   :status: rejected
   :reject_reason: GenericUDSService interface used instead of CommunicationControl interface
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall call the method
   `SWS_DM_00808.ara::diag::CommunicationControl::CommCtrlRequest`_ to process a communication control service.

   (`RS_Diag_04169`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00865

      <Verification criteria text>

.. sw_req:: Negative Response processing
   :id: SWS_DM_00866
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the external processor raised an error according to `ara::diag::DiagUdsNrcErrc`_, the `Diagnostic Server instance`_
   shall return a negative response with the value of that error code.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00866

      Verify
      1) If a negative response with the value of error code raised by external processor is returned.

.. sw_req:: Positive Response processing
   :id: SWS_DM_00199
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the external processor did raise no :ref:`ApApplicationError<ARMetaClass_ApApplicationError>`, the `Diagnostic
   Server instance`_ shall return a positive response.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00199

      Verify
      1) If a positive response is returned when no error code raised by external processor.


Service 0x29 -- Authentication
""""""""""""""""""""""""""""""

The UDS service Authentication (0x29) is used by the `ECU`_ as a means to identify the client and provide the relevant
access to diagnostic resources, based on the client's 'role'. The access to these diagnostic resources can be limited
in time, or, bound to certain vehicles or `ECU`_. The specifications of this chapter are based on the UDS
Specifications ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_. The specifications of this chapter are a sub-set of
the service 0x29 specifications of ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_, and the Diagnostic Manager may
only implement the specifications of this chapter.

.. sw_req:: Support of UDS service authentication
   :id: SWS_DM_01226
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If configured, the `Diagnostic Server instance`_ shall provide the UDS service 0x29 Authentication with the
   subfunctions.

   - deAuthenticate
   - verifyCertificateUnidirectional
   - verifyCertificateBidirectional
   - proofOfOwnership
   - transmitCertificate
   - authenticationConfiguration

   according to ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01226

      Verify that
      1) the Diagnostic Server provides the UDS service 0x29 Authentication according to ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.

Note: The Diagnostic Manager only implements the authentication via PKI certificate exchange. Authentication with
challenge-response (ACR) is currently out of scope of the Diagnostic Manager.

.. sw_req:: Configuration of authentication types
   :id: SWS_DM_01227
   :status: rejected
   :reject_reason: This is verified by constr_10091 of AUTOSAR_TPS_DiagnosticExtractTemplate.
   :safety_level: QM
   :securityrelevant: False

   If the sub function DiagnosticProofOfOwnership of the
   :ref:`DiagnosticAuthentication<ARMetaClass_DiagnosticAuthentication>`
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>` is configured, the Diagnostic Manager shall
   mandatorily require one of the following sub functions to be configured as well:

   - DiagnosticVerifyCertificateUnidirectional
   - DiagnosticVerifyCertificateBidirectional

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01227

      Not relevant, requirement rejected.

.. sw_req:: Mandatory sub functions
   :id: SWS_DM_01228
   :status: rejected
   :reject_reason: This is verified by constr_10091 of AUTOSAR_TPS_DiagnosticExtractTemplate.
   :safety_level: QM
   :securityrelevant: False

   If one of the following sub functions of :ref:`DiagnosticAuthentication<ARMetaClass_DiagnosticAuthentication>`,
   :ref:`DiagnosticServiceInstance<ARMetaClass_DiagnosticServiceInstance>` is configured:

   - DiagnosticVerifyCertificateUnidirectional
   - DiagnosticVerifyCertificateBidirectional
   - DiagnosticProofOfOwnership

   the Diagnostic Manager shall mandatorily require the following sub functions to be configured as well:

   - DiagnosticDeAuthenticate
   - DiagnosticAuthenticationConfiguration

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01228

      Not relevant, requirement rejected.

.. sw_req:: Support for authentication per Diagnostic Conversation
   :id: SWS_DM_01229
   :status: rejected
   :reject_reason: Authentication is supported per Diagnostic Client and not per Diagnostic Conversation (See Jira: https://jira.autosar.org/browse/AR-117601)
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall support the Authentication service independently for every `Diagnostic
   Conversation`_.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01229

      Not relevant, requirement rejected.

NOTE : The authentication status on one `Diagnostic Conversation`_ shall not influence the access restrictions on a
different Diagnostic Connection.


VerifyCertificateUnidirectional
"""""""""""""""""""""""""""""""

.. sw_req:: Processing the verifyCertificateUnidirectional request
   :id: SWS_DM_01230
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of an Authentication (0x29) service with sub-function equal to verifyCertificateUnidirectional, if all
   checks described in [:need:`SWS_DM_00096`] are successfully completed, the `Diagnostic Server instance`_ shall call the
   method `SWS_DM_01126.ara::diag::Authentication::VerifyCertificateUnidirectional`_ of the class
   `ara::diag::Authentication`_. The `Diagnostic Server instance`_ shall pass the received communicationConfiguration
   (COCO), certificateClient (CECL) and challengeClient (CHCL) to the application in the parameters
   CommunicationConfiguration, ClientCertificate and ClientChallenge of the method respectively.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01230

      Verify that
      1. the Diagnostic Server calls the `SWS_DM_01126.ara::diag::Authentication::VerifyCertificateUnidirectional`_ after successful completion of checks described in [:need:`SWS_DM_00096`].

.. sw_req:: Handling Negative return values of SWS_DM_01126.ara::diag::Authentication::VerifyCertificateUnidirectional method
   :id: SWS_DM_01231
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01230`] returns any of the defined error codes in [:need:`SWS_DM_01126`], the
   `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to the returned error code.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01231

      Verify that
      1. The Diagnostic Server returns the NRCs are as per table (mentioned below) specified in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 86 — Supported negative response codes

.. sw_req:: Handling unspecified negative return values of SWS_DM_01126.ara::diag::Authentication::VerifyCertificateUnidirectional method
   :id: SWS_DM_01232
   :status: rejected
   :reject_reason: This requirement will be removed in AR23-11 (Refer Jira: https://jira.autosar.org/browse/AR-117558).
   :safety_level: QM
   :securityrelevant: False

   If the method called in [:need:`SWS_DM_01230`] returns any error code other than the defined error codes in
   [:need:`SWS_DM_01126`], the `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to 0x10
   (generalReject).

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01232

      Not relevant, requirement rejected.

.. sw_req:: Successful verification of verifyCertificateUnidirectional
   :id: SWS_DM_01233
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01230`] executes successfully and returns no error code, the `Diagnostic Server
   instance`_ shall return a Positive Response to the tester. The field lengthOfChallengeServer (LOCHSE) and
   lengthOfEphemeralPublicKeyServer (LOEPKSE) shall be derived by the `Diagnostic Server instance`_ from the returned
   Challenge and filled in the Positive Response. The `Diagnostic Server instance`_ shall copy the returned Challenge into
   the response field challengeServer (CHSE) and the returned Ephemeral Public Key into the response field
   ephemeralPublicKeyServer (EPKSE). The `Diagnostic Server instance`_ shall set the parameter
   authenticationReturnParameter (RV) to 0x11 (CertificateVerified, OwnershipVerificationNecessary) in the positive
   Response.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01233

      Verify that
      1. The Diagnostic Server returns a positive response as specified in table (mentioned below) in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 77 — Response message definition - SubFunction = verifyCertificateUnidirectional

.. sw_req:: Unexpected verifyCertificateUnidirectional from a different client
   :id: SWS_DM_01234
   :status: rejected
   :reject_reason: The requirement will be replaced by a note in AR23-11 (Refer Jira: https://jira.autosar.org/browse/AR-118282).
   :safety_level: QM
   :securityrelevant: False

   The method `SWS_DM_01126.ara::diag::Authentication::VerifyCertificateUnidirectional`_ shall be re-entrant to requests
   from different clients.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01234

      Not relevant, requirement rejected.

NOTE: The `Diagnostic Server instance`_ shall treat each verifyCertificateUnidirectional sub function request
individually and shall not keep track of previously received verifyCertificateUnidirectional sub function requests. For
E.g., when multiple verifyCertificateUnidirectional requests are received without the proofOfOwnership sub-function
request.


VerifyCertificateBidirectional
""""""""""""""""""""""""""""""

.. sw_req:: Processing the verifyCertificateBidirectional request
   :id: SWS_DM_01235
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of an Authentication (0x29) service with sub-function equal to verifyCertificateBidirectional, if all
   checks described in [:need:`SWS_DM_00096`] are successfully completed, the `Diagnostic Server instance`_ shall call the
   method `SWS_DM_01127.ara::diag::Authentication::VerifyCertificateBidirectional`_ of the class
   `ara::diag::Authentication`_. The `Diagnostic Server instance`_ shall pass the received
   communicationConfiguration(COCO), certificateClient (CECL) and challengeClient (CHCL) to the application in the
   parameters CommunicationConfiguration, ClientCertificate and ClientChallenge of the method respectively.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01235

      Verify that:
      1. the Diagnostic Server calls the `SWS_DM_01127.ara::diag::Authentication::verifyCertificateBidirectional`_ after successful completion of checks described in [:need:`SWS_DM_00096`].


.. sw_req:: Handling Negative return values of SWS_DM_01127.ara::diag::Authentication::VerifyCertificateBidirectional method
   :id: SWS_DM_01236
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01235`] returns any of the defined error codes in [:need:`SWS_DM_01127`], the
   `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to the returned error code.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01236

      Verify that
      1. The Diagnostic Server returns the NRCs are as per table (mentioned below) specified in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 86 — Supported negative response codes

.. sw_req:: Handling unspecified negative return values of SWS_DM_01127.ara::diag::Authentication::VerifyCertificateBidirectional method
   :id: SWS_DM_01237
   :status: rejected
   :reject_reason: This requirement will be removed in AR23-11 (Refer Jira: https://jira.autosar.org/browse/AR-117558).
   :safety_level: QM
   :securityrelevant: False

   If the method called in [:need:`SWS_DM_01235`] returns any error code other than the defined error codes in
   [:need:`SWS_DM_01127`], the `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to 0x10
   (generalReject).

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01237

      Not relevant, requirement rejected.

.. sw_req:: Successful verification of verifyCertificateBidirectional
   :id: SWS_DM_01238
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01235`] executes successfully and returns no error code, the Diagnostic Manager
   shall return a Positive Response to the tester. The fields lengthOfChallengeServer (LOCHSE), lengthOfCertificateServer
   (LOCESE) and lengthOfProofOfOwnershipServer (LPOWNSE) and lengthOfEphemeralPublicKeyServer(LOEPKSE) shall be derived by
   the `Diagnostic Server instance`_ from the returned Challenge, Certificate, ProofOfOwnership and EphemeralPublicKey and
   filled in the Positive Response. The `Diagnostic Server instance`_ shall copy the returned Challenge into the response
   field challengeServer (CHSE), the returned Certificate into the response field certificateServer (CESE), the returned
   ProofOfOwnership into the response field proofOfOwnershipServer (POWNSE) and the returned Ephemeral Public Key into the
   response field ephemeralPublicKeyServer (EPKSE). The `Diagnostic Server instance`_ shall set the parameter
   authenticationReturnParameter (RV) to 0x11 (CertificateVerified, OwnershipVerificationNecessary) in the positive
   Response.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01238

      Verify that
      1. The Diagnostic Server returns a positive response as specified in table (mentioned below) in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 78 — Response message definition - SubFunction = verifyCertificateBidirectional

.. sw_req:: Unexpected verifyCertificateBidirectional from a different client
   :id: SWS_DM_01239
   :status: rejected
   :reject_reason: The requirement will be replaced by a note in AR23-11 (Refer Jira: https://jira.autosar.org/browse/AR-118282).
   :safety_level: QM
   :securityrelevant: False

   If the method `SWS_DM_01127.ara::diag::Authentication::VerifyCertificateBidirectional`_ shall be re-entrant to requests
   from different clients.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01239

      Not relevant, requirement rejected.

NOTE: The `Diagnostic Server instance`_ shall treat each verifyCertificateBidirectional sub function request
individually and shall not keep track of previously received verifyCertificateBidirectional sub function requests. For
E.g, when multiple verifyCertificateBidirectional requests are received without the proofOfOwnership sub-function
request


ProofOfOwnership
""""""""""""""""

.. sw_req:: Processing the proofOfOwnership request
   :id: SWS_DM_01240
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of an Authentication (0x29) service with sub-function equal to proofOfOwnership, if all checks described
   in [:need:`SWS_DM_00096`] are successfully completed, the `Diagnostic Server instance`_ shall call the method
   `SWS_DM_01128.ara::diag::Authentication::VerifyOwnership`_ of the class `ara::diag::Authentication`_. The `Diagnostic
   Server instance`_ shall pass the received proofOfOwnershipClient (POWNCL) and ephemeralPublicKeyClient (EPKCL) to the
   application in the parameters ClientPOWN and ClientEphemeralPublicKey of the method respectively.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01240

      Verify that
      1. the Diagnostic Server calls the `SWS_DM_01128.ara::diag::Authentication::VerifyOwnership`_ after successful completion of checks described in [:need:`SWS_DM_00096`].


.. sw_req:: Handling Negative return values of SWS_DM_01128.ara::diag::Authentication::VerifyOwnership method
   :id: SWS_DM_01241
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01240`] returns any of the defined error codes in [:need:`SWS_DM_01128`], the
   `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to the returned error code.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01241

      Verify that
      1. The Diagnostic Server returns the NRCs are as per table (mentioned below) specified in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 86 — Supported negative response codes

.. sw_req:: Handling unspecified negative return values of SWS_DM_01128.ara::diag::Authentication::VerifyOwnership method
   :id: SWS_DM_01242
   :status: rejected
   :reject_reason: This requirement will be removed in AR23-11 (Refer Jira: https://jira.autosar.org/browse/AR-117558).
   :safety_level: QM
   :securityrelevant: False

   If the method called in [:need:`SWS_DM_01240`] returns any error code other than the defined error codes in
   [:need:`SWS_DM_01128`], the `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to 0x10
   (generalReject).

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01242

      Not relevant, requirement rejected.

.. sw_req:: Successful verification of Client proofOfOwnership
   :id: SWS_DM_01243
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01240`] executes successfully and returns no error code, the `Diagnostic Server
   instance`_ shall return a Positive Response to the tester. The fields lengthOfSessionKeyInfo (LOSKI), shall be derived
   by the `Diagnostic Server instance`_ from the returned SessionKeyInfo and filled in the Positive Response The
   `Diagnostic Server instance`_ shall copy the returned SessionKeyInfo into the response field sessionKeyInfo (SKI). The
   `Diagnostic Server instance`_ shall set the parameter authenticationReturnParameter (RV) to 0x12
   (OwnershipVerified,AuthenticationComplete) in the positive Response.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01243

      Verify that
      1. The Diagnostic Server returns a positive response as specified in table (mentioned below) in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 79 — Response message definition - SubFunction = proofOfOwnership

Once a positive or negative response has been sent to the tester for a proofOfOwnership sub-function request, the
authentication sequence shall be deemed to be complete, by the `Diagnostic Server instance`_. A new authentication
sequence must be started with a verifyCertificateUnidirectional or verifyCertificateBidirectional sub function request.


DeAuthenticate
""""""""""""""

.. sw_req:: Processing the deAuthenticate request
   :id: SWS_DM_01244
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   On reception of an Authentication (0x29) service with sub-function equal to deAuthenticate, if all checks described in
   [:need:`SWS_DM_00096`] are successfully completed, the `Diagnostic Server instance`_ shall perform the steps described
   in [:need:`SWS_DM_01212`].

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01244

      Verify that:
      1. The Diagnostic Server resets the authentication roles of the client to its default roles and the state of the Diagnostic Client is deauthenticated.
      2. `SWS_DM_01143.ara::diag::ClientAuthentication::GetState`_ function returns DiagAuthState kDeAuthenticated( 0x00).
      3. The notifier callback registered using `SWS_DM_01144.ara::diag::ClientAuthentication::SetNotifier`_ is called with the new authentication state kDeAuthenticated.

.. sw_req:: Successful completion of deAuthenticate
   :id: SWS_DM_01245
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the requirement in [:need:`SWS_DM_01244`] is executed successfully, the `Diagnostic Server instance`_ shall return a
   Positive Response to the tester. The `Diagnostic Server instance`_ shall set the parameter
   authenticationReturnParameter (RV) to 0x10 (Deauthentication Successful) in the positive Response.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01245

      Verify that
       1. The Diagnostic Server returns a positive response as specified in table (mentioned below) in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
       Table 76 — Response message definition - SubFunction = deAuthenticate
       2. The services which were allowed for the tester after successfull authentication yields NRC 0x34 (Authentication Required).

AuthenticationConfiguration
"""""""""""""""""""""""""""

.. sw_req:: Processing the authenticationConfiguration request
   :id: SWS_DM_01246
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices

   On reception of an Authentication (0x29) service with sub-function equal to authenticationConfiguration, if all checks
   described in [:need:`SWS_DM_00096`] are successfully completed, the `Diagnostic Server instance`_ shall return a
   positive response. The `Diagnostic Server instance`_ shall set the parameter authenticationReturnParameter (RV) to 0x02
   (AuthenticationConfiguration APCE) in the positive Response.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01246

      Verify that
      1. The Diagnostic Server returns a positive response as specified in table (mentioned below) in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 84 — Response message definition - SubFunction = authenticationConfiguration
      2. The authenticationReturnParameter (RV) is set to 0x02.

TransmitCertificate
"""""""""""""""""""

.. sw_req:: Validation of the transmitCertificate certificateEvaluationId
   :id: SWS_DM_01247
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of an Authentication (0x29) service with sub-function equal to transmitCertificate, if all checks
   described in [:need:`SWS_DM_00096`] are successfully completed, the `Diagnostic Server instance`_ shall validate if the
   received request parameter certificateEvaluationId (CEID) is supported by the
   DiagnosticAuthTransmitCertificate.DiagnosticAuthTransmitCertificate.DiagnosticAuthCertificateEvaluation.evaluationId
   configuration. If the parameter is not supported, the `Diagnostic Server instance`_ shall send a Negative Response with
   `NRC`_ 0x31 (Request outOfRange).

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01247

      Verify that
      1. The Diagnostic Server returns a negative response with NRC set to 0x31(RequestOutOfRange) if DiagnosticAuthTransmitCertificate.DiagnosticAuthTransmitCertificate.DiagnosticAuthCertificateEvaluation.evaluationId configuration value does not match with the received certificateEvaluationId(CEID).

.. sw_req:: Processing the transmitCertificate request
   :id: SWS_DM_01248
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the checks described in [:need:`SWS_DM_01247`] are successfully completed, the `Diagnostic Server instance`_ shall
   call the method `SWS_DM_01129.ara::diag::Authentication::TransmitCertificate`_ of the class
   `ara::diag::Authentication`_. The `Diagnostic Server instance`_ shall pass the received certificateData (CEDA) in the
   parameter CertificateData of the method.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01248

      Verify that
      1. the Diagnostic Server calls the `SWS_DM_01129.ara::diag::Authentication::TransmitCertificate`_ after successful completion of checks described in [:need:`SWS_DM_01247`].


.. sw_req:: Handling Negative return values of SWS_DM_01129.ara::diag::Authentication::TransmitCertificate method
   :id: SWS_DM_01249
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01248`] returns any of the defined error codes in [:need:`SWS_DM_01129`], the
   `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to the returned error code.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01249

      Verify that
      1. The Diagnostic Server returns the NRCs are as per table (mentioned below) specified in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 86 — Supported negative response codes
      including the detailed NRCs 5016 to 5D16 mentioned in Table A.1.

.. sw_req:: Handling unspecified negative return values of SWS_DM_01129.ara::diag::Authentication::TransmitCertificate method
   :id: SWS_DM_01250
   :status: rejected
   :reject_reason: This requirement will be removed in AR23-11 (Refer Jira: https://jira.autosar.org/browse/AR-117558).
   :safety_level: QM
   :securityrelevant: False

   If the method called in [:need:`SWS_DM_01248`] returns any error code other than the defined error codes in
   [:need:`SWS_DM_01129`], the `Diagnostic Server instance`_ shall return a Negative Response with `NRC`_ equal to 0x10
   (generalReject).

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01250

      Not relevant, requirement rejected.

.. sw_req:: Successful verification of transmitCertificate
   :id: SWS_DM_01251
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the method called in [:need:`SWS_DM_01248`] executes successfully and returns no error code, the `Diagnostic Server
   instance`_ shall return a Positive Response to the tester. The `Diagnostic Server instance`_ shall set the parameter
   authenticationReturnParameter (RV) to 0x13 (CertificateVerified) in the positive Response.

   (`RS_Diag_04251`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01251

      Verify that
      1. The Diagnostic Server returns a positive response as specified in table (mentioned below) in ISO 14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.
      Table 80 — Response message definition - SubFunction = transmitCertificate


Service 0x2A -- ReadDataByPeriodicIdentifier
""""""""""""""""""""""""""""""""""""""""""""

The processing of a `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) is described in ISO 14229-1\
`DOC_ISO_2d_14229_2d_1_2d_2020`_. On processing, the `Diagnostic Server instance`_ needs to perform various checks. The
following requirements determine the relation between the input data to be checked and the configuration provided to
the `Diagnostic Server instance`_ via `DEXT`_ parameters.

.. sw_req:: Realization of UDS service ReadDataByPeriodicIdentifier(0x2A)
   :id: SWS_DM_01040
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x2A ReadDataByPeriodicIdentifier according to
   ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2020`_.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01040

      <Verification criteria text>

.. sw_req:: Check requested number of periodic DataIdentifiers
   :id: SWS_DM_01041
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ receives the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) and the number of the requested
   PeriodicDataIdentifiers is larger than
   :ref:`DiagnosticReadDataByPeriodicIDClass<ARMetaClass_DiagnosticReadDataByPeriodicIDClass>`.\
   `DiagnosticReadDataByPeriodicIDClass.maxPeriodicDidToRead`_, the `DM`_ shall return `NRC`_ 0x13
   (incorrectMessageLengthOrInvalidFormat).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01041

      <Verification criteria text>

.. sw_req:: Minimum length check for ReadDataByPeriodicIdentifier
   :id: SWS_DM_01042
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A), the `DM`_ shall check the request minimum
   length. If length of the request is less than 3 bytes for subfunctions different to 'stopSending' or less than 2 bytes,
   the `DM`_ shall respond with `NRC`_ 0x13 (incorrectMessageLengthOrInvalidFormat).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01042

      <Verification criteria text>

.. sw_req:: Check supported periodic DataIdentifier
   :id: SWS_DM_01043
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A), the `DM`_ shall consider a requested
   PeriodicDataIdentifier as supported if and only if there exists a DiagnosticDataIdentifier in the range between 0xF200
   and 0xF2FF with id matching the PeriodicDataIdentifier. If none of the requested Periodic `DID`_ are supported, the
   `DM`_ shall respond with `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01043

      <Verification criteria text>

.. sw_req:: Check Transmission Mode
   :id: SWS_DM_01044
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) and if the requested transmission mode is
   different to a configured :ref:`DiagnosticPeriodicRate<ARMetaClass_DiagnosticPeriodicRate>`.\
   `DiagnosticPeriodicRate.periodicRateCategory`_ or to 'stopSending' , the `DM`_ shall respond with `NRC`_ 0x31
   (requestOutOfRange).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01044

      <Verification criteria text>

.. sw_req:: Check Scheduler Availability
   :id: SWS_DM_01045
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmissionMode different than 0x04 'stopSending' is
   received, and the number existing `PDID`_ and the new `PDID`_ from the request is larger than
   :ref:`DiagnosticReadDataByPeriodicIDClass<ARMetaClass_DiagnosticReadDataByPeriodicIDClass>`.\
   `DiagnosticReadDataByPeriodicIDClass.schedulerMaxNumber`_ , the `DM`_ shall respond with `NRC`_ 0x31(requestOutOfRange).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01045

      <Verification criteria text>

.. sw_req:: Check supported DataIdentifier in active session
   :id: SWS_DM_01046
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmission-Mode different than
   'stopSending', a requested Periodic DataIdentifier shall be considered as supported if and only if the active session
   passes the execution permission check according to [:need:`SWS_DM_00413`] else process next periodic `DID`_. If Session
   not supported for none of the periodic `DID`_ `DM`_ shall respond with `NRC`_ 0x31(requestOutOfRange).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01046

      <Verification criteria text>

.. sw_req:: Check supported DataIdentifier on active security level
   :id: SWS_DM_01047
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmission-Mode different than
   stopSending, a requested PeriodicDataIdentifier shall be considered as supported on active security level if and only
   if the DataIdentifier the active security level passes the execution permission check according to
   [:need:`SWS_DM_00414`] else the `DM`_ shall respond with `NRC`_ 0x33 (securityAccessDenied).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01047

      <Verification criteria text>

.. sw_req:: Check DataIdentifier for environmental conditions
   :id: SWS_DM_01048
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmission-Mode different than
   stopSending, a requested PeriodicDataIdentifier shall be considered as supported if and only if the DataIdentifiers
   environmentalCondition allow an execution according to [:need:`SWS_DM_00112`] else the `DM`_ shall respond with the
   `NRC`_ according to [:need:`SWS_DM_00289`].

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01048

      <Verification criteria text>

.. sw_req:: Checks Dynamically Defined DID in ReadDataByPeriodicIdentifier
   :id: SWS_DM_01049
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to true and the `UDS`_ Service
   ReadDataByPeriodicIdentifier (0x2A) is received with transmission- Mode different than stopSending, if verification has
   been successfully done according to [:need:`SWS_DM_01046`], [:need:`SWS_DM_01047`] and [:need:`SWS_DM_01048`] and if
   the request contains one or more dynamically defined `DID`_\ (s), the `DM`_ shall do the session, security checks and
   environmental condition checks for all source data.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01049

      <Verification criteria text>

.. sw_req:: Periodic DID length check
   :id: SWS_DM_01050
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmission-Mode different than
   stopSending, the `DM`_ shall check if the length of each requested PeriodicDataIdentifier is smaller or equal than the
   value provided by the periodic transmission handler
   `SWS_DM_01066.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::GetMaxPayloadLength`_ and if the size is
   exceeded for one or more PeriodicDataIdentifier, the `DM`_ shall return `NRC`_ 0x14 (responseTooLong).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01050

      <Verification criteria text>

.. sw_req:: DM behavior on transmission Mode stopSending without periodicDataIdentifier in the request
   :id: SWS_DM_01051
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmissionMode set to 'stopSending' and
   no periodicDataIdentifier in the request, the `DM`_ shall stop all scheduled periodicDataIdentifier transmissions.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01051

      <Verification criteria text>

.. sw_req:: DM behavior on transmission Mode stopSending with supported periodicDataIdentifier in the request
   :id: SWS_DM_01052
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmissionMode set to 'stopSending' and
   more than one supported periodicDataIdentifier is in the request, the `DM`_ shall stop the supported scheduled periodic
   data transmissions for all requested periodicDataIdentifiers.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01052

      <Verification criteria text>

.. sw_req:: DM behavior on transmission Mode stopSending with not supported periodicDataIdentifier in the request
   :id: SWS_DM_01053
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmissionMode set to 'stopSending' and
   none of the periodicDataIdentifiers of the request is supported, the `DM`_ shall return `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01053

      <Verification criteria text>

.. sw_req:: Starting to transmit PDID after positive response
   :id: SWS_DM_01054
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   After the positive response of the `UDS`_ Service ReadDataByPeriodicIdentifier (0x2A) with transmissionMode different
   than stopSending was sent, the `DM`_ shall start to send the periodic `DID`_.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01054

      <Verification criteria text>

.. sw_req:: Reaction on ApplicationError
   :id: SWS_DM_01055
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an external processor to read the `DID`_ data raises an error of `ara::diag::DiagUdsNrcErrorDomain`_, the `DM`_
   shall skip the scheduled periodic response for the periodic DataIdentifier.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01055

      <Verification criteria text>

.. sw_req:: Optional condition checks for sending periodic DID
   :id: SWS_DM_01056
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to TRUE, the `DM`_ shall transmit the `PDID`_
   only if the session, security and mode checks were executed successfully.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01056

      <Verification criteria text>

.. sw_req:: Optional stopping PDID after session change
   :id: SWS_DM_01057
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to TRUE and the `DM`_ is changing the
   diagnostic session, the `DM`_ shall remove all `PDID`_ from the list of scheduled `PDID`_ that are not allowed to be
   read in the new session.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01057

      <Verification criteria text>

.. sw_req:: Optional stopping PDID after security level change
   :id: SWS_DM_01058
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to TRUE and the `DM`_ is changing the
   security level session, the `DM`_ shall remove all `PDID`_ from the list of scheduled `PDID`_ that are not allowed to
   be read in the new security level.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01058

      <Verification criteria text>

.. sw_req:: No periodic DID in default session
   :id: SWS_DM_01059
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   When the diagnostic session changes to or is in the DefaultSession, the `DM`_ shall stop all scheduled periodic `DID`_.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01059

      <Verification criteria text>

**Scheduler Periodic Transmission**

ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2020`_ defines two distinct scheduler types for ReadDataByPeriodicIdentifier.
The `DM`_ uses only scheduler type 1 as transmission strategy and NumPeriodicAddr is identical to
:ref:`DiagnosticReadDataByPeriodicIDClass<ARMetaClass_DiagnosticReadDataByPeriodicIDClass>`.\
`DiagnosticReadDataByPeriodicIDClass.schedulerMaxNumber`_. This means that with each scheduler call, all the configured
`PDID`_ for that scheduler rate are transmitted.

.. sw_req:: Support of Scheduler type 1
   :id: SWS_DM_01060
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall support the scheduling of `PDID`_ based on scheduler type 1 as defined in ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2020`_.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01060

      <Verification criteria text>

.. sw_req:: Trigger all scheduled PDID per scheduler
   :id: SWS_DM_01061
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   When a periodic scheduler elapses for a requested transmission rate, the `DM`_ shall trigger the transmission of all
   scheduled `PDID`_ assigned to this transmission rate.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01061

      <Verification criteria text>

.. sw_req:: Transmission of all PDID on the periodic connection
   :id: SWS_DM_01062
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `PDID`_ transmission is triggered for a requested transmission rate, the `DM`_ shall transmit all `PDID`_ on the
   periodic transmission on the periodic connection starting with the first `PDID`_ in the list of scheduled `PDID`_.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01062

      <Verification criteria text>

.. sw_req:: Transmission error behavior
   :id: SWS_DM_01063
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   In case of a `PDID`_ transmission error, the `DM`_ shall use always the same order of periodicDIDs per client.
   Transmission errors shall not influence this order, the `DM`_ shall continue to retry the transmission and start the
   next `PDID`_ only after the `PDID`_ was transmitted successfully.

   (`RS_Diag_04215`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01063

      <Verification criteria text>


Service 0x2C -- DynamicallyDefineDataIdentifier
"""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: Support of UDS service 0x2C in Adaptive AUTOSAR DM
   :id: SWS_DM_01070
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x2C DynamicallyDefineDataIdentifier with
   subfunctions 0x01 (defineByIdentifier) and 0x03 (clearDynamicallyDefinedDataIdentifier) according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2020`_.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01070

      <Verification criteria text>

The support of subfunction 0x02 (defineByMemoryAddress) is not appropriate in an AUTOSAR Adaptive system. These systems
have mostly more virtual address spaces. Therefore, this subfunction is not supported.

All testers share the same `DDID`_. In default session the last defined `DDID`_ will be used. The client can switch to
a non-default session ensure that no other testers interfere with it's `DDID`_.

.. sw_req:: No persistency of defined DDID
   :id: SWS_DM_01071
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.configurationHandling`_ is set to volatile, the `DM`_ shall initialize
   all `DDID`_ as not present at `DM`_ Initialization.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01071

      <Verification criteria text>

.. sw_req:: Persistency of defined DDID
   :id: SWS_DM_01072
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.configurationHandling`_ is set to nonVolatile, the `DM`_ shall persist
   `DDID`_ configured by the `UDS`_ service 0x2C and restore the DDDID definition from Non-Volatile Memory at `DM`_
   Initialization.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01072

      <Verification criteria text>

.. sw_req:: DM behavior for subfunction 'defineByIdentifier'
   :id: SWS_DM_01073
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunction 'defineByIdentifier' the `DM`_ shall
   activate this new `DID`_ and append the associated information received from the diagnostic request: `DID`_ source,
   position and size.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01073

      <Verification criteria text>

.. sw_req:: Only static DID as sourceDataIdentifier
   :id: SWS_DM_01074
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is receiving the service 'DynamicallyDefineDataIdentifier' with subfunction 'defineByIdentifier' and one
   or more of the sourceDataIdentifier are itself a active dynamically defined data identifier, the `DM`_ shall return an
   `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01074

      <Verification criteria text>

.. sw_req:: Maximum number of sourceDataIdentifiers in the request
   :id: SWS_DM_01075
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ receives an the `UDS`_ service 'DynamicallyDefineDataIdentifier' (0x2C) and the number of
   sourceDataIdentifiers in the request is larger than the configured
   :ref:`DiagnosticDynamicallyDefineDataIdentifier<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifier>`.\
   `DiagnosticDynamicallyDefineDataIdentifier.maxSourceElement`_, the `DM`_ shall send `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01075

      <Verification criteria text>

.. sw_req:: Clearing all configured DDID
   :id: SWS_DM_01076
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunction 0x03 clearDynamicallyDefinedDataIdentifier
   and no dynamicallyDefinedDataIdentifier in the request, the `DM`_ shall clear all the configured `DDID`_.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01076

      <Verification criteria text>

.. sw_req:: Clearing individual configured DDID
   :id: SWS_DM_01077
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunction 0x03 clearDynamicallyDefinedDataIdentifier
   and one ore more dynamicallyDefinedDataIdentifier in the request, the `DM`_ shall clear all the `DDID`_ from the
   request.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01077

      <Verification criteria text>

A cleared `DDID`_ is considered as not configured. A request to read such a `DDID`_ is treated in the same way as a
request to a static `DID`_ that is not configured.

.. sw_req:: Clear DDID on session change
   :id: SWS_DM_01078
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to true and a diagnostic session change
   occurs, the `DM`_ shall clear all defined `DDID`_ that have sourceDataIdentifiers that are no longer supported in the
   new session and security level.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01078

      <Verification criteria text>

.. sw_req:: Session check for DDID
   :id: SWS_DM_01079
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunction 'defineByIdentifier', the `DM`_ shall check
   if the `DDID`_ can be defined in the current session according to [:need:`SWS_DM_00413`]. If the `DDID`_ cannot be
   defined in the current session, the `DM`_ shall return an `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01079

      <Verification criteria text>

.. sw_req:: Security level check for DDID
   :id: SWS_DM_01080
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunction 'defineByIdentifier', the `DM`_ shall check
   if the DDDID can be defined in the security level according to [:need:`SWS_DM_00414`]. If the `DDID`_ cannot be defined
   in the current security level, the `DM`_ shall return an `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01080

      <Verification criteria text>

.. sw_req:: Session check for sourceDataIdentifier
   :id: SWS_DM_01081
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunctiondefineByIdentifier and if
   :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to true, the `DM`_ shall check if the
   sourceDataIdentifier can be defined in the current session according to [:need:`SWS_DM_00413`]. If the `DDID`_ cannot
   be defined in the current session, the `DM`_ shall return an `NRC`_ 0x31 (requestOutOfRange).

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01081

      <Verification criteria text>

.. sw_req:: Security level check for sourceDataIdentifier
   :id: SWS_DM_01082
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   On reception of service 'DynamicallyDefineDataIdentifier' with subfunction 'defineByIdentifier' and if
   :ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
   `DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to TRUE, the `DM`_ shall check if the
   sourceDataIdentifier can be defined in the current security level according to [:need:`SWS_DM_00414`]. If the `DDID`_
   cannot be defined in the current security level, the `DM`_ shall return an `NRC`_ 0x33 (securityAccessDenied).

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01082

      <Verification criteria text>

The `DM`_ does further session and security checks for all source `DID`_ if
:ref:`DiagnosticDynamicallyDefineDataIdentifierClass<ARMetaClass_DiagnosticDynamicallyDefineDataIdentifierClass>`.\
`DiagnosticDynamicallyDefineDataIdentifierClass.checkPerSourceId`_ is set to TRUE when the `DDID`_ is requested with
`UDS`_ service 0x22 or 0x2A.

.. sw_req:: Use of configured DID ports to get DDID data
   :id: SWS_DM_01083
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If a `DDID`_ read operation is requested, the `DM`_ shall retrieve the data for the dataRecord of the `DDID`_ by using
   the configuration of the contained `DID`_.

   (`RS_Diag_04246`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01083

      <Verification criteria text>


Service 0x2E -- WriteDataByIdentifier
"""""""""""""""""""""""""""""""""""""

The processing of a `UDS`_ Service WriteDataByIdentifier (0x2E) is described in ISO 14229-1\
`DOC_ISO_2d_14229_2d_1_2d_2013`_, see in particular the evaluation sequence in Figure 21. On processing, the
`Diagnostic Server instance`_ needs to perform various checks. The following requirements determine the relation
between the input data to be checked and the configuration provided to the `Diagnostic Server instance`_ via `DEXT`_
parameters.

.. sw_req:: Realisation of UDS service WriteDataByIdentifier (0x2E)
   :id: SWS_DM_00186
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x2E WriteDataByIdentifier according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00186

      Verify
      1) If cleint can write a dataRecord into server where data is identified by a DID

      2) Refer ISO 14229_1 doc Chapter 10.7 WriteDataByIdentifier (0x2E) service

      3) Refer Table 231 — Request message definition

      4) Refer Table 233 — Positive response message definition

      5) Table 235 — Supported negative response codes

      6) Check Figure 21 — NRC handling for WriteDataByIdentifier service

.. sw_req:: Check supported DataIdentifier
   :id: SWS_DM_00415
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service WriteDataByIdentifier (0x2E), a requested DataIdentifier shall be considered as
   supported if and only if there exists a :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` with
   `DiagnosticAbstractDataIdentifier.id`_ matching the DataIdentifier and this
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` is referenced by a
   :ref:`DiagnosticWriteDataByIdentifier<ARMetaClass_DiagnosticWriteDataByIdentifier>`.

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00415

      Verify:
      1) If on reception of the UDS Service WriteDataByIdentifier (0x2E), a requested DataIdentifier is considered as supported, only when there exists a DiagnosticDataIdentifier with DiagnosticAbstractDataIdentifier.id matching the DataIdentifier and this DiagnosticDataIdentifier is referenced by a DiagnosticWriteDataByIdentifier

.. sw_req:: Check supported DataIdentifier in active session
   :id: SWS_DM_00416
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service WriteDataByIdentifier (0x2E), a requested DataIdentifier shall be considered as
   supported in active session if and only if the DataIdentifier is supported according to [:need:`SWS_DM_00415`] and the
   active session passes the execution permission check as per [:need:`SWS_DM_00101`].

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00416

      Verify:
      1) If on reception of the UDS Service WriteDataByIdentifier (0x2E), a requested DataIdentifier is considered as supported in active session if and only if the DataIdentifier is supported accordingly and when the active session passes execution permission check

.. sw_req:: Check supported DataIdentifier on active security level
   :id: SWS_DM_00417
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service WriteDataByIdentifier (0x2E), a requested DataIdentifier shall be considered as
   supported on active security level if and only if the DataIdentifier is supported according to [:need:`SWS_DM_00415`]
   and the active security level passes the execution permission check as per [:need:`SWS_DM_00103`].

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00417

      Verify:
      1) If requested DID is supported in active security level on reception of the UDS Service WriteDataByIdentifier (0x2E), only when the DataIdentifier is supported accordingly and when the active security level passes the execution permission check

.. sw_req:: Writing data for requested DataIdentifier
   :id: SWS_DM_00572
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On reception of the `UDS`_ Service WriteDataByIdentifier (0x2E) the `Diagnostic Server instance`_ shall provide the
   data for a DataIdentifier to the mapped RPortPrototypes.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00572

      Verify
      1) if the data written for a DID is as per configuration on reception of the UDS Service WriteDataByIdentifier (0x2E)

      2) Refer ISO 14229_1 doc Chapter WriteDataByIdentifier (0x2E) service

      Table 232 — Request message data-parameter definition

      Table 234 — Response message data-parameter definition

      3) This scenario can be checked by doing a read, write and reading of the respective DID to check if the data is writen successfully

.. sw_req:: Reaction on ApplicationError
   :id: SWS_DM_00573
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the *ara::core::Result* of external processor has an error of `ara::diag::DiagUdsNrcErrorDomain`_, the `Diagnostic
   Server instance`_ shall return a negative response with the value of that error code.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00573

      Verify
      1) If the UDS NRCs are as per below table from ISO spec

      2) Refer ISO 14229_1 doc Chapter WriteDataByIdentifier (0x2E) service

      Table 235 — Supported negative response codes


Service 0x31 -- RoutineControl
""""""""""""""""""""""""""""""

.. sw_req:: Realization of UDS service RoutineControl (0x31)
   :id: SWS_DM_00201
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the diagnostic service RoutineControl (0x31) according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ for subFunctions *startRoutine*, *stopRoutine* and *requestRoutineResults*.

   (`RS_Diag_04196`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00201

      Verify
      1) If UDS Service is implemented as per ISO spec 14229_1

      2) Refer ISO doc Chapter 13.2 RoutineControl (0x31) service

      3) Refer table Table 378 — Request message definition

      4) Table 379 — Request message sub-function definition

      5) Table 381 — Positive response message definition

      6)Table 382 — Response message data-parameter definition

      7) Table 383 — Supported negative response codes

      8) Figure 25 — NRC handling for RoutineControl service

.. sw_req:: Check for Supported RoutineIdentifier and Reaction
   :id: SWS_DM_00202
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall check, whether the RoutineIdentifier addressed by the `UDS`_ Service
   RoutineControl (0x31) is supported by an existing :ref:`DiagnosticRoutine<ARMetaClass_DiagnosticRoutine>` with a
   matching `DiagnosticRoutine.id`_ in the configuration. If the RoutineIdentifier addressed by the `UDS`_ Service
   RoutineControl (0x31) is not supported a negative response with `NRC`_ 0x31 (requestOutOfRange) shall be returned.

   (`RS_Diag_04203`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00202

      Verify
      1) If the Diagnostic Server checks, whether the RoutineIdentifier addressed by the UDS Service RoutineControl (0x31) is supported by an existing DiagnosticRoutine with a matching DiagnosticRoutine.id in the configuration.

      2) If a negative response with NRC 0x31 (requestOutOfRange) is returned, when the RoutineIdentifier addressed by the UDS Service RoutineControl (0x31) is not supported

.. sw_req:: Check supported RoutineIdentifier subfunction in active session
   :id: SWS_DM_00448
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service RoutineControl (0x31), the `DM`_ shall check if the
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>` referenced by the
   :ref:`DiagnosticRoutine<ARMetaClass_DiagnosticRoutine>` has permissions to be executed in the current session and send
   a `NRC`_ 0x31 if the permissions are not given.

   (`RS_Diag_04203`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00448

      Verify
      1) If the RoutineIdentifier is supported in active session accordingly, on reception of the UDS Service RoutineControl (0x31),only when the RoutineIdentifier is supported accordingly and when the active session passes the execution permission check

.. sw_req:: Security Level check for RoutineIdentifier
   :id: SWS_DM_00437
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg

   On reception of the `UDS`_ Service RoutineControl (0x31), the `DM`_ shall check if the
   :ref:`DiagnosticAccessPermission<ARMetaClass_DiagnosticAccessPermission>` referenced by the
   :ref:`DiagnosticRoutine<ARMetaClass_DiagnosticRoutine>` has permissions to be executed with the current security level
   and send a `NRC`_ 0x33 (Security access denied) if the permissions are not given.

   (`RS_Diag_04203`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00437

      Verify
      1)If the RoutineIdentifier is supported in active security level on reception of the UDS Service RoutineControl (0x31),only when the RoutineIdentifier subfunction is supported accordingly and when active security level passes the execution permission check

.. sw_req:: Check for Supported Subfunction and Reaction
   :id: SWS_DM_00203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall check, whether the Subfunction addressed by the `UDS`_ Service RoutineControl
   (0x31) is supported by checking the existence of the corresponding attributes `DiagnosticRoutine.start`_ or
   `DiagnosticRoutine.stop`_ or `DiagnosticRoutine.requestResult`_ in the related
   :ref:`DiagnosticRoutine<ARMetaClass_DiagnosticRoutine>` configuration. If the Subfunction addressed by the `UDS`_
   Service RoutineControl (0x31) is not supported by the configuration a negative response `NRC`_ 0x12
   (SubfunctionNotSupported) shall be returned.

   (`RS_Diag_04203`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00203

      Verify
      1) If the Diagnostic Server checks, whether the Subfunction addressed by the UDS Service RoutineControl (0x31) is supported by checking the existence of the corresponding attributes DiagnosticRoutine.start or DiagnosticRoutine.stop or DiagnosticRoutine.requestResult in the related DiagnosticRoutine configuration.

      2) If a negative response NRC 0x12 (SubfunctionNotSupported) is returned , when the Subfunction addressed by the UDS Service RoutineControl (0x31) is not supported by the configuration

.. sw_req:: UDS Service RoutineControl (0x31) startRoutine processing
   :id: SWS_DM_00574
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call the `SWS_DM_00554.ara::diag::GenericRoutine::Start`_ or
   `SWS_DM_00591.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfRIPortInterface::Start`_ according to
   the mapped diagnostic interface to process the subfunction *startRoutine*.

   (`RS_Diag_04196`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00574

      Verify
      1) If the Diagnostic Server calls the diag::GenericRoutine::Start / Routine::Start to process the subfunction startRoutine

.. sw_req:: UDS Service RoutineControl (0x31) requestRoutineResults processing
   :id: SWS_DM_00575
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call `SWS_DM_00556.ara::diag::GenericRoutine::RequestResults`_ or
   `SWS_DM_00593.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfRIPortInterface::RequestResults`_
   according to the mapped diagnostic interface to process the subfunction *requestRoutineResults*.

   (`RS_Diag_04196`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00575

      Verify
      1) If the Diagnostic Server calls the diag::GenericRoutine::RequestResults / Routine::RequestResults to process the subfunction requestRoutineResults

.. sw_req:: UDS Service RoutineControl (0x31) stopRoutine processing
   :id: SWS_DM_00576
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_routines, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call
   `SWS_DM_00592.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfRIPortInterface::Stop`_ or
   `SWS_DM_00555.ara::diag::GenericRoutine::Stop`_ according to the mapped diagnostic interface to process the subfunction
   *stopRoutine*.

   (`RS_Diag_04196`_, `RS_Diag_04224`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00576

      Verify
      1) If the Diagnostic Server calls the diag::GenericRoutine::Stop / Routine::Stop to process the subfunction stopRoutine


Service 0x34 -- RequestDownload
"""""""""""""""""""""""""""""""

.. sw_req:: Realization of UDS service RequestDownload (0x34)
   :id: SWS_DM_00128
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the `UDS`_ service RequestDownload (0x34) according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_, `RS_Diag_04033`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00128

      Verify:
      1) If the UDS service is implemented as per ISO 14229 spec.

      2) Refer Chapter 14.2 RequestDownload (0x34) service in the ISO 14229_1 spec

      3) Table 394 — Request message data-parameter definition

      4) Table 396 — Response message data-parameter definition

      5) Table 397 — Supported negative response codes

      6) Figure 26 — NRC handling for RequestDownload service

.. sw_req:: UDS service RequestDownload (0x34) processing
   :id: SWS_DM_00867
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call `SWS_DM_00789.ara::diag::DownloadService::RequestDownload`_ to process an
   `UDS`_ service RequestDownload (0x34).

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00867

      Verify
      1) If the Diagnostic Server shall call the diag::GenericUDSService::HandleMessage to process a UDS service RequestDownload (0x34)


      Hint: there exists alternative interfaces:
      ara::diag::DownloadService / diag::GenericUDSService
      This will be clarified in AR R 20-11 with following Jira: AR-96281


Service 0x35 -- RequestUpload
"""""""""""""""""""""""""""""

.. sw_req:: Realization of UDS service RequestUpload (0x35)
   :id: SWS_DM_00134
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall implement the `UDS`_ service RequestUpload (0x35) according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00134

      <Verification criteria text>

.. sw_req:: UDS service RequestUpload (0x35) processing
   :id: SWS_DM_00868
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall call `SWS_DM_00799.ara::diag::UploadService::RequestUpload`_ to process a
   `UDS`_ service RequestUpload (0x35).

   (`RS_Diag_04033`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00868

      <Verification criteria text>


Service 0x36 -- TransferData
""""""""""""""""""""""""""""

.. sw_req:: Realization of UDS service TransferData (0x36)
   :id: SWS_DM_00137
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the `UDS`_ service TransferData (0x36) according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00137

      Verify:
      1) If the UDS service is implemented as per ISO 14229 spec.

      2) Refer Chapter 14.4 TransferData (0x36) servicein the ISO 14229_1 spec

      3) Table 404 — Request message data-parameter definition

      4) Table 406 — Response message data-parameter definition

      5) Table 407 — Supported negative response codes

      6) Figure 28 — NRC handling for TransferData service

.. sw_req:: UDS service TransferData (0x36) download processing
   :id: SWS_DM_00869
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   To download data via the `UDS`_ service TransferData, the `Diagnostic Server instance`_ shall call
   `SWS_DM_00790.ara::diag::DownloadService::DownloadData`_ to process the service.

   (`RS_Diag_04033`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00869

      Verify
      1)If the Diagnostic Server calls the to diag::GenericUDSSerive::HandleMessage to process a UDS service TransferData (0x36)

      Hint: there exist an alternative interface:
      ara::diag::DownloadService::DownloadData
      This will be clarified in AR R 20-11 with following Jira: AR-96281

ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ provides a `UDS`_ service TransferData (0x36) specific `NRC`_ evaluation
sequence. This sequence has checks that in rotating order needs to be done by the `Diagnostic Server instance`_ and by
the service processor itself. Therefore before actually running the service processor, the service processor needs
means to do a certain verification step. As the `GenericUDSService class`_ has only one single method this is not
possible for the `GenericUDSService class`_. As a result of this, the entire service specific `NRC`_ handling is inside
the `GenericUDSService class`_ for `UDS`_ service TransferData (0x36).

.. sw_req:: UDS service TransferData (0x36) upload processing
   :id: SWS_DM_01096
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   To upload data via the `UDS`_ service TransferData, the `Diagnostic Server instance`_ shall call
   `SWS_DM_00800.ara::diag::UploadService::UploadData`_ to process the service.

   (`RS_Diag_04033`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01096

      <Verification criteria text>

Besides the `NRC`_ checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the `DM`_ does not further
service validation. All other `NRC`_ checks required by ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ for `UDS`_
service TransferData have to be implemented in the application called in [:need:`SWS_DM_00869`] and
[:need:`SWS_DM_01096`].


Service 0x37 -- RequestTransferExit
"""""""""""""""""""""""""""""""""""

.. sw_req:: Realization of UDS service RequestTransferExit (0x37)
   :id: SWS_DM_00141
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall implement the `UDS`_ service RequestTransferExit (0x37) according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00141

      Verify
      1) If the UDS service is implemented as per the UDS ISO 14229 spec

      2) Refer Chapter 14.5 RequestTransferExit (0x37) service

      3) Refer Table 409 — Request message data-parameter definition

      4) Table 411 — Response message data-parameter definition

      5) Table 412 — Supported negative response codes

      6)Figure 29 — NRC handling for RequestTransferExit service

.. sw_req:: UDS service RequestTransferExit (0x37) download processing
   :id: SWS_DM_00871
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   The `Diagnostic Server instance`_ shall call `SWS_DM_00791.ara::diag::DownloadService::RequestDownloadExit`_ to process
   a `UDS`_ service RequestTransferExit (0x37) for a download.

   (`RS_Diag_04033`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00871

      Verify
      1) If the Diagnostic Server calls the ara::diag::GernericUDSService::HandleMessage to process a UDS service RequestTransferExit (0x37).

.. sw_req:: UDS service RequestTransferExit (0x37) upload processing
   :id: SWS_DM_01097
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall call `SWS_DM_00801.ara::diag::UploadService::RequestUploadExit`_ to process a
   `UDS`_ service RequestTransferExit (0x37) for an upload.

   (`RS_Diag_04033`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01097

      <Verification criteria text>

Besides the `NRC`_ checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the `DM`_ does not further
service validation. All other `NRC`_ checks required by ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ for UDS service
TransferExit have to be implemented in the application called in [:need:`SWS_DM_00871`] and [:need:`SWS_DM_01097`].


Service 0x3E -- TesterPresent
"""""""""""""""""""""""""""""

.. sw_req:: Realisation of UDS service 0x3E TesterPresent
   :id: SWS_DM_00126
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   The `Diagnostic Server instance`_ shall internally implement the diagnostic service 0x3E TesterPresent according to ISO
   14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04196`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00126

      Verify:
      1) Verify is the UDS service is implemeted as per the ISO 14229 specification.

      2) Refer Chapter 9.6 of UDS-ISO spec

      3) Refer Table 66 — Request message sub-function parameter definition

      4) Table 67 — Positive response message definition

      5) Table 69 — Supported negative response codes


Service 0x85 -- ControlDTCSetting
"""""""""""""""""""""""""""""""""

The `UDS`_ service ControlDTCSetting is used by a client to stop or resume the updating of DTC status bits in the
server.

.. sw_req:: Support of UDS service ControlDTCSetting (0x85)
   :id: SWS_DM_00229
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrte_flatcfg, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   The `Diagnostic Server instance`_ shall provide the `UDS`_ service ControlDTCSetting (0x85) according to ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04180`_, `RS_Diag_04159`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00229

      Verify
      1) If the UDS service is implemented as per the UDS ISO 14229 spec

      2) Refer Chapter 9.9 ControlDTCSetting (0x85) servicee

      3) Refer Table 86 — Request message definition

      4) Refer Table 87 — Request message sub-function parameter definition

      5) Refer Table 88 — Request message data-parameter definition

      6)Table 89 — Positive response message definition

      7) Table 90 — Response message data-parameter definition

      8) Table 90 — Response message data-parameter definition

.. sw_req:: Check Support of UDS service ControlDTCSetting (0x85) in active session
   :id: SWS_DM_00444
   :status: rejected
   :reject_reason: Duplicate of SWS_DM_00101, to be removed in AUTOSAR.
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ service ControlDTCSetting (0x85), a requested subfunction shall be considered as supported
   in active session if and only if the active session passes the execution permission check as per [:need:`SWS_DM_00101`].

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00444

      Verify
      1) If on reception of the UDS service ControlDTCSetting (0x85), a requested subfunction is considered as supported in active session if and only if the active session passes the execution permission check as per

.. sw_req:: Check Support of UDS service ControlDTCSetting (0x85) on active security level
   :id: SWS_DM_00445
   :status: rejected
   :reject_reason: Duplicate of SWS_DM_00103, to be removed in AUTOSAR.
   :safety_level: QM
   :securityrelevant: False

   On reception of the `UDS`_ service ControlDTCSetting (0x85), a requested subfunction shall be considered as supported
   on active security level if and only if the active security level passes the execution permission check as per
   [:need:`SWS_DM_00103`].

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00445

      Verify
      1) If on reception of the UDS service ControlDTCSetting (0x85), a requested subfunction is considered as supported on active security level if and only if the active security level passes the execution permission check as per

.. sw_req:: Check for supported subfunctions
   :id: SWS_DM_00230
   :status: rejected
   :reject_reason: Duplicate of SWS_DM_00100, to be removed in AUTOSAR.
   :safety_level: QM
   :securityrelevant: False

   If the Subfunction addressed by the `UDS`_ service ControlDTCSetting (0x85) according to [:need:`SWS_DM_00229`] is not
   Subfunction 0x01 (ON) or Subfunction 0x02 (OFF), then the `Diagnostic Server instance`_ shall return a `NRC`_ 0x12
   (SubfunctionNotSupported).

   (`RS_Diag_04203`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00230

      Verify
      1) If the Diagnostic Server returns a NRC 0x12 (SubfunctionNotSupported)
      , when a Subfunction addressed by the UDS service ControlDTCSetting (0x85) is not equal to 0x01 (ON) / 0x02 (OFF).

.. sw_req:: Invalid value for optional request parameter
   :id: SWS_DM_00231
   :status: rejected
   :reject_reason: DTCSettingControlOptionRecord provision is excluded in the system requirement
   :safety_level: QM
   :securityrelevant: False

   If the `Diagnostic Server instance`_ receives a `UDS`_ service ControlDTCSetting (0x85) request with
   DTCSettingControlOptionRecord != 0xFFFFFF, the `Diagnostic Server instance`_ shall send a `NRC`_ 0x31
   (RequestOutOfRange).

   (`RS_Diag_04203`_, `RS_Diag_04115`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00231

      <Verification criteria text>

.. sw_req:: Support of Subfunction 0x01 (ON)
   :id: SWS_DM_00909
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrteplugin_rbdiag_eventmanagement

   If the `Diagnostic Server instance`_ receives a valid `UDS`_ service ControlDTCSetting (0x85) with Subfunction 0x01
   (ON) and optionally with DTCSettingControlOptionRecord of value 0xFFFFFF, the `Diagnostic Server instance`_ shall:

   - enable the update of the `UDS DTC status byte`_ in the primary `event memory`_
   - enable the storage in the primary `event memory`_
   - update `ara::diag::ControlDtcStatusType`_ to `ara::diag::ControlDtcStatusType.kDTCSettingOn`_

   (`RS_Diag_04180`_, `RS_Diag_04159`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00909

      Verify
      1) If the Diagnostic Server :

      a) enables the update of the UDS DTC status byte

      b) enables the storage in event memory

      c) updates the
      diag::DTCInformation::ControlDtcStatusType to kDTCSettingOn

      when the Diagnostic Server receives a valid UDS service ControlDTCSetting (0x85) with Subfunction 0x01 (ON)

      Attention: DTCSettingControlOptionRecord excluded in the system requirement
      Also the service interface is excluded

.. sw_req:: Support of Subfunction 0x02 (OFF)
   :id: SWS_DM_00910
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_coreplugin_dem_srvhdl, SC_dia_vrteplugin_rbdiag_eventmanagement

   If the `Diagnostic Server instance`_ receives a valid `UDS`_ service ControlDTCSetting (0x85) with Subfunction 0x02
   (OFF) and optionally with DTCSettingControlOptionRecord of value 0xFFFFFF, the `Diagnostic Server instance`_ shall:

   - disable the update of the `UDS DTC status byte`_ in the primary `event memory`_
   - disable the storage in the primary `event memory`_
   - update `ara::diag::ControlDtcStatusType`_ to `ara::diag::ControlDtcStatusType.kDTCSettingOff`_

   (`RS_Diag_04180`_, `RS_Diag_04159`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00910

      Verify
      1) If the Diagnostic Server :

      a) disables the update of the UDS DTC status byte

      b) disables the storage in event memory

      c) updates
      diag::DTCInformation::ControlDtcStatusType to kDTCSettingOff

      when the Diagnostic Server receives a valid UDS service ControlDTCSetting (0x85) with Subfunction 0x02 (OFF)

      Attention: DTCSettingControlOptionRecord excluded in the system requirement
      Also the service interface is excluded

.. sw_req:: Re-enabling of ControlDTCSetting by Diagnostic Application
   :id: SWS_DM_00811
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   In case the DTCSetting is disabled and the Diagnostic Server receives a call to
   `SWS_DM_00674.ara::diag::DTCInformation::EnableControlDtc`_ function from the application the `Diagnostic Server
   instance`_ shall:

   - enable the update of the `UDS DTC status byte`_
   - enable the storage in event memory
   - update `ara::diag::ControlDtcStatusType`_ to `ara::diag::ControlDtcStatusType.kDTCSettingOn`_

   (`RS_Diag_04159`_, `RS_Diag_04211`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00811

      <Verification criteria text>

Hint: The monitoring application is responsible for the re-enabling of ControlDTCSetting in case some conditions or
states demands so. For this purpose the application can use the interface `ara::diag::DTCInformation`_ with the
function `SWS_DM_00674.ara::diag::DTCInformation::EnableControlDtc`_.


Service 0x86 -- ResponseOnEvent
"""""""""""""""""""""""""""""""

With the `UDS`_ Service ResponseOnEvent (0x86), a tester requests an ECU to start or stop transmission of responses
initiated by a specified event. Upon registering an event for transmission, the tester also specifies the corresponding
service to respond to (e.g: `UDS`_ Service ReadDataByIdentifier 0x22).


.. _tab_3a_Supted_sub_funion_of_Resent__28_0x86_29___38dd9b7f:

   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | **Sub function ID** | **Sub-function name**                       | **Kind of sub-function** | **Value of DEXT parameter DiagnosticResponseOnEvent.responseOnEventAction**                   |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x00                | stopResponseOnEvent                         | Control                  | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.stop`_                                                   |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x01                | onDTCStatusChange                           | Setup                    | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.onDTCStatusChange`_                                      |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x03                | onChangeOfDataIdentifier                    | Setup                    | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.onChangeOfDataIdentifier`_                               |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x04                | reportActivatedEvents                       | Control                  | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.report`_                                                 |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x05                | startResponseOnEvent                        | Control                  | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.start`_                                                  |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x06                | clearResponseOnEvent                        | Control                  | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.clear`_                                                  |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x07                | onComparisonOfValues                        | Setup                    | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.onComparisonOfValues`_                                   |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x08                | reportMostRecentDtcOnStatusChange           | Control                  | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.reportMostRecentDtcOnStatusChange`_                      |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+
   | 0x09                | reportDTCRecordInformationOnDtcStatusChange | Control                  | :ref:`DiagnosticResponseOnEventActionEnum<ARMetaClass_DiagnosticResponseOnEventActionEnum>`.\ |
   |                     |                                             |                          | `DiagnosticResponseOnEventActionEnum.reportDTCRecordInformationOnDtcStatusChange`_            |
   +---------------------+---------------------------------------------+--------------------------+-----------------------------------------------------------------------------------------------+

_`tab_3a_ROE_SUBF`\ The `Diagnostic Server instance`_ supports one active ResponseOnEvent logic per session (the
default session or a non-default session) as specified by `DOC_ISO_2d_14229_2d_1_2d_2020`_. In general, the `Diagnostic
Client`_ that starts ResponseOnEvent owns the whole ResponseOnEvent logic. This means that a `Diagnostic Client`_ can
take over the ResponseOnEvent logic set up previously by another `Diagnostic Client`_.

.. sw_req:: Realisation of UDS service 0x86 ResponseOnEvent
   :id: SWS_DM_00491
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   The `Diagnostic Server instance`_ shall implement the diagnostic service 0x86 ResponseOnEvent according to ISO
   14229-1:2020 `DOC_ISO_2d_14229_2d_1_2d_2020`_.

   The implementation rules mentioned in `DOC_ISO_2d_14229_2d_1_2d_2020`_, chapter 10.9.1 Service description shall be
   adhered to.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00491

      Verifies if the Diagnostic Server is capable of handling the RoE service as defined in ISO-14229-1:2020
      1) Except for the in the "known limitations" chapter listed restrictions
      2) For every in the ISO 14229-1:2020 define functionality the respectve error handling as defined in table 148 shall apply

.. sw_req:: Reestablishing of Client Server communication
   :id: SWS_DM_00493
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_roe, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine, SC_dia_coreplugin_doip

   In case of a canceled diagnostic conversation this client receives the serviceToRespondTo-responses after a successful
   reestablishing of a diagnostic conversation.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00493

      Is verified if the Diagnostic Server reestablishes the connection to the tester instance that triggered the RoE processing
      via RoE.Start subfunction (0x05). This is covered through the termination of the respective diagnostic conversation after
      a final positive response in default session and autonomously reconnecting and sending STRT responses.

.. sw_req:: Supported sub functions of ResponseOnEvent service
   :id: SWS_DM_00494
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:

   The `Diagnostic Server instance`_ shall support the sub functions of diagnostic service 0x86 ResponseOnEvent as listed
   in Table `tab_3a_ROE_SUBF`_ Supported sub function of Response on Event (0x86).

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00494

      Verified if the Diagnostic Manager can handle all subfunction defined in ISO-14229-1:2020 according to their requirements.
      1) Except for subfunctions listed the in the "known limitations" chapter
      2) For every in the ISO 14229-1:2020 define subfunction the respectve error handling as defined in table 148 shall apply

.. sw_req:: Starting ResponseOnEvent in single and multiple client scenarios
   :id: SWS_DM_01098
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   If the ResponseOnEvent sub function startResponseOnEvent is requested by a client, the `Diagnostic Server instance`_
   shall start the ResponseOnEvent logic and send all the serviceToRespondTo messages on the transmission channel of that
   client.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01098

      <Verification criteria text>

Note: This means that two or more clients can set up the ResponseOnEvent logic, but only the client that calls
startResponseOnEvent receives the messages.

.. sw_req:: Support of eventWindowTime values for ResponseOnEvent
   :id: SWS_DM_01117
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   The `Diagnostic Server instance`_ shall support the event window times as configured by the value of the `DEXT`_
   parameter :ref:`DiagnosticResponseOnEvent<ARMetaClass_DiagnosticResponseOnEvent>`.\
   `DiagnosticResponseOnEvent.eventWindow`_.\ `DiagnosticEventWindow.eventWindowTime`_.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01117

      Verify if
      1) the ResponseOnEvent handler only supports the powerWindowTime(0x06) and infiniteTimeToResponse(0x02) values for the eventWindowTime parameter, depending on configuration.
      Possible scenarios:
      a) PowerWindow time is configured
      b) InfiniteWindow time is configured
      c) Both when DEXT configuration is missing
      A negative response code (NRC 0x31) is returned in case of an unsupported value.

.. sw_req:: Support of DEXT parameter DiagnosticResponseOnEventClass.responseOnEventSchedulerRate
   :id: SWS_DM_01118
   :status: rejected
   :reject_reason: will be handled within the validation set of the diagnostic config tool
   :safety_level: QM
   :securityrelevant: False

   The `Diagnostic Server instance`_ shall map the `DEXT`_ parameter
   :ref:`DiagnosticResponseOnEventClass<ARMetaClass_DiagnosticResponseOnEventClass>`.\
   `DiagnosticResponseOnEventClass.responseOnEventSchedulerRate`_ to the ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_
   parameter responseOnEventSchedulerRate.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01118

      Verified if the value set for configuration parameter DiagnosticResponseOnEventClass.responseOnEventSchedulerRate
      set in the DEXT configuration input is reflected during runtime of the Diagnostic Mangager.

.. sw_req:: Support of DEXT parameter DiagnosticResponseOnEventClass.maxNumChangeOfDataIdentfierEvents
   :id: SWS_DM_01119
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   The `Diagnostic Server instance`_ shall map the `DEXT`_ parameter
   :ref:`DiagnosticResponseOnEventClass<ARMetaClass_DiagnosticResponseOnEventClass>`.\
   `DiagnosticResponseOnEventClass.maxNumChangeOfDataIdentfierEvents`_ to the ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_ parameter maxNumChangeOfDataIdentfierEvents.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01119

      Is verified when the Diagnostic Manager sends a regative response (NRC 0x31, according to ISO-14229-1:2020, table 148)
      is sent when the number of already registered RoE.onChangeOfDataIdentifier requests exceed the value of in the DEXT
      configured amount of supported DIDs.

.. sw_req:: Support of DEXT parameter DiagnosticResponseOnEventClass.maxNumComparisionOfValueEvents
   :id: SWS_DM_01120
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:

   The `Diagnostic Server instance`_ shall map the `DEXT`_ parameter
   :ref:`DiagnosticResponseOnEventClass<ARMetaClass_DiagnosticResponseOnEventClass>`.\
   `DiagnosticResponseOnEventClass.maxNumComparisionOfValueEvents`_ to the ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_
   parameter MaxNumComparisionOfValueEvents.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01120

      <Verification criteria text>

.. sw_req:: Support of DEXT parameter DiagnosticResponseOnEventClass.maxSupportedDIDLength
   :id: SWS_DM_01121
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   The `Diagnostic Server instance`_ shall map the `DEXT`_ parameter
   :ref:`DiagnosticResponseOnEventClass<ARMetaClass_DiagnosticResponseOnEventClass>`.\
   `DiagnosticResponseOnEventClass.maxSupportedDIDLength`_ to the ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ parameter
   maxSupportedDIDLength.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01121

      Requirement is verified the Diagnostic Server sends a negative respones (NRC 0x31, accoring to ISO-14229-1:2020, table 148)
      when the length of the requested DID to be tracked exceeds the configured value of the DiagnosticResponseOnEventClass.maxSupportedDIDLength parameter set in DEXT.

.. sw_req:: Support of DEXT parameter DiagnosticResponseOnEventClass.maxNumberOfStoredDTCStatusChangedEvents
   :id: SWS_DM_01122
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_roe

   The `Diagnostic Server instance`_ shall map the `DEXT`_ parameter
   :ref:`DiagnosticResponseOnEventClass<ARMetaClass_DiagnosticResponseOnEventClass>`.\
   `DiagnosticResponseOnEventClass.maxNumberOfStoredDTCStatusChangedEvents`_ to the ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_ parameter maxNumberOfStoredDTCStatusChangedEvents.

   (`RS_Diag_04160`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01122

      <Verification criteria text>


Custom Diagnostic Services
""""""""""""""""""""""""""

In addition to supported `UDS`_ diagnostic services, as shown in `tab_3a_UDS_SRVS`_, an `OEM`_ or system supplier may
have a need for a diagnostic service which is not the part of the services standardized in ISO 14229-1\
`DOC_ISO_2d_14229_2d_1_2d_2013`_.

.. sw_req:: Support for Custom Diagnostic Services
   :id: SWS_DM_00502
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall provide a service processor on `SID`_ level for a custom services request
   (defined by :ref:`DiagnosticCustomServiceInstance<ARMetaClass_DiagnosticCustomServiceInstance>`\ ), which is specified
   by a system supplier.
   (`RS_Diag_04177`_)

   NOTE: Besides the :ref:`NRC<NRC>` checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the :ref:`DM<DM>` does no further service validation.

   .. verify:: Diagnostic Server instance provides a service processor for custom SID
      :id: VC_SWS_DM_00502

      Verify

      1) that the Diagnostic Server accepts the UDS request with the given custom SID and sends a response (positive or NRC).

   NOTE: Suppression of postive/negative response is specified with [:need:`SWS_DM_00365`] and [:need:`SWS_DM_00862`].

.. sw_req:: Processing of Custom Diagnostic Services
   :id: SWS_DM_00983
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_vrte_flatcfg

   The `Diagnostic Server instance`_ shall call `SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage`_ to process a
   custom `UDS`_ service by the given `SID`_.

   (`RS_Diag_04177`_)

   .. verify:: Processing of Custom Diagnostic service
      :id: VC_SWS_DM_00983

      Verify

      1) that the Diagnostic Server calls the ara::diag::GenericUDSService::HandleMessage to process UDS service with the given SID.

Meta-class :ref:`DiagnosticCustomServiceInstance<ARMetaClass_DiagnosticCustomServiceInstance>` can be used to define
the instance of a Custom Service. Modeling of Custom Diagnostic Services is described in the TPS Manifest Specification
[`DOC_TPS_2d_ManifestSpecification`_].

Note: `SID`_ range for custom service requests is defined in Table 2 of ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.


Cancellation of a Diagnostic Conversation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following is the root cause for the cancellation of a `Diagnostic Conversation`_:

- Replacement by a newly requested Diagnostic Conversation according to [:need:`SWS_DM_00431`].

This section describes the actions to be performed on cancellation of a `Diagnostic Conversation`_.

.. sw_req:: Cancellation of a Diagnostic Conversation
   :id: SWS_DM_00482
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_coreplugin_routines, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_security

   Cancellation of a `Diagnostic Conversation`_ shall be performed according to [:need:`SWS_DM_00277`],
   [:need:`SWS_DM_00278`], [:need:`SWS_DM_00279`], [:need:`SWS_DM_00280`], [:need:`SWS_DM_00847`].

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00482

      Verify if
      1) the cancellation is performed properly

.. sw_req:: Cancellation of a Diagnostic Conversation in case of External Service Processing
   :id: SWS_DM_00277
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_coreplugin_routines, SC_dia_coreplugin_ecureset, SC_dia_coreplugin_security

   On Cancellation of a `Diagnostic Conversation`_ in case a diagnostic request is currently processed on this `Diagnostic
   Conversation`_ by a service processor external to the `Diagnostic Server instance`_, the `Diagnostic Server instance`_
   shall notify this external service processor, that the processing for this service shall be canceled according to
   [:need:`SWS_DM_00577`].

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00277

      Verify if
      1) the external service processor is cancelled properly

.. sw_req:: Cancellation of a Diagnostic Conversation in case of Internal Processing
   :id: SWS_DM_00278
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   On Cancellation of a `Diagnostic Conversation`_ in case a diagnostic request is currently processed on this protocol
   internally within the `Diagnostic Server instance`_, the `Diagnostic Server instance`_ shall abort started activity as
   far as possible.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00278

      Verify if
      1) the internal service processor is cancelled properly

.. sw_req:: Cancellation of a Diagnostic Conversation before Response Transmission
   :id: SWS_DM_00279
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   On Cancellation of a `Diagnostic Conversation`_ in case a diagnostic request is currently processed on this protocol
   and response transmission has not yet been started, the `Diagnostic Server instance`_ shall skip sending any response,
   which implies **not** to call `SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`_ of the
   respective UDS Transport Protocol Handler.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00279

      Verify if
      1) no response is given in case the cancellation is before triggering the response transmission

.. sw_req:: Cancellation of a Diagnostic Conversation at Response Transmission
   :id: SWS_DM_00280
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_doip, SC_dia_coreplugin_udd, SC_dia_coreplugin_engine

   On Cancellation of a `Diagnostic Conversation`_ in case a diagnostic request is currently processed on this `Diagnostic
   Conversation`_ and `SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`_ of the UDS
   TransportLayer was already called, nothing has to be done by the `Diagnostic Server instance`_. This implies a sent out
   response.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00280

      Verify if
      1) the response is given in case the cancellation is after triggering the response transmission

.. sw_req:: Reinitialization of Service Instance on Cancellation of a Diagnostic Conversation
   :id: SWS_DM_00847
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_engine

   On Cancellation of a `Diagnostic Conversation`_, the `Diagnostic Server instance`_ shall reset the values of the fields
   of the associated `ara::diag::Conversation`_ class Instance according to [:need:`SWS_DM_00843`].

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00847

      Verify if
      1) the fields of the diag::conversation class are reset after cancellation

.. sw_req:: Canceling external service processors
   :id: SWS_DM_00577
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_engine, SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   On Cancellation of a `Diagnostic Conversation`_ in case a diagnostic request is currently processed within an external
   service processor, the supporting `ara::diag::CancellationHandler`_ shall trigger all registered notifiers.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00577

      Verify that
      1. Cancel method is called by the DM on the service interface (by simulating some time-out scenario in test application)
      2. The DM is responsive by sending a next UDS service after the cancel method is called. The DM should respond with a negative or a positive response.

.. sw_req:: Return of cancellation status
   :id: SWS_DM_00984
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_udsservices

   A call to `SWS_DM_00614.ara::diag::CancellationHandler::IsCanceled`_ shall return false if the corresponding
   `Diagnostic Conversation`_ is not canceled. On Cancellation of this `Diagnostic Conversation`_
   `SWS_DM_00614.ara::diag::CancellationHandler::IsCanceled`_ shall return true until the
   `ara::diag::CancellationHandler`_ is destructed.

   (`RS_Diag_04167`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00984

      Verify if
      1) IsCanceled is returned with false when the diagnostic conversation is not canceled yet. IsCanceled is returned with true when the diagnostic conversation is canceled.


.. _chap_3a_Diatic_Event_Manent__f851410e:

Diagnostic Event Management
---------------------------


Caching of application call for event processing
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

There is a difference between diagnostic service processing and diagnostic event management. Diagnostic services
processing is always triggered by the `DM`_ as reaction of a received diagnostic request. For diagnostic event
management the application is calling `DM`_ functions at any point in time and independent for a diagnostic service
request. For the application calling such a function it is unknown if the `DM`_ is actually currently available.
Typical examples are:

- At startup the application is up and running and reporting information but the `DM`_ is not yet started and likely be
  up shortly after the call
- The communication between the ara::diag interface and the `DM`_ itself is temporarily interrupted

If the application would need to handle these situations to react on the not available `DM`_, they would get very
complex. Furthermore, each and every application would need to implement a complex strategy. To avoid this and to ease
the interaction between application and `DM`_ for these functions, the ara::diag methods where the application calling
the `DM`_ outside of service processing, the `DM`_ caches the relevant information and forwards this data to the `DM`_
instance once it is available. The application itself can simply concentrate on its function. Examples where this is
applied are:

- Reporting states for enabled conditions
- Reporting state for clear DTC conditions
- Reporting state for monitor results

A detailed description of APIs that cache the function and also about what is cached, can be found in the individual
chapters where these APIs are described.


Diagnostic Events
^^^^^^^^^^^^^^^^^


Definition
""""""""""

`event`_ are used by applications to report the state of a monitored entity to the `DM`_. An `event`_ uniquely
identifies the monitored entity in the system. The `DM`_ receives event notifications from the applications and
performs defined actions such as `DTC`_ status changes or capturing and storage of `extended data records`_ or
`snapshot record`_. In other words, events are the input source for the `Diagnostic Event Management`_ unit of the
`DM`_.

.. _`Example of diagnostic event usage`:

.. figure:: img/EventsAndDM.png

   Example of diagnostic event usage

.. sw_req:: Uniqueness of diagnostic events
   :id: SWS_DM_00007
   :status: rejected
   :reject_reason: will be handled within the validation set of the diagnostic config tool
   :safety_level: QM
   :securityrelevant: False

   An `event`_ is unique within the system and the `DM`_ shall only support notifications for a certain `event`_ from one
   single source. This implies that only one application can report a certain `event`_ and the event reporting interface
   is explicitly not re-entrant.

   (`RS_Diag_04063`_, `RS_Diag_04179`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00007

      <Verification criteria text>

.. sw_req:: Diagnostic event processing interface
   :id: SWS_DM_00873
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The `DM`_ shall provide an instance of `ara::diag::Event`_ per mapped
   :ref:`DiagnosticMonitorInterface<ARMetaClass_DiagnosticMonitorInterface>`.

   (`RS_Diag_04179`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00873

      Verify that instance of ara::diag::Event is available for each event configured.

The available `event`_ are derived from :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`.


Monitors
""""""""

A `diagnostic monitor`_ is a routine running inside an `AA`_ entity determining the proper functionality of a
component. This monitoring function identifies a specific fault type (e.g. short-circuit to ground, missing signal,
etc.) for a monitoring path. A monitoring path represents the physical system or a circuit, that is being monitored
(e.g. sensor input). Each monitoring path is associated with exactly one `diagnostic event`_.

In general `diagnostic monitor`_ are independent from the `DM`_. Once the `ECU`_ is started and initialized they are
permanently monitoring a part of the system and reporting the state to the `DM`_. There are use cases, where it might
not be required to continue to monitor the system part and the `monitor`_ could stop its task until a certain situation
arises.

Besides the reporting direction of the `monitor`_ (\ `AA`_ report the monitoring status towards the `DM`_\ ), there is
also a connection in the opposite direction: The `DM`_ uses the

- :ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor>`
  (for Monitors with Monitor-internal debouncing)
- :ref:`SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor>`
  (for Monitors with counter-based debouncing)
- :ref:`SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor>`
  (for Monitors with time-based debouncing)

notifier to trigger a (re-)initialization of `diagnostic monitor`_ in the `AA`_. The above listed notifier methods are
registered via the constructors

- `SWS_DM_00548.ara::diag::Monitor::Monitor`_, for Monitor-internal debouncing.
- `SWS_DM_00549.ara::diag::Monitor::Monitor`_, for counter-based debouncing.
- `SWS_DM_00550.ara::diag::Monitor::Monitor`_, for time-based debouncing.

.. sw_req:: Monitor initialization for clearing reason
   :id: SWS_DM_00562
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If an associated `DTC`_, belonging to the current monitoring path, was actually cleared, the `DM`_ shall call the
   registered notifier method (either

   \-
   :ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor>`
   (for Monitor-internal debouncing) or

   \-
   :ref:`SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor>`
   (for counter-based debouncing) or

   \-
   :ref:`SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor>`
   (for time-based debouncing)

   )

   with the parameter `ara::diag::InitMonitorReason`_ set to `ara::diag::InitMonitorReason.kClear`_.

   (`RS_Diag_04185`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00562

      Verify that InitMonitorReason is called with kClear if an associated DTC is cleared by Clear DTC.

      AR R21-11:
      AR-103411: ara::diag::InitMonitorReason not called when required
      This will bring in the correction, that SWS_DM_00562 is processed in general in case of a clear. Means also with ClearDTCInformation (SID 0x14) call.

.. sw_req:: Monitor initialization for operation cycle restart reason
   :id: SWS_DM_00563
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If a `diagnostic event`_ was (re)started by calling the method
   `SWS_DM_01102.ara::diag::OperationCycle::RestartOperationCycle`_, the `DM`_ shall call the registered notifier method
   (either

   \-
   :ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor>`
   (for Monitor-internal debouncing) or

   \-
   :ref:`SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor>`
   (for counter-based debouncing) or

   \-
   :ref:`SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor>`
   (for time-based debouncing)

   )

   with the parameter `ara::diag::InitMonitorReason`_ set to `ara::diag::InitMonitorReason.kRestart`_.

   (`RS_Diag_04186`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00563

      Verify that InitMonitor is called with kRestart if an associated operation cycle is (re)started.

.. sw_req:: Monitor initialization for enable condition re-enabling reason and ControlDTCSetting set to On
   :id: SWS_DM_01094
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   In case an `enable condition`_ mapped to the `diagnostic event`_ was changed to fulfilled and in this way all related
   `enable condition`_ of the event were fulfilled and DTC-setting is re-enabled via the `UDS service`_ request
   ControlDTCSetting - 0x85 set to On (see ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_\ ), the `DM`_ shall call the
   registered notifier method (either

   \-
   :ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor>`
   (for Monitor-internal debouncing) or

   \-
   :ref:`SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor>`
   (for counter-based debouncing) or

   \-
   :ref:`SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor>`
   (for time-based debouncing)

   ) with the parameter `ara::diag::InitMonitorReason`_ set to `ara::diag::InitMonitorReason.kReenabled`_.

   (`RS_Diag_04125`_, `RS_Diag_04159`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01094

      Verify if
      1) InitMonitor is called with kReenabled when all related enable conditions of the event become fulfilled and DTC-setting is re-enabled.

.. sw_req:: Monitor initialization for enable condition not fulfilled or ControlDTCSetting set to Off
   :id: SWS_DM_01095
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   In case an `enable condition`_ mapped to the `diagnostic event`_ was changed to not fulfilled or DTC-setting is
   disabled via the `UDS service`_ request ControlDTCSetting - 0x85 set to Off (see ISO 14229-1\
   `DOC_ISO_2d_14229_2d_1_2d_2013`_\ ), the `DM`_ shall call the registered notifier method (either

   \-
   :ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.initMonitor>`
   (for Monitor-internal debouncing) or

   \-
   :ref:`SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00549.ara::diag::Monitor::Monitor.initMonitor>`
   (for counter-based debouncing) or

   \-
   :ref:`SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor<ARCppParam_SWS_DM_00550.ara::diag::Monitor::Monitor.initMonitor>`
   (for time-based debouncing)

   ) with the parameter `ara::diag::InitMonitorReason`_ set to `ara::diag::InitMonitorReason.kDisabled`_.

   (`RS_Diag_04125`_, `RS_Diag_04192`_, `RS_Diag_04159`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01095

      Verify if
      1) InitMonitor is called with kDisabled when an enable condition mapped to the event is not fulfilled anymore or DTC-setting is disabled.


Reporting
"""""""""

Per `diagnostic monitor`_ an instance of the class `ara::diag::Monitor`_ is created by the application. Diagnostic
results are reported to the `DM`_ via the method `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_. The method
`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ calculates the update of the corresponding instance of
`ara::diag::Event`_ (from :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`\ ) and the `UDS DTC status byte`_ as well
as the storage in the `event memory`_ and the capturing of `DTC`_ related data.

For more details about `operation cycles`_ see `Operation Cycles Management`_.

The connection between the `ara::diag::Monitor`_ interface and the `DM`_ might be not active, when
`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ is called. A typical situation is the start up phase of the
`ECU`_, the `DM`_ process might be up and running after the application is started. In that case, the `DM`_ provides
means to cache the action provided with `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ to bridge the time-span
until the `DM`_ is up and running and the connection between `ara::diag::Monitor`_ and the `DM`_ is established. Also
in case the connection is lost and reestablished, the caching is used.

.. sw_req:: Caching of monitor results
   :id: SWS_DM_00965
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ is called and the `DM`_ is currently not ready
   to process reported event qualification, the `DM`_ shall cache at least one qualified PASSED and qualified FAILED
   result and process the qualified FAILED/PASSED, when the daemon connection is (re-)established.

   (`RS_Diag_04179`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00965

      Verify if
      1) the DM chaches at least one qualified PASSED and one qualified FAILED in case the DM is currently not ready to process event reports and processes them, when the daemon connnection is established

Note: The debouncing is executed independently of this caching. Only the event qualification trigger is stored in the
cache (e.g. no snapshot data included).


Event Combination
"""""""""""""""""

Event combination defines the ability of the `DM`_ to map several events to one `DTC`_. It is used to adapt different
monitor results to one significant fault, which is clearly evaluable in a service-station. The essential part of
implementing a combined `DTC`_ is the calculation of its status information. The combined `DTC`_ status byte results
from a bitwise logical operation of all associated events.

The `DM`_ supports the following event combination types:

- Combination on storage: The combined `DTC`_ is stored and updated in a single `event memory`_ entry. Event related data
  is stored only for one `event`_.
- Combination on retrieval: Each `event`_ is stored in a separate `event memory`_ location. The event related data for
  all stored `event`_ are reported for a `DTC`_.

Event combination is enabled by setting :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
`DiagnosticCommonProps.typeOfEventCombinationSupported`_ to one of the supported event combination types. Event
combination types have a direct impact on `UDS`_ response messages and therefore are available individually per `event
memory`_.

.. sw_req:: Applicability of Event Combination
   :id: SWS_DM_01106
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall apply event combination for a `DTC`_ if more than one
   :ref:`DiagnosticEventToTroubleCodeUdsMapping<ARMetaClass_DiagnosticEventToTroubleCodeUdsMapping>` refer the same
   :ref:`DiagnosticTroubleCodeUds<ARMetaClass_DiagnosticTroubleCodeUds>`.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01106

      <Verification criteria text>

`table_3a_DemCombinedEvents`_ shows an example configuration with event combination in place. Several `event`_ are
mapped to the same `DTC`_. The combination on storage is represented by the DTC[1]. The DTC[2] shows an example of the
combination on retrieval. The freeze frame data is stored individually for each `event`_.


.. _table_3a_DemCombinedEvents:

   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | **Unique EventId** | **Monitor status** | **UDS status** | **Assigned DTC** | **Freeze frame** | **....** |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[1]           | S1                 | S1\| S2\| S3   | DTC[1]           | FF[28]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[2]           | S2                 | S1\| S2\| S3   | DTC[1]           | FF[28]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[3]           | S3                 | S1\| S2\| S3   | DTC[1]           | FF[28]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[4]           | S4                 | S4\| S5\| S6   | DTC[2]           | FF[74]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[5]           | S5                 | S4\| S5\| S6   | DTC[2]           | FF[77]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[6]           | S6                 | S4\| S5\| S6   | DTC[2]           | FF[75]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[7]           | S7                 | S7             | DTC[3]           | FF[89]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | Event[8]           | S8                 | S8             | DTC[4]           | FF[67]           |          |
   +--------------------+--------------------+----------------+------------------+------------------+----------+
   | \..\..             | \..\..             | \..\..         | \..\..           | \..\..           | \..\..   |
   +--------------------+--------------------+----------------+------------------+------------------+----------+

.. sw_req:: DTC Status Byte calculation
   :id: SWS_DM_01107
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.typeOfEventCombinationSupported`_ is configured, the `DM`_ shall calculate the `UDS DTC status
   byte`_ according to `table_3a_DemEventStatusBitCalculation`_ for all `event`_ with event combination that are mapped
   to `DTC`_ in that :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01107

      <Verification criteria text>

The `ara::diag::EventStatusBit`_ type does not define all `UDS DTC status bit`_ for an `Event`_. Some of the `Event
status`_ bits for the calculation in `table_3a_DemEventStatusBitCalculation`_ need to be derived by the Diagnostic
Manager. The Derived Event Status of an individual event will be calculated as if it were a `UDS DTC status byte`_ as
specified in `UDS DTC Status`_. The Derived `event status`_ is not available outside of the Diagnostic Manager.


.. _table_3a_DemEventStatusBitCalculation:

   +-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **UDS status bit description**          | **Combined UDS status information logical equation**                                                                    |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 0 | TestFailed                          | CbDTC\ :math:`_{Bit 0}` = Event[1]\ :math:`_{Bit 0}` \| Event[2]\ :math:`_{Bit 0}` \| ... \| Event[n]\ :math:`_{Bit 0}` |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 1 | TestFailedThis OperationCycle       | CbDTC\ :math:`_{Bit 1}` = Event[1]\ :math:`_{Bit 1}` \| Event[2]\ :math:`_{Bit 1}` \| ... \| Event[n]\ :math:`_{Bit 1}` |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 2 | PendingDTC                          | CbDTC\ :math:`_{Bit 2}` = Event[1]\ :math:`_{Bit 2}` \| Event[2]\ :math:`_{Bit 2}` \| ... \| Event[n]\ :math:`_{Bit 2}` |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 3 | ConfirmedDTC                        | CbDTC\ :math:`_{Bit 3}` = Event[1]\ :math:`_{Bit 3}` \| Event[2]\ :math:`_{Bit 3}` \| ... \| Event[n]\ :math:`_{Bit 3}` |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 4 | TestNotCompleted SinceLastClear     | CbDTC\ :math:`_{Bit 4}` = ( Event[1]\ :math:`_{Bit 4}` \| Event[2]\ :math:`_{Bit 4}` \| ... \| Event[n]\ :math:`_{Bit   |
   |   |                                     | 4}` ) & ! CbDTC\ :math:`_{Bit 5}`                                                                                       |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 5 | TestFailedSince LastClear           | CbDTC\ :math:`_{Bit 5}` = Event[1]\ :math:`_{Bit 5}` \| Event[2]\ :math:`_{Bit 5}` \| ... \| Event[n]\ :math:`_{Bit 5}` |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 6 | TestNotCompleted ThisOperationCycle | CbDTC\ :math:`_{Bit 6}` = ( Event[1]\ :math:`_{Bit 6}` \| Event[2]\ :math:`_{Bit 6}` \| ... \| Event[n]\ :math:`_{Bit   |
   |   |                                     | 6}` ) & ! CbDTC\ :math:`_{Bit 1}` CbDTC                                                                                 |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | 7 | WarningIndicator Requested          | CbDTC\ :math:`_{Bit 7}` = Event[1]\ :math:`_{Bit 7}` \| Event[2]\ :math:`_{Bit 7}` \| ... \| Event[n]\ :math:`_{Bit 7}` |
   +---+-------------------------------------+-------------------------------------------------------------------------------------------------------------------------+

In table `table_3a_DemEventStatusBitCalculation`_ the following logical
operators are used:

- ! = logical negation (NOT)
- \ :math:`\vert` = logical bitwise OR-operation
- & logical bitwise AND-operation

The calculation of the EventStatusByte is not affected by any event combination (i.e. EventStatusByte always represents
the status of the corresponding `event`_\ ).

Event combination has no effect on clearing `DTC`_.

.. sw_req:: Clear all DTC event with event combination
   :id: SWS_DM_01108
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is performing a clearDTC operation, the `DM`_ shall clear all related `event`_ independently if the event
   combination is used or not.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01108

      <Verification criteria text>

.. sw_req:: UDS DTC status update for combined DTC
   :id: SWS_DM_01109
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   Each time the status of an event is updated, the `DM`_ shall calculate the combined DTC status.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01109

      <Verification criteria text>

.. sw_req:: Callbacks for combined UDS DTC status change
   :id: SWS_DM_01110
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   Each time the combined `DTC`_ status has changed, the `DM`_ shall call all configured callbacks.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01110

      <Verification criteria text>

The `DTC`_ fault detection counter is a signed value in the range between -128 and +127. A positive value represents
the situation that an `event`_ has been reported as failed debouncing of a qualified failed is in place. For event
combination the scenario that an `event`_ is about to be qualified failed gets a higher priority than the scenario that
an `event`_ is about to be qualified passed.

.. sw_req:: Fault detection counter for combined events
   :id: SWS_DM_01111
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If event combination is used for the `event`_ of an `DTC`_, the `DM`_ shall calculate the fault detection counter (\
   `FDC`_\ ) of that `DTC`_ by taking the greatest fault detection counter value of the sub-events.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01111

      <Verification criteria text>


Combination On Storage
""""""""""""""""""""""

For event combination on storage, the `DM`_ stores event related data only for one single event per `DTC`_. The
reporting of the event related data via `UDS`_ behaves in the same way as only one `event`_ would be assigned for this
`DTC`_.

.. sw_req:: Event memory entry for event with the combination on storage
   :id: SWS_DM_01112
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.typeOfEventCombinationSupported`_ is set to
   `DiagnosticEventCombinationBehaviorEnum.eventCombinationOnStorage`_, then, the `DM`_ shall use the combined `UDS DTC
   status bit`_ transitions as trigger source for the allocation of the `event memory`_ entry, collection or update of the
   event related data.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01112

      <Verification criteria text>

.. sw_req:: Aging counter for combined events
   :id: SWS_DM_01113
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.typeOfEventCombinationSupported`_ is set to
   `DiagnosticEventCombinationBehaviorEnum.eventCombinationOnStorage`_, the `DM`_ shall calculate the aging counter based
   on the combined DTC status.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01113

      <Verification criteria text>


Combination On Retrieval
""""""""""""""""""""""""

For event combination on retrieval, the `DM`_ allocates the stored data per event in the same way as if no event
combination is used. The event combination is done on data retrieval while reporting the `event`_ related data via
`UDS`_. The positive response message for ReadDTCInformation contains the data of all stored events concatenated. Thus,
the length of the response message increases with each event that has stored data for this `DTC`_.

.. sw_req:: Data storage for event combination on retrieval
   :id: SWS_DM_01114
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.typeOfEventCombinationSupported`_ is set to
   `DiagnosticEventCombinationBehaviorEnum.eventCombinationOnRetrieval`_, the `DM`_ shall trigger the collection, update
   and storage of event related data per event.

   (`RS_Diag_04200`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01114

      <Verification criteria text>

.. sw_req:: Data reporting for event combination on retrieval
   :id: SWS_DM_01115
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.typeOfEventCombinationSupported`_ is set to
   `DiagnosticEventCombinationBehaviorEnum.eventCombinationOnRetrieval`_, the `DM`_ shall return the event related data of
   all assigned events to `UDS`_ by concatenating the data of all events into one response for the same `DTC`_.

   (`RS_Diag_04200`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01115

      <Verification criteria text>

The aging and displacement of `DTC`_ with event combination on retrieval is done in the same way as for `DTC`_ with
only one assigned event.

With event combination on retrieval the positive response of a `UDS`_ request to retrieve `snapshot record`_ or
extended data records contains the same record multiple times. In [:need:`SWS_DM_01116`] there is an optional
definition for a reporting order. Chronological order is based on the time the `event`_ was initially stored in the
server. The event storage is not the storage of the record, as an event entry store multiple records and only a
chronological order of `event`_ not of the individual records is provided.

.. sw_req:: Reporting order of snapshot and extended data records
   :id: SWS_DM_01116
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.typeOfEventCombinationSupported`_ is set to
   `DiagnosticEventCombinationBehaviorEnum.eventCombinationOnRetrieval`_ and
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.eventCombinationReportingBehavior`_ is set to
   `DiagnosticEventCombinationReportingBehaviorEnum.reportingInChronlogicalOrderOldestFirst`_ and the `DM`_ is reporting
   snapshot records or extended data records and for one record number multiple `event`_ have data, the `DM`_ shall report
   the stored event data in chronological order of the event data storage with the oldest entry first.

   (`RS_Diag_04200`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01116

      <Verification criteria text>


EnableConditions
""""""""""""""""

The `DM`_ provides also `Enable Condition`_ to ignore a certain call of
`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ in required situations.

:ref:`DiagnosticEnableCondition<ARMetaClass_DiagnosticEnableCondition>`\ s are mapped to
:ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`\ s by
:ref:`DiagnosticEventToEnableConditionGroupMapping<ARMetaClass_DiagnosticEventToEnableConditionGroupMapping>`\ s.

`Enable Condition`_ are controlled via the function `SWS_DM_00715.ara::diag::Condition::SetCondition`_. There current
corresponding status, either ' `ara::diag::ConditionType.kConditionFalse`_' or
`ara::diag::ConditionType.kConditionTrue`_ can be retrieved via '`SWS_DM_00714.ara::diag::Condition::GetCondition`_'.

.. sw_req:: Handling of enable condition
   :id: SWS_DM_00568
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the function `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ is called and one or more of the event assigned
   enable conditions are not fulfilled, the `DM`_ shall ignore the reported monitor result.

   (`RS_Diag_04192`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00568

      Verify if
      1) the diag::Monitor::ReportMonitorAction() return without processing in case one enable condition mapped to the event is not fulfilled

Note: For a regular processing of `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ **all** of the `enable
condition`_ mapped to the corresponding `event`_ have to be fulfilled.


Debouncing
""""""""""

Debouncing of reported `event`_ is the capability of the `DM`_ to filter out undesirable noise reported by `monitor`_.
This is used to mature the result of the `monitor`_.

Debouncing means that a report from a `monitor`_ does not immediately lead to a change of the `UDS DTC status bit`_
"`ara::diag::UdsDtcStatusBitType.kTestFailed`_" but that a delaying threshold value must be reached before. This
results in the states for `ara::diag::Event::DebouncingState`_. If this threshold value is reached (\ `FDC`_-equivalent
is +127 (FDC\ :sub:`max`\ ) or -128 (FDC\ :sub:`min`\ )), the `ara::diag::Event::DebouncingState`_ is either
`ara::diag::Event::DebouncingState.kFinallyDefective`_ or `ara::diag::Event::DebouncingState.kFinallyHealed`_. This
finally also leads than to a change of the `UDS DTC status bit`_ "`ara::diag::UdsDtcStatusBitType.kTestFailed`_".

There are two kind of different debounce algorithms implemented by the `DM`_:

- Counter-based debouncing ( see :ref:`Counter-based debouncing<subsubsub_3a_Counter_2d_based_20_debouncing>`\ ))
- Time-based debouncing ( see `Time-based debouncing`_\ ))

Besides the here described debouncing algorithms within the `DM`_ implementation, there is also the possibility to do
the debouncing monitor-internal within the `AA`_ (compare [:need:`SWS_DM_00548`]). But since this functionality is not
part of the `DM`_, this document just describes this use case in `Monitor-internal debouncing`_\ ).

If the `FDC`_ for an `event`_ with monitor-internal debouncing is needed, the registered function parameter
:ref:`SWS_DM_00548.ara::diag::Monitor::Monitor.getFaultDetectionCounter<ARCppParam_SWS_DM_00548.ara::diag::Monitor::Monitor.getFaultDetectionCounter>`
from the constructor `SWS_DM_00548.ara::diag::Monitor::Monitor`_ needs to be used.

Which algorithm is used can be configured on a per `event`_ basis.

If an event is not referenced by any
:ref:`DiagnosticEventToDebounceAlgorithmMapping<ARMetaClass_DiagnosticEventToDebounceAlgorithmMapping>`.\
`DiagnosticEventToDebounceAlgorithmMapping.diagnosticEvent`_, the `DM`_ does not use a debounce algorithm for this
event.

A monitoring application will call the method `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the
parameter
:ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
set to `ara::diag::MonitorAction.kPrepassed`_ or `ara::diag::MonitorAction.kPrefailed`_ for events, that are debounced
by the `DM`_.

.. sw_req:: Reporting kPrepassed or kPrefailed for events without an assigned debouncing algorithm
   :id: SWS_DM_00874
   :status: rejected
   :reject_reason: Replaced with SWS_AUTOSAR_DIAGNOSTICS_EXT_00018
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ is called with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kPrepassed`_ or `ara::diag::MonitorAction.kPrefailed`_ for a `diagnostic event`_
   without assigned counter-based, time-based or monitor-internal debouncing algorithm, the `DM`_ shall trigger a Log and
   Trace message and ignore the reported values.

   (`RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00874

      Verify if
      1) the DM interprets a reported kPrepassed as kPassed and a KPrefailed as kFailed

For debouncing configuration values associated with diagnostic `event`_, two sources can be referenced - 1) `DEXT`_, 2)
Monitor constructor. The debouncing configuration provided to the Monitor constructor is considered as default and is
overwritten if a debouncing configuration is provided in `DEXT`_. As a consequence, any debouncing configuration in
`DEXT`_ needs to have a meaningful value.

.. sw_req:: Debouncing parameters from DEXT
   :id: SWS_DM_01099
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If Debouncing parameters are present in `DEXT`_ and Debouncing Algorithm is fitting (i.e. Timer Based or Counter
   based), `DM`_ shall refer to the `DEXT`_ values as given in the requirements below and ignore any values derived from
   Monitor Constructors.

   (`RS_Diag_04068`_)

   .. verify:: Counter Based debouncing parameters from DEXT
      :id: VC_SWS_DM_01099_1

      Verify that the `DEXT`_ values are used when they are present and the Counter Based debouncing is the desired algorithm in both `DEXT`_
      and monitor's constructor, while the values derived from constructor are ignored.

   .. verify:: Timer Based debouncing parameters from DEXT (testable only when Timer Based debouncing feature gets implemented)
      :id: VC_SWS_DM_01099_2

      Verify that the `DEXT`_ values are used when they are present and the Timer Based debouncing is the desired algorithm in both `DEXT`_
      and monitor's constructor, while the values derived from constructor are ignored.

.. sw_req:: Debouncing Algorithm not fitting
   :id: SWS_DM_01100
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If Debouncing parameters are present in `DEXT`_ and Debouncing Algorithm is not fitting (Timer or Counter based method
   is not configured appropriately), `DM`_ shall abort Monitor Constructor process (for example, via using
   *ara::Core::Abort*\ ) and issues a log message for mismatching monitor.

   (`RS_Diag_04068`_)

   .. verify:: Counter Based debouncing parameters not fitting
      :id: VC_SWS_DM_01100_1

      Verify that the Monitor Constructor process is aborted and an error message logged when the constructor corresponding to the
      counter based debouncing algorithm is used, but a different debouncing algorithm (e.g. timer based) is configured in `DEXT`_ for that monitor.

   .. verify:: Timer Based debouncing parameters not fitting (testable only when Timer Based debouncing feature gets implemented)
      :id: VC_SWS_DM_01100_2

      Verify that the Monitor Constructor process is aborted and an error message logged when the constructor corresponding to the
      timer based debouncing algorithm is used, but a different debouncing algorithm (e.g. counter based) is configured in `DEXT`_ for that monitor.

.. sw_req:: Debouncing parameters from Monitor Constructor
   :id: SWS_DM_01101
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If Debouncing parameters and methods are not present in `DEXT`_, `DM`_ shall use the Monitor Constructor values and
   Algorithm, as provided. In these instances, debouncing relevant `DEXT`_ parameters in the following requirements shall
   be replaced by the Monitor Constructor values.

   (`RS_Diag_04068`_)

   .. verify:: Counter Based debouncing parameters from Monitor Constructor
      :id: VC_SWS_DM_01101_1

      Verify that the Counter Based debouncing algorithm and the Monitor Constructor values are applied when the corresponding
      constructor is used and there are no Debouncing parameters / methods present in `DEXT`_.

   .. verify:: Timer Based debouncing parameters from Monitor Constructor (testable only when Timer Based debouncing feature gets implemented)
      :id: VC_SWS_DM_01101_2

      Verify that the Timer Based debouncing algorithm and the Monitor Constructor values are applied when the corresponding
      constructor is used and there are no Debouncing parameters / methods present in `DEXT`_.


.. _subsubsub_3a_Counter_2d_based_20_debouncing:

Counter-based debouncing
""""""""""""""""""""""""

Counter-based debouncing is done on a per `event`_ based counting policy of reported
`ara::diag::MonitorAction.kPrepassed`_ or `ara::diag::MonitorAction.kPrefailed`_ from `diagnostic monitor`_. Per event
an internal debounce counter is used. Passed or failed event states for events are calculated by evaluating configured
thresholds of the internal debounce counter.

.. sw_req:: Use of counter-based debouncing for events
   :id: SWS_DM_00014
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   A :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` shall be subject to counter-based debouncing if the
   :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` is referenced in the role
   `DiagnosticEventToDebounceAlgorithmMapping.diagnosticEvent`_ by a
   :ref:`DiagnosticEventToDebounceAlgorithmMapping<ARMetaClass_DiagnosticEventToDebounceAlgorithmMapping>`, where the
   referenced `DiagnosticEventToDebounceAlgorithmMapping.debounceAlgorithm`_ aggregates a
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>` in the role
   `DiagnosticEventToDebounceAlgorithmMapping.debounceAlgorithm`_.

   (`RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00014

      Verify that after sending a prefailed report for an event which is supposed to be configured with counter based debouncing,
      the debouncing has started by observing the UDS status byte: kTestFailed, kTestFailedThisOperationCycle bits must have not been set
      until the failed threshold is reached.

.. sw_req:: Internal debounce counter init
   :id: SWS_DM_00018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   Upon start-up, the `DM`_ shall initialize the event's internal debounce counter to '0'.

   (`RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00018

      Verify that the internal debounce counter is initialized to 0 at start-up.

.. sw_req:: Calculation of the FDC based on the internal debounce counter
   :id: SWS_DM_00017
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The `DM`_ shall calculate the `FDC`_ according to UDS, based on the value and range of the internal debounce counter by
   linear mapping in order to achieve a value range of -128 ... +127.

   (`RS_Diag_04125`_, `RS_Diag_04190`_)

   .. verify:: Verify that FDC is correctly calculated according to the internal debounce counter
      :id: VC_SWS_DM_00017

      Verify that `FDC`_ is calculated according to UDS based on the value and range of the internal debounce counter
      and it is linearly mapped so its value is in range -128 ... +127.

.. sw_req:: Internal debounce counter incrementation
   :id: SWS_DM_00875
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The `DM`_ shall increment the event's internal debounce counter by the configured step-size value of
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterIncrementStepSize`_, when the related `monitor`_ calls the method
   `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kPrefailed`_. If after the incrementation the debounce counter value is greater than
   the threshold :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterFailedThreshold`_, the `DM`_ shall set the debounce counter value equal to the
   threshold.

   (`RS_Diag_04125`_, `RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00875

      Verify that internal debounce counter of a event is always increased by counterIncrementStepSize when a prefailed result is reported
      and in the same time it is also limited to counterFailedThreshold when it exceeds this value.

.. sw_req:: Qualified failed event using counter-based debouncing
   :id: SWS_DM_00024
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the internal debounce counter is greater or equal to
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterFailedThreshold`_ the `DM`_ shall process the event as
   `ara::diag::Event::DebouncingState.kFinallyDefective`_.

   (`RS_Diag_04125`_, `RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00024

      Start the operation cycle and after sending PREFAILED reports for an event until the failed threshold is reached, check the corresponding UDS status byte: kTestFailed, kTestFailedThisOperationCycle, kPendingDTC and kTestFailedSinceLastClear bits must have been set.

.. sw_req:: Internal debounce counter decrementation
   :id: SWS_DM_00876
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The `DM`_ shall decrement the event's internal debounce counter by the configured step-size value of
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterDecrementStepSize`_, when the related `monitor`_ calls the method
   `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kPrepassed`_. If after the decrementation the debounce counter value is lower than the
   threshold :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterPassedThreshold`_, the `DM`_ shall set the debounce counter value equal to the
   threshold.

   (`RS_Diag_04125`_, `RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00876

      Verify that internal debounce counter of a event is always decreased by counterDecrementStepSize when a prepassed result is reported
      and in the same time it is also limited to counterPassedThreshold when its value becomes smaller than the threshold.

.. sw_req:: Qualified passed event using counter-based debouncing
   :id: SWS_DM_00025
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the internal debounce counter is less or equal to
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterPassedThreshold`_ the `DM`_ shall process the event as
   `ara::diag::Event::DebouncingState.kFinallyHealed`_.

   (`RS_Diag_04125`_, `RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00025

      Start the operation cycle and after sending PREPASSED reports for an event until the passed threshold is reached, check the corresponding UDS status byte: kTestFailed,kTestFailedThisOperationCycle and kTestNotCompleteThisOperationCycle bits are reset.

.. sw_req:: Direct failed qualification of counter-based events
   :id: SWS_DM_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the `monitor`_ reports `ara::diag::MonitorAction.kFailed`_, the `DM`_ shall set the internal debounce counter to the
   value :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterFailedThreshold`_ and process the event as
   `ara::diag::Event::DebouncingState.kFinallyDefective`_.

   (`RS_Diag_04125`_, `RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00021

      Start the operation cycle and
      after sending a FAILED report for an event, check the corresponding UDS status byte: kTestFailed, KTestFailedThisOperationCycle, kPendingDTC and kTestFailedSinceLastClear bits must have been set.

.. sw_req:: Direct passed qualification of counter-based events
   :id: SWS_DM_00029
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the `monitor`_ reports `ara::diag::MonitorAction.kPassed`_, the `DM`_ shall set the internal debounce counter to the
   value :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterPassedThreshold`_ and process the event as
   `ara::diag::Event::DebouncingState.kFinallyHealed`_.

   (`RS_Diag_04125`_, `RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00029

      Start the operation cycle and after sending a PASSED report for an event, check the corresponding UDS status byte: kTestFailed,kTestFailedThisOperationCycle and kTestNotCompleteThisOperationCycle bits are reset.

.. sw_req:: Internal debounce counter jump up behavior
   :id: SWS_DM_00022
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpUp`_ is set to true for an `event`_, the `DM`_ shall set the event's internal
   debounce counter to :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpUpValue`_ if `ara::diag::MonitorAction.kPrefailed`_ is reported for this
   `event`_ and the current internal debounce counter value is less than
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpUpValue`_. After setting the internal debounce counter to
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpUpValue`_ the processing according to [:need:`SWS_DM_00875`] shall be done.

   (`RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00022

      Verify that, when kPrefailed is reported, the event's internal debounce counter is set to counterJumpUpValue
      if counterJumpUp is true and the current counter value is below counterJumpUpValue.

.. sw_req:: Internal debounce counter jump down behavior
   :id: SWS_DM_00023
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If `ara::diag::MonitorAction.kPrepassed`_ is reported for an `event`_ and the current internal debounce counter value
   is greater than :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpDownValue`_ and `DiagEventDebounceCounterBased.counterJumpDown`_ is set to
   true for this `event`_, the `DM`_ shall set the event's internal debounce counter to
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpDownValue`_. After setting the internal debounce counter to
   :ref:`DiagEventDebounceCounterBased<ARMetaClass_DiagEventDebounceCounterBased>`.\
   `DiagEventDebounceCounterBased.counterJumpDownValue`_ the processing according to [:need:`SWS_DM_00876`] shall be done.

   (`RS_Diag_04068`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00023

      Verify that, when kPrepassed is reported, the event's internal debounce counter is set to counterJumpDownValue
      if counterJumpDown is true and the current counter value is above counterJumpDownValue.

.. _fig_3a_debounce_CounterBasedExample:

.. figure:: img/debounce_CounterBasedExample.png

   Counter-based debouncing


Time-based debouncing
"""""""""""""""""""""

Time-based debouncing is done on a per `event`_ based counting policy of reported
`ara::diag::MonitorAction.kPrepassed`_ or `ara::diag::MonitorAction.kPrefailed`_ from `diagnostic monitor`_. Per
`event`_ an internal debounce timer value is used. Passed or failed event states for `event`_ are calculated by
evaluating configured thresholds of the internal debounce counter.

.. sw_req:: Use of timer based debouncing for events
   :id: SWS_DM_00015
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The existence of a
   :ref:`DiagnosticEventToDebounceAlgorithmMapping<ARMetaClass_DiagnosticEventToDebounceAlgorithmMapping>` with an
   aggregation of :ref:`DiagEventDebounceTimeBased<ARMetaClass_DiagEventDebounceTimeBased>` by the referenced
   :ref:`DiagnosticDebounceAlgorithmProps<ARMetaClass_DiagnosticDebounceAlgorithmProps>`.\
   `DiagnosticDebounceAlgorithmProps.debounceAlgorithm`_ shall activate a time-based debouncing for this `event`_.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00015

      <Verification criteria text>

.. sw_req:: Internal debounce counter init
   :id: SWS_DM_00085
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall initialize the event's internal debounce counter to '0' upon start-up.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00085

      <Verification criteria text>

Note: `DiagnosticDebounceAlgorithmProps.debounceCounterStorage`_ is not supported for time-based debouncing.

.. sw_req:: Calculation of the FDC based on the internal debounce timer
   :id: SWS_DM_00030
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall calculate the `FDC`_ according to UDS, based on the value and range of the internal debounce timer by
   linear mapping in order to achieve a value range of -128 ... +127.

   (`RS_Diag_04225`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00030

      <Verification criteria text>

The internal debounce counter is used to count upon a `ara::diag::MonitorAction.kPrefailed`_ towards the qualified
failed and upon a `ara::diag::MonitorAction.kPrepassed`_ towards a qualified passed.

.. sw_req:: Starting time-based event debouncing for failed
   :id: SWS_DM_00877
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ module shall start the debounce timer when the related `monitor`_ calls the method
   `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kPrefailed`_ to qualify the reported event as
   `ara::diag::Event::DebouncingState.kFinallyDefective`_ only when the following conditions are met:

   - The debounce timer for the event is not already counting towards `ara::diag::Event::DebouncingState.kFinallyDefective`_.
   - The event is not already qualified as `ara::diag::Event::DebouncingState.kFinallyDefective`_.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00877

      <Verification criteria text>

.. sw_req:: Debounce timer behavior upon reported failed
   :id: SWS_DM_00033
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `monitor`_ reports `ara::diag::MonitorAction.kFailed`_, the `DM`_ shall set the debounce timer value to
   :ref:`DiagEventDebounceTimeBased<ARMetaClass_DiagEventDebounceTimeBased>`.\
   `DiagEventDebounceTimeBased.timeFailedThreshold`_ and process the event as
   `ara::diag::Event::DebouncingState.kFinallyDefective`_.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00033

      <Verification criteria text>

.. sw_req:: Starting time-based event debouncing for passed
   :id: SWS_DM_00878
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ module shall start the debounce timer when the related `monitor`_ calls the method
   `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kPrepassed`_ to qualify the reported event as
   `ara::diag::Event::DebouncingState.kFinallyHealed`_ only when the following conditions are met:

   - The debounce timer for the event is not already counting towards `ara::diag::Event::DebouncingState.kFinallyHealed`_.
   - The event is not already qualified as `ara::diag::Event::DebouncingState.kFinallyHealed`_.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00878

      <Verification criteria text>

.. sw_req:: Debounce timer behavior upon reported passed
   :id: SWS_DM_00036
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `monitor`_ reports `ara::diag::MonitorAction.kPassed`_, the `DM`_ shall set the debounce timer value to
   :ref:`DiagEventDebounceTimeBased<ARMetaClass_DiagEventDebounceTimeBased>`.\
   `DiagEventDebounceTimeBased.timePassedThreshold`_ and process the event as
   `ara::diag::Event::DebouncingState.kFinallyHealed`_.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00036

      <Verification criteria text>

.. _`Timer based debouncing`:

.. figure:: img/debounce_TimeBasedExample.png

   Timer based debouncing

.. sw_req:: Debounce time freeze request
   :id: SWS_DM_00880
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ method of a `ara::diag::Monitor`_ instance is called
   with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kFreezeDebouncing`_, the `DM`_ shall freeze the related debounce timer of the
   corresponding `event`_.

   (`RS_Diag_04068`_, `RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00880

      <Verification criteria text>

Freezing of the timer is only supported for events with
:ref:`DiagEventDebounceTimeBased<ARMetaClass_DiagEventDebounceTimeBased>` debouncing.

.. sw_req:: Continuing a frozen debounce timer
   :id: SWS_DM_00038
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If a debounce timer is frozen (i.e. the corresponding `monitor`_ has called
   `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kFreezeDebouncing`_\ ) and a new `ara::diag::MonitorAction.kPrepassed`_ or
   `ara::diag::MonitorAction.kPrefailed`_ is reported for this event, the `DM`_ module shall continue running the debounce
   timer starting with the frozen value.

   (`RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00038

      <Verification criteria text>


Monitor-internal debouncing
"""""""""""""""""""""""""""

Monitor-internal debouncing is completely left to the diagnostic monitor `AA`_ which just reports the final debouncing
results (\ `ara::diag::MonitorAction.kPassed`_ or `ara::diag::MonitorAction.kFailed`_\ ) by calling
`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ on a per event base. Consequently, there is no DM-internal
debouncing logic for these events. Monitor-internal events are modeled in `DEXT`_ by
:ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` referenced in the role
`DiagnosticEventToDebounceAlgorithmMapping.diagnosticEvent`_ by a
:ref:`DiagnosticEventToDebounceAlgorithmMapping<ARMetaClass_DiagnosticEventToDebounceAlgorithmMapping>`, where the
referenced `DiagnosticEventToDebounceAlgorithmMapping.debounceAlgorithm`_ aggregates a
:ref:`DiagEventDebounceMonitorInternal<ARMetaClass_DiagEventDebounceMonitorInternal>` in the role
`DiagnosticEventToDebounceAlgorithmMapping.debounceAlgorithm`_. The `DM`_ processes these events according to
[:need:`SWS_DM_01025`].


Debounce algorithm reset
""""""""""""""""""""""""

In some situations the application might want to reset the debouncing or to freeze it. The `DM`_ provides the parameter
:ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
with value `ara::diag::MonitorAction.kResetDebouncing`_ or `ara::diag::MonitorAction.kFreezeDebouncing`_ for the method
`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ of class `ara::diag::Monitor`_ to provide some means of
external control of the internal debounce counter.

.. sw_req:: Definition of internal debounce counter reset
   :id: SWS_DM_00040
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   To reset the internal debounce counter of an `event`_, the `DM`_ shall set the corresponding internal debounce counter
   to zero. For time-based debouncing the debounce timer shall be stopped as well.

   (`RS_Diag_04068`_, `RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00040

      <Verification criteria text>

Only on the next call of `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ with the parameter
:ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
set to `ara::diag::MonitorAction.kPrepassed`_ or to `ara::diag::MonitorAction.kPrefailed`_ the debouncing shall start
over again.

.. sw_req:: Application resetting the internal debounce counter
   :id: SWS_DM_00879
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ method of a `ara::diag::Monitor`_ instance is called
   with the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   set to `ara::diag::MonitorAction.kResetDebouncing`_, the `DM`_ shall reset the internal debounce counter or timer of
   the corresponding event.

   (`RS_Diag_04068`_, `RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00879

      <Verification criteria text>

While resetting a timer based internal debounce counter, it is regardless if the timer is counting towards a failed or
passed.

.. sw_req:: Resetting the internal debounce counter upon restarting an operation cycle
   :id: SWS_DM_00039
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an operation cycle is restarted, the `DM`_ shall reset the internal debounce counter for all events referenced by
   :ref:`DiagnosticEventToOperationCycleMapping<ARMetaClass_DiagnosticEventToOperationCycleMapping>`.\
   `DiagnosticEventToOperationCycleMapping.diagnosticEvent`_ and referencing the restarted operation cycle by
   :ref:`DiagnosticEventToOperationCycleMapping<ARMetaClass_DiagnosticEventToOperationCycleMapping>`.\
   `DiagnosticEventToOperationCycleMapping.operationCycle`_.

   (`RS_Diag_04068`_, `RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00039

      <Verification criteria text>

.. sw_req:: Resetting the internal debounce counter after clearing DTC
   :id: SWS_DM_00086
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ executes a ClearDTC command, the `DM`_ shall reset the internal debounce counter for all events that have
   a :ref:`DiagnosticEventToTroubleCodeUdsMapping<ARMetaClass_DiagnosticEventToTroubleCodeUdsMapping>` to one of the
   cleared `DTC`_.

   (`RS_Diag_04068`_, `RS_Diag_04225`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00086

      <Verification criteria text>


Dependencies to enable conditions
"""""""""""""""""""""""""""""""""

As described in section `EnableConditions`_ `enable condition`_ are used to suppress the result of reported event
status information. `Enable Condition`_ have also effect on the debouncing behavior of the `DM`_.

.. sw_req:: Enable condition influence on debouncing behavior (freeze)
   :id: SWS_DM_00881
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `enable condition`_ are not fulfilled for an `event`_ according to [:need:`SWS_DM_00568`] and the debounce
   algorithm referenced by that event has the
   :ref:`DiagnosticDebounceAlgorithmProps<ARMetaClass_DiagnosticDebounceAlgorithmProps>`.\
   `DiagnosticDebounceAlgorithmProps.debounceBehavior`_ set to `DiagnosticDebounceBehaviorEnum.freeze`_, the `DM`_ shall
   freeze the according debounce timer or counter for the time the `enable condition`_ are not fulfilled. This means that
   the debounce timer or counter remains unchanged.

   (`RS_Diag_04192`_, `RS_Diag_04125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00881

      <Verification criteria text>

.. sw_req:: Enable condition influence on debouncing behavior (reset)
   :id: SWS_DM_00882
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `enable condition`_ are not fulfilled for an `event`_ according to [:need:`SWS_DM_00568`] and the debounce
   algorithm referenced by that event has the
   :ref:`DiagnosticDebounceAlgorithmProps<ARMetaClass_DiagnosticDebounceAlgorithmProps>`.\
   `DiagnosticDebounceAlgorithmProps.debounceBehavior`_ set to `DiagnosticDebounceBehaviorEnum.reset`_, the `DM`_ shall
   reset the according internal debounce counter or timer and freeze it for the time the `enable condition`_ are not
   fulfilled.

   (`RS_Diag_04192`_, `RS_Diag_04125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00882

      <Verification criteria text>


Dependencies to UDS service 0x85 ControlDTCSettings
"""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: ControlDTCSetting influence (freeze)
   :id: SWS_DM_00088
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If ControlDTCSetting is set to disabled according to [:need:`SWS_DM_00910`] and the debounce algorithm referenced has
   the :ref:`DiagnosticDebounceAlgorithmProps<ARMetaClass_DiagnosticDebounceAlgorithmProps>`.\
   `DiagnosticDebounceAlgorithmProps.debounceBehavior`_ set to `DiagnosticDebounceBehaviorEnum.freeze`_, the `DM`_ shall
   freeze the according internal debounce counter or timer for the time the ControlDTCSetting is set to disabled. This
   means that the internal debounce counter or timer remains unchanged.

   (`RS_Diag_04159`_, `RS_Diag_04125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00088

      <Verification criteria text>

.. sw_req:: ControlDTCSetting influence (reset)
   :id: SWS_DM_00378
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If ControlDTCSetting is set to disabled according to [:need:`SWS_DM_00910`] and the debounce algorithm referenced has
   the :ref:`DiagnosticDebounceAlgorithmProps<ARMetaClass_DiagnosticDebounceAlgorithmProps>`.\
   `DiagnosticDebounceAlgorithmProps.debounceBehavior`_ set to `DiagnosticDebounceBehaviorEnum.reset`_, the `DM`_ shall
   reset the according internal debounce counter or timer and freeze it for the time the ControlDTCSetting is set to
   disabled.

   (`RS_Diag_04159`_, `RS_Diag_04125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00378

      <Verification criteria text>


Event Status processing
"""""""""""""""""""""""

The 'Event Status processing' is the `DM`_ ability to record and retain `Event`_, `Event status`_ and associated data.

The `DM`_ provides means to other SW parts in order to control the `Event status`_ bits and is therefore the first
processing step after the `monitor`_ reporting.

.. sw_req:: Event Status processing
   :id: SWS_DM_01024
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The `DM`_ shall process the existing `Event status`_ bits ([:need:`SWS_DM_00643`]) like the processing of the
   corresponding `UDS DTC status bit`_ as specified by the ISO 14229-1 `DOC_ISO_2d_14229_2d_1_2d_2013`_ standard.

   (`RS_Diag_04151`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01024

      Verify if
      1) the DM process the Event status bits as like the UDS DTC status bits as specified in ISO 14229-1

ISO 14229-1 Annex D generally defines `UDS DTC status byte`_ handling and the corresponding triggerings for them. The
three corresponding `Event status`_ bits are handled in the same way. The following requirements map interfaces and
configuration parameters of the `DM`_ to generic `Event status`_ bit transition descriptions.

.. sw_req:: Event status bit transitions triggered by test results
   :id: SWS_DM_01025
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   The `DM`_ shall process the `Event status`_ bits triggered by the test results (kPassed or kFailed) reported via the
   function `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ of the corresponding `ara::diag::Monitor`_ instance.
   Here, `ara::diag::MonitorAction.kPassed`_ shall be used as "*TestResult [Passed]*" and
   `ara::diag::MonitorAction.kFailed`_ as "*TestResult [Failed]*" as described in [ISO 14229-1] Annex D.2.

   (`RS_Diag_04151`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01025

      Verify if
      1) the DM processes the Event status bit transition when test results (kPassed / kFailed) are reported via the monitor interface

Note that if debouncing for an `event`_ is configured, `ara::diag::MonitorAction.kPrepassed`_ or
`ara::diag::MonitorAction.kPrefailed`_ reported via `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_, trigger
debounce mechanisms (see section `Debouncing`_\ ). These status reports do not have direct impact on the `Event
status`_ bits. If the status of an event gets fully qualified after debouncing (i.e.
`ara::diag::Event::DebouncingState.kFinallyHealed`_ or `ara::diag::Event::DebouncingState.kFinallyDefective`_ ), this
information has the same impact on the `Event status`_ bits as if `ara::diag::MonitorAction.kPassed`_ or
`ara::diag::MonitorAction.kFailed`_ would have been reported via
`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_.

.. sw_req:: Resetting the status of an Event
   :id: SWS_DM_01026
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the parameter
   :ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
   in the function `SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction`_ is set to
   `ara::diag::MonitorAction.kResetTestFailed`_, the `DM`_ shall update the `Event status`_ by setting **only** the
   "`ara::diag::EventStatusBit.kTestFailed`_" bit to FALSE and leave all other bits unchanged.

   (`RS_Diag_04151`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01026

      Verify if
      1) the DM processes the Event status bit transition (reset of kTestFailed) when Reset_Test_failed is reported via the monitor interface

Rationale: This is an AUTOSAR-specific additional reset condition for the '`ara::diag::EventStatusBit.kTestFailed`_'
bit of the `Event status`_ bits.

.. sw_req:: Event status bit transitions triggered by operation cycle restarting
   :id: SWS_DM_01027
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the function `SWS_DM_01102.ara::diag::OperationCycle::RestartOperationCycle`_ is called, the `DM`_ shall reset the
   `Event status`_ bits:

   - `ara::diag::EventStatusBit.kTestFailedThisOperationCycle`_ = 0;
   - `ara::diag::EventStatusBit.kTestNotCompletedThisOperationCycle`_ = 1;

   for all `event`_ having a
   :ref:`DiagnosticEventToOperationCycleMapping<ARMetaClass_DiagnosticEventToOperationCycleMapping>` to the restarted
   `operation cycle`_.

   (`RS_Diag_04178`_, `RS_Diag_04182`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01027

      Verify if
      1) the DM processes the Event status bit transition when triggered by operation cycle change

.. sw_req:: Event status bit transitions triggered by ClearDiagnosticInformation UDS service
   :id: SWS_DM_01028
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the clearing of a `DTC`_ is triggered by the `UDS service`_ 0x14 *ClearDiagnosticInformation*, the `DM`_ shall reset
   the `Event status`_ bits to:

   - `ara::diag::EventStatusBit.kTestFailed`_ = 0;
   - `ara::diag::EventStatusBit.kTestFailedThisOperationCycle`_ = 0;
   - `ara::diag::EventStatusBit.kTestNotCompletedThisOperationCycle`_ = 1;

   (`RS_Diag_04180`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01028

      Verify if
      1) the DM processes the Event status bit transition when triggered by ClearDiagnosticInformation UDS service


`Event status`_ change notifications
""""""""""""""""""""""""""""""""""""

.. sw_req:: Observability of the Event status byte
   :id: SWS_DM_00886
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If an `AA`_ calls the function `SWS_DM_00649.ara::diag::Event::GetEventStatus`_, the `DM`_ shall provide the current
   status of this `event`_ from the corresponding `ara::diag::Event`_ instance.

   (`RS_Diag_04183`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00886

      Verify if
      1) the DM provides the current status of the event for a GetEventStatus call

.. sw_req:: Notification about Event status changes
   :id: SWS_DM_01029
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the `AA`_ has registered for a `Event status`_ change notification via the function
   `SWS_DM_00650.ara::diag::Event::SetEventStatusChangedNotifier`_ of the corresponding `ara::diag::Event`_ instance, the
   `DM`_ shall call this notifier for each status change of this `Event`_.

   (`RS_Diag_04183`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01029

      Verify if
      1) the DM call a registered notifier callback for every event status change


Event occurrence
""""""""""""""""

Event occurrence is defined as the number of repetitions of the same error. An occurrence counter exists per event
memory entry as part of the event related datas to that entry. The event occurrence counter is expected to have a size
of one byte.

.. sw_req:: Occurrence Counter initial value
   :id: SWS_DM_00945
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If an `event`_ is entered in the respective `event memory`_, the `DM`_ module shall initialize the associated
   occurrence counter with the value '1'.

   (`RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00945

      Verify if
      1) the DM initialize the occurrence counter to 1 when the event is entered in the event memory

.. sw_req:: Occurrence Counter increment strategy 'testFailed'-only
   :id: SWS_DM_00946
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.occurrenceCounterProcessing`_ is set to
   `DiagnosticOccurrenceCounterProcessingEnum.testFailedBit`_ and a certain `event`_ is already stored in the `event
   memory`_, for each transition of `UDS DTC status bit`_ "`ara::diag::UdsDtcStatusBitType.kTestFailed`_" from '0' to '1',
   the `DM`_ module shall trigger the increment of the associated occurrence counter by one.

   (`RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00946

      Verify if
      1) the DM increment the occurence counter by one in case the increment strategy is configured to testFailed and there is a UDS DTC status bit kTestFailed transition from 0 to 1

.. sw_req:: Occurrence Counter increment strategy 'confirmedDtcBit'
   :id: SWS_DM_00947
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\
   `DiagnosticCommonProps.occurrenceCounterProcessing`_ is set to
   `DiagnosticOccurrenceCounterProcessingEnum.confirmedDtcBit`_ and a certain `event`_ is already stored in the `event
   memory`_ and the `UDS DTC status bit`_ "`ara::diag::UdsDtcStatusBitType.kConfirmedDTC`_" is equal to '1', for each
   transition of `UDS DTC status bit`_ "`ara::diag::UdsDtcStatusBitType.kTestFailed`_" from '0' to '1', the `DM`_ module
   shall trigger the increment of the associated occurrence counter by one.

   (`RS_Diag_04105`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00947

      Verify if
      1) the DM increment the occurence counter by one in case the increment strategy is configured to confirmedDtcBit, UDS DTC status bit kConfirmedDTC is 1 and there is a UDS DTC status bit kTestFailed transition from 0 to 1

.. sw_req:: Occurrence Counter upper limit
   :id: SWS_DM_00948
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If an occurrence counter has reached its maximum value of 255 and the conditions to increment this occurrence counter
   are met, the `DM`_ module shall latch this occurrence counter at its maximum value.

   (`RS_Diag_04125`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00948

      Verify if
      1) the DM handles the occurence counter with a maximum value of 255

A rollover of the occurrence counter byte from 255 to 0 must be avoided.


Condition Mangement
^^^^^^^^^^^^^^^^^^^

The `DM`_ supports the use of conditions in situations where the processing of event or clearing DTCs is not desired.
For that purpose the `ara::diag::Condition`_ is used. Examples for the use of conditions are:

- EnableConditions ( see `EnableConditions`_\ )
- ClearDTCConditions ( see `ClearConditions`_\ )

At the time the application calls the `SWS_DM_00715.ara::diag::Condition::SetCondition`_ method, the connection between
the interface and the `DM`_ might not be active. Typical situations are startup or communication interruptions. To
ensure that no crucial data is lost, the conditions interface is caching the result and bridges the time-span, until
the connection to the `DM`_ is up and running again.

.. sw_req:: Caching of conditions
   :id: SWS_DM_01093
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement

   If the function SetCondition() is called and the `DM`_ is currently not ready to process the reported condition state,
   the `DM`_ shall cache the latest reported condition and evaluate it when the connection to the `DM`_ is
   (re-)established.

   (`RS_Diag_04192`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01093

      Verify if
      1) the reported condition state is stored and then forwarded to the application consuming the condition even if the daemon is not running.


Operation Cycles Management
^^^^^^^^^^^^^^^^^^^^^^^^^^^

The `DM`_ supports operation cycles according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_. Operation cycles have
direct effect on the `UDS DTC status byte`_ and the event memory behavior.

Examples of typical operation cycles are:

- Ignition on/off cycles
- Power up/power down cycle
- Accumulated operating time cycles
- ...

Operation cycles are managed by the `AA`_, the `DM`_ is notified about the restart of an `operation cycle`_ by using
the API interface function `SWS_DM_01102.ara::diag::OperationCycle::RestartOperationCycle`_.

.. sw_req:: Caching of RestartOperationCycle
   :id: SWS_DM_01103
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_01102.ara::diag::OperationCycle::RestartOperationCycle`_ is called and the `DM`_ is currently
   not ready to process the reported restart of the `operation cycle`_, the `DM`_ shall cache one reported `operation
   cycle`_ restart and evaluate it when the connection to the `DM`_ is (re-)established.

   (`RS_Diag_04178`_, `RS_Diag_04182`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01103

      <Verification criteria text>

.. sw_req:: Operation Cycle restart
   :id: SWS_DM_01104
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall only restart `operation cycle`_ after the previous restart has been fully processed. In other words
   this means that there is no `operation cycle`_ restart queue.

   (`RS_Diag_04178`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01104

      <Verification criteria text>

.. sw_req:: Restart OperationCycle during the processing of previous call
   :id: SWS_DM_01105
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is still processing the previous `SWS_DM_01102.ara::diag::OperationCycle::RestartOperationCycle`_ call of
   the same `operation cycle`_, the `DM`_ shall ignore the current method call.

   (`RS_Diag_04178`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01105

      <Verification criteria text>


Event memory
^^^^^^^^^^^^

The `event memory`_ is the database for faults detected by the system. It stores status information for `event`_,
`DTC`_ and `DTC`_ related data.

The term "`event memory`_", wherever used in this specification, refers to the term "*fault memory*" as specified in
ISO 14229-1 `DOC_ISO_2d_14229_2d_1_2d_2013`_. The DM "`event memory`_" is compliant to the "*fault memory*" in ISO.

There can be multiple `event memories`_ handled by the `DM`_.

.. sw_req:: Supported event memories
   :id: SWS_DM_00055
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall support the

   - `primary event memory`_
   - up to 256 `user-defined event memories`_

   according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04214`_, `RS_Diag_04150`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00055

      Verify if
      1) the DM supports primary event memory and up to 256 user defined event memories

.. sw_req:: Instances of DTCInformation interface
   :id: SWS_DM_00911
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_rb_diag_eventmanagement, SC_dia_vrteplugin_rbdiag_eventmanagement

   The `DM`_ shall link each instance of the `ara::diag::DTCInformation`_ class with the mapped
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>` referenced by the corresponding
   :ref:`DiagnosticMemoryDestinationPortMapping<ARMetaClass_DiagnosticMemoryDestinationPortMapping>`.

   (`RS_Diag_04214`_, `RS_Diag_04150`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00911

      Verify if
      1) the DM provides an instance of DTCInformation interface per DiagnosticMemoryDestination

.. sw_req:: Availability of the primary event memory
   :id: SWS_DM_00056
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall support the `primary event memory`_ if a `DTC`_ exists having a
   :ref:`DiagnosticMemoryDestinationPrimary<ARMetaClass_DiagnosticMemoryDestinationPrimary>` referenced by its
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.DiagnosticTroubleCodeProps.memoryDestination.

   (`RS_Diag_04150`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00056

      Verify
      1) the storage of UDS status bytes and event related data in primary memory over multiple power cycles using service interfaces (eg: $19 04).
      2) In case more event memories are supported, upon a clear request addressing primary memory, then only primary memory is cleared.

.. sw_req:: Availability of a user-defined event memory
   :id: SWS_DM_00057
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall support the `user-defined event memory`_ with the number
   :ref:`DiagnosticMemoryDestinationUserDefined<ARMetaClass_DiagnosticMemoryDestinationUserDefined>`.\
   `DiagnosticMemoryDestinationUserDefined.memoryId`_ if a `DTC`_ exists having a
   :ref:`DiagnosticMemoryDestinationUserDefined<ARMetaClass_DiagnosticMemoryDestinationUserDefined>` with that
   user-defined number referenced by its
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.DiagnosticTroubleCodeProps.memoryDestination.

   (`RS_Diag_04214`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00057

      Verify if
      1) the DM provides user defined event memory in case at least one DTC is having the use of user defined event memory configured

The size of the different `event memories`_ is configurable by the DM configuration parameters.

.. sw_req:: Configuration of the event memory size
   :id: SWS_DM_00920
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall provide `event memories`_ of a size according to the configuration parameter
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.maxNumberOfEventEntries`_, where each single event memory entry is to be understood as the
   complete data set that belongs to a `DTC`_, including counters, cycles, `snapshot record`_ and `extended data records`_.

   (`RS_Diag_04064`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00920

      <Verification criteria text>

If there are limitations to the event memory size, an overflow can occur as a consequence. Therefore the DM provides an
overflow indication in case the `event memory overflow`_ occurs and a `displacement`_ strategy.


`DTC`_ Introduction
"""""""""""""""""""

A diagnostic trouble code (\ `DTC`_\ ) defines a unique identifier mapped to a `diagnostic event`_ via
:ref:`DiagnosticEventToTroubleCodeUdsMapping<ARMetaClass_DiagnosticEventToTroubleCodeUdsMapping>`. The `DTC`_ is used
by diagnostics, including e.g. `UDS`_ communication with an external tester, to uniquely identify data within the
`event memory`_ database.

.. sw_req:: Set of supported DTC
   :id: SWS_DM_00060
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The existence of a :ref:`DiagnosticTroubleCodeUds<ARMetaClass_DiagnosticTroubleCodeUds>` indicates that the `DM`_ shall
   support this `DTC`_.

   (`RS_Diag_04201`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00060

      Verify if
      1) the DM supports a DTC , when the corresponding DiagnosticTroubleCodeUds exists

Note: Due to `DM`_ restrictions the 'DiagnosticTroubleCodeObd' and 'DiagnosticTroubleCodeJ1939' are not supported.


Format
""""""

The `DTC`_ itself is a 3 byte value, that could have different interpretations.

.. sw_req:: DTC interpretation format
   :id: SWS_DM_00058
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall use one internal `DTC`_ format interpretation that is defined in
   :ref:`DiagnosticMemoryDestinationPrimary<ARMetaClass_DiagnosticMemoryDestinationPrimary>`.\
   `DiagnosticMemoryDestinationPrimary.typeOfDtcSupported`_.

   (`RS_Diag_04157`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00058

      Verify if
      1) the DM uses one internal DTC format interpretation that is defined in DiagnosticCommonProps.DiagnosticCommonProps.typeOfDtcSupported.

Note: Refers to [TPS_DEXT_01008] in `DOC_TPS_2d_DiagnosticExtractTemplate`_.

.. sw_req:: Restriction on supported DTC format
   :id: SWS_DM_CONSTR_00059
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall support the following literals from interpreted
   :ref:`DiagnosticMemoryDestinationPrimary<ARMetaClass_DiagnosticMemoryDestinationPrimary>`.\
   `DiagnosticMemoryDestinationPrimary.typeOfDtcSupported`_ (see also [:need:`SWS_DM_00058`])

   - iso11992_4
   - iso14229_1
   - saeJ2012_da

   Further information about the format mapping is defined in [:need:`SWS_DM_00062`].

   The following literals are **not** supported by the `DM`_:

   - iso15031_6
   - saeJ1939_73

   (`RS_Diag_04201`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00059

      Verify if

      1) the DM supports the following literals from interpreted DiagnosticCommonProps.DiagnosticCommonProps.typeOfDtcSupported

      2) The following literals are not supported by the DM:

       iso11992_4

       saeJ2012_da

       iso15031_6

       saeJ1939_73


Groups
""""""

Besides the term `DTC`_, diagnostics uses `DTC group`_ to address a range of single `DTC`_. A `DTC group`_ is defined
by using a dedicated `DTC`_ value out of the range of valid `DTC`_ to identify the `group of DTCs`_.

A definition of valid `DTC group`_ is provided by ISO 14229-1 `DOC_ISO_2d_14229_2d_1_2d_2013`_ - Annex D.1. The `DTC
group`_ is used in diagnostic just as any other `DTC`_ value, the `DM`_ internally resolves the `DTC group`_ and
applies the requested operation to all `DTC`_ of that group. The most common `DTC group`_ is the group of all DTCs,
assigned to the `DTC`_ value 0xFFFFFF.

.. sw_req:: Definition of DTC groups
   :id: SWS_DM_00064
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The existence of a :ref:`DiagnosticTroubleCodeGroup<ARMetaClass_DiagnosticTroubleCodeGroup>` shall define the existence
   of the `DTC group`_ with the `DTC`_ identifier
   :ref:`DiagnosticTroubleCodeGroup<ARMetaClass_DiagnosticTroubleCodeGroup>`.\ `DiagnosticTroubleCodeGroup.groupNumber`_

   (`RS_Diag_04117`_, `RS_Diag_04115`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00064

      Verify if
      1) DM defines a DTC group with the DTC identifier DiagnosticTroubleCodeGroup.DiagnosticTroubleCodeGroup.groupNumber, when a DiagnosticTroubleCodeGroup exists

Note: Refers to [TPS_DEXT_03014] in `DOC_TPS_2d_DiagnosticExtractTemplate`_.

.. sw_req:: Always supported availability of the group of all DTCs
   :id: SWS_DM_00065
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall provide by default the `DTC group`_ 'GroupOfAllDTCs' assigned to the `DTC`_ group identifier 0xFFFFFF.
   This `DTC`_ group contains always all configured DTCs.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00065

      Verify if
      1) the DM provides by default the DTC group 'GroupOfAllDTCs' assigned to the DTC group identifier 0xFFFFFF.

      2) this DTC group (0xFFFFFF) contains always all configured DTCs

.. sw_req:: Restriction on the configuration of the DTC group GroupOfAllDTCs
   :id: SWS_DM_CONSTR_00082
   :status: rejected
   :reject_reason: constraint shall be checked by tooling, coverage cannot be verified at runtime
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall ignore any configuration of a
   :ref:`DiagnosticTroubleCodeGroup<ARMetaClass_DiagnosticTroubleCodeGroup>`.\ `DiagnosticTroubleCodeGroup.groupNumber`_
   with a value of 0xFFFFFF.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00082

      <Verification criteria text>

A configuration of the `DTC`_ group 0xFFFFFF via
:ref:`DiagnosticTroubleCodeGroup<ARMetaClass_DiagnosticTroubleCodeGroup>`.\ `DiagnosticTroubleCodeGroup.groupNumber`_
is not required. Within the `DM`_ basically all services and diagnostic requests having a `DTC`_ as input parameter
accept also `DTC group`_. As result of this, the operation is applied on all `DTC`_ of that `DTC group`_. To provide
the reader a clear understanding if the `DTC`_ also can be a `DTC group`_, it is explicitly mentioned in this
specification. In case a `DTC group`_ is also valid, the `DTC group`_ definition of this chapter applies.


Priority
""""""""

DTC priority is defined as a ranking based upon the level of importance. It is used to determine which entry may be
removed from the `event memory`_ in case the number of already stored events exceeds the maximum number of memory
entries (event memory is full) (\ `Event memory entry displacement`_\ ).

It is also used for `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`\ s connected to a
`DTC`_ `extended data record`_.

Each supported `DTC`_ has a priority assigned to it:
:ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\ `DiagnosticTroubleCodeProps.priority`_;

.. sw_req:: Priority values
   :id: SWS_DM_00916
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If a `DTC`_ has a priority value of 1 and `displacement`_ needs to be applied, the `DM`_ shall consider this as the
   highest priority. A higher value shall define a lower priority.

   (`RS_Diag_04118`_, `RS_Diag_04071`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00916

      <Verification criteria text>

.. sw_req:: Limits of priority values
   :id: SWS_DM_CONSTR_00961
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall only support :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.priority`_ values in the range of 1..255.

   (`RS_Diag_04118`_, `RS_Diag_04071`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00961

      <Verification criteria text>


UDS DTC Status
""""""""""""""


Status processing
"""""""""""""""""

The 'UDS DTC Status processing' is the `DM`_ ability to record and retain `UDS`_ status and associated interactions
with other SW parts.

Thus the 'UDS Status processing' is an essential part of the `DM`_ functionality and is the second processing step
after the `Event status`_ handling, as defined in `Event Status processing`_. The `DM`_ provides means to other SW
parts in order to control the `UDS DTC status bit`_.

.. sw_req:: DTC status processing
   :id: SWS_DM_00213
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_plugin_persistence

   The `DM`_ shall process the `UDS DTC status byte`_ harmonizing with the ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_
   standard.

   (`RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00213

      Verify if
      1) The DM processes the UDS DTC status byte harmonizing with the ISO 14229-1ISO_2d_14229_2d_1_2d_2013 standard

      2) Annex D of ISO 14229 spec is followed in storage of DTC Status bytes

ISO 14229-1 Annex D generally defines `UDS DTC status byte`_ handling and the corresponding triggerings for them. The
following requirements map interfaces and configuration parameters of the `DM`_ to generic `UDS DTC status bit`_
transition descriptions.

.. sw_req:: UDS DTC status bit transitions triggered by test results
   :id: SWS_DM_00883
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_plugin_persistence

   The `DM`_ shall process the `UDS DTC status byte`_ based on the `Event status`_ bits.

   (`RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00883

      Verify if

      1) the DM processes the UDS DTC status byte triggered by the test results reported via the ReportMonitorAction() of the corresponding ara::diag::monitor service interface

.. sw_req:: UDS DTC status bit transitions triggered by ClearDiagnosticInformation UDS service
   :id: SWS_DM_00217
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_plugin_persistence

   If the clearing of a `DTC`_ is triggered by the `UDS service`_ 0x14 *ClearDiagnosticInformation*, the `DM`_ shall
   process the `UDS DTC status byte`_ according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_.

   (`RS_Diag_04180`_, `RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00217

      Verify if
      1) the DM processes the UDS DTC status byte triggered by the clearing of a DTC using the 0x14 ClearDiagnosticInformation UDS service

.. sw_req:: UDS DTC status bit 'ara::diag::UdsDtcStatusBitType.kConfirmedDTC'
   :id: SWS_DM_00218
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_rb_diag_eventmanagement, SC_dia_vrteplugin_rbdiag_eventmanagement

   If the `UDS DTC status bit`_ "`ara::diag::UdsDtcStatusBitType.kTestFailedThisOperationCycle`_" is set
   :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`.\ `DiagnosticEvent.confirmationThreshold`_ number of times, the
   `DM`_ shall set the `UDS DTC status bit`_ '`ara::diag::UdsDtcStatusBitType.kConfirmedDTC`_' to 'TRUE'.

   (`RS_Diag_04136`_, `RS_Diag_04180`_, `RS_Diag_04157`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00218

      Verify if

      1) the DM confirms the status of the UDS DTC status byte by setting the kConfirmedDTC bit to TRUE, when the threshold determined by the corresponding DiagnosticEvent.DiagnosticEvent.eventFailureCycleCounterThreshold configuration parameter is reached.

If `Aging`_ is supported for a `DTC`_, the status is handled according to [:need:`SWS_DM_00243`].

If there is an indicator mapped to the `DTC`_, the "`ara::diag::UdsDtcStatusBitType.kWarningIndicatorRequested`_" bit
is handled as described in section `Indicators`_.

.. sw_req:: Behavior of not configured DiagnosticEvent.DiagnosticEvent.confirmationThreshold
   :id: SWS_DM_01037
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_rb_diag_eventmanagement, SC_dia_vrteplugin_rbdiag_eventmanagement

   If the optional parameter :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`.\
   `DiagnosticEvent.confirmationThreshold`_ is not configured, the `DM`_ shall use a default value of '1' for that
   parameter.

   (`RS_Diag_04067`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01037

      Verify if

      1) the DM is using the default value of 1 in case the confirmationThreshold is not configured

This means that a confirmedDTC is set to '1' along with a reported `ara::diag::MonitorAction.kFailed`_ monitor
:ref:`SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action<ARCppParam_SWS_DM_00543.ara::diag::Monitor::ReportMonitorAction.action>`
result.


UDS DTC Status change notifications
"""""""""""""""""""""""""""""""""""

.. sw_req:: Observability of the UDS DTC status byte
   :id: SWS_DM_01030
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_rb_diag_eventmanagement, SC_dia_vrteplugin_rbdiag_eventmanagement

   If an `AA`_ calls the function `SWS_DM_00666.ara::diag::DTCInformation::GetCurrentStatus`_\ (
   :ref:`SWS_DM_00666.ara::diag::DTCInformation::GetCurrentStatus.dtc<ARCppParam_SWS_DM_00666.ara::diag::DTCInformation::GetCurrentStatus.dtc>`\
   ), the `DM`_ shall provide the current status of the given
   :ref:`SWS_DM_00666.ara::diag::DTCInformation::GetCurrentStatus.dtc<ARCppParam_SWS_DM_00666.ara::diag::DTCInformation::GetCurrentStatus.dtc>`
   ID from within the corresponding `ara::diag::DTCInformation`_ instance.

   (`RS_Diag_04183`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01030

      Verify if
      1) the DM provides the current status of the DTC ID for a GetCurrentStatus call

.. sw_req:: Notification about UDS DTC status changes
   :id: SWS_DM_01031
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_rb_diag_eventmanagement, SC_dia_vrteplugin_rbdiag_eventmanagement

   If the `AA`_ has registered for a UDS `DTC`_ status change notification via the function
   `SWS_DM_00667.ara::diag::DTCInformation::SetDTCStatusChangedNotifier`_ of the corresponding
   `ara::diag::DTCInformation`_ instance, the `DM`_ shall call this notifier on any UDS `DTC`_ status change for every
   single `DTC`_ mapped to this fault memory.

   (`RS_Diag_04183`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01031

      Verify if
      1) the DM call a registered notifier callback for every UDS DTC ID status change


Indicators
""""""""""

Indicators can be associated with a particular :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`. Indicators or
'warning outputs' may consist of lamp(s), displayed text information or similar vendor specific expressions. There can
be various :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` per indicator and one
:ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` can have zero, one or more different indicators assigned.

The indicators are activated and deactivated based on the configured failure and healing cycles per Event.

.. sw_req:: Handling indicator status
   :id: SWS_DM_00221
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall handle the status of indicators assigned to `event`_ by the
   :ref:`DiagnosticConnectedIndicator<ARMetaClass_DiagnosticConnectedIndicator>` configuration item.

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00221

      <Verification criteria text>

.. sw_req:: Observability of indicator status
   :id: SWS_DM_00888
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall provide the status of an indicator via the function `SWS_DM_00744.ara::diag::Indicator::GetIndicator`_
   of the corresponding `ara::diag::Indicator`_ instance.

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00888

      <Verification criteria text>

Note that the status of an indicator is determined by all the status information votes provided by events assigned to
the corresponding indicator.

.. sw_req:: Handling of 'warningIndicatorRequested' bit
   :id: SWS_DM_00223
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall process the "`ara::diag::UdsDtcStatusBitType.kWarningIndicatorRequested`_" bit of `DTC`_ in accordance
   with the status vote for the assigned indicator. The "`ara::diag::UdsDtcStatusBitType.kWarningIndicatorRequested`_" bit
   shall be set in case the status gets confirmed and consequently the `event`_ shall vote positively for setting the
   connected indicators.

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00223

      <Verification criteria text>

For confirmation check [:need:`SWS_DM_00218`].

.. sw_req:: Handling of 'WIR' bit without connected indicators
   :id: SWS_DM_01032
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If there exists no :ref:`DiagnosticConnectedIndicator<ARMetaClass_DiagnosticConnectedIndicator>` configuration item for
   a :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` and therefore no indicators are assigned to an event and the
   status for this event gets confirmed, the `DM`_ shall always keep the `UDS DTC status bit`_
   "`ara::diag::UdsDtcStatusBitType.kWarningIndicatorRequested`_" at value '0'.

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01032

      <Verification criteria text>

The `DM`_ process the indicator healing based on the
:ref:`DiagnosticConnectedIndicator<ARMetaClass_DiagnosticConnectedIndicator>`.\
`DiagnosticConnectedIndicator.healingCycleCounterThreshold`_ configuration parameter of the corrsponding indicator
assigned to an event via :ref:`DiagnosticConnectedIndicator<ARMetaClass_DiagnosticConnectedIndicator>`.\
`DiagnosticConnectedIndicator.indicator`_.

.. sw_req:: Indicator healing
   :id: SWS_DM_00224
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the number of cycles (\ :ref:`DiagnosticConnectedIndicator<ARMetaClass_DiagnosticConnectedIndicator>`.\
   `DiagnosticConnectedIndicator.healingCycle`_\ ) in which the status was reported, but not failed, reaches the threshold
   and no user controlled WIR-bit request was set via the function `SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_\
   () for this event, the `DM`_ shall set the `UDS DTC status bit`_
   "`ara::diag::UdsDtcStatusBitType.kWarningIndicatorRequested`_" to 0 and the event shall vote negatively for the
   activation of the indicator.

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00224

      <Verification criteria text>


User controlled WarningIndicatorRequest-bit
"""""""""""""""""""""""""""""""""""""""""""

In some cases (e.g. controlling a failsafe reaction in an application) the WIR-bit (WarningIndicatorRequest-bit) of a
corresponding event in `DM`_ shall be set/reset by a dedicated "fail-safe `AA`_".

The "failsafe `AA`_" has to ensure a proper status of the WIR-bit (e.g. regarding to ISO- 14229-1[2] or manufacture
specific requirements).

The failsafe `AA`_ shall report the required WIR-status to `DM`_ (via the function
`SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_ of the corresponding `ara::diag::Event`_ instance) and has to
ensure that the current WIR-status of an event (in `DM`_\ ) fits to the current fail-safe-status in the application:

- `fail-safe reaction`_ active: WIR-bit shall be set to "1"
- `fail-safe reaction`_ not active: WIR-bit shall be set to "0"

The fail-safe `AA`_ has to report the status after every change of its fail-safe state.

Therefore the `DM`_ provides the function `SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_ to set or reset the
`UDS DTC status bit`_ "`ara::diag::UdsDtcStatusBitType.kWarningIndicatorRequested`_" of the related `DTC`_.

Each invocation of the function `SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_ of an `ara::diag::Event`_
instance updates the WIR-bit for the corresponding `DTC`_

Due to not storing the Status-Bit 7 ('warningIndicatorRequested' bit) on Shutdown, the fail-safe `AA`_ has to ensure
that the 'warningIndicatorRequest' bit of a DTC fits to the current failsafe status after initialization of the `DM`_.

Setting the WIR-bit of a DTC can be controlled via SetLatchedWIRStatus() OR by the DM internal WIR-bit handling.
(OR-Operation).

.. sw_req:: User controlled set of WIR-bit
   :id: SWS_DM_01033
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_ is called with parameter
   :ref:`SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus.status<ARCppParam_SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus.status>`
   = TRUE, the `DM`_ shall set the WIR-bit of the corresponding DTC to "1".

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01033

      <Verification criteria text>

.. sw_req:: User controlled reset of WIR-bit
   :id: SWS_DM_01034
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_ is called with parameter
   :ref:`SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus.status<ARCppParam_SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus.status>`
   = FALSE and the DM internal WIR-bit handling is also not requesting it, the `DM`_ shall reset the WIR-bit of the
   corresponding event to "0".

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01034

      <Verification criteria text>

.. sw_req:: User controlled WIR-bit handling and ControlDTCSetting
   :id: SWS_DM_01035
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If ControlDTCSetting is set to disabled according to [:need:`SWS_DM_00910`] and the function
   `SWS_DM_00652.ara::diag::Event::SetLatchedWIRStatus`_ is called, the DM shall not change the status of the WIR-bit and
   the function shall return `ara::diag::DiagErrc.kReportIgnored`_.

   (`RS_Diag_04204`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01035

      <Verification criteria text>


Destination
"""""""""""

Each `DTC`_ is stored in one of the supported `event memories`_ according to [:need:`SWS_DM_00056`] and
[:need:`SWS_DM_00057`].

.. sw_req:: Event memory destination of an DTC
   :id: SWS_DM_00083
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The existence of
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.DiagnosticTroubleCodeProps.memoryDestination
   shall assign all DTCs referencing this :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>` to the
   `event memory`_ referenced by
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.DiagnosticTroubleCodeProps.memoryDestination.

   (`RS_Diag_04150`_, `RS_Diag_04214`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00083

      Verify if
      1) the DM assigns all DTCs properly to the configured memoryDestination

.. sw_req:: Each DTC shall be assigned to an event memory destination
   :id: SWS_DM_CONSTR_00084
   :status: rejected
   :reject_reason: will be handled within the validation set of the diagnostic config tool
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall only support `DTC`_ with a configured
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.DiagnosticTroubleCodeProps.memoryDestination.

   (`RS_Diag_04150`_, `RS_Diag_04214`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00084

      <Verification criteria text>


`DTC`_ related data
"""""""""""""""""""

The following sections deal with the `DTC`_ related data, what includes the triggering and location of freeze frames
and extended data records to be stored to. Freeze frames consist of a set of `DID`_ and `extended data record`_ consist
of a set of data elements, which shall be stored in configuration dependent situations.

.. sw_req:: Persistent storage of event memory entries
   :id: SWS_DM_00148
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_plugin_persistence, SC_dia_vrteplugin_dem

   The `DM`_ shall be able to persistently store the status of all `DTC`_ and for
   `DiagnosticMemoryDestination.maxNumberOfEventEntries`_ per `event memory`_ the `DTC`_ related data:

   - snapshot data if configured (at least one corresponding
     :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\ `DiagnosticTroubleCodeProps.freezeFrame`_
     reference exists in the configuration)
   - extended data if configured (at least one corresponding
     :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
     `DiagnosticTroubleCodeProps.extendedDataRecord`_ reference exists in the configuration)

   (`RS_Diag_04211`_, `RS_Diag_04105`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00148

      Verify if
      1) the DM persistently store status of DTC and the DTC related data in case of snapshot data / extended data

      2)
      no snapshot data is persistently stored in case no corresponding DiagnosticTroubleCodeProps.freezeFrame reference exists in the configuration

      3)
      no extended data is persistently stored in case no corresponding DiagnosticTroubleCodeProps.extendedDataRecord reference exists in the configuration

.. sw_req:: Padding in case of failed data capturing
   :id: SWS_DM_00969
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If during data collection due to [:need:`SWS_DM_00895`] an external processor has an error of
   `ara::diag::DiagUdsNrcErrorDomain`_, the `DM`_ shall fill the missing data with the padding value 0xFF and trigger a
   Log and Trace message.

   (`RS_Diag_04205`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00969

      Verify if
      1) the DM fills missing data with the padding value 0xFF and trigger a Log and Trace message


Triggering for data storage
"""""""""""""""""""""""""""

.. sw_req:: Primary trigger for event memory entry storage
   :id: SWS_DM_00150
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Creating and storing memory entries (incl. collecting `DTC`_-related data) shall be triggered according to the
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.memoryEntryStorageTrigger`_ configuration parameter (see
   `DOC_TPS_2d_DiagnosticExtractTemplate`_\ ).

   (`RS_Diag_04211`_, `RS_Diag_04105`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00150

      Verify if
      1) the DM creates and stores memory entries based on the configured memoryEntryStorageTrigger

Note that for updating `snapshot record`_ and extended data information record specific configuration options are
available. For details check the following sections.


Storage of `snapshot record`_ data
""""""""""""""""""""""""""""""""""

.. sw_req:: snapshot record numeration
   :id: SWS_DM_00151
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   In case :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration`_ is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.calculated`_, the `DM`_ shall store freeze frames numbered
   consecutively starting with 1 in their chronological order. If the parameter is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.configured`_, the DM shall store the records based on the
   :ref:`DiagnosticFreezeFrame<ARMetaClass_DiagnosticFreezeFrame>`.\ `DiagnosticFreezeFrame.recordNumber`_ configuration
   parameters of the respective freeze frames.

   (`RS_Diag_04205`_, `RS_Diag_04189`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00151

      Verify if
      1) the DM interprets the configuration of DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration properly for the handling of snapshot record numeration

.. sw_req:: Number of snapshot record for a DTC
   :id: SWS_DM_00152
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   In case :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration`_ is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.calculated`_, the number of snapshot record the `DM`_ is able to store
   for a `DTC`_ shall be determined by the :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.maxNumberFreezeFrameRecords`_ configuration parameter. In case
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration`_ is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.configured`_, the number of `snapshot record`_\ s is determined by the
   number of :ref:`DiagnosticFreezeFrame<ARMetaClass_DiagnosticFreezeFrame>`\ s configured for a `DTC`_.

   (`RS_Diag_04205`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00152

      Verify if
      1) the DM interprets the configuration of DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration properly for the number of snapshot records per DTC

Note that different `snapshot record`_ represent different snapshots collected in different points in time.

.. sw_req:: Triggering for snapshot record storage (calculated)
   :id: SWS_DM_01084
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration`_ is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.calculated`_ and the `UDS DTC status bit`_ 'testFailed' has a
   transition from '0' to '1', the `DM`_ shall collect and store the `snapshot record`_.

   (`RS_Diag_04205`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01084

      Verify that

      1) the DM collect and store snapshot date only in case testFailed bit transits from 0 to 1 when DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated

.. sw_req:: Triggering for snapshot record storage (configured, without update)
   :id: SWS_DM_01085
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration`_ is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.configured`_,
   :ref:`DiagnosticFreezeFrame<ARMetaClass_DiagnosticFreezeFrame>`.\ `DiagnosticFreezeFrame.update`_ is set to 'False',
   the configured :ref:`DiagnosticFreezeFrame<ARMetaClass_DiagnosticFreezeFrame>`.\ `DiagnosticFreezeFrame.trigger`_ is
   fulfilled and the snapshot is not yet stored, the `DM`_ shall collect and store the `snapshot record`_.

   (`RS_Diag_04205`_, `RS_Diag_04127`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01085

      Verify that

      1) the DM collect and store snapshot date only in case the DiagnosticFreezeFrameTrigger is fulfilled and the snapshot is not yet stored when DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated and DiagnosticFreezeFrame.update is set to False

.. sw_req:: Triggering for snapshot record storage (configured, with update)
   :id: SWS_DM_01086
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration`_ is set to
   `DiagnosticTypeOfFreezeFrameRecordNumerationEnum.configured`_,
   :ref:`DiagnosticFreezeFrame<ARMetaClass_DiagnosticFreezeFrame>`.\ `DiagnosticFreezeFrame.update`_ is set to 'True' and
   the configured :ref:`DiagnosticFreezeFrame<ARMetaClass_DiagnosticFreezeFrame>`.\ `DiagnosticFreezeFrame.trigger`_ is
   fulfilled, the `DM`_ shall collect and store, respectively update the `snapshot record`_.

   (`RS_Diag_04205`_, `RS_Diag_04127`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01086

      Verify that

      1) the DM collect and store snapshot date only in case the DiagnosticFreezeFrameTrigger is fulfilled when DiagnosticMemoryDestination.typeOfFreezeFrameRecordNumeration is set to calculated and DiagnosticFreezeFrame.update is set to True

.. sw_req:: Snapshot record layout
   :id: SWS_DM_01087
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If any `snapshot record`_ storage trigger occures, the `DM`_ shall capture the data defined by
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.snapshotRecordContent`_. Each referenced
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` shall be captured via the
   :ref:`PortPrototype<ARMetaClass_PortPrototype>` configured for these `DID`_.

   (`RS_Diag_04205`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01087

      Verify if
      the DM minds the configuration of DiagnosticTroubleCodeProps.snapshotRecordContent for the order of DataIdenfier in the snapshot

.. sw_req:: Notification event upon snapshot record updates
   :id: SWS_DM_00894
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   After the `DM`_ has captured and stored a new `snapshot record`_ or overwritten an existing `snapshot record`_ with new
   data and there is a registered update notification via the function
   `SWS_DM_00668.ara::diag::DTCInformation::SetSnapshotRecordUpdatedNotifier`_, the `DM`_ shall call this notifier for
   each `snapshot record`_ update.

   (`RS_Diag_04148`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00894

      Verify if
      1) the DM calls the SetSnapshotRecordUpdatedNotifier() of the corresponding ara::diag::DTCInformation instance in case this is registered and a snapshot record is updated

In case of

- deletion (\ `Clearing DTC`_\ )
- aging (\ :ref:`Aging<sec_3a_aging>`\ )
- displacement (\ `Event memory entry displacement`_\ )

the `DM`_ doesn't trigger the notification calls for updates.


Storage of extended data
""""""""""""""""""""""""

This section describes the configuration of and the access to extended data for a `DTC`_.

.. sw_req:: Number of extended data for a DTC
   :id: SWS_DM_00154
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrte_flatcfg

   The `DM`_ shall store zero or one extended data for a `DTC`_. Extended data consists of `extended data record`_. If at
   least one :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.extendedDataRecord`_ is configured for the corresponding `DTC`_, the extended data shall be
   present in the event memory entry.

   (`RS_Diag_04206`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00154

      Verify if
      1) extended data is present for a DTC in case at least one DiagnosticTroubleCodeProps.extendedDataRecord is configured for that DTC

      2) no extended data is present for a DTC in case no DiagnosticTroubleCodeProps.extendedDataRecord is configured for that DTC

Note that contrary to `snapshot record`_, `extended data record`_ do not necessarily represent data collected in
different points in time. Extended data consists of a configurable number of `extended data record`_, which are all
collected when the respective memory entry is created in the event memory. The update mechanism of `extended data
record`_ is configurable.

An `extended data record`_ typically contains `DM`_ `internal`_ data information. This is represented as
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` referenced from
:ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`, where the
`DiagnosticProvidedDataMapping.dataProvider`_ defines the content of the `internal`_ data. Such data elements can only
be used within the scope of an `extended data record`_. The DEXT limits a use in other
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` such as from `snapshot record`_ or
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` from `DID`_.

.. sw_req:: Extended data record numeration
   :id: SWS_DM_00155
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrte_flatcfg

   Extended data record numbers shall always be determined by the configuration. The
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`.\
   `DiagnosticExtendedDataRecord.recordNumber`_ configuration parameter defines the record number for each `extended data
   record`_.

   (`RS_Diag_04206`_, `RS_Diag_04189`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00155

      Verify if
      1) the DM uses the DiagnosticExtendedDataRecord.recordNumber properly for the extended data record numeration

.. sw_req:: Triggering for extended data record storage and updates
   :id: SWS_DM_00895
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_udsservices, SC_dia_vrte_flatcfg

   The data collection and storage of the `extended data record`_ shall be triggered by the
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`.\
   `DiagnosticExtendedDataRecord.trigger`_. Updating extended data records after being first stored, shall be configurable
   with the :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`.\
   `DiagnosticExtendedDataRecord.update`_ configuration parameter. The data layout of `extended data record`_ is defined
   by the order of :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`.\
   `DiagnosticExtendedDataRecord.recordElement`_. Each :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`
   shall be captured in its order via the corresponding read function instance for Typed DataElement:
   `SWS_DM_00596.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDEPortInterface::Read`_.

   (`RS_Diag_04206`_, `RS_Diag_04127`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00895

      Verify if
      1) the DM handles the triggering of extended data storage properly according to the DiagnosticCommonProps.memoryEntryStorageTrigger configuration

      2) the DM minds the configuration of DiagnosticExtendedDataRecord.recordElement for the order of extended data

      3) the DM minds the configuration of
      DiagnosticExtendedDataRecord.update for the update handling of extended data records


Internal statistical data elements in `EDR`_
""""""""""""""""""""""""""""""""""""""""""""

The `DM`_ module provides the ability to map `internal data element`_, like e.g. aging counter, occurrence counter, ...
(see Table `tab_3a_internaldataelements`_ for the full list) to a specific `DiagnosticParameter.dataElement`_ contained
in a :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`.

If a `DM`_ - `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is mapped to an `extended data
record`_ by configuration, this information can be requested by the `UDS service`_ 0x19 ReadDTCInformation -
SubFunction 0x06 reportDTCExtendedDataRecordByDTCNumber (\ `SF 0x06 -- reportDTCExtDataRecordByDTCNumber`_\ ).

The `internal data element`_ with context "DEM" in Table `tab_3a_internaldataelements`_ are not additionally stored or
frozen in the `extended data record`_ when the event memory storage is triggered.

.. sw_req:: Generation and usage of internal DiagnosticDataElements
   :id: SWS_DM_00949
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If an `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` with context "DEM" gets used when the
   error memory is read out via diagnostic communication, the `DM`_ shall use the current value of that `internal data
   element`_ at the time when the error memory is read out.

   (`RS_Diag_04127`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00949

      Verify if
      1) the DM reads out the current value of internal data elements when the error memory is read out via diagnostic communication

.. sw_req:: Configuration of DTC priority as extended data record
   :id: SWS_DM_00950
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_PRIORITY`` , the `DM`_ shall set the value of this `internal data element`_ to the DTC priority assigned by
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\ `DiagnosticTroubleCodeProps.priority`_ for
   this `DTC`_.

   The length of this `internal data element`_ is one byte.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00950

      <Verification criteria text>

.. sw_req:: Configuration of Error Memory Overflow Indication as extended data record
   :id: SWS_DM_00921
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_OVFLIND`` , the `DM`_ shall set the value of this `internal data element`_ to the DM-internal value for `event
   memory overflow`_ to which the related `DTC`_ belongs to and map it:

   - "0" = False, in case no event memory overflow was detected.
   - "1" = True, in case an event memory overflow was detected.

   The length of this `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is one byte.

   (`RS_Diag_04093`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00921

      <Verification criteria text>

For more details, see also :ref:`Event memory overflow<subsec_3a_EventMemoryOverflow>`.

.. sw_req:: Configuration of DTC "current FDC" as extended data record
   :id: SWS_DM_00951
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_CURRENT_FDC`` , the `DM`_ shall report the internal value of the current Fault Detection Counter of the
   contextual `DTC`_ in the respective :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04190`_)

   .. verify:: Verify reporting of the FDC value into ExtendedDataRecord
      :id: VC_SWS_DM_00951

      Verify that the DM reports the internal value of fault detection counter into ExtendedDataRecord, when configured.

The value translation from the internal debouncing mechanisms to the FDC is defined in [:need:`SWS_DM_00017`] and
[:need:`SWS_DM_00030`].

.. sw_req:: Configuration of DTC "max. FDC since clear" as extended data record
   :id: SWS_DM_00952
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_MAX_FDC_SINCE_LAST_CLEAR`` , the `DM`_ shall report the internal value of the current maximum
   Fault Detection Counter since last clear of the contextual `DTC`_ in the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04068`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00952

      <Verification criteria text>

.. sw_req:: Configuration of DTC "max. FDC current cycle" as extended data record
   :id: SWS_DM_00953
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_MAX_FDC_DURING_CURRENT_CYCLE`` , the `DM`_ shall report the internal value of the current maximum
   Fault Detection Counter during the current operation cycle of the contextual `DTC`_ in the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04127`_, `RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00953

      <Verification criteria text>

.. sw_req:: Configuration of DTC "occurrence counter" as extended data record
   :id: SWS_DM_00954
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_OCCCTR`` , the `DM`_ shall report the internal value of the current occurrence counter of the contextual `DTC`_
   in the respective :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00954

      Verify if
      1) the DM reports the internal value of current occurence counter into ExtendedDataRecord, when configured

For Event occurrence see `Event occurrence`_.

.. sw_req:: Configuration of DTC "aging counter up/down" as extended data record
   :id: SWS_DM_00955
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_AGINGCTR_UPCNT``  or to ``DEM_AGINGCTR_DOWNCNT`` , the `DM`_ shall report the internal value of the current aging
   counter of the contextual `DTC`_ in the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` based on [:need:`SWS_DM_00956`] or
   [:need:`SWS_DM_00957`].

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00955

      Verify if
      1) the DM reports the internal value of aging counter into ExtendedDataRecord, when configured

For Aging see :ref:`Aging<sec_3a_aging>`.

.. sw_req:: Configuration of DTC "aging counter up" as extended data record
   :id: SWS_DM_00956
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ is set to ``DEM_AGINGCTR_UPCNT`` , the `DM`_ shall map the internal aging
   counter in such a way that a counting-up mode from '0' to the :ref:`DiagnosticAging<ARMetaClass_DiagnosticAging>`.\
   `DiagnosticAging.threshold`_ value is created according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_, Annex D.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00956

      Verify if
      1) the DM reports the internal value of Aging Up Counter into ExtendedDataRecord, when configured

.. sw_req:: Configuration of DTC "aging counter down" as extended data record
   :id: SWS_DM_00957
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ is set to ``DEM_AGINGCTR_DOWNCNT`` , the `DM`_ shall map the internal
   aging counter in such a way that a counting-down mode from the :ref:`DiagnosticAging<ARMetaClass_DiagnosticAging>`.\
   `DiagnosticAging.threshold`_ value to '0' is created.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00957

      Verify if
      1) the DM reports the internal value of Aging Down Counter into ExtendedDataRecord, when configured

.. sw_req:: Default value for DTC "aging counter up" if aging is not allowed
   :id: SWS_DM_00958
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the element :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.aging`_ does not exist and the configuration parameter
   :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_AGINGCTR_UPCNT`` , the `DM`_ shall set the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` value to '0'.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00958

      Verify if
      1) the DM reports the internal default value of Aging Up Counter to '0' into ExtendedDataRecord, when aging not configured

.. sw_req:: Default value for DTC "aging counter down" if aging is not allowed
   :id: SWS_DM_00959
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If the element :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.aging`_ does not exist and the configuration parameter
   :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_AGINGCTR_DOWNCNT`` , the `DM`_ shall set the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` value to
   :ref:`DiagnosticAging<ARMetaClass_DiagnosticAging>`.\ `DiagnosticAging.threshold`_ if configured or '255' otherwise.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00959

      Verify if
      1) the DM reports the internal default value of Aging Down Counter to '255' into ExtendedDataRecord, when aging not configured

.. sw_req:: No support for DEM_AGINGCTR_UPCNT_FIRST_ACTIVE
   :id: SWS_DM_CONSTR_00960
   :status: rejected
   :reject_reason: DEM_AGINGCTR_UPCNT_FIRST_ACTIVE is not given as supported DataProvider in the Table 7.9: Supported internal DiagnosticDataElements
   :safety_level: QM
   :securityrelevant: False

   "DEM_AGINGCTR_UPCNT_FIRST_ACTIVE" for the configuration parameter
   :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of a :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\
   `DiagnosticParameter.dataElement`_ shall not be supported by the `DM`_.

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00960

      Not relevant, requirement rejected

.. sw_req:: Configuration of a DTCs significance as extended data record
   :id: SWS_DM_00961
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_SIGNIFICANCE`` , the `DM`_ shall set the value of this `internal data element`_ to the DTCs significance assigned
   by :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\
   `DiagnosticTroubleCodeProps.significance`_ for this `DTC`_ and map it:

   - "0" = `DiagnosticSignificanceEnum.occurence`_.
   - "1" = `DiagnosticSignificanceEnum.fault`_.

   The length of this `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is one byte.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00961

      <Verification criteria text>

.. sw_req:: Configuration of a DTCs Failed Operation Cycles as extended data record
   :id: SWS_DM_00962
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_FAILED_CYCLES`` , the `DM`_ shall report the internal value of the current Failed Operation Cycles Counter of the
   contextual `DTC`_ in the respective :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00962

      Verify if
      1) the DM provides the internal value of the current failed operation cycle counter of the contextual DTC as extended data record

.. sw_req:: Configuration of a DTCs failed operation Cycles Since First Failed as extended data record
   :id: SWS_DM_00963
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_CYCLES_SINCE_FIRST_FAILED`` , the `DM`_ shall report the internal value of the current Operation Cycles Since
   First Failed Counter of the contextual `DTC`_ in the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00963

      Verify if
      1) the DM provides the internal value of the currenct operation cycle since first failed counter of the contextual DTC as extended data record

.. sw_req:: Configuration of a DTCs failed operation Cycles Since Last Failed as extended data record
   :id: SWS_DM_00964
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the configuration parameter :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
   `DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
   :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ is set to
   ``DEM_CYCLES_SINCE_LAST_FAILED`` , the `DM`_ shall report the internal value of the current Operation Cycles Since Last
   Failed Counter of the contextual `DTC`_ in the respective
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`'s
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   The length of this internal data element is one byte.

   (`RS_Diag_04190`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00964

      Verify if
      1) the DM provides the internal value of the currenct operation cycle since last failed counter of the contextual DTC as extended data record


Clearing `DTC`_
"""""""""""""""

Clearing a `DTC`_ or a `DTC group`_ is the ability of the `DM`_ to reset the `UDS DTC status byte`_ of each DTC and
deleting `DTC`_ assigned `snapshot record`_, `extended data record`_ and further `DTC`_-related data.

.. sw_req:: Clearing a DTC group
   :id: SWS_DM_00116
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   When the `DM`_ is about to clear a `DTC group`_ it shall apply the same clear operation process as for a single `DTC`_
   on all the `DTC`_ of the `DTC group`_ which is cleared.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00116

      Verify if
      1) the DM applies the same clear operation process as for a single DTC on all the DTCs of the DTC group which is cleared, when it is about to clear a DTC group

.. sw_req:: Clearing a DTC
   :id: SWS_DM_00117
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   When the `DM`_ is about to clear a `DTC`_ it shall reset the event and `UDS DTC status byte`_ and clear the `snapshot
   record`_ and `extended data record`_ stored for this `DTC`_ and its `DTC`_-related data.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00117

      Verify if
      1) the DM resets the event and UDS DTC status bytes and clears the snapshot records and extended data records stored for a DTC, when it is about to clear the DTC


Locking of the `DTC`_ clearing process by a client
""""""""""""""""""""""""""""""""""""""""""""""""""

The `DM`_ supports more than one `Diagnostic Client`_ as described in section `Parallel Client Handling`_. All
configured clients can simultaneously send a ClearDTC diagnostic request. This chapter describes the `DM`_ behavior in
this situations.

.. sw_req:: Parallel clearing DTCs in different DiagnosticMemoryDestination
   :id: SWS_DM_00144
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall support parallel clearing of DTCs if the target of the clear `DTC`_ operation is a different
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00144

      Verify if
      1) if parallel clearing of DTC is supported for different DiagnosticMemoryDestination

.. sw_req:: Allow only one simultaneous clear DTC operation for one DiagnosticMemoryDestination
   :id: SWS_DM_00145
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If a `Diagnostic Client`_ is clearing the DTCs of a
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>` the `DM`_ shall lock the clear `DTC`_
   operation for all other clients requesting to clear the DTCs of the same
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00145

      Verify if
      1) one diagnostic client is clearing DTCs of one DiagnosticMemoryDestination, that this DiagnosticMemoryDestination is locked for other diagnostic clients

.. sw_req:: Unlock clear DTC operation for one DiagnosticMemoryDestination
   :id: SWS_DM_00146
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   After the `DM`_ has finished the clear `DTC`_ operation, it shall unlock the clear `DTC`_ operation for this
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00146

      Verify if
      1) the clear operation is finished the DiagnosticMemoryDestination, is unlocked for other diagnostic client access

.. sw_req:: Behavior while trying to clear DTCs on a locked DiagnosticMemoryDestination
   :id: SWS_DM_00147
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is requested to clear DTCs of a
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>` and the `DM`_ has locked this
   :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>` for clearing DTCs according to
   [:need:`SWS_DM_00144`], the `DM`_ shall refuse the second clear `DTC`_ operation and shall return a NRC 0x22
   (ConditionsNotCorrect).

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00147

      Verify if
      1) a negative response NRC 0x22 is given in case the DiagnosticMemoryDestination is locked and other diagnostic client tries to clear


ClearConditions
"""""""""""""""

In certain situations it is desirable to avoid that a `DTC`_ is cleared from the `event memory`_.
:ref:`DiagnosticClearCondition<ARMetaClass_DiagnosticClearCondition>`\ s are mapped to `DTC`_\ s by
:ref:`DiagnosticTroubleCodeUdsToClearConditionGroupMapping<ARMetaClass_DiagnosticTroubleCodeUdsToClearConditionGroupMapping>`\
s.

.. sw_req:: Handling of DiagnosticClearConditions
   :id: SWS_DM_00896
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If any of the clear conditions mapped to the `DTC`_ to be cleared are not fulfilled by a call of the function
   `SWS_DM_00715.ara::diag::Condition::SetCondition`_ with the value `ara::diag::ConditionType.kConditionFalse`_, the
   clear is forbidden. Otherwise (all of the clear conditions mapped to the `DTC`_ are fulfilled) the clear is allowed.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00896

      Verify if
      1) the clear is not processed in case one of the clear conditions mapped to the DTC is not fulfilled (kConditionFalse given within ara::diag::Condition call)
      2) the clear is processed in case all of the clear conditions mapped to the DTC are fulfilled

The effect of a forbidden clear `DTC`_ operation is described in the requirements below:

.. sw_req:: Block clearing of UDS DTC status byte during a clear DTC operation
   :id: SWS_DM_00123
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is requested to clear a `DTC`_ with a forbidden clear according to [:need:`SWS_DM_00896`] and a
   :ref:`DiagnosticEventToTroubleCodeUdsMapping<ARMetaClass_DiagnosticEventToTroubleCodeUdsMapping>` exists with a mapping
   from this `DTC`_ to an `event`_ and the `event`_ has :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`.\
   `DiagnosticEvent.clearEventAllowedBehavior`_ set to `DiagnosticClearEventAllowedBehaviorEnum.noStatusByteChange`_, the
   `DM`_ shall not change the `UDS DTC status byte`_.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00123

      Verify if
      1) the DM not change the UDS DTC status byte in case a clear condition is set and the mapped event is having DiagnosticEvent.clearEventBehavior set to noStatusByteChange

.. sw_req:: Limited clearing of UDS DTC status byte during a clear DTC operation
   :id: SWS_DM_00124
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is requested to clear a `DTC`_ with a forbidden clear according to [:need:`SWS_DM_00896`] and a
   :ref:`DiagnosticEventToTroubleCodeUdsMapping<ARMetaClass_DiagnosticEventToTroubleCodeUdsMapping>` exists with a mapping
   from this `DTC`_ to an `event`_ and the `event`_ has :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>`.\
   `DiagnosticEvent.clearEventAllowedBehavior`_ set to
   `DiagnosticClearEventAllowedBehaviorEnum.onlyThisCycleAndReadiness`_, the `DM`_ shall set the following `UDS DTC status
   bit`_:

   - Bit 1 TestFailedThisOperationCycle to '0'
   - Bit 4 TestNotCompletedSinceLastClear to '1'
   - Bit 5 TestFailedSinceLastClear to '0'
   - Bit 6 TestNotCompletedThisOperationCycle to '1'

   and leave all other bits unchanged.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00124

      Verify if
      1) the DM changes UDS DTC status bits 1, 4, 5 and 6 in case a clear condition is set and the mapped event is having DiagnosticEvent.clearEventBehavior set to onlyThisCycleAndReadiness

.. sw_req:: Forbidden clearing of snapshot record and extended data record
   :id: SWS_DM_00121
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ is requested to clear a `DTC`_ with a forbidden clear according to [:need:`SWS_DM_00896`] the `DM`_ shall
   leave all `snapshot record`_ and `extended data record`_ for this `DTC`_ unchanged.

   (`RS_Diag_04117`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00121

      Verify if
      1) the DM leaves all snapshot records and extended data records unchanged in case a clear condition is set


`DTC`_ clearing triggered by application
""""""""""""""""""""""""""""""""""""""""

Besides the UDS request ClearDiagnosticInformation according to section `Clearing user-defined fault memory`_ the `DM`_
supports the use case that the fault memory is cleared by an application call. One of the use cases is clearing of
`user-defined event memory`_. This could be realized using a dedicated diagnostic routine service, whose application is
in charge of the clearing process.

.. sw_req:: Common semantic behavior for ClearDTC triggered via diagnostics or application
   :id: SWS_DM_00262
   :status: rejected
   :reject_reason: This requirement will be removed in AR22-11 (Refer Jira: https://jira.autosar.org/browse/AR-95012 )
   :safety_level: QM
   :securityrelevant: False

   The clear `DTC`_ operation itself is semantically identical, independent if triggered via diagnostic service or
   application method call. All requirements for clear `DTC`_ apply in either case.

   (`RS_Diag_04194`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00262

      Not relevant, requirement rejected.

.. sw_req:: Usage of ClearDTC Interface
   :id: SWS_DM_00897
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00671.ara::diag::DTCInformation::Clear`_ is called, the `DM`_ shall clear the `DTC`_ or `DTC
   group`_ provided in the functions parameter
   :ref:`SWS_DM_00671.ara::diag::DTCInformation::Clear.DTCGroup<ARCppParam_SWS_DM_00671.ara::diag::DTCInformation::Clear.DTCGroup>`.
   The clear `DTC`_ shall clear the fault memory associated to the instance of the `ara::diag::DTCInformation`_ class only.

   (`RS_Diag_04194`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00897

      Verify if

      1) the DM clears the DTC or DTC group provided in the parameter DiagnosticMemory.Clear.DTC, when the method DiagnosticMemory.Clear of the DiagnosticMemory interface is called.

      2) the clear DTC clears the fault memory associated to the instance of the clearDTC interface only

.. sw_req:: ClearDTC call on invalid DTC or DTC group
   :id: SWS_DM_00898
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00671.ara::diag::DTCInformation::Clear`_ is called and the functions parameter
   :ref:`SWS_DM_00671.ara::diag::DTCInformation::Clear.DTCGroup<ARCppParam_SWS_DM_00671.ara::diag::DTCInformation::Clear.DTCGroup>`
   has no matching configured `DTC group`_ according to [:need:`SWS_DM_00064`] or has no matching configured `DTC`_ by
   :ref:`DiagnosticTroubleCodeUds<ARMetaClass_DiagnosticTroubleCodeUds>`.\ `DiagnosticTroubleCodeUds.udsDtcValue`_, the
   `DM`_ shall trigger the error `ara::diag::DiagErrc.kWrongDtc`_ for that function call and the `DM`_ shall return
   without any further action.

   (`RS_Diag_04194`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00898

      Verify if

      1) the DM triggers the error WRONG_DTC for method call,
      when the method DiagnosticMemory.Clear of the DiagnosticMemory interface is called and the parameter DiagnosticMemory.Clear.DTC has no matching configured DTC group according to or configured DTC by DiagnosticTroubleCodeUds.DiagnosticTroubleCodeUds.udsDtcValue,

.. sw_req:: ClearDTC called while another clear operation is in progress
   :id: SWS_DM_00899
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00671.ara::diag::DTCInformation::Clear`_ is called and another clear `DTC`_ operation is
   currently in progress, the `DM`_ shall trigger the error `ara::diag::DiagErrc.kBusy`_.

   (`RS_Diag_04194`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00899

      Verify if

      1) the DM triggers the error BUSY,
      when the method DiagnosticMemory.Clear of the DiagnosticMemory interface is called and another clear DTC operation is currently in progress

.. sw_req:: ClearDTC processing in case of memory errors
   :id: SWS_DM_00900
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_ukernel, SC_dia_coreplugin_dem_base, SC_dia_vrteplugin_rbdiag_eventmanagement, SC_rb_diag_eventmanagement

   If the function `SWS_DM_00671.ara::diag::DTCInformation::Clear`_ is called and the `DM`_ receives physical memory
   errors upon its access to the `Non-volatile Memory`_ and thus cannot guarantee that the clear operation was done
   successfully, the `DM`_ shall trigger the error `ara::diag::DiagErrc.kMemoryError`_.

   (`RS_Diag_04194`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00900

      Verify if
      1) the DM triggers the error MEMORY_ERROR, when the method DiagnosticMemory.Clear of the DiagnosticMemory interface is called and the DM detects physical memory errors and thus cannot guarantee that the clear operation was done successfully,

.. sw_req:: Possible failure of ClearDTC
   :id: SWS_DM_00901
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00671.ara::diag::DTCInformation::Clear`_ is called and the clear operation fails due to the
   reasons according to [:need:`SWS_DM_00122`], the `DM`_ shall trigger the error `ara::diag::DiagErrc.kFailed`_.

   (`RS_Diag_04194`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00901

      Verify if

      1) the DM triggers the error FAILED , when the method DiagnosticMemory.Clear of the DiagnosticMemory interface is called and the clear operation fails


.. _sec_3a_aging:

`Aging`_
""""""""

A stored `DTC`_ can age in terms of reaching a threshold value of passed `operation cycle`_, specified by the vendor,
where no failed tests have been reported by a monitoring application. The amount of `operation cycle`_, where these
non-failed reports occur is called the `Aging`_ counter. After the threshold is reached, the `DTC`_ is cleared from the
`event memory`_.

.. sw_req:: Aging
   :id: SWS_DM_00237
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall only support `Aging`_ for `DTC`_, if the corresponding configuration parameter
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>`.\ `DiagnosticTroubleCodeProps.aging`_ exists.

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00237

      Verify if
      1) the DM only support aging in case the DiagnosticTroubleCodeProps.agingAllowed is set

.. sw_req:: Aging and healing
   :id: SWS_DM_00238
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an indicator is configured for the corresponding `event`_, the process of `Aging`_ (counting of `Aging`_ counter)
   shall be started only after the healing (according to [:need:`SWS_DM_00224`]) is completed ('warningIndicatorRequested'
   bit is set to 0).

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00238

      Verify if
      1) the DM only starts the process of aging in case healing is completed

.. sw_req:: Aging counter
   :id: SWS_DM_00239
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall support an `Aging`_ counter for each `event memory`_ entry.

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00239

      Verify if
      1) the DM supports an aging counter for each event memory entry

Note that this counter shall be available as internal data element of extended data records.

The implementation of the internal aging counter mechanism is independent from the configuration parameter
:ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`.\
`DiagnosticProvidedDataMapping.dataProvider`_ of the corresponding
:ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>`.\ `DiagnosticParameter.dataElement`_ set to
``DEM_AGINGCTR_UPCNT``  or to ``DEM_AGINGCTR_DOWNCNT`` . Only for reading the internal data element, a mapping as
defined in [:need:`SWS_DM_00956`] and [:need:`SWS_DM_00957`] is applied.

.. sw_req:: Processing the Aging counter
   :id: SWS_DM_00240
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `DM`_ shall only allow processing the `Aging`_ counter if the related `DTC`_ is stored in the `event memory`_, the
   status is qualified as passed ('testFailed' bit is set to 0) and healing, according to [:need:`SWS_DM_00238`], is
   fulfilled.

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00240

      Verify if
      1) the DM only process the aging counter if the related DTC is stored in the event memory, the status is set to passed and healing is fulfilled.

.. sw_req:: Aging cycle and threshold
   :id: SWS_DM_00241
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   The `Aging`_ shall be calculated based on the referred DiagnosticOperationCycle via the reference
   :ref:`DiagnosticAging<ARMetaClass_DiagnosticAging>`.\ `DiagnosticAging.agingCycle`_. The
   :ref:`DiagnosticAging<ARMetaClass_DiagnosticAging>`.\ `DiagnosticAging.threshold`_ defines the number of `Aging`_
   cycles until `Aging`_. If
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.DiagnosticCommonProps.agingRequiresTestedCycle is set,
   the cycle shall only be considered in which the status was reported but not failed
   ('testNotCompletedThisOperationCycle' bit and 'testFailedThisOperationCycle' bit are set to 0). If the threshold is
   reached, the event memory entry shall be deleted (aged) from the `event memory`_ including the snapshot records and
   extended data records belonging to that aged `DTC`_.

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00241

      Verify if
      1) the DM handles the operationcycle and the threshold for deleting the event memory entry properly

.. sw_req:: Aging-related UDS DTC status byte processing
   :id: SWS_DM_00243
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   As a consequence of `Aging`_, the `DM`_ shall set the following `UDS DTC status bit`_ to 0:

   - 'confirmedDTC' unconditionally
   - 'testFailedSinceLastClear' conditionally, if DiagnosticCommonProps.statusBitHandlingTestFailedSinceLastClear is set to
     `DiagnosticStatusBitHandlingTestFailedSinceLastClearEnum.statusBitAgingAndDisplacement`_

   (`RS_Diag_04140`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00243

      Verify if
      1) the DM re-sets in case of aging the UDS DTC status bits confirmedDTC / testFailedSincleLastClear properly

.. sw_req:: Re-occurrence after Aging
   :id: SWS_DM_00242
   :status: rejected
   :reject_reason: change to explanatory text in AR R23-11 with JIRA https://jira.autosar.org/browse/AR-95014
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall treat the re-occurrence of previously aged events like new events, since they were previously deleted
   from the event memory by `Aging`_. This corresponds to all `DTC`_-related data (i.e. counters, thresholds, etc.) being
   reset to their initial values.

   (`RS_Diag_04133`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00242

      Not relevant, requirement rejected.


NumberOfStoredEntries
"""""""""""""""""""""

.. sw_req:: NumberOfStoredEntries
   :id: SWS_DM_00902
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   If the function `SWS_DM_00669.ara::diag::DTCInformation::GetNumberOfStoredEntries`_ is called, the `DM`_ shall return
   the number of event memory entries (DTCs) currently stored in this `event memory`_. An update notification shall be
   sent to the function registered via `SWS_DM_00670.ara::diag::DTCInformation::SetNumberOfStoredEntriesNotifier`_
   whenever the value of NumberOfStoredEntries has changed.

   (`RS_Diag_04109`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00902

      Verify if
      1) the DM provides the number of event memory entries currently stored in the callback GetNumberOfStoredEntries


Active / Passive Status of Events
"""""""""""""""""""""""""""""""""

If an `event`_ gets qualified as failed, it becomes "``active`` ". If the event gets qualified as passed, it becomes
"``passive`` ". This status can be derived from the `UDS DTC status byte`_. As the behavior for the `UDS DTC status
bit`_ 0 / 'TestFailed' is configurable whether it is persistently stored or not (see
:ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.DiagnosticCommonProps.statusBitStorageTestFailed), also
the meaning of "``active`` " / "``passive`` " is influenced:

- If the 'TestFailed' bit is stored non-volatile, "``event active`` " equals to '``TestFailed = 1`` ' and "``event
  passive`` " equals to '``TestFailed = 0`` '.
- If the 'TestFailed' bit is only stored volatile, additionally the information, if the event was already tested/
  reported this power cycle, is required. As long, as this information is not present, the "``active`` /``passive`` "
  status is "``undefined`` ".


.. _subsec_3a_EventMemoryOverflow:

Event memory overflow
"""""""""""""""""""""

An `event memory`_ is considered to be full in case that already
<:ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
`DiagnosticMemoryDestination.maxNumberOfEventEntries`_> are stored in this `event memory`_. If in this situation a new
`event`_ needs to be stored in this `event memory`_, an `event memory overflow`_ occurs and error information got lost.

An `event memory overflow`_ can happen to `primary event memory`_ and `user-defined event memories`_.

.. sw_req:: Persistent storage for event memory overflow information
   :id: SWS_DM_00922
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ module shall store and provide the `event memory overflow`_ information persistently for each of the
   configured `event memories`_ separately.

   (`RS_Diag_04093`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00922

      <Verification criteria text>

.. sw_req:: Event memory overflow set condition
   :id: SWS_DM_00923
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If there exists already <`DiagnosticMemoryDestination.maxNumberOfEventEntries`_> in one of the configured DM `event
   memories`_ and there is an attempt to store an additional entry to this `event memory`_, the `DM`_ module shall from
   then on return ``true``  on calling the function `SWS_DM_00919.ara::diag::DTCInformation::GetEventMemoryOverflow`_ for
   this event memory instance of `ara::diag::DTCInformation`_.

   (`RS_Diag_04093`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00923

      <Verification criteria text>

This overflow indication can be used to trigger further internal behavior of the `DM`_ module (e.g. `displacement`_
strategy). Furthermore, it can be used for additional fault analysis in workshops in case this overflow information is
used in a DTC `extended data record`_.

.. sw_req:: Event memory overflow reset condition
   :id: SWS_DM_00924
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If there never happened an `event memory overflow`_ before (compare to [:need:`SWS_DM_00923`]) or if the clear of all
   `DTC`_ was executed for a specific `event memory`_, the `DM`_ shall from then on return ``false``  on calling the
   function `SWS_DM_00919.ara::diag::DTCInformation::GetEventMemoryOverflow`_ for this `event memory`_ instance.

   (`RS_Diag_04093`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00924

      <Verification criteria text>

In case of `aging`_ and deleting single `DTC`_, the overflow indication of the `event memory`_ is not reset.

.. sw_req:: Event memory overflow notifier on occurence
   :id: SWS_DM_00925
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If there exists already <`DiagnosticMemoryDestination.maxNumberOfEventEntries`_> in one of the configured DM `event
   memories`_ and there is an attempt to store an additional entry to this `event memory`_, the `DM`_ shall each time call
   the corresponding overflow notification function for that `event memory`_, which was registered via the function
   `SWS_DM_00918.ara::diag::DTCInformation::SetEventMemoryOverflowNotifier`_ for this `event memory`_ instance of
   `ara::diag::DTCInformation`_, with the parameter value set to ``true`` .

   (`RS_Diag_04093`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00925

      <Verification criteria text>

.. sw_req:: Event memory overflow notifier on clear
   :id: SWS_DM_00926
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an `event memory overflow`_ has occurred, as specified in [:need:`SWS_DM_00923`]), for a particular `event memory`_,
   the `DM`_ shall, after the next execution of clear all DTCs for that particular `event memory`_, call the corresponding
   overflow notification function for that `event memory`_, which was registered via the function
   `SWS_DM_00918.ara::diag::DTCInformation::SetEventMemoryOverflowNotifier`_ for this `event memory`_ instance, with the
   parameter value set to ``false`` .

   (`RS_Diag_04093`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00926

      <Verification criteria text>


Event memory entry displacement
"""""""""""""""""""""""""""""""

`Displacement`_ is applied in case the `event memory`_ has already reached the maximum allowed number of stored entries
and a further new event memory entry shall be stored.

In this case the decision between

- displacing an already earlier stored event memory entry

or

- discarding the new reported event

needs to be taken.

`Displacement`_ means, that the least significant, already existing event memory entry is replaced by a new reported
and more significant `event`_, which needs to be stored. During `displacement`_, the least significant entry gets lost.

If there is no maximum allowed number of entries for a specific `event memory`_ or if the maximum allowed number is
configured to cover all possible `event`_, no `displacement`_ will occur.

In the following, the expression "overflow situation" is used for the condition that the `event memory`_ was already
full, i.e. <`DiagnosticMemoryDestination.maxNumberOfEventEntries`_> were already stored in that `event memory`_ and now
a new entry needs to be added to that `event memory`_.

.. sw_req:: Disabled displacement
   :id: SWS_DM_00927
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.eventDisplacementStrategy`_ selects `DiagnosticEventDisplacementStrategyEnum.none`_ and an
   `event memory overflow`_ situation occurred in that particular `event memory`_, the `DM`_ shall discard the new
   reported `event`_.

   (`RS_Diag_04118`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00927

      <Verification criteria text>

.. sw_req:: Priority and occurrence based displacement
   :id: SWS_DM_00928
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.eventDisplacementStrategy`_ selects `DiagnosticEventDisplacementStrategyEnum.prioOcc`_ and
   an `event memory overflow`_ situation occurred in that particular `event memory`_, the `DM`_ shall

   - **step 1**: search through that `event memory`_ for entries that

     - have the lowest priority value in that `event memory`_ AND
     - have a lower priority than the new entry.

   - **step 2**: Out of that list the `DM`_ shall select the chronologically oldest occurred memory entry for the
     `displacement`_.

   (`RS_Diag_04118`_, `RS_Diag_04105`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00928

      <Verification criteria text>

For strategy `DiagnosticEventDisplacementStrategyEnum.prioOcc`_ there is no `displacement`_ for equal or higher
priority event memory entries. The `UDS DTC status bit`_ are also not considered.

.. sw_req:: Displacement strategy "full"
   :id: SWS_DM_00929
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If :ref:`DiagnosticMemoryDestination<ARMetaClass_DiagnosticMemoryDestination>`.\
   `DiagnosticMemoryDestination.eventDisplacementStrategy`_ selects `DiagnosticEventDisplacementStrategyEnum.full`_ and an
   `event memory overflow`_ situation occurred in that particular `event memory`_, the `DM`_ module shall perform the
   following selection sequence by combination of the different displacement criteria, listed by their descending
   importance:

   - **1) Priority** (compare [:need:`SWS_DM_00916`]): search through that `event memory`_ for entries that have the lowest
     priority value in that `event memory`_.
   - **2) Active / Passive Status**: out of the above filtered selection from 1): search for events in the following order:

     - **a.)**: If the lowest priority in the `event memory`_ is less than the priority of the new event:

       - **i.)**: In the first place, the `DM`_ shall select Passive events .
       - **ii.)**: In case no Passive events are available, the `DM`_ shall select all events from the above filtered criteria
         (independent from the `UDS DTC status bit`_\ ).

     - **b.)**: If the lowest priority in the `event memory`_ is equal to the priority of the new event:

       - **i.)**: In the first place, the `DM`_ shall select Passive events.
       - **ii.)**: In case no Passive events are available, the `DM`_ shall select events with `UDS DTC status bit`_
         "TestNotCompletedThisOperationCycle" is set.


   - **3) Oldest entry**: If the selection from the above criteria results in one or more event entries, the `DM`_ shall
     select the chronologically oldest occurred event memory entry for the displacement operation.

   (`RS_Diag_04118`_, `RS_Diag_04105`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00929

      <Verification criteria text>

Details about Active / Passive Status are specified in `Active / Passive Status of Events`_

For strategy `DiagnosticEventDisplacementStrategyEnum.full`_ there is no `displacement`_ for active
(testCompletedThisOperationCycle) event memory entries with equal priority or for higher priority event memory entries.

.. _`Combined displacement criteria processing`:

.. figure:: img/DM_EventMemoryDisplacement.png

   Combined displacement criteria processing

.. sw_req:: Displacement operation
   :id: SWS_DM_00930
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an event memory entry for displacement is identified as specified in [:need:`SWS_DM_00928`] or
   [:need:`SWS_DM_00929`], the `DM`_ module shall remove this old event memory entry from the `event memory`_ and add the
   new reported event to the memory.

   (`RS_Diag_04118`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00930

      <Verification criteria text>

.. sw_req:: UDS DTC status bit 3 / 'ConfirmedDTC' after displacement
   :id: SWS_DM_00932
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an event memory entry was removed during displacement AND the configuration parameter
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\ `DiagnosticCommonProps.resetConfirmedBitOnOverflow`_
   is set to "``true`` ", the `DM`_ module shall reset the `UDS DTC status bit`_ 3 / 'ConfirmedDTC' to '0'.

   (`RS_Diag_04067`_, `RS_Diag_04118`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00932

      <Verification criteria text>

.. sw_req:: UDS DTC status bit 5 / 'testFailedSinceLastClear' after displacement
   :id: SWS_DM_00933
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an event memory entry was removed during displacement AND the configuration parameter
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.DiagnosticCommonProps.statusBitHandlingTestFailedSinceLastClear
   is set to `DiagnosticStatusBitHandlingTestFailedSinceLastClearEnum.statusBitAgingAndDisplacement`_ AND
   :ref:`DiagnosticCommonProps<ARMetaClass_DiagnosticCommonProps>`.\ `DiagnosticCommonProps.resetConfirmedBitOnOverflow`_
   is set to "``true`` ", the `DM`_ shall reset the `UDS DTC status bit`_ 5 / 'testFailedSinceLastClear' to '0'.

   (`RS_Diag_04067`_, `RS_Diag_04118`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00933

      <Verification criteria text>

.. sw_req:: Condition for discarding the new event
   :id: SWS_DM_00934
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If an overflow situation occurred and no event memory entry for displacement was identified as specified in
   [:need:`SWS_DM_00928`] and [:need:`SWS_DM_00929`], the `DM`_ module shall discard the storage request for the new
   reported `event`_.

   (`RS_Diag_04118`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00934

      <Verification criteria text>


Reporting order of event memory entries
"""""""""""""""""""""""""""""""""""""""

.. sw_req:: Conditions of status based reporting order
   :id: SWS_DM_00981
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   Upon requests of the following sub-functions from `UDS`_ service ID 0x19 as shown in
   table `ReadDTCInfo_SubFunctions_ChronoOrder`_ , the `DM`_ module shall report `DTC`_ in the chronological order of the
   event storage (compare `DiagnosticMemoryDestination.memoryEntryStorageTrigger`_\ ), if:

   - the *DTCStatusMask* parameter in the `UDS`_ request message has the `UDS DTC status bit`_ 'pending DTC' or 'confirmed
     DTC' bit or both bits set and
   - all other `UDS DTC status bit`_ of the *DTCStatusMask* parameter in the `UDS`_ request message are set to false and
   - `DiagnosticCommonProps.resetConfirmedBitOnOverflow`_ is set to true.

   (`RS_Diag_04195`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00981

      <Verification criteria text>


.. _ReadDTCInfo_SubFunctions_ChronoOrder:

   +----------+--------------------------------------------------------------------+
   | **SSID** | **Name**                                                           |
   +----------+--------------------------------------------------------------------+
   | 0x02     | reportDTCByStatusMask(DTCStatusMask)                               |
   +----------+--------------------------------------------------------------------+
   | 0x17     | reportUserDefMemoryDTCByStatusMask(DTCStatusMask, MemorySelection) |
   +----------+--------------------------------------------------------------------+

.. sw_req:: Reporting order direction
   :id: SWS_DM_00982
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ module is requested to report in chronological order as specified in [:need:`SWS_DM_00981`], the most
   recent `event memory`_ entry shall be reported at first.

   (`RS_Diag_04195`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00982

      <Verification criteria text>


Required Configuration
----------------------

The Autosar Diagnostic Extract Template (DEXT) `DOC_TPS_2d_DiagnosticExtractTemplate`_ is used for the DM
configuration. By design this format is made as exchange format between the tools in the diagnostic workflow, in
different steps data is added. To accommodate the fact that data is incomplete and refined in a later step, the DEXT
`DOC_TPS_2d_DiagnosticExtractTemplate`_ allows most of the elements to be optional and added at a later point in time.
However at the point in time, when the DEXT `DOC_TPS_2d_DiagnosticExtractTemplate`_ is used to configure the DM, a
certain minimum content is required. In this chapter a loose list of DEXT `DOC_TPS_2d_DiagnosticExtractTemplate`_
constraints is given. The mentioned elements need to be present so that the DM can be configured. Also the reaction on
such missing elements is implementation specific, it is stated that the DM will not be able to behave as described in
the document. A possible but not mandatory reaction is to refuse the DM generation at all and forcing the user to
provide complete data.

.. sw_req:: Required operation cycles for diagnostic events
   :id: SWS_DM_CONSTR_00168
   :status: rejected
   :reject_reason: will be handled within the validation set of the diagnostic config tool
   :safety_level: QM
   :securityrelevant: False

   Each :ref:`DiagnosticEvent<ARMetaClass_DiagnosticEvent>` requires exactly one
   :ref:`DiagnosticEventToOperationCycleMapping<ARMetaClass_DiagnosticEventToOperationCycleMapping>` referencing the
   `DiagnosticEventToOperationCycleMapping.diagnosticEvent`_ and one
   :ref:`DiagnosticOperationCycle<ARMetaClass_DiagnosticOperationCycle>`.

   (`RS_Diag_04178`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00168

      <Verification criteria text>

.. sw_req:: Supported format for data identifier for VINDataIdentifier
   :id: SWS_DM_CONSTR_00206
   :status: rejected
   :reject_reason: will be handled within the validation set of the diagnostic config tool
   :safety_level: QM
   :securityrelevant: False

   A :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` with `DiagnosticDataIdentifier.representsVin`_
   set to true, requires that it aggregates only one :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>` which
   itself aggregates a :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` having a 17 byte uint8 array as
   `SwDataDefProps.baseType`_.

   (`SRS_Eth_00026`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00206

      <Verification criteria text>


Diagnostic Data Management
--------------------------

In various situations, the `Diagnostic Server instance`_ facilitates reading or writing of particular diagnostic data.
One needs to distinguish between internal and external diagnostic data. By definition, internal data is managed by the
`Diagnostic Server instance`_ itself, and external data is managed by external applications. In the latter case,
communication between `Diagnostic Server instance`_ and the external application takes place via Service Interfaces.
There are several Service Interfaces defined concerning diagnostic data.

The purpose of this chapter is to describe the supported use-cases for handling diagnostic data and the way how to
configure each use-case within the `DEXT`_.

Recall that a :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` is composed of
:ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>` each of which aggregates a single
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`. In different use cases, it is required to manage
diagnostic data either on the level of :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` or on the
fine granular level of :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.


Internal and External Diagnostic Data Elements
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

A :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is called `internal`_ if there exists a
:ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>` referencing this
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`, otherwise it is called an `external`_
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

Table `tab_3a_internaldataelements`_ gives a list of the supported `internal`_
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`, where

   - **Data Provider**
      refers to the NameToken defined by the attribute `DiagnosticProvidedDataMapping.dataProvider`_ of the associated
      :ref:`DiagnosticProvidedDataMapping<ARMetaClass_DiagnosticProvidedDataMapping>`,

   - **Content**
      describes the actual content of the data,

   - **Format**
      describes the data format of the :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   - **Context**
      defines the exclusive context in which this :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is defined
      (if applicable). For "DEM" see `Diagnostic Event Management`_. For "DCM" see `Diagnostic Communication Management`_.



.. _tab_3a_internaldataelements:

   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | **Data Provider**                   | **Content**                                                                                       | **Format** | **Context** |
   +=====================================+===================================================================================================+============+=============+
   | DEM_AGINGCTR_DOWNCNT                | Down-counting aging counter of contextual `DTC`_                                                  | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_AGINGCTR_UPCNT                  | Up-counting aging counter of contextual `DTC`_                                                    | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_CURRENT_FDC                     | Fault Detection Counter of contextual `DTC`_                                                      | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_CYCLES_SINCE_FIRST_FAILED       | Operation Cycle Counter of contextual `DTC`_-- Cycles since first failed                          | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_CYCLES_SINCE_LAST_FAILED        | Operation Cycle Counter of contextual `DTC`_ -- Cycles since last failed                          | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_FAILED_CYCLES                   | Operation Cycle Counter of contextual `DTC`_ -- Failed cycles                                     | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_MAX_FDC_DURING_CURRENT_CYCLE    | Fault Detection Counter maximum value during current operation cycle of contextual `DTC`_         | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_MAX_FDC_SINCE_LAST_CLEAR        | Fault Detection Counter maximum value since last clear of contextual `DTC`_                       | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_OCCCTR                          | Occurrence counter of contextual `DTC`_                                                           | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_OVFLIND                         | Overflow indication of contextual `DTC`_ error memory(0 = False, 1 = True)                        | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_SIGNIFICANCE                    | Event significance of contextual `DTC`_ (refer to DemDTCSignificance) (0 = OCCURRENCE, 1 = FAULT) | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_PRIORITY                        | Priority of the contextual `DTC`_                                                                 | 1 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DCM_SESSION                         | Current session of contextual `Diagnostic Conversation`_                                          | 1 byte     | DCM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DCM_SECURITY_LEVEL                  | Current security level of contextual `Diagnostic Conversation`_                                   | 1 byte     | DCM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+
   | DEM_EVENT_ASSOCIATED_IDENTIFICATION | Represents the static value associated to it by `DiagnosticEvent.associatedEventIdentification`_  | 4 byte     | DEM         |
   +-------------------------------------+---------------------------------------------------------------------------------------------------+------------+-------------+

.. sw_req:: Retrieving data for internal DiagnosticDataElement
   :id: SWS_DM_00393
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_dem_base

   If `DM`_ requires to provide or store data configured as `internal`_
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` which is supported by the `Diagnostic Server instance`_
   according to Table `tab_3a_internaldataelements`_, then `DM`_ shall use the respective internally managed data value as
   defined in Table `tab_3a_internaldataelements`_.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00393

      Verify if
      1) the DM retrieves the internal DiagnosticDataElements properly according to the requested Data Provider (NameToken)

.. sw_req:: Internal DiagnosticDataElement are read-only
   :id: SWS_DM_CONSTR_00394
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   A :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` referenced by a
   :ref:`DiagnosticWriteDataByIdentifier<ARMetaClass_DiagnosticWriteDataByIdentifier>` service shall not contain any
   `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00394

      Verify if
      1) the DM properly treats the internal DiagnosticDataElements as read-only

An `internal`_ :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is called DCM-exclusive resp.
DEM-exclusive if the context of the name token described in Table `tab_3a_internaldataelements`_ is set accordingly.
The implicit restriction of such :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` to the context in
which they are defined is made explicit in the following requirements. These requirements are formulated in a way that
Table `tab_3a_internaldataelements`_ might in future be extended by `internal`_
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` not restricted to exclusive use within a DCM resp. DEM
context.

.. sw_req:: Restriction on DEM-exclusive DiagnosticDataElement
   :id: SWS_DM_CONSTR_00395
   :status: rejected
   :reject_reason: will be handled within the validation set of the diagnostic config tool
   :safety_level: QM
   :securityrelevant: False

   A :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>` containing a DEM-exclusive `internal`_
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` shall not be contained in a
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` referenced by a
   :ref:`DiagnosticReadDataByIdentifier<ARMetaClass_DiagnosticReadDataByIdentifier>`, nor shall it be contained in a
   realization of :ref:`DiagnosticRoutineSubfunction<ARMetaClass_DiagnosticRoutineSubfunction>`.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00395

      Not relevant, requirement rejected.

.. sw_req:: Restriction on DCM-exclusive DiagnosticDataElement
   :id: SWS_DM_CONSTR_00396
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   A :ref:`DiagnosticParameter<ARMetaClass_DiagnosticParameter>` containing a DCM-exclusive `internal`_
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` shall not be contained in a
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` referenced by a
   :ref:`DiagnosticDataIdentifierSet<ARMetaClass_DiagnosticDataIdentifierSet>` which is referenced by some
   :ref:`DiagnosticTroubleCodeProps<ARMetaClass_DiagnosticTroubleCodeProps>` in the role of
   `DiagnosticTroubleCodeProps.snapshotRecordContent`_, nor shall it be contained in a
   :ref:`DiagnosticExtendedDataRecord<ARMetaClass_DiagnosticExtendedDataRecord>`.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_CONSTR_00396

      Verify if
      1) the DM properly forbids to use DCM internal DiagnosticDataElements for FreezeFrames / ExtendedDataRecords

Note: The notion of `internal`_ and `external`_ is exclusively defined for
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` and does not apply to
:ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`.

.. sw_req:: Retrieving data for external DiagnosticDataElement
   :id: SWS_DM_00905
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ is required to read data configured as `external`_
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>`, then the `Diagnostic Server instance`_ shall utilize
   the associated :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by the
   `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDEPortInterface`_ class and call its
   `SWS_DM_00596.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDEPortInterface::Read`_ function.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00905

      Verify if
      1) the DM retrieves the external DiagnosticDataElements properly according the the associated RPortPrototye with the DataElement::Read function

Note: In general, there are multiple instances of
`Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDEPortInterface`_ class available in the running
system. Which instance to choose for the given request to read an `external`_
:ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` is part of system integration. Support for this
integration is provided by :ref:`DiagnosticMapping<ARMetaClass_DiagnosticMapping>` described in section `Supported
Diagnostic Mappings`_.


Reading and Writing Diagnostic Data Identifier
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The `Diagnostic Server instance`_ supports multiple ways to read or write diagnostic data defined as
:ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`:

- reading each :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` contained in the
  :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` independently as described in section `Internal
  and External Diagnostic Data Elements`_,
- reading or writing the :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` as a whole via the
  DataIdentifier diagnostic interface,
- reading or writing the :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` as a whole via the
  GenericService diagnostic interface.

The method to choose between these ways of data handling is by configuration of
:ref:`DiagnosticMapping<ARMetaClass_DiagnosticMapping>` referring to the
:ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`. This chapter describes the supported
:ref:`DiagnosticMapping<ARMetaClass_DiagnosticMapping>` and provides requirements on reading and writing
:ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` reflecting the short description above.


Supported Diagnostic Mappings
"""""""""""""""""""""""""""""

Details regarding the modeling of diagnostic mappings can be found in the TPS Manifest Specification
`DOC_TPS_2d_ManifestSpecification`_.


Reading Diagnostic Data Identifier
""""""""""""""""""""""""""""""""""

.. sw_req:: Reading Diagnostic Data Identifier on Data Element level
   :id: SWS_DM_00401
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ is required to read data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` and at least one of the
   :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` aggregated in this
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` is referenced by some
   :ref:`DiagnosticMapping<ARMetaClass_DiagnosticMapping>`, then `Diagnostic Server instance`_ shall retrieve the data by
   reading data from each :ref:`DiagnosticDataElement<ARMetaClass_DiagnosticDataElement>` separately according to
   [:need:`SWS_DM_00393`] and [:need:`SWS_DM_00905`].

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00401

      Verify if
      1) the DM is able to read Diagnostic Data Identifier on Data Element level

.. sw_req:: Reading Diagnostic Data Identifier by typed DataIdentifier interface
   :id: SWS_DM_00848
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ is required to read data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` which is referenced by a
   :ref:`DiagnosticDataPortMapping<ARMetaClass_DiagnosticDataPortMapping>`, then the `Diagnostic Server instance`_ shall
   use the `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ class and associated to the
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` for reading the data.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00848

      Verify if
      1) the DM uses the proper class (DataIdentifier or GenericDataIdentifier) according to the PortPrototype mapping

.. sw_req:: Reading Diagnostic Data Identifier by ara::diag::GenericDataIdentifier interface
   :id: SWS_DM_01038
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ is required to read data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` which is referenced by a
   :ref:`DiagnosticServiceGenericMapping<ARMetaClass_DiagnosticServiceGenericMapping>`, then the `Diagnostic Server
   instance`_ shall use the `ara::diag::GenericDataIdentifier`_ instance according to its
   :ref:`PortPrototype<ARMetaClass_PortPrototype>` mapping.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01038

      Verify if
      1) the DM uses the proper class (DataIdentifier or GenericDataIdentifier) according to the PortPrototype mapping

.. sw_req:: Reading Diagnostic Data Identifier by GenericUDSService interface
   :id: SWS_DM_00849
   :status: rejected
   :reject_reason: for the UDS service ReadDataByIdentifier the GenericUDSService interface is not provided
   :safety_level: QM
   :securityrelevant: False

   If the `Diagnostic Server instance`_ is required to read data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` which is referenced by a
   :ref:`DiagnosticServiceGenericMapping<ARMetaClass_DiagnosticServiceGenericMapping>` , then the `Diagnostic Server
   instance`_ shall use the instance of the `ara::diag::GenericUDSService`_ class referenced by the
   :ref:`DiagnosticServiceGenericMapping<ARMetaClass_DiagnosticServiceGenericMapping>` and call its
   `SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage`_ method with
   :ref:`SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.sid<ARCppParam_SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.sid>`
   parameter set to 0x22 and
   :ref:`SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.requestData<ARCppParam_SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.requestData>`
   parameter set to the `DiagnosticAbstractDataIdentifier.id`_ of the
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`. The
   `ara::diag::GenericUDSService::OperationOutput`_ is respectively composed of the requested
   `DiagnosticAbstractDataIdentifier.id`_ and the content of every
   `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDEPortInterface::OperationOutput`_ of the related
   `DiagnosticDataIdentifier.dataElement`_.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00849

      <Verification criteria text>

.. sw_req:: Default Service Interface for reading DiagnosticDataIdentifier
   :id: SWS_DM_00850
   :status: rejected
   :reject_reason: for the UDS service ReadDataByIdentifier the GenericUDSService interface is not provided
   :safety_level: QM
   :securityrelevant: False

   If the `Diagnostic Server instance`_ is required to read data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` and none of the requirements
   [:need:`SWS_DM_00401`], [:need:`SWS_DM_00848`], [:need:`SWS_DM_00849`] applies, then the `Diagnostic Server instance`_
   shall utilize the associated :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by the
   `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ and call its
   `SWS_DM_00640.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface::Read`_ function.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00850

      <Verification criteria text>

Note: The default configuration as described in [:need:`SWS_DM_00850`] assumes, that there is a single instance of
:ref:`PPortPrototype<ARMetaClass_PPortPrototype>` defined in the system, matching the
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` associated to the requested
:ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`. In this case, it is part of integration step to
link these two ports.


Writing Diagnostic Data Identifier
""""""""""""""""""""""""""""""""""

.. sw_req:: Writing Diagnostic Data Identifier by DataIdentifier interface
   :id: SWS_DM_00906
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ is required to write data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` which is referenced by a
   :ref:`DiagnosticDataPortMapping<ARMetaClass_DiagnosticDataPortMapping>`, then the `Diagnostic Server instance`_ shall
   use the `ara::diag::GenericDataIdentifier`_ instance and associated to the
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` for writing the data.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00906

      Verify if
      1) the DM uses the proper class (DataIdentifier or GenericDataIdentifier) according to the PortPrototype mapping

.. sw_req:: Writing Diagnostic Data Identifier by DataIdentifier interface
   :id: SWS_DM_01039
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices

   If the `Diagnostic Server instance`_ is required to write data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` which is referenced by a
   :ref:`DiagnosticServiceGenericMapping<ARMetaClass_DiagnosticServiceGenericMapping>`, then the `Diagnostic Server
   instance`_ shall use the `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ according
   to its PortPrototype mapping.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_01039

      Verify if
      1) the DM uses the proper class (DataIdentifier or GenericDataIdentifier) according to the PortPrototype mapping

.. sw_req:: Writing Diagnostic Data Identifier by GenericUDSService interface
   :id: SWS_DM_00908
   :status: rejected
   :reject_reason: for the UDS service WriteDataByIdentifer the GenericUDSService interface is not provided
   :safety_level: QM
   :securityrelevant: False

   If the `Diagnostic Server instance`_ is required to write data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` which is referenced by a
   :ref:`DiagnosticServiceGenericMapping<ARMetaClass_DiagnosticServiceGenericMapping>`, then the `Diagnostic Server
   instance`_ shall use the instance of the `ara::diag::GenericUDSService`_ class referenced by the
   :ref:`DiagnosticServiceGenericMapping<ARMetaClass_DiagnosticServiceGenericMapping>` and call its
   `SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage`_ with
   :ref:`SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.sid<ARCppParam_SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.sid>`
   set to 0x2E and
   :ref:`SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.requestData<ARCppParam_SWS_DM_00618.ara::diag::GenericUDSService::HandleMessage.requestData>`
   set to the `DiagnosticAbstractDataIdentifier.id`_ of this
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` followed by the data to be written to this
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00908

      <Verification criteria text>

.. sw_req:: Default Service Interface for writing DiagnosticDataIdentifier
   :id: SWS_DM_00907
   :status: rejected
   :reject_reason: for the UDS service WriteDataByIdentifer the GenericUDSService interface is not provided
   :safety_level: QM
   :securityrelevant: False

   If the `Diagnostic Server instance`_ is required to write data configured as
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>` and none of the requirements
   [:need:`SWS_DM_00906`], [:need:`SWS_DM_00908`] applies, then the `Diagnostic Server instance`_ shall utilize the
   associated :ref:`RPortPrototype<ARMetaClass_RPortPrototype>` typed by the
   `Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface`_ and call
   `SWS_DM_00598.Namespace1OfPortInterface::Namespace2OfPortInterface::ShortnameOfDIPortInterface::Write`_.

   (`RS_Diag_04097`_)

   .. verify:: <VC Head>
      :id: VC_SWS_DM_00907

      <Verification criteria text>

Note: The default configuration as described in [:need:`SWS_DM_00907`] assumes, that there is a single instance of
:ref:`PPortPrototype<ARMetaClass_PPortPrototype>` defined in the system matching the
:ref:`RPortPrototype<ARMetaClass_RPortPrototype>` associated to the requested
:ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`. In this case, it is part of integration step to
link these two ports.
