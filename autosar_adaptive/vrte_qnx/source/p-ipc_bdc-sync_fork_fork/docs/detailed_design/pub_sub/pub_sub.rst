pub_sub
#######

The pub_sub component provides the app layer and corresponding Publisher and Subscriber classes to support Pub/Sub communication,
with and without zero-copy messaging.


Message Protocol
****************

The following messages are available in the Pub/Sub's app layer:

.. list-table:: Subscriber Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - SubscriptionIndication
     - Inform the Publisher to subscribe the Subscriber
     - Max Sample Count requested
   * - UnsubscriptionIndication
     - Inform the Publisher to unsubscribe the Subscriber
     - N/A

.. list-table:: Publisher Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - SubscriptionAcknowledge
     - Confirmation of a SubscriptionIndication
     - Max Sample Count supported
   * - UnsubscriptionAcknowledge
     - Confirmation of a UnsubscriptionIndication
     - N/A
   * - UnsubscriptionNotification
     - Inform about a forced unsubscription
     - N/A


Classes
***************

Overview of the main classes for Publishers and Subscribers:

.. uml:: Publisher_Classes.puml

.. uml:: Subscriber_Classes.puml

The diagrams show the classes for Publishers and Subscribers for self-contained as well as loan-restitute variants.
The classes are specifically designed to minimize code size (they are going to be available in a shared library later).


State Diagrams
***************

Besides the session's offer state, the Publisher has an offer state for subscriptions, which represents whether subscription requests will be processed or not.
With this functionality, subscribers can be put on halt but still stay connected to the publisher.
If the Publisher stops offering subscriptions, all users who desire subscription will be put to subscription pending state.
Vice versa if the Publisher starts offering subscriptions again, all users who desire subscription will be put to subscribed state.

.. uml:: Publisher_States.puml


The Subscriber states are more diverse:
We distinguish between a "public" state, which is part of the external API of the Subscriber, and an internal state with logical dependencies towards
the session layer.

.. uml:: Subscriber_PublicStates.puml

.. uml:: Subscriber_InternalStates.puml


Sequence Diagrams
*****************

The following diagram shows a detailed example of sending & receiving a value via Pub/Sub.
It shows all involved layers, including the optional invocation of a callout function on the usr layer upon message reception
exemplifying the `tryReceive`, `registerEventReceivedCbk` methods of the subscriber API as well the `send` method of the publisher
API.

.. uml:: PubSub_SendReceive.puml

In the zero copy case:

.. uml:: PubSub_SendReceiveZeroCopy.puml

The following diagram shows how `subscribe`, `unsubscribe`, `registerSubscriptionStateChangeCbk` methods of the public interface of
the subscriber perform a subscribe and unsubscribe with a corresponding subscription state change.

.. uml:: Subscriber_SubscribeStateChange.puml

Subscribe with a specific maxSampleCount( only for zero copy case) :

.. uml:: Subscriber_SubscribeStateChangeMaxSampleCount.puml

The following diagram shows how `StopOfferSubscription` method of the Publisher works.

.. uml:: Publisher_StopOfferSubscription.puml

API (doxygen)
*************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1pub__sub.html>`_.
