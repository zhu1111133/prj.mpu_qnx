.. _PRS_SOMEIPServiceDiscoveryProtocol:

#########################################################
SOME/IP Service Discovery Protocol Specification EXTENDED
#########################################################

*************************
Introduction and overview
*************************

This protocol specification specifies the format, message sequences and semantics of the Protocol SOME/IP Service Discovery (SOME/IP-SD).

The main tasks of the Service Discovery Protocol are communicating the availability of functional entities called services in the in-vehicle communication as well as controlling the send behavior of event messages. This allows sending only event messages to receivers requiring them (Publish/Subscribe). The solution described here is also known as SOME/IP-SD (Scalable service-Oriented MiddlewarE over IP - Service Discovery).


Purpose and meaning of 7 digits notation
=========================================

- The purpose of splitting requirements into atomic requirements it was to keep track of what is tested or implemented more easily from big requirements (e.g. Diagrams).
- The approach of choosing 7 digits instead of 5 for new PRS Extended requirements was to highlight with first 5 digits required the number of diagram and 2 optional digits to highlight the transition that corresponds with the one from the diagram.
- For example PRS_SOMEIPSD_EXT_0000223, can be interpreted as:

   - An external requirement.
   - First 5 digits 00002 highlight 2nd diagram (stm SD Client State Machine).
   - Last 2 digits 23 highlight 23 transition from the diagram.

Applicability of the protocol
=============================

SOME/IP SD can be used for service discovery in automotive vehicle networks.


Constraints and assumptions
---------------------------

The SOME/IP-SD has the following constraints:

- SOME/IP-SD supports only IP based communication.
- The network communication design has to consider the following limitations, if a client service subscribes with an client service multicast endpoint announced via a Multicast option:

  - Communication which is based on a point to point connection may not be working properly (e.g. End to end related communication, IPsec communication)
  - Initial events have to be used carefully, because all client services subscribed with the same multicast endpoint to the same server service, receive the initial events every time a new client service is subscribed with the same multicast endpoint to the same server service



Dependencies
============


Dependencies to other protocol layers
-------------------------------------

SOME/IP-SD depends on SOME/IP. SOME/IP itself supports both TCP and UDP communications but SOME/IP SD is constraint to use SOME/IP only over UDP (See [:need:`PRS_SOMEIPSD_00220`]).

.. _`SOME/IP-SD Dependencies to other protocol layers`:

.. figure:: img/SOME-IP-SD-Dependencies.png
   
   SOME/IP-SD Dependencies to other protocol layers
   

**********************
Protocol specification
**********************


SOME/IP Service Discovery (SOME/IP-SD)
======================================


General
-------

SOME/IP-SD is used to

- Locate service instances.
- Detect if service instances are running.
- Implement the Publish/Subscribe handling.

Inside the vehicular network service instance locations are commonly known; therefore, the state of the service instance is of primary concern. The location of the service (i.e. IP-Address, transport protocol, and port number) are of secondary concern.


Terms and Definitions
^^^^^^^^^^^^^^^^^^^^^

.. note:: Diagram with numbered transitions corresponding to PRS_SOMEIPSD_00434

.. figure:: img/Server_State_Machine.png
   :scale: 75 %

.. sw_req:: PRS_SOMEIPSD_EXT_0000101
   :id: PRS_SOMEIPSD_EXT_0000101
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point SD Server State Machine(Service)
    #. TO Not Ready
    #. WITH [ifstatus!=up_and_configured or service-status==down]
    #. Corresponding to transition No. 1

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000101
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000102
   :id: PRS_SOMEIPSD_EXT_0000102
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point SD Server State Machine(Service)
    #. TO Not Ready
    #. WITH [ifstatus==up_and_configured or service-status==up]
    #. Corresponding to transition No. 2

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000102
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000103
   :id: PRS_SOMEIPSD_EXT_0000103
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Not Ready
    #. TO Ready
    #. WITH if-status-changed() or service-status-changed() [ifstatus==up_and_configured and service-status==up]
    #. Corresponding to transition No. 3

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000103
      
      #. From Ready to Not Ready by service down (arrow 5) and back again to Ready (arrow 3), which is verified
      #. From Ready to Not Ready by ifstatus change (arrow 4) and back again to Ready (arrow 3), which is verified
      #. From Initial to Not Ready (arrow 1) and from Not Ready to Ready (arrow 3), which is currently not working

