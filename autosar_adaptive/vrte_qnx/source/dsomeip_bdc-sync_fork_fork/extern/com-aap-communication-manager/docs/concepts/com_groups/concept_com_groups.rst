**********************************
Communication Groups VRTE Concpet
**********************************

Introduction
=============
Give a brief evaluation on new AUTOSAR concept "Communication Groups" in ar20-11.

If communication groups are rarely used and not important for the overall performance,
it is possible to base the group concept on existing communication primitives.
This is the scope of the concept below.

Of course it is also possible to introduce new communication primitives to support communication groups.
The decision can only be taken once more information about the use-cases is available.

Concept
========

.. uml:: comp_com_groups.puml

The image depicts the components involved in a Communication Group setup.
Basically, the ComGroupServer will have a proxy instance for each client "under the hood".
Clients are found via a (permanently running?) StartFindService call (static function in the ServiceProxy).
On broadcast, the ComGroupServer iterates over all active proxy instances and sends out a copy of the same message.

ComGroupClients have a service skeleton under the hood each.
They can join the group by offering that service.

Questions
==========
From more fundamental to details.

1. Do we have enough use cases for this concept?
    IMHO, it's possible to manually implement the concept for a single user with reasonable effort.
    If the number of users are ~1, this is less effort than implementing generators etc. for the concept.

2. Why have a response event at all?
    method::msg could have a response, which is returned and collected by the server.

    However, "deferred" method request handling (i.e. don't fulfill the promise immediately, but later) is currently not possible in VRTE.
    But this is a technical debt of VRTE and actually mandated by AUTOSAR.

    Advantage of event: Multi-step responses possible.

3. How to technically hide the fact that there are multiple proxies getting responses etc.?
    Might work out with a default event handler and ``future.then()`` method which points to the same user-provided implementation, injecting the clientID on the fly.

4. How to handle the clientID?
    In fact this could be an abstraction in the Server only.
    So communication only happens via ara::com instance ID, but this is mapped to a number in the ComGroupServer.

5. Do we need a priori knowledge of the client IDs?
    In above idea, the ids would be created on the fly, so no "coding time" knowledge of the IDs are possible.
    -> Instance Specifier abstraction might help, but that's something else than the client ID.

6. Dynamic creation of proxy instances in the server?
    Might be necessary, but without upper bound problematic wrt safety.
