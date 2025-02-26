Terms and Abbreviations
=======================

The main list of terms and abbreviations are defined in `DOC_TR_2d_Glossary`_. The following table contains the list of
terms and abbreviations used in the scope of this document which are not already defined in `DOC_TR_2d_Glossary`_ along
with the spelled-out meaning of each of the abbreviations.


.. _table_3a_List_of_abbreviations:

   +----------------+-----------------------------------------------------------------+
   | *Abbreviation* | *Meaning*                                                       |
   +================+=================================================================+
   | AES            | Advanced Encryption Standard                                    |
   +----------------+-----------------------------------------------------------------+
   | ATP            | AUTOSAR Template Profile                                        |
   +----------------+-----------------------------------------------------------------+
   | ARXML          | AUTOSAR XML                                                     |
   +----------------+-----------------------------------------------------------------+
   | CTM            | Counter Mode                                                    |
   +----------------+-----------------------------------------------------------------+
   | DDS            | Data Distribution Service                                       |
   +----------------+-----------------------------------------------------------------+
   | DES            | Data Encryption Standard                                        |
   +----------------+-----------------------------------------------------------------+
   | DM             | Diagnostic Manager                                              |
   +----------------+-----------------------------------------------------------------+
   | DTC            | Diagnostic Trouble Code                                         |
   +----------------+-----------------------------------------------------------------+
   | ECB            | Electronic Code Book                                            |
   +----------------+-----------------------------------------------------------------+
   | ECC            | Elliptic Curve Cryptography                                     |
   +----------------+-----------------------------------------------------------------+
   | ECDSA          | Elliptic Curve Digital Signature Algorithm                      |
   +----------------+-----------------------------------------------------------------+
   | ECIES          | Elliptic Curve Integrated Encryption Scheme                     |
   +----------------+-----------------------------------------------------------------+
   | EDDSA          | Edwards-Curve Digital Signature Algorithm                       |
   +----------------+-----------------------------------------------------------------+
   | FQDN           | Fully-Qualified Domain Name                                     |
   +----------------+-----------------------------------------------------------------+
   | GCM            | Galios/Counter Mode                                             |
   +----------------+-----------------------------------------------------------------+
   | HMAC           | Hash-based Message Authentication Code                          |
   +----------------+-----------------------------------------------------------------+
   | HTTP           | Hypertext Transport Protocol                                    |
   +----------------+-----------------------------------------------------------------+
   | ID             | Identifier                                                      |
   +----------------+-----------------------------------------------------------------+
   | IP             | Internet Protocol                                               |
   +----------------+-----------------------------------------------------------------+
   | ISO            | International Standardization Organization                      |
   +----------------+-----------------------------------------------------------------+
   | JSON           | JavaScript Object Notation\ _`JSON`                             |
   +----------------+-----------------------------------------------------------------+
   | LAN            | Local Area Network                                              |
   +----------------+-----------------------------------------------------------------+
   | MAC            | Media Access Control                                            |
   +----------------+-----------------------------------------------------------------+
   | MAC            | Message Authentication Code                                     |
   +----------------+-----------------------------------------------------------------+
   | MD             | Message Digest                                                  |
   +----------------+-----------------------------------------------------------------+
   | MTU            | Maximum Transmission Unit                                       |
   +----------------+-----------------------------------------------------------------+
   | NM             | Network Management                                              |
   +----------------+-----------------------------------------------------------------+
   | NV             | Non-Volatile                                                    |
   +----------------+-----------------------------------------------------------------+
   | PHM            | Platform Health Management                                      |
   +----------------+-----------------------------------------------------------------+
   | PKCS           | Public Key Cryptography Standards                               |
   +----------------+-----------------------------------------------------------------+
   | POSIX          | Portable Operating System Interface                             |
   +----------------+-----------------------------------------------------------------+
   | PSK            | Pre-Shared Key                                                  |
   +----------------+-----------------------------------------------------------------+
   | ROM            | Read-Only Memory                                                |
   +----------------+-----------------------------------------------------------------+
   | RSA            | Cryptographic approach according to Rivest, Shamir, and Adleman |
   +----------------+-----------------------------------------------------------------+
   | SD             | Service Discovery                                               |
   +----------------+-----------------------------------------------------------------+
   | SDG            | Special Data Group                                              |
   +----------------+-----------------------------------------------------------------+
   | SHA            | Secure Hash Algorithm                                           |
   +----------------+-----------------------------------------------------------------+
   | SOME/IP        | Scalable service-Oriented MiddlewarE over IP                    |
   +----------------+-----------------------------------------------------------------+
   | SWC            | Software Component                                              |
   +----------------+-----------------------------------------------------------------+
   | TLS            | Transport Layer Security                                        |
   +----------------+-----------------------------------------------------------------+
   | TLV            | Tag Length Value                                                |
   +----------------+-----------------------------------------------------------------+
   | TTL            | Time to Live                                                    |
   +----------------+-----------------------------------------------------------------+
   | UDS            | Unified Diagnostic Services                                     |
   +----------------+-----------------------------------------------------------------+
   | UML            | Unified Modeling Language                                       |
   +----------------+-----------------------------------------------------------------+
   | URI            | Uniform Resource Identifier\ _`URI`                             |
   +----------------+-----------------------------------------------------------------+
   | URL            | Uniform Resource Locator\ _`URL`                                |
   +----------------+-----------------------------------------------------------------+
   | UUID           | Universally Unique Identifier\ _`UUID`                          |
   +----------------+-----------------------------------------------------------------+
   | VLAN           | Virtual Local Area Network\ _`VLAN`                             |
   +----------------+-----------------------------------------------------------------+
   | VSA            | Variable Size Array                                             |
   +----------------+-----------------------------------------------------------------+

