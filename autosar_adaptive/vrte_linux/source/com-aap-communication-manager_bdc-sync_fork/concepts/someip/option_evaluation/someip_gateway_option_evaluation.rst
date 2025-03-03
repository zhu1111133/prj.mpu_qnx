SOME/IP Gateway Architecture
*****************************

Introduction
-------------

After some discussions, we evaluate two options for the future architecture of the SOME/IP gateway.

- Option1: Use the current setup, optimize and extend with dynamic configuration capabilities
- Option2: Move SOME/IP functionality (back) to apps, but cut out socket handling (if requried for safety)

This document will provide evaluation of the options.

Comparison
-----------

.. csv-table:: Comparison of Option 1 and 2
  :file: someip_gateway_comparison_opt1_opt2.csv
  :widths: 20, 40, 40
  :header-rows: 1

Option 1
---------

.. uml:: COMP_someip_gw_opt1.puml


Implementation characteristics:

- Sent over IPC are individual SOME/IP messages of event/method handling instances

  - In fact, this would be dsomeip messages, with additional information

- User library, is a (mostly?) stateless hull, all user calls are forwarded to gateway
  
  - Effect: Static setup of IPC route between process and gateway.
  - Effect: One IPC channel/port per event / method

- Threading mechanism in dsomeip is not so useful anymore, because the callback only forwards to IPC channel.
- IPC threading mechanism required both for IPC reception in GW and the same in user lib (relation to method modes!)

Questions for normal messages:

- For event/method forwarding: Do we support sending multiple instances of one event?

  - Yes, we do, because dsomeip::message actually is more than a someip packet.

- Sending path: Send dsomeip::messages to one central receiver, which forwards to dsomeip lib.
  
  - Sending path actually supports single receiver port for all messages.
  - IPC gateway receives all messages and forwards to dsomeip_lib via call to ``application`` interface.

- Reception path: Registration of callbacks in dsomeip lib necessary
  
  - Callbacks work per event / method
  - Individual ports per event instance? IPC mechanism required for this
  - Efficient multiplication necessary? (n receivers)
  - IPC gateway needs to maintain these routes, i.e. open IPC ports, ensure callbacks use the right ports.

Questions for Service Discovery:

- We don't want the full subscriber list in user lib, but do we maintain a subscription state in the user library?

  - Would impact need to forward notifications to the gateway.

Questions for Configuration:

- New configuration interface and messages from application?
- Or trigger to re-read json files?
- Possible to dynamically add to lib? E.g. via extended sd_message?
- Sent via offer / find / subscribe?
- I (Bastian) would like to have some "app triggers its own config read in gateway"


Option 2
---------

.. uml:: COMP_someip_gw_opt2.puml

As discussed, separation of libsocket and ASIL application is required.
Thus, option 3 is not evaluated.

Implementation characteristics:

- Full someip code (routes, subscriptions, ...) is in app
  
  - App also "pays" for execution
  
- socket separation in the form of ``portxyz->sendTo(dest, message)`` on the send path
- on message reception, message and sender information (ip + port) need forwarding to the libsomeip part in app process
  
  - for routing, the socket handling part needs to know the IPC port <-> Service ID relation. TODO: Check again if sufficient.
  
- IPC routes are between process and individual port handling objects (i.e. one per open network port).

Questions for normal messages:

- Location of "protocol handler" part is arguable, may be different process than SD
- dsomeip lib will only need to handle SOME/IP services of one process (not of all)
- status handling and message processing in application process


Questions for Service Discovery

- SD messages still need to be sent to SD gateway (unless we explore a partly distributed SD).
- SD would forward all offer/find/subscribe messages to "interested parties" (who is this)
- Which configuration is required for individual SDs?
- If I get this right, TCP connections would be opened on subscription, but also need to be re-established on connection loss

  - Effect: Some ``connect(dest)`` call for TCP required for requried service ports.
