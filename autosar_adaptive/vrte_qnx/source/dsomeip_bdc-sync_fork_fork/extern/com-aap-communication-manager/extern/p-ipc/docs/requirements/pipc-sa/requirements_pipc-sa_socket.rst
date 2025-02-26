################################################
PIPC-SA (Standalone) SWS Requirements for Socket
################################################

API Specification
=================

.. sw_req:: Socket shall support bidirectional communication
   :id: SWS_PIPC_SA_00050
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   A :term:`Socket<Socket>` shall support bidirectional communication. With bidirectional communication meaning that the same :term:`Socket<Socket>` can be used to send and receive :term:`Messages<Message>`.

   .. verify:: Verify that a Socket is able to send and receive Messages.
      :id: VC_SWS_PIPC_SA_00050

      Verify that a :term:`Socket<Socket>` can be used to send and receive :term:`Messages<Message>`.


.. sw_req:: Socket shall support the compile time configuration of a Notifier
   :id: SWS_PIPC_SA_00030
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   A :term:`Socket<Socket>` shall offer a compile time parameter to enable or disable a Notifier.

   .. _tab_parameters_SWS_PIPC_SA_00030:

   .. table::
      :widths: auto
      :align: left

      +---------------------+----------------------------------------------------------------------------------------------------------------+--------------------+
      | **Parameter Value** |                                                **Description**                                                 |   **Evaluation**   |
      +=====================+================================================================================================================+====================+
      | value == true       | A Notifier shall inform the User Application about received :term:`Messages<Message>`.                         | Runtime check      |
      +---------------------+----------------------------------------------------------------------------------------------------------------+--------------------+
      | value == false      | The user application shall not inform if a new :term:`Message` has been received.                              | Runtime check      |
      +---------------------+----------------------------------------------------------------------------------------------------------------+--------------------+

   .. verify:: Socket notifies if Notifier is enabled
      :id: VC_SWS_PIPC_SA_00030
      
      A :term:`Socket<Socket>` is successfully created and connected. Then the connected side waits for received data. The creator side sends data, that will then be
      notified to the connector side. The same sequence successfully works in the other direction from the connector to the creator Socket. 


.. sw_req:: Socket shall support the configuration of the maximum Message size
   :id: SWS_PIPC_SA_00031
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall support the configuration of the maximum size of a :term:`Message<Message>` during compile time.

   The :term:`Socket<Socket>` shall check the maximum :term:`Message<Message>` size value for validity according to :need:`SWS_PIPC_SA_00046`.
   A Runtime error due to the :term:`Message<Message>` size value shall be returned according to :need:`SWS_PIPC_SA_00001`.

   .. verify:: Maximum Messages size of a socket is configurable
      :id: VC_SWS_PIPC_SA_00031
      
      A :term:`Socket<Socket>` is constructed with different maximum :term:`Message<Message>` sizes.
      Checks according to :need:`SWS_PIPC_SA_00046`.


.. sw_req:: Socket shall support the configuration of the maximum number of Messages
   :id: SWS_PIPC_SA_00032
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall support the configuration of the maximum number of :term:`Messages<Message>` it can hold during compile time.

   The maximum number of :term:`Messages<Message>` shall be checked for validity according to :need:`SWS_PIPC_SA_00046`.
   An error due to the max number of :term:`Messages<Message>` value shall be returned according to :need:`SWS_PIPC_SA_00001`.
   
   .. verify:: Maximum number of Messages is configurable
      :id: VC_SWS_PIPC_SA_00032
      
      A :term:`Socket<Socket>` is constructed with different numbers of maximum :term:`Messages<Message>`.


.. sw_req:: Public create method
   :id: SWS_PIPC_SA_00033
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall provide a create method which shall be invoked before the usage of this :term:`Socket<Socket>`.

   .. _tab_parameters_SWS_PIPC_SA_00033:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | create                                                                     |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                              |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to create the connection point of the |
   |                   | Socket. This connection point makes possible to establish a connection     |
   |                   | between different Sockets.                                                 |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **name**                                                                   |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The unique Identifier of the Socket.                   |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | const char*                                            |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **mode**                                                                   |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The File Mode of the created connection point.         |
   |                   |                   | Refer to :need:`SWS_PIPC_SA_00048`.                    |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | mode_t                                                 |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the create was successful                               |
   |                   +----------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.               |
   +-------------------+----------------------------------------------------------------------------+
   
   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00033
      
      The method signature is provided as specified.


