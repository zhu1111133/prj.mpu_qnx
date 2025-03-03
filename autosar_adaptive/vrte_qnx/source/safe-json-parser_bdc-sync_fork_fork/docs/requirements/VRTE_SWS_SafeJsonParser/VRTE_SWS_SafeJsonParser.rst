#################################
Specification of Safe Json Parser
#################################

Introduction and functional overview
====================================

This document is the software specification of the functional cluster :term:`Safe Json Parser` within the *Adaptive Platform*.

:term:`Safe Json Parser` is implemented as a library that runs within the process of an *Adaptive Application* so it inherits the rights of that process.

:term:`Safe Json Parser` was developed with focus on safety and provide convenient interface for parsing :term:`JSON` files.


Acronyms and abbreviations
==========================

The glossary below includes acronyms and abbreviations relevant to the :term:`Safe Json Parser`.

.. glossary::

	JSON
	  JavaScript Object Notation

	Safe Json Parser
	  The functional cluster described in this document, which enables other functional clusters to parse JSON files.


Related documentation
=====================

Constraints and assumptions
===========================

Functional requirements
=======================

Grammar
-------

:term:`Safe Json Parser` implements the standard grammar as described in https://www.json.org/json-en.html

.. sw_req:: Object
   :id: SWS_VRTE_SAFEJSONPARSER_211675
   :dng_id: 211675
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   \ |image1|

   .. verify:: Create :term:`JSON` file with an object containing at least one string and one value and verify if this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211675

      Create :term:`JSON` file with an object containing at least one string and one value and verify if this is properly parsed.


.. sw_req:: JSON file which do not have an Object as entry point shall be rejected
   :id: SWS_VRTE_SAFEJSONPARSER_211687
   :dng_id: 211687
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   :term:`JSON` file which do not have an Object as entry point shall be rejected

   .. verify:: Create a Json file without object as an entry point and verify whether parser will refuse to load it and return an appropriate error code.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211687

      Create a :term:`JSON` file without object as an entry point and verify whether parser will refuse to load it and return an appropriate error code.


.. sw_req:: String
   :id: SWS_VRTE_SAFEJSONPARSER_211677
   :dng_id: 211677
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   \ |image2|

   .. verify:: Create :term:`JSON` file with various strings (according to grammar) and verify if this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211677

      Create :term:`JSON` file with various strings (according to grammar) and verify if this is properly parsed.


.. sw_req:: :term:`Safe Json Parser` shall support flowing characters as hex digits: ‘0’-‘9’, ‘a’-‘f’ and ‘A’-‘F’.
   :id: SWS_VRTE_SAFEJSONPARSER_211688
   :dng_id: 211688
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   Safe :term:`Safe Json Parser` shall support flowing characters as hex digits: ‘0’-‘9’, ‘a’-‘f’ and ‘A’-‘F’.

   .. verify:: Create Json file with various strings (according to grammar) which contains control character ('/u') followed by hex digits and verify is this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211688

      Create :term:`JSON` file with various strings (according to grammar) which contains control character ('/u') followed by hex digits and verify is this is properly parsed.


.. sw_req:: Value
   :id: SWS_VRTE_SAFEJSONPARSER_211679
   :dng_id: 211679
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   \ |image3|

   .. verify:: Create :term:`JSON` file with various values (according to grammar) and verify if this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211679

      Create :term:`JSON` file with various values (according to grammar) and verify if this is properly parsed.


.. sw_req:: Number
   :id: SWS_VRTE_SAFEJSONPARSER_211681
   :dng_id: 211681
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   \ |image4|

   .. verify:: Create :term:`JSON` file with various numbers (according to grammar) and verify if this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211681

      Create :term:`JSON` file with various numbers (according to grammar) and verify if this is properly parsed.


.. sw_req:: Array
   :id: SWS_VRTE_SAFEJSONPARSER_211683
   :dng_id: 211683
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   \ |image5|

   .. verify:: Create :term:`JSON` file with an array of value(s) (according to grammar) and verify if this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211683

      Create :term:`JSON` file with an array of value(s) (according to grammar) and verify if this is properly parsed.


.. sw_req:: Whitespace
   :id: SWS_VRTE_SAFEJSONPARSER_211685
   :dng_id: 211685
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   \ |image6|

   .. verify:: Create :term:`JSON` file with any value surrounded by various white-spaces (according to grammar) and verify if this is properly parsed.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_211685

      Create :term:`JSON` file with any value surrounded by various white-spaces (according to grammar) and verify if this is properly parsed.


Safety requirements
-------------------

.. sw_req:: Dynamic memory
   :id: SWS_VRTE_SAFEJSONPARSER_217649
   :dng_id: 217649
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   :term:`Safe Json Parser` shall not dynamically allocate memory.

   .. verify:: Design review.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_217649

      Design review.


.. sw_req:: Nesting level for :term:`JSON` elements shall be configurable.
   :id: SWS_VRTE_SAFEJSONPARSER_217650
   :dng_id: 217650
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   Nesting level for :term:`JSON` elements shall be configurable.

   .. verify:: Design review.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_217650

      Design review.


.. sw_req:: :term:`Safe Json Parser` shall exit with dedicated error code, when nesting level has exceeded predefined threshold.
   :id: SWS_VRTE_SAFEJSONPARSER_217653
   :dng_id: 217653
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   :term:`Safe Json Parser` shall exit with dedicated error code, when nesting level has exceeded predefined threshold.

   .. verify:: Create :term:`JSON` file with nested elements where nesting level exceeds predefined threshold.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_217653

      Create :term:`JSON` file with nested elements where nesting level exceeds predefined threshold.
      Verify if parser has terminated with expected error code.


.. sw_req:: C++ exception handling shall not be used.
   :id: SWS_VRTE_SAFEJSONPARSER_217651
   :dng_id: 217651
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   C++ exception handling shall not be used.

   .. verify:: Design review.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_217651

      Design review.


Interface requirements
======================

Non-functional requirements
===========================

.. sw_req:: Namespace
   :id: SWS_VRTE_SAFEJSONPARSER_217652
   :dng_id: 217652
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_JSON_PARSER, PUB_JSON_PARSER

   Implementation shall be done within namespace bosch::vrte::json

   .. verify:: Design review.
      :id: VC_SWS_VRTE_SAFEJSONPARSER_217652

      Design review.


.. |image1| image:: img/5dcbb119-56de-4ffd-80bf-bd98e0b2fc5e_url_5eef0d06-6191-4831-8ed4-e7ebf40c8fd7.tmp
   :scale: 30%
   :class: image_class14

.. |image2| image:: img/bb0e9acb-986f-4bb1-a1d3-52db704f8d4c_url_b24aaf4e-b062-49ba-9b20-4c8c7bc76d29.tmp
   :scale: 30%
   :class: image_class14

.. |image3| image:: img/4440028c-1c60-4ae3-8d4a-c07f60a311a3_url_3c60d63e-36d5-4eea-9909-adf80346f216.tmp
   :class: image_class14
   :scale: 30%

.. |image4| image:: img/643e4676-0ea9-4403-8538-3e4c32188817_url_898eaf7b-39cb-425a-949e-3aec8a5fc209.tmp
   :class: image_class14
   :scale: 30%

.. |image5| image:: img/d4537317-297f-4735-9bcd-49c0992777a3_url_acd49813-4bb8-4244-ae68-7766d8399b3f.tmp
   :class: image_class14
   :scale: 30%

.. |image6| image:: img/7cb363b8-f5fc-4c26-a7d5-036262775746_url_4909f610-898d-40ea-8d2c-873d9d1eef17.tmp
   :class: image_class14
   :scale: 30%