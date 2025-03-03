#####################
Product Documentation
#####################


************
Introduction
************

Safe json-parser is a fully featured Json parser developed with focus on safety. 
It is implemented as SAX parser and is compliant with ECMA-404 The JSON Data Interchange Standard.


***********
Interaction
***********

Interaction with the parser consists of different stages: 

- Definition and implementation of user specific hooks which are invoked during parsing
- Allocation of memory 
- Construction of parser object
- Parsing the file

*******************************
Features / Main Functionalities
*******************************

Definition of JsonParserInterface 
#################################

Convenient C++ interface where user can implement its own handling for json elements like Objects, Arrays and Values is provided.
The ``JsonStorerInterface`` is a virtual class that must be inherited and implemented by the user for its specific use case.
Each of the overloaded function can return ``true`` when parsing was successful or ``false`` in case of error.
The last case will result in error ``JSON_STORER_ERROR`` propagated to the user.

:cpp:class:`bosch::vrte::json::JsonStorerInterface`


Construction of the parser
##########################

Instance of the parser can be created with factory method:

:cpp:func:`bosch::vrte::json::JsonParserInterface::create_parser`

Due to safety restriction json parser is not allowed to dynamically allocate memory, therefore memory must be provided by the user.
How much memory is required depends on of the length of the names of json tags and nesting level. 
Normally 4KB are sufficient. It shall be considered that memory is not only used for parsing, but all internal objects are allocated on that memory as well.
Deletion of the returned pointer is allowed. If there is not enough memory to construct the parser object a ``nullptr`` is returned.

Invoking parser
###############

:cpp:func:`bosch::vrte::json::JsonParserInterface::parse`

This method parses the content from the input and for every item that it found the overlaoded function from ``JsonStorerInterface`` object is called.
Following error codes are implemented:

==================  ===============================================================
Error code 			Description
==================  ===============================================================
JSON_NO_ERROR 		Parsing successful
JSON_OUT_OF_MEMORY	Memory provided during constructing of the parser is exhausted.
JSON_PARSE_ERROR 	Input stream not compliant with JSON grammar.
JSON_CALL_ERROR 	Maximum nesting level of arrays or objects is reached.
JSON_STORER_ERROR  	Error reported by user specific JsonParserInterface 
==================  ===============================================================

********
API List
********

:cpp:class:`bosch::vrte::json::JsonStorerInterface`
:cpp:func:`bosch::vrte::json::JsonParserInterface::create_parser`
:cpp:func:`bosch::vrte::json::JsonParserInterface::parse`

*****************************
Configuration and Integration
*****************************

No configuration required.

*****************
Known Limitations
*****************

**Known Limitations**: :doc:`known_limitations`
