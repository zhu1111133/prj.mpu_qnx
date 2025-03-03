#############################
Product Documentation SOME/IP
#############################

*************
Introduction
*************

..
    *Mandatory:
    Give a brief introduction on the FC (corresponding to the chapter 1 
    of the SWS for the AUTOSAR components) and describe in a few words the 
    general task and the purpose of the FC. In other words, the chapter 
    shall give an answer to the questions "What?", "For what?" and "How?".
    Provide information on the Autosar Release version applied*

Introduction SOME/IP
"""""""""""""""""""""
This protocol specification specifies the format, message sequences and semantics of the
AUTOSAR Protocol "Scalable service-Oriented MiddlewarE over IP(SOME/IP)".
SOME/IP is an automotive/embedded communication protocol which supports remote
procedure calls, event notifications and the underlying serialization/wire format.
The only valid abbreviation is SOME/IP. Other abbreviations (e.g. Some/IP) are wrong and
shall not be used.


Introduction SOME/IP Service Discovery
""""""""""""""""""""""""""""""""""""""
This protocol specification specifies the format, message sequences and semantics of
the Protocol SOME/IP Service Discovery (SOME/IP-SD).
The main tasks of the Service Discovery Protocol are communicating the availability of
functional entities called services in the in-vehicle communication as well as controlling
the send behavior of event messages. This allows sending only event messages to receivers requiring them (Publish/Subscribe).
The solution described here is also known as SOME/IP-SD (Scalable service-Oriented MiddlewarE over IP - Service Discovery).

************
Interaction
************
 
..
    *Mandatory: 
    Explain the place of the FC in the architecture, including the input 
    and output flows with other components. For example make a picture with 
    your FC in the middle and all others having interactions with it 
    around, linked by arrows. (see ARC42 Business and Technical Context)*

.. uml:: ../architecture/dsomeip_overall_design.puml

Dsomeip has interfaces for communcation with COM (Communication Management) which is a Functional Cluster within the Adaptive Platform architecture.
The connection is made through a communication bridge and the data is sent via a network stack.
For instance an AUTOSAR application providing a service with an event needs to model the service and
event via VRTE Adaptive Studio. This modelling gets transformed into standard AUTOSAR arxml. Out of this
arxml VRTE tools generate C++ source code classes. 

*******************************
Features / Main Functionalities
*******************************

..
    *Mandatory:
    Describe the features of the FC, i.e. which are the key intentions 
    of its actions. By reading only this chapter, the reader shall get a complete 
    overview of the general functionality and behavior of the FC without going into 
    API-specific details.*

SOME/IP support a wide range of middleware solution features:

1.Serialization:
  - Serialization describes the way data is represented in protocol data units (PDUs) as payload of either UDP or TCP messages, transported over an IP-based automotive in-vehicle network.

2.Remote Procedure Call(RPC):
  - A method call from one ECU to another that is transmitted using messages.
  - SOME/IP services support the following messages: Request, Request_no_return, Notification, Response, Error.
       
3.SOME/IP Service Discovery(SD):
  SOME/IP-SD is used to:Locate service instances, detect if service instances are running, implement the Publish/Subscribe handling.
	
********
API List
********

..
    *Mandatory:
    Overview of supported API or link to API documentation (e.g. Doxygen)*

.. toctree::
	:maxdepth: 1
 
	fields.rst

*****************************
Configuration and Integration
*****************************

..
    *Mandatory: 
    Describe how to configure and integrate the FC. If possible, give hints and examples.*

.. uml:: ../architecture/dsomeip_configuration.puml

The deployment of the services with events, methods and fields can be modelled in the VRTE Adaptive Studio in a hadl-file generating arxml-files.
Events provide data that are sent cyclically or on change from the provider to the subscriber.
Methods provide the possibility to the subscriber to issue remote procedure calls which are executed on provider side.
Fields are combinations of one or more of the following three:
- A notifier which sends data on change from the provider to the subscribers.
- A getter which can be called by the subscriber to explicitly query the provider for the value.
- A setter which can be called by the subscriber when it wants to change the value on provider side.
The arxml-files then can be converted in json files. 

.. toctree::
    :maxdepth: 1

    configuration_of_multiple_network_inferfaces.rst


.. toctree::
	:maxdepth: 1
 
	TP_messages.rst

*****************
Known Limitations
*****************

..
    *Mandatory:
    Description of all currently known limitations or link to a seperate document.
    Known Limitations shall be described following the 
    :doc:`known-limitations.rst </docs/misc/documentation/known-limitations` template*

**Known Limitations**: :doc:`known_limitations`

******
HowTos
******

..
    *Optional: 
    Description of the use cases, hints, best practices for the FC, i.e. 
    what the user has to do to configure and deploy the FC, for the typical 
    needs/expectations he can have. Make a sub-chapter for each how to.*

**About packet loss in UDP communication due to waiting for ARP response**

Packet loss may occur if an application sends multiple packets in a consecutive transmission when no ARP entry exists.
It is maybe because QNX can only hold one packet while it waits for an ARP response.
The packet loss occurs only on QNX and not on Linux.

| The following workarounds are available.
|  - Create an ARP entry before sending consecutive packets (for example, creating an entry with an "arp -s" command)
|  - Avoid sending consecutive packets without an ARP entry
|  - Communicate using the TCP protocol

*************
Miscellaneous
*************
    
..
    *Optional: 
    This chapter describes the miscellaneous information of the FC, 
    which are not part of the existing chapters. It can contain for example 
    an FAQ.*

*********
Glossary
*********

..
    *Optional: 
    Add an alphabetically sorted list of component specific terms and abbreviations.
    Use the sphinx ``.. glossary::`` directive for this purpose.*

