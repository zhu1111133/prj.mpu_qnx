Protocol purpose and objectives
===============================

Main purpose of the NM protocol is to coordinate one or more groups of ECUs to wake up and shutdown their communication stack synchronously.

The NM algorithm is based on periodic NM messages, which are received by all nodes in a NM cluster. Reception of NM messages indicates that sending nodes want to keep NM cluster awake. If any node does not need communication any more, it stops sending NM messages, but if NM messages from other nodes are received, it postpones transition to sleep mode. Finally, if a dedicated timer elapses because no NM messages are received anymore, every node initiates transition to the sleep mode, the NM node initiate the shutdown of the corresponding (partial) network.

If any node in the NM cluster requires bus-communication, it can keep the NM cluster awake by transmitting NM messages.

