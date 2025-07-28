.. highlight:: cpp

Messaging Patterns
******************

All you need to know about design patterns for messaging is located in here.

Let's start with naming conventions, which facilitate the interpretation of messages and the expectation they imply to handling them.
We distinguish between the following types of messages:

Request
  A request from one peer to another to do something for the requester.
  Sending a request implies receiving a reply at a later point in time.

Reply
  The response to the related request message.

Indication
  An indication is a statement that something has happened.
  It implies receiving a reply similar to a request, but the reply is only
  a confirmation that the indication has been received.

Notification
  A notification is, similar to an indication, a statement that something has happened.
  Unlike an indication, a notification is a one-way message and never gets replied to.


Variant Messages
================

In our communication middleware, message contents have to be clearly defined, so that the communicating entities know what they are talking about.
The message patterns can be quite simple to rather complex. The following examples show use cases with increasing complexity:

- Pub/Sub Events: A subscriber knows that the message it receives will be a Notification message with the data of the event.
- Remote Prodecure Calls: Client & Server know that they talk about the same method with given input & output values.
  The Server knows that it will receive a Request message, which corresponds to the method's input values, while the Client
  can expect to receive a Reply message containing the output values.
- Service Discovery: The Client can send a collection of different messages to the Server (FindService, FindProviderId, StopOfferNotification...).
  Every message can be completely different.
  

In order to support the required variety of different messages within PIPC without having to assign a separate port for every
different message, we apply the "Variant Message" pattern. It's basically about (surprise!) using a Variant to distinguish between the message types.
PIPC provides a custom data type "TrivialVariant", which is a subset of C++17's std::variant and currently only supports trivial types.

Below you can find an example for the Variant Message pattern::

  namespace MyMsgs
  {
  /** @brief Send some integer. */
  struct MagicIntNotification
  {
    int number;
  };

  /** @brief Send some float.  */
  struct MagicFloatNotification
  {
    float number;
  };

  /** @brief Request to add something up. */
  struct AddRequest
  {
    int a;
    int b;
  };

  /** @brief The reply to the add request from before. */
  struct AddReply
  {
    int sum;
  };

  /** @brief A list of all messages. */
  enum Type
  {
      kMagicIntNotification = 0,
      kMagicFloatNotification,
      kAddRequest,
      kAddReply
  };
  /** @brief The Variant holding all possible messages (declaration order must match the enum). */
  using Container = utils::TrivialVariant<MagicIntNotification, MagicFloatNotification, AddRequest, AddReply>;
  } // namespace ClientMsgs

  /** @brief Variant Message MyMsg, which can be used to send any message included in this. */
  using MyMsg = MyMsgs::Container;


Upon declaring MyMsg with the above pattern, a Variant Message of it can be sent by emplacing the desired type into it.
The receiver can then find out about its content by using the index() function, just like with std::variant::

  void receive(const MyMsg& msg)
  {
    switch(msg.index())
    {
      case MyMsgs::kMagicIntNoficiation:
        doIntSorcery(msg.get<MyMsgs::MagicIntNotification>().number);
        break;
      case MyMsgs::kMagicFloatNofication:
        doFloatWitchcraft(msg.get<MyMsgs::MagicFloatNotification>().number);
        break;
      case MyMsgs::kAddRequest:
        auto& vals = msg.get<MyMsgs::AddRequest>();
        auto sum = vals.a + vals.b;
        MyMsg reply;
        reply.emplace<MyMsgs::AddReply>(reply);
        send(reply);
        break;
    }
