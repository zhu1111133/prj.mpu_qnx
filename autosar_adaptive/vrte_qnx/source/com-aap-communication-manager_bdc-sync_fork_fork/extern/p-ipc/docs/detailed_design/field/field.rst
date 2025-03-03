field
#####

Briefly explained, a field is an extension of an event which holds the information about the latest sent value.
If any User subscribes to such a field, the publisher sends a notification with the latest known value.
Therewith, the User does not have to wait until the next event might or never occurs on Publisher side.
An important information is the fact, that as a Subscriber, the field notification is a normal event. The extension is on Publisher side.
Transferring this brief description to PIPC, the field component extends the :doc:`../pub_sub/pub_sub` component to provide the field functionality. The field extends:

- activateSubscriber(...), sends an initial Datagram to the subscriber after the successful subscription.
- startOfferSubscription(...), it sends an initial Datagram if any subscriber is already registered as activeSubscriber. Therewith, receives each pending Subscriber immediately after the subscription the latest sample.

The activation of any Subscriber is a standard use case of the field. Subscriptions are processed immediately or subscriptions can be temporarily revoked and requests deferred with startOfferSubscription/stopOfferSubscription, for example if this is required in a gateway scenario. Details can be found in :doc:`../pub_sub/pub_sub`.

Message Protocol
****************

The message protocol is not extended and relates to the messages of :doc:`../pub_sub/pub_sub`.

Classes
*******

The field::LoanPublisher is an Injector Class, which injects the field::LoanPublisherPtmpLayer into the pub_sub::LoanPublisher.
It does not override or provide any additional function.
Whereas the field::LoanPublisherPtmpLayer Class overwrites most of the pub_sub::LoanPublisherPtmpLayer functions.
The class introduces an internal debitor handling and a currentLoanId\_. 
These members are required to provide the specified functionality of fields, that once a Subscriber is subscribed, all existing Subscribers are going to be notified about the last known sample of the field.
This mechanism is achieved, by storing the currentLoanId\_ (to get the last Sample) and adding the field::LoanPublisherPtmpLayer as a Debitor of itself (Details in the Activity Diagram).
To do so, the MSB of the activeSubscribers\_ member of the Base Class is utilized. Thus, a field can provide PIPC_MAX_USERS_PER_PROVIDER - 1 field subscribers instead of PIPC_MAX_USERS_PER_PROVIDER event subscribers.
The Pub/Sub-Classes in the Class diagram below represent just those functions, which are relevant for this field component. The details about the Base Classes can be found in :doc:`../pub_sub/pub_sub`.

.. uml:: FieldPublisher_Subscriber_Classes.puml

State Diagrams
**************

The states are not extended. All states are described in :doc:`../pub_sub/pub_sub`.

Activities
**********

The shown activities describe the offering of a field and the successful subscription from the Publisher point of view. It is based on the standard sequence of:

1. SendData is invoked first by the publishing User.
2. A subscribing User sends a subscription indication, means the publisher receive()s it.
3. In addition a stopOfferSubscription activity for an exemplary Gateway use case.

The most important extension which is introduced by the field::LoanPublisherPtmpLayer Class is, that it registers itself as debitor of any Creditor loan which is created.
This prevents the deletion of the loan if no debitors reside anymore. This can be the case, if sendData is invoked and no subscription is set active.
But exactly this behavior shall be achieved by the field component. Therefore, the MSB of the debitor states is reserved to be used as InternalDebitorState\_.
This InternalDebitorState\_ is set as debitor for each created Creditor loan and therewith the deletion of the Loan is prevented. 
Therewith, the Loan can be stored in the currentLoanId\_ member of the field::LoanPublisherPtmpLayer Class and used to send the latest known sample.
Such a case is shown in the Activity diagram below (Point 1):

.. uml:: Field_Publish_Subscribe_sendData_Activity.puml

After the above activity, a potential subscription indication can be received, which leads to the activity below (Point 2).
It shows, that if no currentLoanId\_ is set, what indicates that no sendData(..) has been ever invoked during the lifetime of the field::LoanPublisherPtmpLayer object, no notification will be sent to the subscriber.

.. uml:: Field_Publish_activateSubscriber_Activity.puml

An activity, which can occur for example in a gateway use case, that stopOfferSubscription() and then startOfferSubscription() is invoked. 
The member of a Pub/Sub Class is initialized by default with startOfferSubscription\_ = true. 
In a Gateway use case, it might happen that the subscription offering is stopped (= false) and invoked (= true). 
In the case of startOfferSubscription(), the startOfferSubscription() of the parent class is used: pub_sub::LoanPublisherPtmpLayer.
However, for stopOfferSubscription() we need additionally to restitute the loan and reset it.

.. uml:: Field_Publish_stopOfferSubscription.puml

API (doxygen)
*************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1field.html>`_.
