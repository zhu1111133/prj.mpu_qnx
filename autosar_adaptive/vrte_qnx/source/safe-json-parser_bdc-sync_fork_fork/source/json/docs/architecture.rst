################
SAFE-JSON-PARSER
################

.. sw_comp:: SW component safe-json-parser
   :id: SC_JSON_PARSER
   :status: accepted

   Contains the functionality of safe-json-parser.

   **Detailed Design**: :doc:`detailed_design`


*****************
Design  Decisions
*****************

.. des_dec:: Nesting level in json file is unlimited
   :id: DD_JSON_PARSER_RECURSION
   :status: accepted
   :relates_to: SC_JSON_PARSER

	Json grammar is defined in a recursive way which is in conflict with safety design.
	Recursion without restrictions might produce unpredectible runtime/memory issues, therefore nesting lesel is limited.
	If the number of recursive calls exceeds a predefined number, the parser terminates with a dedicated error code.

.. des_dec:: Dynamic memoryallocation is not allowed
   :id: DD_JSON_PARSER_DYN_MEM
   :status: accepted
   :relates_to: SC_JSON_PARSER

	Because use of dynamic memory is restricted, the JSON parser has to use memory that will be allocated outside from the caller and
	this is the only memory that is used by the parser to store data.


.. des_dec:: CPP Exceptions
   :id: DD_JSON_PARSER_CPP_EXCEPTIONS
   :status: accepted
   :relates_to: SC_JSON_PARSER

	All C++ Exception handling is deactivated with the keyword “noexcept”. Errors are returned as return values of the function.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_JSON_PARSER" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_JSON_PARSER" in tests
   :style: table
   :columns: id;status
