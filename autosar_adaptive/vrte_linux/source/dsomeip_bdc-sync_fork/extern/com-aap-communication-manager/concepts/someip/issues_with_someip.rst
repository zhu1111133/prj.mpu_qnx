********************
Issues with SOME/IP
********************

This file contains some personal ideas about the SOME/IP protocol from the author, Bastian Baetz.

- The name and usage of ports suggests it's a transport layer protocol (SOME/IP vs. UDP/IP TCP/IP), but in fact it isn't.

  - It's a layer 7 Application Layer protocol
  - As a layer 7 protocol, it should not need and deal more than necessary with layer 4 items such as TCP / UDP ports
  - This may not be true for SD (need to find source of the service)

- Event groups are useless. I don't see a need for subgrouping under the grouping possibilities of a service

  - Moreover, they create the need for implicit knowledge of the service structure, disconnecting subscription from event notification
  - In practice, this hinders routing of event notifications, as some layer 4 knowledge is required to distinguish event instances and identify their group
  - They are totally over-engineered, with support for n-to-m assignment, and field support.


- Instance to request assignment is broken.

  - Why do we have instance identifiers in SD, but
  - In events: Nothing at all, instances are identified by their port, but the Request ID is unused.
  - In methods: Some separate client and session ID.

- SD messages need to be sent over a central entity, which may be fine on a uC, but on a uP it actually enforces a central SD deamon with large architectural overhead.
- This may be reasonable for the real service discovery, but for event subscription it's definitely not.

- Fields are nonesense on the transport layer

Proposal
=========

- Events: Publish the instance ID and the eventgroup ID in the request ID field
- Methods: Use the instance ID as client ID + a 16bit session ID -> This does not work, because we need to identify the client!
- Get rid of event groups
- Remove any traces of fields from the spec

Effect
=======
