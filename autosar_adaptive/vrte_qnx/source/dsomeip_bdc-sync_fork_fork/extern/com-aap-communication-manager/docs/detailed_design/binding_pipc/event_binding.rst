Event Binding Detailed Design
#############################

The event binding provides **Event Receiver** classes for handling the subscriber side in the proxy,
and **Event Sender** classes for the publisher side in the skeletons.

Each of this class can have one of these properties:

- Serialized or unserialized data transfer
- Non-S2S or S2S (signal-based binding) 

.. note:: Currently, the unserialized version is not used.

These classes are the glue code for using the pipc::pub_sub components for ara::com event calls.

Event Receiver
**************

Overview of event receiver classes:

TODO

Dead Event Receiver (IAM)
*************************

On event registration to arapipcd, the IAM lib is used to check if the component has required configured grant.
A grantDenied flag is set in the pipc::rte layer which is checked on any event API call:

.. uml:: iam_event_sequence.puml

Code documentation
^^^^^^^^^^^^^^^^^^

.. doxygenclass:: com::binding_pipc::EventSubscriber
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::EventSubscriberBase
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::EventSubscriberSerialized
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::S2SEventSubscriber
   :project: VRTE
   :members:


Event Sender
************

.. doxygenclass:: com::binding_pipc::EventPublisher
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::EventPublisherSerialized
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::EventPublisherSerializedBase
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::S2SEventPublisher
   :project: VRTE
   :members:
