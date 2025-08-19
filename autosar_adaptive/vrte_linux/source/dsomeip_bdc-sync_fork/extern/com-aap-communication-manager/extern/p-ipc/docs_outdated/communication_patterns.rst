Communication Patterns
======================


.. need:: Writing and reading of the same message's memory shall never happen concurrently
  :id: PIPC_COM_0000
  :status: agreed

  Reading message memory while it is being written to can result in reading corrupted data.
  Reads can overlap other reads, though.


.. need:: All communication patterns shall be able to be realized as zero-copy implementations.
  :id: PIPC_COM_0001
  :status: open

  It shall be possible to decide in the implementation if zero copy is beneficial or not, 
  thus it shall not be prevented by the patterns themselves.


1:n
---

Overview:

One sender populates a message and publishes it to a number "n" of subscribers.  
Without loss of generality, n can also be 1.

.. uml:: one_to_n_component_diagram.puml


.. need:: The publisher port can loan a default constructed message to the business logic.
  :id: PIPC_COM_PUB_0001
  :status: open
  :links: PIPC_COM_0001

  If the publisher's business logic would allocate the message to send on the stack, or in it's own heap,
  ownership of the massege could not be taken by the middleware without copying.
  This would contradict :need:`PIPC_COM_0001`.  Thus, the publisher's business logic must get access
  to memory that can be accessed by the middleware and later the subscribers.
  To send message data that has been assembled in it's own memory, the business logic itself would need to 
  copy the message contents into the message memory given by the middleware.

.. need:: To publish a message, the business logic passes ownership to the publisher port.
  :id: PIPC_COM_PUB_0002
  :status: open
  :links: PIPC_COM_0000, PIPC_COM_0001

  "Ownership" means that one and only one software entity has the right to access the message.
  Zero-copy implementations must leave the written memory in place and only pass the right to access it
  from the publisher to to the subscribers.

.. need:: It must be prevented that business logic can modify the message after passing ownership to the publisher port.
  :id: PIPC_COM_PUB_0003
  :status: open
  :links: PIPC_COM_PUB_0002

  The design shall ensure that the business logic can not execute a write to that message as soon as the middleware
  passed access to the subscribers.

  Possible safe guards: C++ move semantics; either execute business logic or publisher_port, never concurrent.

.. need:: Memory of a message must not be reused for loaning, before all subscribers signalled that they don't use it anymore.
  :id: PIPC_COM_PUB_0004
  :status: open
  :links: PIPC_COM_0000

  Obviously all reads have to be finished in order to use a message's memory for writing again.

The publisher port will finish as fast as possible, as soon as all subscribers have been notified.
Then, an undefined time later, the subscribers will be able to access the message.
Subscriber ports can either just record that a message arrived and be polled, or wake up a blocked
thread and realize a data trigegr for processing.

.. uml:: one_to_n_sequence_diagram.puml
