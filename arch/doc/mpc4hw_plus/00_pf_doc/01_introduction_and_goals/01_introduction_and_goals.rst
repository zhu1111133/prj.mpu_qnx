.. _sec_Introduction_and_Goals:

######################
Introduction and Goals
######################

This document outlines the platform software architecture of the A520AE processor for the J6B SOC control unit in the MPC4 project.

The artifacts covered in this documentation are:

.. list-table:: Overview
   :widths: 50 50 50
   :header-rows: 1

   * - Item
     - Location
     - Scope

   * - Runtime View
     - :ref:`sec_Runtime_View`
     - Refer Runtime view
   * - Deployment View
     - :ref:`sec_Deployment_View`
     - Defines the Deployment of the Software on various core's.
   * - Building Block  View
     - :ref:`sec_Building_Block_View`
     - Container for Feature view and Logical architecture view.
   * - Feature View
     - :ref:`sec_Feature_View`
     - Definition of static and dynamic view, and verification criteria for the interface for the defined feature.
   * - Logical static Architecture APU
     - :ref:`sec_Logical_Static_Architecture_APU`
     - Defines the Building Blocks (Composites, Components) of the A520AE Cores, interface definition of the components.
   * - Crosscutting Concepts
     - :ref:`sec_Crosscutting_Concepts`
     - Definition of Feature independent, cross cutting concepts like Memory Management or Variant Management.


.. Describes the relevant requirements and the driving forces that software architects and development team must consider. These include
..    underlying business goals, essential features and functional requirements for the system,
..    quality goals for the architecture,
..    relevant stakeholders and their expectations

*********************
Requirements Overview
*********************

.. The requirements are defined in

.. Doors Folder Path: /FD3_Sys_TolimanECU/20 - Bosch Specs/40 - SWRS/L4_SW_ACP


*************
Quality Goals
*************

Quality Goals are defined in `ISO-25010 <https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&doknr=ISO%2FIEC+25010>`_


***********
Stakeholder
***********

.. list-table:: Stakeholder Overview
   :widths: 50 50
   :header-rows: 1

   * - Role
     - Description
   * - Project Software Architect
     - * knows the System Architecture and System Concepts
       * Does the Software Break Down
       * Is the interface to the customer for overall software architecture topics
   * - Software Feature Architect
     - * has excellent and detailed feature know-how
       * knows and understands the project needs and requirements for the owned feature
       * Identifies and forces feature concepts within the project
   * - Software Project Manager SW-PCM
     - The software project manager is the overall responsible for the project software.
   * - Chief Product Owner
     - The Product Owner is responsible for planning and delivering a software feature
   * - Security Manager
     - Is responsible for releasing a security approved product
   * - Safety Manager
     - Is responsible for releasing a safety approved product.
