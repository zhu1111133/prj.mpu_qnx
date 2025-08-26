.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Appendix
========

.. glossary::
   :sorted:

   CAN
      *Controller Area Network*

   CMake
      *cross-platform make*

      CMake is cross-platform free and open-source build environment.

   DCM
      *Diagnostic Communication Management* ⇒ *diagnostic service processing* / *Diagnostic Communication Manager*

      Used in Adaptive AUTOSAR and other project environments.

   DEM
      *Diagnostic Event Memory* / *Diagnostic Event Manager*

   DID
      *Data Identifier*

   DoIP
      *Diagnostics over Internet Protocol*

      The diagnostic communication over internet protocol (DoIP) is a standardized diagnostic transport protocol 
      (ISO 13400) used to transmit :term:`UDS` messages via ethernet. With increasing complexity and size of 
      modern ECUs DoIP seems to be established as de facto standard for diagnostic communication as it provides a 
      much higher bandwidth as ISO-TP based diagnostic communication via :term:`CAN`.

   DTC
      *Diagnostic Trouble Code*

      The Diagnostic Trouble Code (:term:`DTC`) is a hexadecimal code used in automotive engineering to identify
      malfunctions that may occur during operation of an automobile. 

   ECU
      *Electronic Control Unit*

   ISO
      *International Standards Organization*

   NRC
      *Negative Response Codes*

   ROE
      *Response On Event Unified Diagnostic Service (0x86)*

   STRT
      *Service to Respond To*

   RST
      :term:`RST` is an easy-to-read, what-you-see-is-what-you-get plain text markup syntax and parser system. It is useful for in-line program 
      documentation (such as Python docstrings), for quickly creating simple web pages, and for standalone documents. :term:`RST` is designed for 
      extensibility for specific application domains. The :term:`RST` parser is a component of Docutils.

   SECA
      *Security Access*

   SID
      *Service Identifier*

   UDD
      *Unified Diagnostics Driver / Universal Diagnostic Driver (complex device driver)*
      
      UDD acts as a gateway as it receives :term:`UDS` messages via :term:`CAN` (ISO-TP is used as transport protocol) and based on its configuration it 
      forwards the :term:`UDS` messages to the :term:`DCM` on the µC or via INC (Inter-Node-Communication) to the diagnostics application running on the µP.

   UML
      *Unified Modeling Language*

   UDS
      *Unified Diagnostic Services*
      
      Standardized diagnostic communication protocol specified in ISO-14229 https://de.wikipedia.org/wiki/Unified_Diagnostic_Services

   VRTE
      *Vehicle Runtime Environment*