# Concept Ideas for introducing a protocol stack in PIPC

In PIPC we currently do message handling in the following way:
The dispatch mechanism is designed to invoke a certain callback function with only one indirection, and this callback should
handle the incoming message as fast as possible.
Currently there are generally two callbacks per component, one handling control messages and the other one handling data messages.
This gives benefits for performance, since the data port callback handles exactly one message type and can very quickly process incoming data.
On the other hand the control port callback handles different types of messages for more complex tasks, so it takes longer but does not matter for performance.
Also the code handling control ports can be the same for all components of a type, so we have less code bloat.

The control port callback always addresses something like a highest-layer endpoint, though.
Pub/Sub is mixed up with session handling, strictly speaking we dont have a pure Pub/Sub layer in our implementation.
Subscribing to a service implicitly leads to a connection request, while unsubscribing does not mean
the subscriber gets disconnected; for a zero-copy use case loaned samples are kept and only forcecully reclaimed on a disconnect.

This fuzzy handling is not really nice, as we have neither a pure Pub/Sub layer nor a pure connection layer.
If we had a pure connection layer, we could re-use it for other components (like RPC).

Unfortunately we don't have any layer concept yet, and it's quite difficult to introduce one without sacrificing performance:
Existing layer concepts tend to go through layers back and forth by calling virtual functions and copying message parts again & again,
until the lowest layer is reached to send the message. We could still consider sacrificing performance as long as only the control port callback is affected, though...

Some concepts (and their pitfalls..) are shown here to get a better feeling about was has been tried for protocol layer concepts so far.


## flat_stack: Using a "flat" protocol stack to reuse some functionality

The idea is to use inheritance to incorporate session handling functionality from a base class.
The protocol stack is "flat" in a way, that messages from different layers don't share common header parts & a message to a port still reaches the highest layer first.
The highest layer distinguishes which layer is actually targeted by putting its own messages and the ones
from the lower layer into a Variant Message, which is used for sending and receiving.

So if a subscriber receives a message which is actually meant for the session layer, the following happens:
- The subscriber gets the message and checks the variant index, which relates to a session msg
- It invokes the base class callback, which processes the message
- If the message has led to a change in connection state, the upper layer can override a virtual function "connectionStateChanged" to act upon any changes


### Pitfalls

Too complex to go start with the highest layer just to get down again.
Also we need to tell the lower layer how the variant of the message must look like.
Could be another template param, but in the end the design pattern seems to be too much of a hassle.
Using inheritance is more like a "one-way stack", but we need to be able to traverse it into both directions.


## templated_stack:

Usage of a template-based, and therefore compile-time configurable stack.