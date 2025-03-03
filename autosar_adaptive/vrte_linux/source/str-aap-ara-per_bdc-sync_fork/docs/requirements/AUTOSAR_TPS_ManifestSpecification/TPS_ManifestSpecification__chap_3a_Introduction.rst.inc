************
Introduction
************

This document contains the specification of the so-called the *Manifest* on the *AUTOSAR adaptive platform*. A
description of the overall modeling approach can be found in section `Modeling Approach`_. A reference to the
definition of the term *service* is given in section `The Term Service`_.

The term *Manifest* is used in this specification in the meaning of a formal specification of configuration content.
Please find a more detailed description of the term and the implications for the *AUTOSAR adaptive platform* in
section `Big Picture of Manifest Definition`_.

Please note that the content of the document (despite the name) extends to the description of design elements necessary
to develop software for the *AUTOSAR adaptive platform*.

The design-related modeling mainly is focused on the development of application software on the *AUTOSAR adaptive
platform* as well as the connection between application and diagnostics and is described in detail\ [#d1e1242]_ in
section `Application Design`_ and section ``Diagnostic Design``.

Section ``System Design``, in particular, describes the big picture of *AUTOSAR classic platform* and *AUTOSAR adaptive
platform* communicating via service-oriented communication.

Section :ref:`Machine Manifest<chap_3a_MachineManifest>` describes the options for configuring a machine by means of a
*manifest*.

Section ``Execution Manifest<chap_3a_executionManifest>`` represents that counterpart to section `Application
Design`_ on deployment level, it describes the content of the so-called *execution manifest*.

Section `Platform Module Development`_ contains a string of sub-sections that explain the manifest content of platform
module functionality.

Section ``Service Instance Manifest<chap_3a_ServiceInstanceManifest>`` provides a detailed description of how
service-oriented communication shall be configured on *manifest* level.

Section ``Raw Data Stream Manifest`` describes the deployment modeling for raw data stream communication.

Section ``Signal-based communication`` explains how signal-based communication can be transformed into service-oriented
communication and vice versa in order to participate in the communication between ECUs on the *AUTOSAR classic
platform*.

Section `Cross-FunctionalCluster interaction`_ explains the modeling of interactions among functional clusters in the
AUTOSAR stack.

Section ``Software Distribution<chap_3a_SoftwareDistribution>`` describes the idea behind and the configuration of
the concept of an uploadable software package.

Finally, section ``Interoperability between Classic Platform and Adaptive Platform`` makes some remarks about the
interaction of the *AUTOSAR adaptive platform* with software on the *AUTOSAR adaptive platform*.


.. include:: TPS_ManifestSpecification__chap_3a_DocumentModelingApproach.rst.inc


.. include:: TPS_ManifestSpecification__chap_3a_TheTermService.rst.inc


.. include:: TPS_ManifestSpecification__sec_3a_TermsAndAbbreviations.rst.inc


.. include:: TPS_ManifestSpecification__sec_3a_RequirementsTracing.rst.inc

