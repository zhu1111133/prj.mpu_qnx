.. test_spec:: Validate the correct functionality of safe-json-parser
   :id: TS_BINARY_SAFE-JSON-PARSER
   :status: accepted
   :tests: SWS_VRTE_SAFEJSONPARSER_211675, SWS_VRTE_SAFEJSONPARSER_211687, SWS_VRTE_SAFEJSONPARSER_211677,
           SWS_VRTE_SAFEJSONPARSER_211688, SWS_VRTE_SAFEJSONPARSER_211679, SWS_VRTE_SAFEJSONPARSER_211681,
           SWS_VRTE_SAFEJSONPARSER_211683, SWS_VRTE_SAFEJSONPARSER_211685, SWS_VRTE_SAFEJSONPARSER_217653,
           PUB_JSON_PARSER,
           SB_LIB_JSON_PARSER
   :satisfied_by: BT_SAFE_JSON_PARSER
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if the safe-json-parser interfaces behaves as specified in the requirement

      The following usage scenarios have been identified and will be tested

         - Scenario 1: Json file with at least one string and one value -> values properly parsed

         - Scenario 2: Json file without object as an entry point -> parser refuse to load it

         - Scenario 3: Json file with different string contains correct ones and malformed -> correct ones should be parsed and malformed ones should be rejected.

         - Scenario 4: Json file with hex digits with and without capitals -> accepting correct scripts, reject bad ones

         - Scenario 5: Json file with various values according to JSON grammar -> values properly parsed

         - Scenario 6: Json file with various numbers according to JSON grammar -> values properly parsed.

         - Scenario 7: Json file with arrays according to JSON grammar -> values properly parsed.

         - Scenario 8: Json file with any value surrounded by various white-spaces -> values properly parsed

         - Scenario 9: Json file with nested elements where nesting level exceeds predefined threshold -> parser returns error

         - Scenario 10: out of memory -> parser returns error

      All Scenarios have to be tested by creating the JSON file with the contents corrosponding to Scenario and Check safe-json-parser interfaces

      calls the methods of storer object properly.

   **Design of storer object**

      Create a  ``storer`` object which is derived from the interface class ``JsonStorerInterface`` and implemented in such a way that for each of its method

      invocation the unique method specific counter will be incremented (refer below for counter for each methods). These counters can be checked in each test step once the parser is called,

      each of this method can return ``true``, if all was ok or ``false``, if there was an error with the arguments parsed. Additional details

      kindly refer the detailed design of ``JsonStorerInterface`` class for each of the virtual function signature. Note that the memory for the

      parser itself will be taken from the memory that is given to the call ``create_parser( mem_size, memory_ptr, storer)``.

   **counter for each methods**

      ``CreateAndEnterSubnodeArrayToObject()`` --> ``CreateAndEnterSubnodeArrayToObjectCallerCounter``

      ``CreateAndEnterSubnodeArrayToArray()`` --> ``CreateAndEnterSubnodeArrayToArrayCallerCounter``

      ``CreateAndEnterSubnodeObjectToObject()`` --> ``CreateAndEnterSubnodeObjectToObjectCallerCounter``

      ``CreateAndEnterSubnodeObjectToArray()`` --> ``CreateAndEnterSubnodeObjectToArrayCallerCounter``

      ``AddStringToArray()`` --> ``AddStringToArrayCallerCounter``

      ``AddBoolToArray()`` --> ``AddBoolToArrayCallerCounter``

      ``AddDoubleToArray()`` --> ``AddDoubleToArrayCallerCounter``

      ``AddInt32ToArray()`` --> ``AddInt32ToArrayCallerCounter``

      ``AddNullToArray()``  --> ``AddNullToArrayCallerCounter``

      ``AddStringToObject()`` --> ``AddStringToObjectCallerCounter``

      ``AddBoolToObject()`` --> ``AddBoolToObjectCallerCounter``

      ``AddDoubleToObject()`` --> ``AddDoubleToObjectCallerCounter``

      ``AddInt32ToObject() --> ``AddInt32ToObjectCallerCounter``

      ``AddNullToObject()`` --> ``AddNullToObjectCallerCounter``

      ``CloseArrayAndLeaveSubnode()`` --> ``CloseArrayAndLeaveSubnodeCallerCounter``

      ``CloseObjectAndLeaveSubnode()`` --> ``CloseObjectAndLeaveSubnodeCallerCounter``


      Used Methods to determine the test content:

      - Requirement based Test


   **Test Details**

      - Test setup

         #. Creation of stream from JSON file

            **Description**

               create istream handle from JSON file created from each ``Test Step Scenario``

            **Expected Result**

               Stream object created successfully

         #. Preparation of storer object

            **Description**

               Create a Storer object by inheriting ``JsonStorerInterface`` class and implement as mentioned in the design

            **Expected Result**

               Storer object created successfully

         #. Preparation of creator

            **Description**

               call create_parser() with memory and its size, m_storer object.

            **Expected Result**

               A valid pointer is assigned to pointer of ``JsonParserInterface`` class


      - Scenario 1: Call parser function for a JSON file which has least one string and one value

         #. JSON file creation

            **Description**

               Create JSON file with at least one string and one value

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |{                                                           |
               +------------------------------------------------------------+
               |\"key1\": \"string\",                                       |
               +------------------------------------------------------------+
               |\"key2\": true                                              |
               +------------------------------------------------------------+
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR``


         #. Validate storer object

            **Description**

               check the counter values

            **Expected Result**

               ``AddStringToObjectCallerCounter`` = ``1``

               ``AddBoolToObjectCallerCounter`` = ``1``


      - Scenario 2: Call parser function without object as an entry point

         #. JSON file creation

            **Description**

               Create JSON file without object as an entry point

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |\"key1\": true\                                             |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation fails with ``bosch::vrte::json::JSON_PARSE_ERROR``


      - Scenario 3: Call parser function which has valid strings and malformed strings

         #. JSON file creation

            **Description**

               Create JSON file with valid strings and malformed strings (key10 is malformed)

               +------------------------------------------------------------+
               |                        Test.json                           |
               +------------------------------------------------------------+
               |{                                                           |
               +------------------------------------------------------------+
               |   \"key1\": " \\",                                         |
               +------------------------------------------------------------+
               |   \"key2\": " \\\",                                        |
               +------------------------------------------------------------+
               |   \"key3\": " \/",                                         |
               +------------------------------------------------------------+
               |   \"key4\": "" \\b",                                       |
               +------------------------------------------------------------+
               |   \"key5\": " \f",                                         |
               +------------------------------------------------------------+
               |   \"key6\": " \n",                                         |
               +------------------------------------------------------------+
               |   \"key7\": " \\r",                                        |
               +------------------------------------------------------------+
               |   \"key8\": " \t",                                         |
               +------------------------------------------------------------+
               |   \"key9\": " \u20ac",                                     |
               +------------------------------------------------------------+
               |   \"key10\": " \y"                                         |
               +------------------------------------------------------------+
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR`` for key1 to key9

               Operation fails with ``bosch::vrte::json::JSON_PARSE_ERROR`` for key10

         #. Validate storer object

            **Description**

               check the counter values

            **Expected Result**

               ``AddStringToObjectCallerCounter`` = ``9``

      - Scenario 4: Call parser function for a JSON file which has hex digits with and without capitals

         #. JSON file creation

            **Description**

               Create JSON file which has hex digits with and without capitals (key3 is malformed)

               +----------------------------------------+
               |            Test.json                   |
               +========================================+
               |{                                       |
               +----------------------------------------+
               |\"key1\": \"\\u20AC\\u20ac\",           |
               +----------------------------------------+
               |\"key2\": \"\\u0123\",                  |
               +----------------------------------------+
               |\"key3\": \"\\u012g\"                   |
               +----------------------------------------+
               |}                                       |
               +----------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR`` for key1 to key2

               Operation fails with ``bosch::vrte::json::JSON_PARSE_ERROR`` for key3

         #. Validate storer object

            **Description**

               check the counter value

            **Expected Result**

               ``AddStringToObjectCallerCounter`` = ``2``


      - Scenario 5: Call parser function with Json file which has various values according to JSON grammar

         #. JSON file creation

            **Description**

               Create JSON file with various values

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |                                                            |
               +------------------------------------------------------------+
               | \"key1\": \"string\",                                      |
               +------------------------------------------------------------+
               | \"key2\": 1234,                                            |
               +------------------------------------------------------------+
               | \"key3\": {},                                              |
               +------------------------------------------------------------+
               | \"key4\": [],                                              |
               +------------------------------------------------------------+
               | \"key5\": true,                                            |
               +------------------------------------------------------------+
               | \"key6\": false,                                           |
               +------------------------------------------------------------+
               | \"key7\": null                                             |
               +------------------------------------------------------------+
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR``


         #. Validate storer object

            **Description**

               check the counter values

            **Expected Result**

               ``AddStringToObjectCallerCounter`` = ``1``

               ``AddInt32ToObjectCallerCounter`` = ``1``

               ``CreateAndEnterSubnodeObjectToObjectCallerCounter`` = ``1``

               ``CreateAndEnterSubnodeArrayToObjectCallerCounter`` = ``1``

               ``AddBoolToObjectCallerCounter`` = ``2``

               ``AddNullToObjectCallerCounter`` = ``1``


      - Scenario 6: Call parser function for a JSON file which has various numbers according to JSON grammar

         #. JSON file creation

            **Description**

               Create JSON file with various numbers (key13 to key15 malformed)

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |{                                                           |
               +------------------------------------------------------------+
               | \"key1\": 0,                                               |
               +------------------------------------------------------------+
               | \"key2\": 1,                                               |
               +------------------------------------------------------------+
               | \"key3\": -1,                                              |
               +------------------------------------------------------------+
               | \"key4\": 12345,                                           |
               +------------------------------------------------------------+
               | \"key5\": 12345.,                                          |
               +------------------------------------------------------------+
               | \"key6\": 12345.012,                                       |
               +------------------------------------------------------------+
               | \"key7\": 12345.345,                                       |
               +------------------------------------------------------------+
               | \"key8\": 12345.678e12,                                    |
               +------------------------------------------------------------+
               | \"key9\": 12345.910E12,                                    |
               +------------------------------------------------------------+
               | \"key10\": 12345e+12,                                      |
               +------------------------------------------------------------+
               | \"key11\": 12345e-12,                                      |
               +------------------------------------------------------------+
               | \"key12\": 0.0E-5,                                         |
               +------------------------------------------------------------+
               | \"key13\": 0.,                                             |
               +------------------------------------------------------------+
               | \"key14\": 01000,                                          |
               +------------------------------------------------------------+
               | \"key15\": 1E-\n\                                          |
               +------------------------------------------------------------+
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR`` for key1 to key12

               Operation fails with ``bosch::vrte::json::JSON_PARSE_ERROR`` for key13 to key15


         #. Validate storer object

            **Description**

               check the counter values

            **Expected Result**

               ``AddInt32ToObjectCallerCounter`` = ``5``

               ``AddDoubleToObjectCallerCounter`` = ``7``


      - Scenario 7: Call parser function for a JSON file which has array

         #. JSON file creation

            **Description**

               Create JSON file with array (key5 malformed)

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |{                                                           |
               +------------------------------------------------------------+
               | \"key1\": [],                                              |
               +------------------------------------------------------------+
               | \"key2\": [ 1 ],                                           |
               +------------------------------------------------------------+
               | \"key3\": [ 1 , \"test\" ],                                |
               +------------------------------------------------------------+
               | \"key4\": [ 1 , \"test\", true ],                          |
               +------------------------------------------------------------+
               | \"key5\": [ 1 ,  \"test\" ]                                |
               +------------------------------------------------------------+
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR`` for key1 to key4

               Operation fails with ``bosch::vrte::json::JSON_PARSE_ERROR`` for key5


         #. Validate storer object

            **Description**

               check the counter values

            **Expected Result**

               ``CreateAndEnterSubnodeArrayToObjectCallerCounter`` = ``5``


      - Scenario 8: Call parser function for a JSON file which has any value surrounded by various white-spaces

         #. JSON file creation

            **Description**

               Create JSON file surrounded by various white-spaces

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |{                                                           |
               +------------------------------------------------------------+
               | \"key1\": \r true,                                         |
               +------------------------------------------------------------+
               | \"key2\": \n true,                                         |
               +------------------------------------------------------------+
               | \"key3\": \t true,                                         |
               +------------------------------------------------------------+
               | \"key4\": \t\t\n\n\r\r true                                |
               +------------------------------------------------------------+
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation success with ``bosch::vrte::json::JSON_NO_ERROR``


         #. Validate storer object

            **Description**

               check the counter values

            **Expected Result**

               ``AddBoolToObjectCallerCounter`` = ``4``


      - Scenario 9: Call parser function where nesting level exceeds

         #. Setup test

            Execute all steps described under ``Test setup``

         #. JSON file creation

            **Description**

               Create JSON file with nesting level equals to 18

               +----------------------------------------------------------------------------------------------------------------------+
               |                        Test.json                                                                                     |
               +======================================================================================================================+
               |  {                                                                                                                   |
               +----------------------------------------------------------------------------------------------------------------------+
               |      \"key1\":{                                                                                                      |
               +----------------------------------------------------------------------------------------------------------------------+
               |          \"key2\":{                                                                                                  |
               +----------------------------------------------------------------------------------------------------------------------+
               |             \"key3\":{                                                                                               |
               +----------------------------------------------------------------------------------------------------------------------+
               |                 \"key4\":{                                                                                           |
               +----------------------------------------------------------------------------------------------------------------------+
               |                     \"key5\":{                                                                                       |
               +----------------------------------------------------------------------------------------------------------------------+
               |                         \"key6\":{                                                                                   |
               +----------------------------------------------------------------------------------------------------------------------+
               |                             \"key7\":{                                                                               |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                 \"key8\":{                                                                           |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                     \"key9\":{                                                                       |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                         \"key10\":{                                                                  |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                             \"key11\":{                                                              |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                 \"key12\":{                                                          |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                     \"key13\":{                                                      |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                         \"key14\":{                                                  |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                             \"key15\":{                                              |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                 \"key16\":{                                          |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                     \"key17\":{                                      |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                         \"key18\":{                                  |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                                      \"key\": \"category:766\"       |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                         }                                            |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                     }                                                |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                                 }                                                    |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                             }                                                        |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                         }                                                            |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                     }                                                                |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                                 }                                                                    |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                             }                                                                        |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                         }                                                                            |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                     }                                                                                |
               +----------------------------------------------------------------------------------------------------------------------+
               |                                 }                                                                                    |
               +----------------------------------------------------------------------------------------------------------------------+
               |                             }                                                                                        |
               +----------------------------------------------------------------------------------------------------------------------+
               |                         }                                                                                            |
               +----------------------------------------------------------------------------------------------------------------------+
               |                     }                                                                                                |
               +----------------------------------------------------------------------------------------------------------------------+
               |                 }                                                                                                    |
               +----------------------------------------------------------------------------------------------------------------------+
               |             }                                                                                                        |
               +----------------------------------------------------------------------------------------------------------------------+
               |         }                                                                                                            |
               +----------------------------------------------------------------------------------------------------------------------+
               |     }                                                                                                                |
               +----------------------------------------------------------------------------------------------------------------------+
               |}                                                                                                                     |
               +----------------------------------------------------------------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Parse stream with maximum caller deepness to 18

            **Description**

               Call ``parse(stream,18)`` from parser object

            **Expected Result**

               Operation fails with ``bosch::vrte::json::JSON_CALL_ERROR``


      - Scenario 10: Out of memory

         #. JSON file creation

            **Description**

               Create JSON file with a big string

               +------------------------------------------------------------+
               |                        Test.json                           |
               +============================================================+
               |{                                                           |
               |\"key\": \"value0123234324324343243232432432432432432432    |
               |0123234324324343243232432432432432432432\n01232343243243    |
               |43243232432432432432432432\n0123234324324343243232432432    |
               |4324324324320123234324324343243232432432432432432432\"      |
               |}                                                           |
               +------------------------------------------------------------+

            **Expected Result**

               JSON file is available

         #. Setup test

            Execute all steps described under ``Test setup``

         #. Parse stream with maximum caller deepness to 16

            **Description**

               Call ``parse(stream,16)`` from parser object

            **Expected Result**

               Operation fails with ``bosch::vrte::json::JSON_OUT_OF_MEMORY``


   **Test Execution**

      #. <short description of the step>

         **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>


      #. <short description of the step>

         **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>
