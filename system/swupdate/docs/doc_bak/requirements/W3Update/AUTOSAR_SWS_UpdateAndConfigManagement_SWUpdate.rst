*********************************************************************
Specification of Wave3 Software update
*********************************************************************

.. container::

   +-------------------------+--------------------+-------------------------+------------------------------------------------+
   | Document Change History |                    |                         |                                                |
   +-------------------------+--------------------+-------------------------+------------------------------------------------+
   | Date                    | Release            | Changed by              | Description                                    |
   +-------------------------+--------------------+-------------------------+------------------------------------------------+
   | 2022-11-17              | Init version       | Wave3 Project BSW Team  | - Add Swupdate  software requirement           |
   +-------------------------+--------------------+-------------------------+------------------------------------------------+


.. contents:: Table of contents

Introduction
=============

This document provides the project specified requirements for diagnostic application (DSA).
DSA is Diagnostic Service Application, defined by VRTE, as part of UCM,Is interface between DM and UCM and implements required interfaces by part) for specific OEM’s required for downloDM(Skeletonad sequence.)
DSACOM is static library.Acronyms and Abbreviations.

==========================

   +-------------------------------------------------+---------------------------------------------------------------------------------------+
   | **Abbreviation / Acronym:**                     | **Description:**                                                                      |
   +=================================================+=======================================================================================+
   | UCM                                             | Update and Configuration Management                                                   |
   +-------------------------------------------------+---------------------------------------------------------------------------------------+
   | UCMM                                            | Update and Configuration Management Master                                            |
   +-------------------------------------------------+---------------------------------------------------------------------------------------+
   | UCMS                                            | Update and Configuration Management Subordinate                                       |
   +-------------------------------------------------+---------------------------------------------------------------------------------------+
   | DSA                                             | Diagnostic Application                                                                |
   +-------------------------------------------------+---------------------------------------------------------------------------------------+


Related documentation
=====================

.. _System Sequence: https://sites.inside-share4.bosch.com/sites/154112/_layouts/15/WopiFrame2.aspx?sourcedoc=%7B9E022368-09C9-4E6D-934A-567EC2EF306B%7D&file=Wave3_UDS_Configuration%20-%20UDS%20on%20IP%20Sequence.xlsx&action=default


Security Requirement
=====================
All ECUs must support the security signature function of Huawei intelligent automotive software pack-ages. For details, see《EEA5.0 ECU软件刷写签名算法规范》.

Safety Requirement
========================



Functional specification
========================


.. toctree::
   :maxdepth: 1

   ./SWRS_DOIP.rst

.. toctree::
   :maxdepth: 1

   ./SWRS_OTA.rst

.. toctree::
   :maxdepth: 1

   ./SWRS_Platform.rst