.. sw_req:: PRS_SOMEIPSD_EXT_0000104
   :id: PRS_SOMEIPSD_EXT_0000104
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Ready
    #. TO Not Ready
    #. WITH if-status-changed [ifstatus!=up_and_configured] /clearAllTimers()
    #. Corresponding to transition No. 4

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000104
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000105
   :id: PRS_SOMEIPSD_EXT_0000105
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Ready
    #. TO Not Ready
    #. WITH service-status==down /clearAllTimers() and send(StopOfferService)
    #. Corresponding to transition No. 5

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000105
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000106
   :id: PRS_SOMEIPSD_EXT_0000106
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM TimerSet
    #. OF Initial Wait Phase
    #. TO Repetition Phase
    #. WITH Timer expired /send(OfferService)
    #. Corresponding to transition No. 6

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000106
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000107
   :id: PRS_SOMEIPSD_EXT_0000107
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM TimerSet
    #. OF Repetition Phase
    #. TO TimerSet
    #. OF Repetition Phase
    #. WITH receive(FindService) /waitAndSend(OfferService)
    #. Corresponding to transition No. 7

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000107
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000108
   :id: PRS_SOMEIPSD_EXT_0000108
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM TimerSet
    #. OF Repetition Phase
    #. TO TimerSet
    #. OF Repetition Phase
    #. WITH Timer expired [run<REPETITIONS_MAX] /send(OfferService) and run++ setTimer((2^run)*REPETITIONS_BASE_DELAY)
    #. Corresponding to transition No. 8

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000108
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000109
   :id: PRS_SOMEIPSD_EXT_0000109
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM TimerSet
    #. OF Repetition Phase
    #. TO Main Phase
    #. WITH Timer expired [run==REPETITIONS_MAX]
    #. Corresponding to transition No. 9

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000109
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000110
   :id: PRS_SOMEIPSD_EXT_0000110
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Ready
    #. TO Initial Wait Phase
    #. Corresponding to transition No. 10

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000110
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000111
   :id: PRS_SOMEIPSD_EXT_0000111
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Initial Wait Phase
    #. TO Timer Set
    #. OF Initial Wait Phase
    #. WITH SetTimerInRange(INITIAL_DELAY_MIN,INITIAL_DELAY_MAX)
    #. Corresponding to transition No. 11

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000111
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000112
   :id: PRS_SOMEIPSD_EXT_0000112
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Repetition Phase
    #. TO Timer Set
    #. OF Repetition Phase
    #. WITH [REPETITIONS_MAX>0] /run=0 setTimer((2^ run)*REPETITIONS_BASE_DELAY)
    #. Corresponding to transition No. 12

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000112
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000113
   :id: PRS_SOMEIPSD_EXT_0000113
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Repetition Phase
    #. TO Main Phase
    #. WITH [REPETITIONS_MAX==0]
    #. Corresponding to transition No. 13

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000113
      
      The transition is correct as specified in PRS_SOMEIPSD_00434


.. sw_req:: PRS_SOMEIPSD_EXT_0000114
   :id: PRS_SOMEIPSD_EXT_0000114
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Main Phase
    #. TO Timer Set
    #. OF Main Phase
    #. WITH /setTimer(CYCLIC_ANNOUNCE_DELAY) and send(OfferService)
    #. Corresponding to transition No. 14

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000114
      
      The transition is correct as specified in PRS_SOMEIPSD_00434


.. sw_req:: PRS_SOMEIPSD_EXT_0000115
   :id: PRS_SOMEIPSD_EXT_0000115
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Timer Set
    #. OF Main Phase
    #. TO Timer Set
    #. OF Main Phase
    #. WITH Timer expired /setTimer(CYCLIC_ANNOUNCE_DELAY) and send(OfferService)
    #. Corresponding to transition No. 15

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000115
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. sw_req:: PRS_SOMEIPSD_EXT_0000116
   :id: PRS_SOMEIPSD_EXT_0000116
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Timer Set
    #. OF Main Phase
    #. TO Timer Set
    #. OF Main Phase
    #. WITH receive(FindService) /waitAndSend(OfferService)
    #. Corresponding to transition No. 16

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000116
      
      The transition is correct as specified in PRS_SOMEIPSD_00434

.. note:: Diagram with numbered transitions corresponding to PRS_SOMEIPSD_00435

.. figure:: img/Client_State_Machine.png
   :scale: 45 %

