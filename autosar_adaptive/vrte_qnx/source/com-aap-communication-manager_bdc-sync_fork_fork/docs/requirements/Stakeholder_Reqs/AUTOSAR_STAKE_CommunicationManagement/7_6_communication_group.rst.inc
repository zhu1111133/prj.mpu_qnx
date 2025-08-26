.. _capis_3a_CG:

Communication Group
===================

The Communication Group is a communication concept based on *ara::com* which is designed for Adaptive State Management applications. It can be seen as a composite Service which manages information routing in a defined manner. A Communication Group has one server and multiple clients. The server is able to send broadcast and peer to peer messages to the clients of a Communication Group. The clients can acknowledge these messages. The server of a Communication Group can further verify how many clients are connected to the Communication Group at every time. Applications can connect/disconnect to a Communication Group instance using one of the two Communication Group Service Interfaces, *CommunicationGroupServer* or *CommunicationGroupClient*.

.. _fig_3a_CG:

.. figure:: img/CG.png
   
   Communication Group
   

Interfaces
----------

The Communication Group uses two Service interfaces, one for a Communication Group Server and one for Communication Group clients.


.. _chap_3a_Comion_Group_Server__c69ebb0f:

Communication Group Server
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: CommunicationGroupServer Service
   :id: STK_CM_99000
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A Communication Group shall provide a *CommunicationGroupServer* Service to be used by the Server of a Communication Group.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99000
      
      <Verification criteria text>
   
.. stake_req:: Broadcast method of CommunicationGroupServer Service
   :id: STK_CM_99001
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *CommunicationGroupServer* Service shall provide the method *broadcast* to broadcast messages to the clients of the Communication Group. This method shall take as input parameter the *message* to be broadcasted. In case the *boardcast* method fails the method return shall provide an error code as specified in [:need:`STK_CM_99024`].
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99001
      
      <Verification criteria text>
   
The C++ signature below presents the resulting *boardcast* method of a generated Service Proxy/Skeleton interface.


.. code-block:: 
   
   template <typename T>
   ara::core::Future<void> broadcast (const T& msg);
   
   
.. stake_req:: Peer To Peer Message method of CommunicationGroupServer Service
   :id: STK_CM_99002
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *CommunicationGroupServer* Service shall provide a method *message* to send a message to a dedicated client of the Communication Group. This method shall take as input parameters the *message* to be sent, and the *clientID* of the client which shall be addressed. In case the *message* method fails the method return shall provide an error code as specified in [:need:`STK_CM_99024`].
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99002
      
      <Verification criteria text>
   
The C++ signature below presents the resulting *message* method of a generated Service Proxy/Skeleton interface.


.. code-block:: 
   
   template <typename T>
   ara::core::Future<void> message (std::uint32_t clientID, const T& msg);
   
   
.. stake_req:: Message Response event of CommunicationGroupServer Service
   :id: STK_CM_99014
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *CommunicationGroupServer* Service shall provide an event *response* that contains the respond of a dedicated client to a broadcast or a peer to peer message of the Communication Group. The event shall provide the *response message* and the *clientID* of this response.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99014
      
      <Verification criteria text>
   
The C++ signature below presents the resulting event *response* message of a generated Service Proxy/Skeleton interface.


.. code-block:: 
   
   template <typename R>
   struct Response {
    std::uint32_t   clientID;
    const R&   responseMsg
   }
   
   
.. stake_req:: List Clients method of CommunicationGroupServer Service
   :id: STK_CM_99015
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *CommunicationGroupServer* Service shall provide a method *listClients* to report about the connected clients of the Communication Group. This method shall have no input parameters and shall return the *list of clients*. In case the *listClients* method fails the method return shall provide an error code as specified in [:need:`STK_CM_99024`].
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99015
      
      <Verification criteria text>
   
The C++ signature below presents the resulting *listClients* method of a generated Service Proxy/Skeleton interface.


.. code-block:: 
   
   ara::core::Future<ara::core::Vector<std::uint32_t>> listClients();
   
   

.. _chap_3a_Comion_Group_Client__4a0b5ef0:

Communication Group Client
^^^^^^^^^^^^^^^^^^^^^^^^^^