.. sw_req:: Public connect method
   :id: SWS_PIPC_SA_00034
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall provide a connection method which establish a connection to an existing
   :term:`Socket<Socket>`.

   .. _tab_parameters_SWS_PIPC_SA_00034:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | connect                                                                    |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                              |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to connect to the connection point of |
   |                   | an existing :term:`Socket<Socket>`.                                        |
   |                   | It is configurable which connection mode is used. As default, the          |
   |                   | ConnectionMode::kStraight shall be used.                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **name**                                                                   |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The unique Identifier of the Socket.                   |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | const char*                                            |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **connectionMode**                                                         |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The ConnectionMode according to                        |
   |                   |                   | :need:`SWS_PIPC_SA_00038`.                             |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | ConnectionMode                                         |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the connection was successful                           |
   |                   +----------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.               |
   +-------------------+----------------------------------------------------------------------------+
   
   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00034
      
      The method signature is provided as specified.


.. sw_req:: Public tryReceive method
   :id: SWS_PIPC_SA_00035
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall provide a tryReceive method which allows to receive 
   a new :term:`Message` at any time. 

   .. _tab_parameters_SWS_PIPC_SA_00035:

   +-------------------+------------------------------------------------------------------------------------+
   | **Name**          | tryReceive                                                                         |
   +-------------------+------------------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                                      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to receive a :term:`Message` in a non         |
   |                   | blocking behavior. It provides an **out parameter containing the value** of the    |
   |                   | last Message in the Sockets queue. The **returned value will be deleted** from the |
   |                   | Socket's Message queue. If no Message is in the queue the value is not valid.      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                               |
   +-------------------+------------------------------------------------------------------------------------+
   | **Parameter**     | **value**                                                                          |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | **Description**   | The parameter value contains the last Message in the           |
   |                   |                   | Sockets queue. The returned value will be popped from the      |
   |                   |                   | queue. If no Message is in the queue the value is empty.       |
   |                   |                   +----------------------------------------------------------------+
   |                   | **Type**          | T& (generic reference type)                                    |
   |                   |                   +----------------------------------------------------------------+
   |                   |                   | OUT                                                            |
   +-------------------+-------------------+----------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the receive was successful.                                     |
   |                   +------------------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.                       |
   +-------------------+------------------------------------------------------------------------------------+

   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00035
      
      The method signature is provided as specified.


.. sw_req:: Public tryPeek method
   :id: SWS_PIPC_SA_00036
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall provide a tryPeek method which allows to check if a new :term:`Message` 
   is available in the :term:`Socket<Socket>`. 

   .. _tab_parameters_SWS_PIPC_SA_00036:

   +-------------------+------------------------------------------------------------------------------------+
   | **Name**          | tryPeek                                                                            |
   +-------------------+------------------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                                      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to check for a :term:`Message` in a non       |
   |                   | blocking behavior. It provides an **out parameter pointing** to the last           |
   |                   | Message in the Sockets queue.                                                      |
   |                   | If no Message is in the queue the parameter is a nullptr.                          |
   +-------------------+------------------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                               |
   +-------------------+------------------------------------------------------------------------------------+
   | **Parameter**     | **value**                                                                          |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | **Description**   | The parameter value pointing to received new :term:`Message`.  |
   |                   |                   | Or if no :term:`Message` is in the queue, value is nullptr.    |
   |                   |                   +----------------------------------------------------------------+
   |                   | **Type**          | T* (generic pointer type)                                      |
   |                   |                   +----------------------------------------------------------------+
   |                   |                   | OUT                                                            |
   +-------------------+-------------------+----------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the pop was successful.                                         |
   |                   +------------------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.                       |
   +-------------------+------------------------------------------------------------------------------------+

   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00036
      
      The method signature is provided as specified. 


.. sw_req:: Public tryPop method
   :id: SWS_PIPC_SA_00037
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall provide a tryPop method which allows to remove the last :term:`Message` 
   from the :term:`Socket<Socket>`. 

   .. _tab_parameters_SWS_PIPC_SA_00037:

   +-------------------+------------------------------------------------------------------------+
   | **Name**          | tryPop                                                                 |
   +-------------------+------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                          |
   +-------------------+------------------------------------------------------------------------+
   | **Description**   | This method provides a non blocking functionality to remove the last   |
   |                   | :term:`Message` from the :term:`Socket<Socket>`.                       |
   +-------------------+------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                   |
   +-------------------+------------------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the pop was successful.                             |
   |                   +------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.           |
   +-------------------+------------------------------------------------------------------------+

   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00037
      
      The method signature is provided as specified. 


