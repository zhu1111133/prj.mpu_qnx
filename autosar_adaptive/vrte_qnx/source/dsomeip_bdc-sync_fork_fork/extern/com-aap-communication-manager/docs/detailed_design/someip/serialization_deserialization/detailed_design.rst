######################################
SOME/IP Serialization/Deserialization
######################################

Introduction
=============

This document provides a detailed explanation of the serialization and deserialization processes for handling
structured data types. The goal is to describe the architecture, interfaces, and workflow involved in these processes.

Scope
=====

The scope of this document includes:

* Explanation of serialization and deserialization processes.
* Description of relevant interfaces and classes.
* Detailed UML diagrams representing the processes.
* Design considerations.

References
==========

* AUTOSAR SOME/IP specifications.
* Internal software architecture documentation.

Overview of Serialization and Deserialization
=============================================

Serialization and deserialization are operations that convert data types between their in-memory representation
and their network representation (byte stream), and vice versa.
It is important to note that the in-memory representation may vary depending on processor architecture or compiler
settings. However, the network representation is precisely defined by the specification. Therefore, serialization
and deserialization not only facilitate network transport but also ensure compatibility between different
architectures and compiler settings.

Interfaces and Classes
======================

ISerializer Interface
---------------------

The ``ISerializer`` interface defines the methods required for serializing objects.
It provides the following methods:

* ``computeSerializedSize``: Calculates the size of the serialized object.
* ``serialize``: Serializes the object into the target buffer.

.. doxygenclass:: com::serializer::ISerializer
   :project: VRTE
   :members:

IDeserializer Interface
-----------------------

The ``IDeserializer`` interface defines the methods required for deserializing objects.
It provides the following methods:

* ``deserialize``: Deserializes the object from the receive buffer.

.. doxygenclass:: com::serializer::IDeserializer
   :project: VRTE
   :members:

Serialization Process
=====================

Overview
--------

The object tree represents the hierarchical structure of an object at the instance-abstraction layer, where each node
corresponds to an instance of a type, and nodes can have child nodes that represent nested structures or primitive types.
In this context, the root node is the top-level object instance, and it can have multiple child nodes, which in turn may
have their own children, forming a tree-like structure. For example, a node representing an instance of a struct can have
child nodes representing instances of its fields, an array node can have child nodes representing each instance of the
array elements, and a map node can have child nodes representing instances of key-value pairs. Primitive types such as
integers or strings are leaf nodes and do not have any children.

The serialization process involves converting an object instance into a byte stream by recursively traversing its nodes
and child structures using a depth-first search approach.

The ``computeSerializedSize`` method calculates the total size of the serialized object, including child structures
and length fields. It is called for the root node, which internally calls ``computeSerializedSize`` for each child.
For nested structures, the method is called recursively until the size of all children is calculated. The length
fields are also taken into account to accommodate the size information. The size of the length field is determined
based on the static configuration.

The ``serialize`` method writes the object data into the target buffer, handling nested structures, primitive types,
and length fields. It is similarly called for the root node and recursively for each child. It writes each child to
the target buffer while keeping track of the total written bytes to ensure the buffer doesn't overflow.

The following sequence diagram shows how the ``computeSerializedSize`` method is called before the ``serialize`` method,
and how the process recursively traverses through the root node and child nodes using a depth-first search approach.

.. uml:: sequence_serialization.puml

The activity diagram below depicts the steps involved in the generic serialization process, including the calculation of
the serialized size before performing the actual serialization.

.. uml:: activity_serialization.puml

Deserialization Process
=======================

Overview
--------

Deserialization is the reverse process, converting a byte stream back into a data structure or object. The deserialization
process follows a similar hierarchical traversal pattern using a depth-first search approach. It begins at the root node
and recursively processes each child until it reconstructs the entire object.

The ``deserialize`` method is called for the root node, which internally calls ``deserialize`` for each child. It reads
each child from the receive buffer while keeping track of the total read bytes to ensure it doesn't read past the end of
the buffer. It ensures that required children are present and properly deserialized.

The following sequence diagram shows how the ``deserialize`` method is called on the root node and how it traverses
through nested structures to deserialize each child, including handling of TLV tags and length fields.

.. uml:: sequence_deserialization.puml

The activity diagram below depicts the steps involved in the deserialization process, from the initiation by the client to
the recursive serialization of nested members.

.. uml:: activity_deserialization.puml

Handling TLV Data IDs for Structured Datatypes
==============================================

When TLV Data IDs are enabled for structured datatypes, the serialization and deserialization processes follow the same
fundamental principles with additional steps to handle the TLV tags. This section describes the additional steps required
for handling TLV tags during serialization and deserialization.

TLV Serialization Process
=========================

Overview
--------

The serialization process with TLV tags involves computing the wire type based on the result of ``computeSerializedSize``
and writing the tag to the target buffer before serializing the data of the structure member. The size of the length field
is determined based on whether TLV tagging is used, adjusting the total size accordingly.

The sequence and activity diagrams below depicts the differences in the serialization process when TLV tags are enabled.

.. uml:: sequence_tlv_serialization.puml

TLV Deserialization Process
=========================

Overview
--------

The deserialization process with TLV tags involves reading the tag, computing the size of the length field, and then
deserializing the data.

It ensures that required children are present and properly deserialized. For optional children, it checks if the data
exists and deserializes it if present. If there are unknown or additional children in the serialized data, it skips them
as per the specifications.

The sequence and activity diagrams below show the deserialization process with TLV tags enabled, including reading the
tag, computing the length field, and deserializing the data accordingly

.. uml:: sequence_tlv_deserialization.puml