.. stake_req:: CommunicationGroupClient Service
   :id: STK_CM_99007
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The clients of a Communication Group shall provide a *CommunicationGroupClient* Service to be used by a Communication Group.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99007
      
      <Verification criteria text>
   
.. stake_req:: Message method of CommunicationGroupClient Service
   :id: STK_CM_99008
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *CommunicationGroupClient* Service shall provide a method *message* for the client to receive a message from the Communication Group. This method shall take as input parameter the *message*. In case the *message* method fails the method return shall provide an error code as specified in [:need:`STK_CM_99024`].
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99008
      
      <Verification criteria text>
   
The C++ signature below presents the resulting *message* method of a generated Service Proxy/Skeleton interface.


.. code-block:: 
   
   template <typename T>
   ara::core::Future<void> message (const T& msg);
   
   
.. stake_req:: Message Response event of CommunicationGroupClient Service
   :id: STK_CM_99009
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *CommunicationGroupClient* Service shall provide an event *response* for the client to send a response message to the Communication Group. The event shall provide the *response message*.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99009
      
      <Verification criteria text>
   
The C++ signature below presents the resulting event *response* message of a generated Service Proxy/Skeleton interface.


.. code-block:: 
   
   template <typename R>
   const R& responseMsg;
   
   

Behavior
--------

The Communication Group performs the following tasks to enable a Communication Group.

.. stake_req:: Broadcast task
   :id: STK_CM_99010
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A Broadcast task shall be triggered by the *broadcast* method of the *CommunicationGroupServer* Service. The CommunicationGroup shall forward this broadcast message to all connected clients by calling the *message* method of the *CommunicationGroupClient* Service from each connected client.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99010
      
      <Verification criteria text>
   
.. stake_req:: Peer To Peer message task
   :id: STK_CM_99011
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   A Peer to Peer message task shall be triggered by the *message* method (which includes the client address) of the *CommunicationGroupServer* Service. The CommunicationGroup shall forward this message to the addressed client by calling the *message* method of the *CommunicationGroupClient* Service of this client.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99011
      
      <Verification criteria text>
   
.. stake_req:: Message Response task
   :id: STK_CM_99012
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The Message Response task shall be triggered by the *message response* event of the *CommunicationGroupClient* Service from a client . The CommunicationGroup shall forward this response message with the client source address to the *message response* event of the *CommunicationGroupServer* Service.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99012
      
      <Verification criteria text>
   
.. stake_req:: List Clients task
   :id: STK_CM_99013
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The List Clients task shall be triggered by the *list clients* method of the *CommunicationGroupServer* Service. The CommunicationGroup shall provide the list of all connected client addresses with the return of the *list clients* method of the *CommunicationGroupServer* Service.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99013
      
      <Verification criteria text>
   

Connection
----------

The connection and disconnection to Communication Group is performed by standard *ara::com* functions.


.. _chap_3a_Comion_Group_Server__b671fd7d:

Communication Group Server
^^^^^^^^^^^^^^^^^^^^^^^^^^

The Server of a Communication Group connects to a Communication Group by connecting to the *CommunicationGroupServer* Service of this Communication group (using *FindService* or *StartFindService*\ ).

.. stake_req:: Connection Status of a Communication Group Server
   :id: STK_CM_99016
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The Server of the Communication Group shall be considered to be connected if the server has successfully subscribed to the response *message response* event of the *CommunicationGroupServer* Service, else the Server shall be considered not connected.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99016
      
      <Verification criteria text>
   

.. _chap_3a_Comion_Group_Client__5ddeab1d:

Communication Group Client
^^^^^^^^^^^^^^^^^^^^^^^^^^

A Communication Group client connects to a Communication Group by offering the *CommunicationGroupClient* Service. A Communication Group client disconnects to a Communication Group by stop offering the *CommunicationGroupClient* Service.


.. _chap_3a_Limons__96b87a29:

Limitations
-----------

The Communication Group concept has the following limitations:

- There is only one Server for an instance of a Communication Group at a given time.
- A Client provides the *CommunicationGroupClient* Service to only one instance of a Communication Group at a given time.