.. sw_req:: Supported Connection Modes
   :id: SWS_PIPC_SA_00038
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   The :term:`Socket<Socket>` shall support the following connection modes.

   .. _tab_mods_SWS_PIPC_SA_00038:

   +---------------------+-------------------------------------------------------------------------------------------------------+
   |      **Mode**       |                                            **Description**                                            |
   +=====================+=======================================================================================================+
   | kStraight (default) | Connect to a :term:`Socket<Socket>` which was initialized via create (:need:`SWS_PIPC_SA_00033`) in   |
   |                     | another process using it.                                                                             |
   +---------------------+-------------------------------------------------------------------------------------------------------+
   | kCrossover          | Connect to a :term:`Socket<Socket>` that has been initialized by                                      |
   |                     | another process. In this case, one process shall connect to the :term:`Socket<Socket>`                |
   |                     | with kStraight and the other with kCrossover mode.                                                    |
   +---------------------+-------------------------------------------------------------------------------------------------------+
   | kLoopBack           | In this mode the :term:`Socket<Socket>` is set in loop-back mode. :term:`Messages<Message>` sent by a |
   |                     | process are received by the same process.                                                             |
   +---------------------+-------------------------------------------------------------------------------------------------------+
   
   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00038
      
     The method signature is provided as specified.


.. sw_req:: Public trySend method
   :id: SWS_PIPC_SA_00039
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   The :term:`Socket<Socket>` shall provide a trySend method to pass a value by reference.

   .. _tab_parameters_SWS_PIPC_SA_00039:

   +-------------------+------------------------------------------------------------------------------------+
   | **Name**          | trySend                                                                            |
   +-------------------+------------------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                                      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to send a :term:`Message` to the Socket.      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                               |
   +-------------------+------------------------------------------------------------------------------------+
   | **Parameter**     | **value**                                                                          |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | **Description**   | The value to be send via the Socket.                           |
   |                   |                   +----------------------------------------------------------------+
   |                   | **Type**          | const T&                                                       |
   |                   |                   +----------------------------------------------------------------+
   |                   |                   | IN                                                             |
   +-------------------+-------------------+----------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If successful.                                                     |
   |                   +------------------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.                       |
   +-------------------+------------------------------------------------------------------------------------+
   
   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00039
      
      The method signature is provided as specified.


.. sw_req:: Public trySendEmplace method
   :id: SWS_PIPC_SA_00040
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   The :term:`Socket<Socket>` shall provide a trySendEmplace method to pass multiple r-value references to be in-place constructed into the :term:`Socket's<Socket>` queue.

   .. _tab_parameters_SWS_PIPC_SA_00040:

   +-------------------+------------------------------------------------------------------------------------+
   | **Name**          | trySendEmplace                                                                     |
   +-------------------+------------------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::pimp                                                                      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to send a pack of :term:`Messages<Message>`   |
   |                   | over the Socket.                                                                   |
   +-------------------+------------------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                               |
   +-------------------+------------------------------------------------------------------------------------+
   | **Parameter**     | **values**                                                                         |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | **Description**   | The values to be in-place into the Socket's queue.             |
   |                   |                   +----------------------------------------------------------------+
   |                   | **Type**          | template<typename T, typename... Args> Args&&...               |
   |                   |                   +----------------------------------------------------------------+
   |                   |                   | IN                                                             |
   +-------------------+-------------------+----------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If successful.                                                     |
   |                   +------------------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.                       |
   +-------------------+------------------------------------------------------------------------------------+
   
   .. verify:: The method signature is provided as specified
      :id: VC_SWS_PIPC_SA_00040
      
      The method signature is provided as specified.


Socket behavior
===============

.. sw_req:: Public create method behavior
   :id: SWS_PIPC_SA_00002
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   A User Application shall create a :term:`Socket<Socket>` with a string as identifier.
   The identifier shall be used to transparently allocate the required Operating System resources as specified in :need:`SWS_PIPC_SA_00045`.

   .. verify:: Socket creation with an identifier
      :id: VC_SWS_PIPC_SA_00002
      
      A :term:`Socket<Socket>` can be successfully created with an identifier.