Technical terms are typeset in mono spaced font, e.g. :ref:`PortPrototype<ARMetaClass_PortPrototype>`. As a general
rule, plural forms of technical terms are created by adding "s" to the singular form, e.g.
:ref:`PortPrototype<ARMetaClass_PortPrototype>`\ s. By this means the document resembles terminology used in the
AUTOSAR XML Schema.

This document contains constraints in textual form that are distinguished from the rest of the text by a unique
numerical constraint ID, a headline, and the actual constraint text starting after the \ :math:`\lceil` character and
terminated by the \ :math:`\rfloor` character.

The purpose of these constraints is to literally constrain the interpretation of the AUTOSAR meta-model such that it is
possible to detect violations of the standardized behavior implemented in an instance of the meta-model (i.e. on M1
level).

Makers of AUTOSAR tools are encouraged to add the numerical ID of a constraint that corresponds to an M1 modeling issue
as part of the diagnostic message issued by the tool.

The attributes of the classes introduced in this document are listed in form of class tables. They have the form shown
in the example of the top-level element AUTOSAR:

Please note that constraints are not supposed to be enforceable at any given time in an AUTOSAR workflow. During the
development of a model, constraints may legitimately be violated because an incomplete model will obviously show
inconsistencies.

However, at specific points in the workflow, constraints shall be enforced as a safeguard against misconfiguration.

The points in the workflow where constraints shall be enforced, sometimes also known as the “binding time” of the
constraint, are different for each model category, e.g. on the classic platform, the constraints defined for
software-components are typically enforced prior to the generation of the RTE while the constraints against the
definition of an Ecu extract shall be applied when the Ecu configuration for the Com stack is created.

For each document, possible binding times of constraints are defined and the binding times are typically mentioned in
the constraint themselves to give a proper orientation for implementers of AUTOSAR authoring tools.

Let ``AUTOSAR<ARMetaClass_AUTOSAR>`` be an example of a typical class table. The first rows in the table have the
following meaning:

**Class**: The name of the class as defined in the UML model.

**Package**: The UML package the class is defined in. This is only listed to help locating the class in the overall
meta model.

**Note**: The comment the modeler gave for the class (class note). Stereotypes and UML tags of the class are also
denoted here.

**Base Classes**: If applicable, the list of direct base classes.

The headers in the table have the following meaning:

**Attribute**: The name of an attribute of the class. Note that AUTOSAR does not distinguish between class attributes
and owned association ends.

**Type**: The type of an attribute of the class.

**Mul.**: The assigned multiplicity of the attribute, i.e. how many instances of the given data type are associated
with the attribute.

**Kind**: Specifies, whether the attribute is aggregated in the class (\ ``aggr``  aggregation), an UML attribute in
the class (\ ``attr``  primitive attribute), or just referenced by it (\ ``ref``  reference). Instance references are
also indicated (\ ``iref``  instance reference) in this field.

**Note**: The comment the modeler gave for the class attribute (role note). Stereotypes and UML tags of the class are
also denoted here.

Please note that the chapters that start with a letter instead of a numerical value represent the appendix of the
document. The purpose of the appendix is to support the explanation of certain aspects of the document and does not
represent binding conventions of the standard.

The verbal forms for the expression of obligation specified in [TPS_STDT_00053] shall be used to indicate requirements,
see Standardization Template, chapter Support for Traceability (\ ``DOC_TPS_2d_StandardizationTemplate``\ ).

The representation of requirements in AUTOSAR documents follows the table specified in [TPS_STDT_00078], see
Standardization Template, chapter Support for Traceability (\ ``DOC_TPS_2d_StandardizationTemplate``\ ).