.. sw_req:: PRS_SOMEIPSD_EXT_0000201
   :id: PRS_SOMEIPSD_EXT_0000201
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point SD Client State Machine(Service)
    #. TO Not Requested
    #. WITH [Service Not Requested]
    #. Corresponding to transition No. 1

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000201
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000202
   :id: PRS_SOMEIPSD_EXT_0000202
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point SD Client State Machine(Service)
    #. TO Requested_but_not_ready
    #. WITH Service Requested and (ifstatus!=up_and_configured)
    #. Corresponding to transition No. 2

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000202
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000203
   :id: PRS_SOMEIPSD_EXT_0000203
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point SD Client State Machine(Service)
    #. TO Searching for Service
    #. WITH Service Requested and ifstatus==up_and_configured
    #. Corresponding to transition No. 3

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000203
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000204
   :id: PRS_SOMEIPSD_EXT_0000204
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Not Requested TO Service Not Seen
    #. Corresponding to transition No. 4

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000204
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000205
   :id: PRS_SOMEIPSD_EXT_0000205
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Not Requested TO Requested_but_not_ready
    #. WITH InternalServiceRequest and [ifstatus!=up_and_configured]
    #. Corresponding to transition No. 5

   .. note:: This transition is duplicated with transition 29

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000205
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000206
   :id: PRS_SOMEIPSD_EXT_0000206
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Not Seen
    #. TO Service Seen
    #. WITH receive(OfferService) and /setTimer(TTL)
    #. Corresponding to transition No. 6

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000206
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000207
   :id: PRS_SOMEIPSD_EXT_0000207
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Repetition Phase
    #. TO Stopped
    #. WITH Repetition Expired
    #. Corresponding to transition No. 7

   .. note:: This transition is duplicated with transition 12

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000207
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000208
   :id: PRS_SOMEIPSD_EXT_0000208
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Repetition Phase
    #. TO Stopped
    #. WITH receive(StopOfferService)
    #. Corresponding to transition No. 8

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000208
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000209
   :id: PRS_SOMEIPSD_EXT_0000209
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Stopped
    #. TO Service Not Seen
    #. WITH [ServiceNotRequired]
    #. Corresponding to transition No. 9

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000209
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000210
   :id: PRS_SOMEIPSD_EXT_0000210
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Seen
    #. TO Service Not Seen
    #. WITH if-status-changed() [ifstatus!=up_and_configured]
    #. Corresponding to transition No. 10

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000210
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000211
   :id: PRS_SOMEIPSD_EXT_0000211
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Seen
    #. TO Service Not Seen
    #. WITH Timer expired (TTL)
    #. Corresponding to transition No. 11

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000211
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000213
   :id: PRS_SOMEIPSD_EXT_0000213
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Seen
    #. TO Service Not Seen
    #. WITH receive(StopServiceOffer)
    #. Corresponding to transition No. 13

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000213
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000214
   :id: PRS_SOMEIPSD_EXT_0000214
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Seen
    #. TO Service Seen
    #. WITH receive(ServiceOffer) /resetTimer(TTL)
    #. Corresponding to transition No. 14

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000214
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000215
   :id: PRS_SOMEIPSD_EXT_0000215
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Seen
    #. TO Service Ready
    #. WITH InternalServiceRequest [ifstatus==up_and_configured]
    #. Corresponding to transition No. 15

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000215
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000216
   :id: PRS_SOMEIPSD_EXT_0000216
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Ready
    #. TO Service Seen
    #. WITH [ServiceNotRequest]
    #. Corresponding to transition No. 16

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000216
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000217
   :id: PRS_SOMEIPSD_EXT_0000217
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Ready
    #. TO Service Ready
    #. WITH receive(OfferService) /resetTimer(TTL)
    #. Corresponding to transition No. 17

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000217
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000218
   :id: PRS_SOMEIPSD_EXT_0000218
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Ready
    #. TO Stopped
    #. WITH receive(StopOfferService) /chancelTimer(TTL)
    #. Corresponding to transition No. 18

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000218
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000219
   :id: PRS_SOMEIPSD_EXT_0000219
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Stopped
    #. TO Service Ready
    #. WITH receive(OfferService) /resetTimer(TTL)
    #. Corresponding to transition No. 19

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000219
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000220
   :id: PRS_SOMEIPSD_EXT_0000220
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Ready
    #. TO Searching for Service
    #. WITH Timer expired (TTL)
    #. Corresponding to transition No. 20

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000220
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000221
   :id: PRS_SOMEIPSD_EXT_0000221
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Searching for Service
    #. TO Service Ready
    #. WITH receive(OfferService) /setTimer(TTL)
    #. Corresponding to transition No. 21

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000221
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000222
   :id: PRS_SOMEIPSD_EXT_0000222
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Searching for Service
    #. TO Requested_but_not_ready
    #. WITH if-status-changed() [ifstatus!=up_and_configured] and /cancelTimer(TTL)
    #. Corresponding to transition No. 22

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000222
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000223
   :id: PRS_SOMEIPSD_EXT_0000223
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Requested_but_not_ready
    #. TO Searching for Service
    #. WITH if-status-changed() [ifstatus==up_and_configured]
    #. Corresponding to transition No. 23

   .. note:: This transition is partially verified, PRS_SOMEIPSD_EXT_0000202 must be verified to verify this PRS as well


   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000223
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000224
   :id: PRS_SOMEIPSD_EXT_0000224
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Searching for Service
    #. TO Initial Wait Phase
    #. Corresponding to transition No. 24

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000224
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000225
   :id: PRS_SOMEIPSD_EXT_0000225
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Initial Wait Phase
    #. TO Timer Set
    #. OF Initial Wait Phase
    #. WITH /setTimerInRange(INITIAL_DELAY_MIN, INITIAL_DELAY_MAX)
    #. Corresponding to transition No. 25

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000225
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000226
   :id: PRS_SOMEIPSD_EXT_0000226
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Timer Set
    #. OF Initial Wait Phase
    #. TO Repetition Phase
    #. WITH TimerExpired /send(FindService)
    #. Corresponding to transition No. 26

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000226
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000227
   :id: PRS_SOMEIPSD_EXT_0000227
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Repetition Phase
    #. TO Timer Set
    #. OF Repetition Phase
    #. WITH [REPETITONS_MAX>0] /run=0 setTimer((2^run)*REPETITIONS_BASE_DELAY)
    #. Corresponding to transition No. 27

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000227
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000228
   :id: PRS_SOMEIPSD_EXT_0000228
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Timer Set
    #. OF Repetition Phase
    #. TO Timer Set
    #. OF Repetition Phase
    #. Corresponding to transition No. 28

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000228
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. sw_req:: PRS_SOMEIPSD_EXT_0000230
   :id: PRS_SOMEIPSD_EXT_0000230
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Not Seen
    #. TO Searching for Service
    #. WITH InternalServiceRequest and [ifstatus==up_and_configured]
    #. Corresponding to transition No. 30

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000230
      
      The transition is correct as specified in PRS_SOMEIPSD_00435