.. sw_req:: Public connect method behavior
   :id: SWS_PIPC_SA_00003
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   A User Application shall open an existing :term:`Socket<Socket>` with a unique string as
   identifier. If a User Application tries to open a non-existing :term:`Socket<Socket>`, the
   open function shall return an error according to :need:`SWS_PIPC_SA_00001`.

   .. verify:: Socket opening fails without existing Socket
      :id: VC_SWS_PIPC_SA_00003
      
      A :term:`Socket<Socket>` is opened without creating it beforehand. The operation
      shall fail. Next, a :term:`Socket<Socket>` is successfully created.
      The opening shall now succeed.


.. sw_req:: Socket notifies about received data
   :id: SWS_PIPC_SA_00004
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   A Notifier shall inform the User Application about received :term:`Messages<Message>`, if the notification is configured according to :need:`SWS_PIPC_SA_00030`.
   The notification shall be delivered to the User Application with a blocking function which waits for a new :term:`Message<Message>`. It shall return if a new :term:`Message` arrived. 

   .. uml:: sequence/sws_pipc_sa_00004.puml

   .. verify:: Socket notifies if notifier is enabled
      :id: VC_SWS_PIPC_SA_00004
      
      A :term:`Socket<Socket>` is successfully created and opened. Then the opening side
      waits for received data. The creation side sends data, that will then be
      notified to the opening side.
      

.. sw_req:: Public tryReceive method behavior
   :id: SWS_PIPC_SA_00017
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>`'s tryReceive function shall provide the possibility to poll for new :term:`Messages<Message>`. The function shall be non-blocking.
   
   1. If :term:`Message` reside in the :term:`Socket<Socket>`, the newest :term:`Message` element shall be returned to the user.
      Than the given sample shall be removed from the :term:`Socket<Socket>` :term:`Messages<Message>` queue.
   2. If no :term:`Message` resides in the :term:`Socket<Socket>`, no element shall be returned to the user. The *ReturnCode::kQueueEmpty* according to :need:`SWS_PIPC_SA_00001` shall indicate that the OUT Parameter *value* is not valid.

   .. uml:: sequence/sws_pipc_sa_00017.puml
   
   .. verify:: Polling of new Messages at any time is possible and not blocking
      :id: VC_SWS_PIPC_SA_00017

      A :term:`Socket<Socket>` is successfully created and opened. Then it shall be possible 
      to connect to the existing :term:`Socket<Socket>`. Afterwards it shall be possible to
      poll new :term:`Messages<Message>`.


.. sw_req:: Public tryPeek - tryPop sequence behavior
   :id: SWS_PIPC_SA_00018
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   :term:`Socket<Socket>` shall provide the possibility to check for new :term:`Messages<Message>` any time.

   1. If :term:`Message` reside in the :term:`Socket<Socket>`, a pointer to the newest :term:`Message` element shall be given to the user.
   2. If no :term:`Message` resides in the :term:`Socket<Socket>`, a *nullptr* shall be given to the user.

   The tryPeek and tryPop method shall be non-blocking. The pointer to the :term:`Message` shall be valid if 1. until the next tryPeek or tryPop call.
   
   The behavior of a tryPop method call shall be non-blocking. 
   The tryPop method shall be used in a sequence with tryPeek.

   .. uml:: sequence/sws_pipc_sa_00018.puml
   
   .. verify:: A checking of new Messages at any time are possible
      :id: VC_SWS_PIPC_SA_00018
      
      A :term:`Socket<Socket>` is successfully created and opened. Then it shall be possible
      to connect to the created :term:`Socket<Socket>`. Afterwards it shall be possible to
      check if a new :term:`Message` available.


.. sw_req:: Public trySend method behavior
   :id: SWS_PIPC_SA_00021
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   The :term:`Socket<Socket>` shall provide the possibility to send a :term:`Message` to this :term:`Socket<Socket>`.
   The :term:`Message<Message>` shall be passed by reference into the :term:`Socket's<Socket>` queue.
   If any failure occurs, the trySend method shall return an ErrorCode according to :need:`SWS_PIPC_SA_00001`.

   .. verify:: Values passed to the trySend method are pushed into the Socket's Message queue correctly
      :id: VC_SWS_PIPC_SA_00021
      
      Values passed to the trySend method are pushed into the Socket's Message queue correctly.
      If a failure occurs or the :term:`Socket's<Socket>` :term:`Message<Message>` queue is full, the method returns an error ReturnCode.


.. sw_req:: Public trySendEmplace method behavior
   :id: SWS_PIPC_SA_00022
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   The :term:`Socket<Socket>` shall provide the possibility to send a pack of :term:`Messages<Message>` to this :term:`Socket<Socket>`.
   The :term:`Messages<Message>` shall be in-place constructed (r-value reference) into the :term:`Socket's<Socket>` queue.
   If any failure occurs, the trySendEmplace method shall return an ErrorCode according to :need:`SWS_PIPC_SA_00001`.

   .. verify:: Values passed to the trySendEmplace method are in-place constructed into the Socket's Message queue correctly
      :id: VC_SWS_PIPC_SA_00022
      
      Values passed to the trySendEmplace method are in-place constructed into the Socket's Message queue correctly.
      If a failure occurs or the :term:`Socket's<Socket>` :term:`Message<Message>` queue is full, the method returns an error ReturnCode.


Thread Safety
-------------

.. sw_req:: Two threads partnering over a Socket
   :id: SWS_PIPC_SA_00062
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   Two threads accessing concurrently the same :term:`Socket<Socket>` to send and receive :term:`Messages<Message>` shall be supported.
   With *accessing* meaning that one thread created the :term:`Socket<Socket>` (:need:`SWS_PIPC_SA_00002`) and another thread connects to the created :term:`Socket<Socket>` (:need:`SWS_PIPC_SA_00003`).
   Afterwards successfully establishing the connection, the threads shall be able to send (:need:`SWS_PIPC_SA_00021` and :need:`SWS_PIPC_SA_00022`) and receive (:need:`SWS_PIPC_SA_00017` and :need:`SWS_PIPC_SA_00018`) :term:`Messages<Message>` **concurrently** using the public methods.

   .. uml:: sequence/sws_pipc_sa_00062.puml

   .. verify:: Socket's public methods shall be thread-safe.
      :id: VC_SWS_PIPC_SA_00062

      Using the same :term:`Socket<Socket>`, send data from two threads and check that it's transmitted correctly.


.. sw_req:: More than two Processes partnering over a Socket
   :id: SWS_PIPC_SA_00063
   :status: accepted
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false
  
   More than two processes accessing concurrently the same :term:`Socket<Socket>` to send and receive :term:`Messages<Message>` shall be supported.
   With *accessing* meaning that one :term:`Socket<Socket>` created (:need:`SWS_PIPC_SA_00002`) and other processes connect to the created :term:`Socket<Socket>` (:need:`SWS_PIPC_SA_00051`).
   Afterwards successfully establishing the connection, the processes shall be able to send (:need:`SWS_PIPC_SA_00021` and :need:`SWS_PIPC_SA_00022`) and receive (:need:`SWS_PIPC_SA_00017` and :need:`SWS_PIPC_SA_00018`) :term:`Messages<Message>` **concurrently** using the public methods.

   .. verify:: Socket's public methods shall be thread-safe.
      :id: VC_SWS_PIPC_SA_00063

      Using the same :term:`Socket<Socket>`, send data from multiple threads and check that it's transmitted correctly.


.. sw_req:: Concurrently connecting to a Socket
   :id: SWS_PIPC_SA_00051
   :status: rejected
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false
   :reject_reason: This check is not required, documenting the correct usage of Socket::connect() is sufficient for users.

   Connecting to an existing :term:`Socket<Socket>` shall succeed if no other connection exists with mode kStraight during the time of calling connect (refer to possible connection modes :need:`SWS_PIPC_SA_00038`). In case of a failure (a connection in mode kStraight exists) an error shall be returned according to :need:`SWS_PIPC_SA_00001`.

   .. verify:: Socket::connect is thread-safe
      :id: VC_SWS_PIPC_SA_00051

      Connect concurrently multiple :term:`Sockets<Socket>` to the same :term:`Socket<Socket>`. Only the first connection with mode kStraight shall succeed, all other shall fail. All connected :term:`Sockets<Socket>` with mode kCrossover shall have the same memory mapping.


.. sw_req:: Concurrent creation of a Socket
   :id: SWS_PIPC_SA_00052
   :status: verified
   :satisfied_by: SC_PIPC_PIMP
   :safety_level: ASIL-B
   :securityrelevant: false

   A :term:`Socket<Socket>` creation shall succeed if the :term:`Socket<Socket>` identifier does not exist during the time of creation. In case of a failure an error shall be returned according to :need:`SWS_PIPC_SA_00001`

   .. verify:: Socket::create is thread-safe
      :id: VC_SWS_PIPC_SA_00052

      Create concurrently multiple :term:`Sockets<Socket>` with the same identifier. Only the first creation shall succeed, the rest shall fail.
