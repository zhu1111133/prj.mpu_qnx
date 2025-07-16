**************************
Acronyms and Abbreviations
**************************

The glossary below includes acronyms and abbreviations relevant to the Communication Management that are not included in the AUTOSAR glossary `DOC_TR_2d_Glossary`_.

   
   +-----------------------------+----------------------------------------------+
   | **Abbreviation / Acronym:** | **Description:**                             |
   +=============================+==============================================+
   | _`CM`\ CM                   | Communication Management                     |
   +-----------------------------+----------------------------------------------+
   | _`IP`\ IP                   | Internet Protocol                            |
   +-----------------------------+----------------------------------------------+
   | _`SOME/IP`\ SOME/IP         | Scalable service-Oriented MiddlewarE over IP |
   +-----------------------------+----------------------------------------------+
   | _`TCP`\ TCP                 | Transmission Control Protocol                |
   +-----------------------------+----------------------------------------------+
   | _`UDP`\ UDP                 | User Datagram Protocol                       |
   +-----------------------------+----------------------------------------------+
   | _`E2E`\ E2E                 | End-to-end communication protection          |
   +-----------------------------+----------------------------------------------+
   | _`SoC`\ SoC                 | Service-Oriented Communication               |
   +-----------------------------+----------------------------------------------+
   | _`SecOC`\ SecOC             | Secure Onboard Communication                 |
   +-----------------------------+----------------------------------------------+
   | _`DTLS`\ DTLS               | Datagram Transport Layer Security            |
   +-----------------------------+----------------------------------------------+
   | _`DDS`\ DDS                 | Data Distribution Service                    |
   +-----------------------------+----------------------------------------------+
   | _`RTPS`\ RTPS               | Real Time Publish Subscribe Protocol         |
   +-----------------------------+----------------------------------------------+
   | _`TTL`\ TTL                 | Time To Live                                 |
   +-----------------------------+----------------------------------------------+
   | _`TLV`\ TLV                 | Tag-Length-Value                             |
   +-----------------------------+----------------------------------------------+
   | _`RPC`\ RPC                 | Remote Procedure Call                        |
   +-----------------------------+----------------------------------------------+
   | _`QoS`\ QoS                 | Quality of Service                           |
   +-----------------------------+----------------------------------------------+
   | _`BOM`\ BOM                 | Byte Order Mark                              |
   +-----------------------------+----------------------------------------------+

   
   +-----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Term:**                               | **Description:**                                                                                                                                                                                                                                                                            |
   +=========================================+=============================================================================================================================================================================================================================================================================================+
   | _`Callable`\ Callable                   | In the context of C++ a Callable is defined as: A Callable type is a type for which the INVOKE operation (used by, e.g., std::function, std::bind, and std::thread::thread) is applicable. This operation may be performed explicitly using the library function std::invoke. (since C++17) |
   +-----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | _`termServiceBinding`\ serializedSample | A serializedSample is the serialization of a C++ object to an array and consists of the header that is part of e2e protection and the serialized data.                                                                                                                                      |
   +-----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | _`termServiceBinding`\ Service Binding  | Act of connecting a Service Requester to a concrete Service Instance of a Service Provider.                                                                                                                                                                                                 |
   +-----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | _`termMultiBinding`\ Multi-Binding      | Multi-Binding describes setups having multiple connections implemented by different technical transport layers and protocol between different instances of a single proxy or skeleton class, e.g.:                                                                                          |
   |                                         |                                                                                                                                                                                                                                                                                             |
   |                                         | - A proxy class uses different transport/IPC to communicate with different skeleton instances.                                                                                                                                                                                              |
   |                                         | - Different proxy instances for the same skeleton instance uses different transport/IPC to communicate with this instance: The skeleton instance supports multiple transport mechanisms to get contacted.                                                                                   |
   +-----------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