.. note:: Diagram with numbered transitions corresponding to PRS_SOMEIPSD_00466

.. figure:: img/Subscribe_State_machine.png
   :scale: 100 %

.. sw_req:: PRS_SOMEIPSD_EXT_0000301
   :id: PRS_SOMEIPSD_EXT_0000301
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Eventgroup_PubSub (Unicast Eventgroup)
    #. TO Service Down
    #. WITH [Service==Down]
    #. Corresponding to transition No. 1

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000301
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000302
   :id: PRS_SOMEIPSD_EXT_0000302
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Eventgroup_PubSub (Unicast Eventgroup)
    #. TO Service UP
    #. WITH [Service==Up]
    #. Corresponding to transition No. 2

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000302
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000303
   :id: PRS_SOMEIPSD_EXT_0000303
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM entry point Service Up
    #. TO Not Subscribed
    #. Corresponding to transition No. 3

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000303
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000304
   :id: PRS_SOMEIPSD_EXT_0000304
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Not Subscribed
    #. TO Subscribed
    #. WITH receive(SubscribeEventgroup) /enableEvents() and  send(SubscribeEventgroupAck)
    #. Corresponding to transition No. 4

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000304
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000305
   :id: PRS_SOMEIPSD_EXT_0000305
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Subscribed
    #. TO Subscribed
    #. WITH receive(SubscribeEventgroup) /send(SubscribeEventgroupAck)
    #. Corresponding to transition No. 5

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000305
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000306
   :id: PRS_SOMEIPSD_EXT_0000306
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Subscribed
    #. TO Not Subscribed
    #. WITH receive(StopSubscribeEventgroup) /disableEvents()
    #. Corresponding to transition No. 6

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000306
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000307
   :id: PRS_SOMEIPSD_EXT_0000307
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Subscribed
    #. TO Not Subscribed
    #. WITH TTL_expired [SubscriptionCounter==1] /disableEvents()
    #. Corresponding to transition No. 7

   .. note:: This requirement is implemented and needs to be verified in the future

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000307
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000308
   :id: PRS_SOMEIPSD_EXT_0000308
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface
   
    #. FROM Service Up
    #. TO Service Down
    #. WITH ServiceDown
    #. Corresponding to transition No. 8

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000308
      
      The transition is correct as specified in PRS_SOMEIPSD_00466

.. sw_req:: PRS_SOMEIPSD_EXT_0000309
   :id: PRS_SOMEIPSD_EXT_0000309
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

    #. FROM Service Down
    #. TO Service Up
    #. WITH ServiceUp
    #. Corresponding to transition No. 9

   .. verify:: Transition is correct
      :id: VC_PRS_SOMEIPSD_EXT_0000309
      
      The transition is correct as specified in PRS_SOMEIPSD_00466
