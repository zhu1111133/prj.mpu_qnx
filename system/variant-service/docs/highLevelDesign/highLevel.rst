Variant Service Architecture Design
====================================

.. toctree::
   :maxdepth: 3

==================================
Function Overview 
==================================
The variable service is primarily used to provide version information, including the version of the SoC, the hardware version, and so on.


==================================
Use Case Diagram
==================================
.. uml:: ./plantUML/usercase.puml

========================================
Static Architecture Design on High Level
========================================
.. image:: ./_res/variant_static.png

=========================================
Dynamic Architecture Design on High Level
=========================================

AOS Read Version Sequence
-----------------------------------------
.. image:: ./_res/get_version_dynamic.png
    