The figure below outlines a connection example for a Communication Group.

.. _`Communication Group connection example`:

.. figure:: img/CG_Example.png
   
   Communication Group connection example
   

Communication Group Model
-------------------------

The model of Communication Group is labeled by one of three standard :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `Identifiable.category`_ values. See also the *TPS_ManifestSpecification* `DOC_TPS_2d_ManifestSpecification`_.

.. stake_req:: Identifiable.category value COMMUNICATION_GROUP
   :id: STK_CM_99017
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `Identifiable.category`_ value *COMMUNICATION_GROUP* shall be used to define a Communication Group *template*.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99017
      
      <Verification criteria text>
   
.. stake_req:: Identifiable.category value COMMUNICATION_GROUP_SERVER
   :id: STK_CM_99018
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `Identifiable.category`_ value *COMMUNICATION_GROUP_SERVER* shall be used to define *CommunicationGroupServer* service.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99018
      
      <Verification criteria text>
   
.. stake_req:: Identifiable.category value COMMUNICATION_GROUP_CLIENT
   :id: STK_CM_99019
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`.\ `Identifiable.category`_ value *COMMUNICATION_GROUP_CLIENT* shall be used to define *CommunicationGroupClient* service.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99019
      
      <Verification criteria text>
   
The figure below presents the relations between these `Identifiable.category`_ values.

.. _`Communication Group service interface categories`:

.. figure:: img/CG_Category.png
   
   Communication Group service interface categories
   

Communication Group Creation
----------------------------

A Communication Group is created by defining a Communication Group *template* only.

.. stake_req:: Communcation Group template
   :id: STK_CM_99020
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The Communication Group *template* is a :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` of type *CommunicationGroupClient* with the `Identifiable.category`_ value *COMMUNICATION_GROUP*. It shall be used to define a Communication Group, where:
   
   - The *SHORT-NAME* of this *template* shall define of the name of the Communication Group.
   - The event definition according to [:need:`STK_CM_99009`] shall define the data type of the *message responses* of the Communication Group.
   - The method definition according to [:need:`STK_CM_99008`] shall define the data type of the *messages* of the Communication Group.

   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99020
      
      <Verification criteria text>
   
Based on the Communication Group *template* [:need:`STK_CM_99020`] the :ref:`ServiceInterface<ARMetaClass_ServiceInterface>`\ s for the *CommunicationGroupServer* [:need:`STK_CM_99000`] and the *CommunicationGroupClient* [:need:`STK_CM_99007`] can be generated/derived.

.. stake_req:: SHORT-NAME value of generated CommunicationGroupServer service
   :id: STK_CM_99021
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *SHORT-NAME* value of generated *CommunicationGroupServer* service shall be the *SHORT-NAME* of the according Communication Group *template* concatenated by the name *Server*.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99021
      
      <Verification criteria text>
   
.. stake_req:: SHORT-NAME value of generated CommunicationGroupClient service
   :id: STK_CM_99022
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The *SHORT-NAME* value of generated *CommunicationGroupClient* service shall be the *SHORT-NAME* of the according Communication Group *template* concatenated by the name *Client*.
   
   (`RS_CM_00600`_, `RS_CM_00601`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99022
      
      <Verification criteria text>
   
The figures below outline the Communication Group creation flow.

The Communication Group *Template* defines the name of the Communication Group and defines the *message* and *message response* datatypes.

.. _`Communication Group Template`:

.. figure:: img/CG_Template.png
   
   Communication Group Template
   
The *CommunicationGroupServer* and the *CommunicationGroupClient* Service descriptions are derived from the Communication Group *Template*.

.. _`Communication Group Flow`:

.. figure:: img/CG_Flow.png
   
   Communication Group Flow
   
.. _`Communication Group Server Service Description`:

.. figure:: img/CG_Server.png
   
   Communication Group Server Service Description
   
Note:

- The *PowerModeResponse* datatype is a structure of *clientID* and *PowerModeRespMsg* datatype.
- The *Clients* datatype is a vector of *uint32* datatype.

.. _`Communication Group Client Service Description`:

.. figure:: img/CG_Client.png
   
   Communication Group Client Service Description
   
