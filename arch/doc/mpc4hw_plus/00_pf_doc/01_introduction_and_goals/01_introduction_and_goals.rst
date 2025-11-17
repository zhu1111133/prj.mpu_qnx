.. _sec_Introduction_and_Goals:

1.Introduction and Goals
=========================

1.1.Requirements Overview
--------------------------



1.2.Quality Goals
-----------------

1.2.1.SWE 2 Software Architectural design guidelines
----------------------------------------------------
To define and document the software architecture that meets the software requirements and enables efficient development, integration, and maintenance.

1.2.1.1.Main Activities
-----------------------
- **Develop Software Architecture**
 
    - Identify software components and their responsibilities.
    - Define the structure and relationships between components.
    - Consider non-functional requirements (performance, safety, security, etc.).

- **Define Interfaces**
  
    - Specify interfaces between software components.
    - Ensure interfaces are consistent and complete.

- **Traceability**
  
    - Ensure all architectural elements trace back to software requirements (SWE.1).
    - Maintain traceability for future changes and impact analysis.

- **Evaluate and Review Architecture**
  
    - Assess architecture for correctness, completeness, and feasibility.
    - Review with stakeholders and update as needed.

- **Document Architecture**
  
    - Create architecture diagrams, interface specifications, and rationale.
    - Ensure documentation is clear and accessible.

1.2.1.2.Typical Work Products
-----------------------------

- Software Architecture Document
- Interface Specifications
- Traceability Matrix (requirements ↔ architecture)
- Architecture Review Records

1.2.2.SWE 2 UML Diagrams
------------------------

In the Software Architectural Design phase (SWE.2) of Automotive SPICE, the following UML diagrams are commonly used

- **Component Diagram**

    - Shows the high-level structure of software components and their relationships.
    - Useful for visualizing the overall architecture.
    
- **Class Diagram**

    - Details the internal structure of components, including classes, attributes, and methods.
    - Helps define interfaces and data structures.
    
- **Sequence Diagram**

    - Illustrates interactions between components over time.
    - Useful for showing how components collaborate to fulfill requirements.
    
- **Deployment Diagram**

    - Maps software components to hardware nodes.
    - Important for embedded and distributed systems.
    
- **Package Diagram**

    - Organizes components or classes into packages/modules.
    - Helps manage complexity and dependencies.
    
- **Optional Diagrams**

    - **State Machine Diagram:** For components with complex states.
    - **Activity Diagram:** For workflow or process logic.
    
These diagrams help ensure clarity, traceability, and completeness in the architectural design phase of ASPICE SWE.2

1.2.3 Project Development Guideline
-----------------------------------
.. :download:`MPC4SoftwareDevelopmentAndDetailDesign(PDF) <_static/MPC4SoftwareDevelopmentAndDetailDesign.pdf>`

1.3.Stakeholders
----------------

.. list-table::
   :header-rows: 1
   :widths: 10 30

   * - Stakeholder
     - Expectations
   * - **SW Arch Team**
     - :term: Follow the Guidelines
   * - **Development Team**
     - :term: Follow the Guidelines
