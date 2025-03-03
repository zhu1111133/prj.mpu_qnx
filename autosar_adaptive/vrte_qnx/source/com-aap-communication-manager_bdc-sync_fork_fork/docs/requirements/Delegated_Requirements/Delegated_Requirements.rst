###########################################
Delegated requirements from other documents
###########################################

'PRS_SOMEIPSD_00155' -> Not existing, remove from our sources!

.. sw_req:: PRS_SOMEIPSD_00158
   :id: PRS_SOMEIPSD_00158__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The Session-ID (SOME/IP header) shall start with 1 and be 1 even after wrapping.

   (`RS_SOMEIPSD_00001`)
   
   .. verify:: Session-ID (SOME/IP header) starts with 1
      :id: VC_PRS_SOMEIPSD_00158
      
      The Session-ID (SOME/IP header) starts with 1 even after wrapping.

.. sw_req:: PRS_SOMEIPSD_00159
   :id: PRS_SOMEIPSD_00159__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The Session-ID (SOME/IP header) shall not be set to 0.

   (`RS_SOMEIPSD_00001`)
   
   .. verify:: Session-ID (SOME/IP header) is not set to 0
      :id: VC_PRS_SOMEIPSD_00159
      
      The Session-ID (SOME/IP header) is not set to 0.

.. sw_req:: PRS_SOMEIP_00065
   :id: PRS_SOMEIP_00065__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The following basic datatypes as shown in Table `table_3a_suppDataTypes`_ shall be supported:

   (`RS_SOMEIP_00030`, `RS_SOMEIP_00031`, `RS_SOMEIP_00032`)
   
   .. verify:: Check if SOME/IP event message with each data type of basic datatype are sent correctly
      :id: VC_PRS_SOMEIP_00065
      
      Check if SOME/IP event message with each data type of basic datatype are sent correctly

.. _table_3a_suppDataTypes:
   
   +----------+-----------------------+----------------+--------------------------------------+
   | **Type** | **Description**       | **Size [bit]** | **Remark**                           |
   +----------+-----------------------+----------------+--------------------------------------+
   | boolean  | TRUE/FALSE value      | 8              | FALSE (0), TRUE (1)                  |
   +----------+-----------------------+----------------+--------------------------------------+
   | uint8    | unsigned Integer      | 8              |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | uint16   | unsigned Integer      | 16             |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | uint32   | unsigned Integer      | 32             |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | uint64   | unsigned Integer      | 64             |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | sint8    | signed Integer        | 8              |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | sint16   | signed Integer        | 16             |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | sint32   | signed Integer        | 32             |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | sint64   | signed Integer        | 64             |                                      |
   +----------+-----------------------+----------------+--------------------------------------+
   | float32  | floating point number | 32             | IEEE 754 binary32 (Single Precision) |
   +----------+-----------------------+----------------+--------------------------------------+
   | float64  | floating point number | 64             | IEEE 754 binary64 (Double Precision) |
   +----------+-----------------------+----------------+--------------------------------------+

The Byte Order is specified for each parameter by configuration.

.. sw_req:: PRS_SOMEIP_00077
   :id: PRS_SOMEIP_00077__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The SOME/IP implementation shall not automatically insert dummy/padding data.

   (`RS_SOMEIP_00033`)
   
   .. verify:: Serialized struct doesn't contain dummy/padding data automatically inserted
      :id: VC_PRS_SOMEIP_00077
      
      Check that the serialized struct doesn't contain dummy/padding data automatically inserted

.. sw_req:: PRS_SOMEIP_00079
   :id: PRS_SOMEIP_00079__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   An optional length field of 8, 16 or 32 Bit may be inserted in front of the Struct depending on the configuration.

   (`RS_SOMEIP_00033`, `RS_SOMEIP_00040`)
   
   .. verify:: Check if the struct length field is inserted
      :id: VC_PRS_SOMEIP_00079
      
      Check if the struct length field is inserted
      SOME/IP event message of struct datatype are sent correctly

.. sw_req:: PRS_SOMEIP_00089
   :id: PRS_SOMEIP_00089__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   Strings with dynamic length shall start with a length field. The length is measured in Bytes.

   (`RS_SOMEIP_00039`)
   
   .. verify:: Check if the value of LengthField of String type is inserted at serialization
      :id: VC_PRS_SOMEIP_00089
      
      Check if the value of LengthField of String type is inserted at serialization

.. sw_req:: PRS_SOMEIP_00090
   :id: PRS_SOMEIP_00090__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The length field is placed before the BOM, and the BOM is included in the length.

   (`RS_SOMEIP_00039`)
   
   .. verify:: Check if the value of LengthField of String type is placed before BOM and included in LengthField
      :id: VC_PRS_SOMEIP_00090
      
      Check if the value of LengthField of String type is placed before BOM and included in LengthField

.. sw_req:: PRS_SOMEIP_00091
   :id: PRS_SOMEIP_00091__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   String are terminated with a "\0".

   (`RS_SOMEIP_00039`)
   
   .. verify:: String is terminated with "\0"
      :id: VC_PRS_SOMEIP_00091
      
      String is terminated with "\0"
   
**Note:**

The maximum number of bytes of the string (including termination with "\0") shall also be derived from the data type definition.

.. sw_req:: PRS_SOMEIP_00093
   :id: PRS_SOMEIP_00093__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   Dynamic length strings shall have a length field of 8, 16 or 32 Bits. This shall be determined by configuration.

   (`RS_SOMEIP_00039`)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_PRS_SOMEIP_00093
      
      Configure a ServiceInterface containing an element using a String as DataType
      Consider S1 the size of the string
      Configure the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. sw_req:: PRS_SOMEIP_00094
   :id: PRS_SOMEIP_00094__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If not configured the length of the length field that is added in front of the string is 32 Bits (default length of length field).

   (`RS_SOMEIP_00039`, `RS_SOMEIP_00040`)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_PRS_SOMEIP_00094
      
      Configure a ServiceInterface containing an element using a String as DataType
      Consider S1 the size of the string
      Ensure that the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. sw_req:: PRS_SOMEIP_00095
   :id: PRS_SOMEIP_00095__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The length of the Strings length field is not considered in the value of the length field; i.e. the length field does not count itself.

   (`RS_SOMEIP_00039`)
   
   .. verify:: Check if that the length of the Length Field of the string does not include the length of the Length Field itself
      :id: VC_PRS_SOMEIP_00095
      
      Check if that the length of the Length Field of the string does not include the length of the Length Field itself

.. sw_req:: PRS_SOMEIP_00099
   :id: PRS_SOMEIP_00099__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The one-dimensional arrays with fixed length "n" shall carry exactly "n" elements of the same type. An optional length field may preceed the first element (see `PRS_SOMEIP_00944`).

   (`RS_SOMEIP_00035`, `RS_SOMEIP_00036`)
   
   .. verify:: Check if one-dimensional Array type Length Field is inserted
      :id: VC_PRS_SOMEIP_00099
      
      Check if one-dimensional Array type Length Field is inserted
      Check the serialized one-dimensional Array are sent correctly

.. sw_req:: PRS_SOMEIP_00101
   :id: PRS_SOMEIP_00101__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The serialization of multidimensional arrays follows the in-memory layout of multidimensional arrays in the programming language (row-major order).

   (`RS_SOMEIP_00028`, `RS_SOMEIP_00035`, `RS_SOMEIP_00036`)
   
   .. verify:: Check if multi-dimensional Array is serialized correctly
      :id: VC_PRS_SOMEIP_00101
      
      Create an object of type multi-dimensional Array and serialize it
      Check in the serialized data if the Length Field of the multi-dimensional Array is inserted
      Check that the elements of the multi-dimensional Array are serialized correctly.

   
**Note:** If a length field is defined for a specific multidimensional fixed-length array, then this array is represented on the bus as a composite of a length field and n collections consisting each of a length field and m elements of the same data type.

The layout of `PRS_SOMEIP_00101` is shown in Figure `Multidimensional array (fixed length)`_.

.. _`Multidimensional array (fixed length)`:

.. figure:: img/SOME-IP-Serial-Array-static-2dim.png
   
   Multidimensional array (fixed length)

.. sw_req:: PRS_SOMEIP_00107
   :id: PRS_SOMEIP_00107__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The length field shall have a length of 0, 8, 16 or 32 Bits. This shall be determined by configuration.

   (`RS_SOMEIP_00037`)
   
   .. verify:: Configure a ServiceInterface containing an element using a Vector as DataType
      :id: VC_PRS_SOMEIP_00107
      
      Configure a ServiceInterface containing an element using a Vector as DataType
      Consider S1 the size of the vector
      Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)

.. sw_req:: PRS_SOMEIP_00118
   :id: PRS_SOMEIP_00118__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   A union shall be used to transport data with alternative data types over the network.

   (`RS_SOMEIP_00034`)
   
   .. verify:: Check if integer type and string type can be sent as Variant type
      :id: VC_PRS_SOMEIP_00118
      
      Check if integer type and string type can be sent as Variant type

.. sw_req:: PRS_SOMEIP_00127
   :id: PRS_SOMEIP_00127__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The length of the type field shall be defined by configuration and shall be 32, 16, or 8 bits.

   (`RS_SOMEIP_00034`)
   
   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_PRS_SOMEIP_00127
      
      Configure a ServiceInterface containing elements using a Variant as DataType
      Configure the parameter sizeOfUnionTypeSelectorField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      Ensure that the parameter sizeOfUnionTypeSelectorField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if length of type field of the serialized data is equal to the value of X (check the packet)

.. sw_req:: PRS_SOMEIP_00129
   :id: PRS_SOMEIP_00129__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The type field shall specify the data type of the data.

   (`RS_SOMEIP_00034`)
   
   .. verify:: Check that Type Field of Variant specifies the type of data
      :id: VC_PRS_SOMEIP_00129
      
      Check that Type Field of Variant specifies the type of data

.. sw_req:: PRS_SOMEIP_00183
   :id: PRS_SOMEIP_00183
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The notifier shall send an event message that transports the value of a field on change and follows the rules for events.

   (`RS_SOMEIP_00005`, `RS_SOMEIP_00009`)

   .. verify:: The notifier shall send an event message on value change.
      :id: VC_PRS_SOMEIP_00183
      
      After a value update, the notifier's data read at the subscriber's end, is the same data transmitted from the publisher.

.. sw_req:: PRS_SOMEIP_00300
   :id: PRS_SOMEIP_00300__COM
   :status: new/changed
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False
   
   Bitfields shall be transported as unsigned datatypes uint8/uint16/uint32.

   .. note:: Autosar Bitfields according to the (Classic-)Autosar SoftwareComponent Template are not supported. The Specification of Language Binding for modeled AP data types does not describe the support of these Bitfields. Currently just C++ Bit-fields with a limit of max. 64 fields are supported.

   (`RS_SOMEIP_00033`, `RS_SOMEIP_00030`)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SOMEIP_00300
      
      <Verification criteria text>
   
   The data type definition will be able to define the name and values of each bit.

.. sw_req:: PRS_SOMEIP_00369
   :id: PRS_SOMEIP_00369
   :status: verified
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   :securityrelevant: False
   
   The byte order of the parameters inside the payload shall be defined by configuration.

   (`RS_SOMEIP_00026`)
   
   .. verify:: Configuration controls byte order of payload
      :id: VC_PRS_SOMEIP_00369
      
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteFirst, the data chunk's most significant byte is located at the lowest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteLast, the data chunk's most significant byte is located at the highest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to opaque, the default configuration of the machine is applied.
      In case ApSomeipTransformationProps.byteOrder is undefined, the data chunk's most significant byte is located at the lowest memory address.

.. sw_req:: PRS_SOMEIP_00370
   :id: PRS_SOMEIP_00370__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The length field of the struct shall describe the number of bytes this struct occupies for SOME/IP transport.

   (`RS_SOMEIP_00033`, `RS_SOMEIP_00040`)
   
   .. verify:: Check if the Struct type size is set to Length Field
      :id: VC_PRS_SOMEIP_00370
      
      Check if the Struct type size is set to Length Field
      SOME/IP event message of struct datatype are sent correctly

.. sw_req:: PRS_SOMEIP_00375
   :id: PRS_SOMEIP_00375__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The layout of arrays with dynamic length shall be based on the layout of fixed length arrays.

   (`RS_SOMEIP_00037`)
   
   .. verify:: Configure a ServiceInterface containing an element using a Vector as DataType
      :id: VC_PRS_SOMEIP_00375
      
      Configure a ServiceInterface containing an element using a Vector as DataType
      Check if the layout of serialized data is the same for Vector and Array (check the packet)
   
.. sw_req:: PRS_SOMEIP_00376
   :id: PRS_SOMEIP_00376__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   An optional length field at the beginning of an array should be used to specify the length of the array in Bytes.

   (`RS_SOMEIP_00037`)
   
   .. verify:: Check if the value of Length Field of Vector type is inserted in the head of array
      :id: VC_PRS_SOMEIP_00376
      
      Check if the value of Length Field of Vector type is inserted in the head of array

.. sw_req:: PRS_SOMEIP_00377
   :id: PRS_SOMEIP_00377__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   The length does not include the size of the length field.

   (`RS_SOMEIP_00037`)
   
   .. verify:: Check if that the Length Field of Vector type does not include the size of the Length Field
      :id: VC_PRS_SOMEIP_00377
      
      Check if that the Length Field of Vector type does not include the size of the Length Field

.. sw_req:: PRS_SOMEIP_00521
   :id: PRS_SOMEIP_00521__COM
   :status: verified
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_BINDING
   :safety_level: QM
   :securityrelevant: False
   
   When the Session ID reaches 0xFFFF, it shall wrap around and start again with ``0x01`` 

   (`RS_SOMEIP_00012`, `RS_SOMEIP_00027`)

   .. note:: Session Handling for events is handled by COM
   
   .. verify:: Session ID is incremented correctly
      :id: VC_PRS_SOMEIP_00521

      Session ID wraps around to 0x01 when it reaches 0xFFFF.

.. sw_req:: PRS_SOMEIP_00705
   :id: PRS_SOMEIP_00705__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   Enumerations are not considered in SOME/IP. Enumerations shall be transmitted as unsigned integer datatypes.

   (`RS_SOMEIP_00030`, `RS_SOMEIP_00033`)
   
   .. verify:: Check if that the enum is sent as same as the primitive type
      :id: VC_PRS_SOMEIP_00705
      
      Check if that the enum is sent as same as the primitive type

.. sw_req:: PRS_SOMEIP_00730
   :id: PRS_SOMEIP_00730
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   Since UDP-based SOME/IP messages are limited to 1400 bytes payload, the maximum length of a segment that is correctly aligned is 1392 bytes.

   (`RS_SOMEIP_00010`, `RS_SOMEIP_00029`, `RS_SOMEIP_00051`)
   
   .. verify:: SOME/IP-TP segment payload size does not exceed the maximum length
      :id: VC_PRS_SOMEIP_00730
   
      SOME/IP-TP segment payload size does not exceed the maximum length as specified in this requirement.

.. sw_req:: PRS_SOMEIP_00900
   :id: PRS_SOMEIP_00900__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If the length is less than the sum of the lengths of all struct members and no substitution for the missing data can be provided locally by the receiver, the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00033`)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00900
      
      Check if correct message of Struct type is received.
      Next, check if malformed message of Struct type which has Length Field less than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00914
   :id: PRS_SOMEIP_00914__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If the length of a string with variable length is greater than expected (expectation shall be based on the data type definition), the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00039`)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00914
      
      Check if correct message of String type is received.
      Next, check if malformed message of String type which has Length Field greater than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00915
   :id: PRS_SOMEIP_00915__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If the length of a union is greater than expected (expectation shall be based on the data type definition) only the bytes specified in the data type shall be interpreted and the other bytes shall be skipped based on the length field.

   (`RS_SOMEIP_00034`)
   
   .. verify:: Check that the only interpreting the expected data
      :id: VC_PRS_SOMEIP_00915
      
      Check that the only interpreting the expected data

.. sw_req:: PRS_SOMEIP_00916
   :id: PRS_SOMEIP_00916__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If the length of a union is less than expected (expectation shall be based on the data type definition) it shall depend on the inner data type whether valid data can be deserialized or the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00034`)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00916
      
      Check if correct message of Variant type is received.
      Next, check if malformed message of Variant type which has Length Field less than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00917
   :id: PRS_SOMEIP_00917
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the length of a fixed length array is greater than expected (expectation shall be based on the data type definition) only the elements specified in the data type shall be interpreted and the other bytes shall be skipped based on the length field.

   (`RS_SOMEIP_00036`)

   .. note:: In the current implementation de-serialization error occurs when the length of a fixed length array is greater than expected
   
   .. verify:: <VC Head>
      :id: VC_PRS_SOMEIP_00917
      
      <Verification criteria text>

.. sw_req:: PRS_SOMEIP_00918
   :id: PRS_SOMEIP_00918__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   If the length of a fixed length array is less than expected (expectation shall be based on the data type definition) and no substitution for the missing data can be provided locally by the receiver, the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00036`)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00918
      
      Check if correct message of Array type is received.
      Next, check if malformed message of Array type which has Length Field less than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00920
   :id: PRS_SOMEIP_00920
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   :securityrelevant: False
   
   For the SOME/IP request message the client has to do the following for payload and header:

   - Construct the payload
   - Set the Message ID based on the method the client wants to call
   - Set the Length field to 8 bytes (for the part of the SOME/IP header after the length field) + length of the serialized payload
   - Optionally set the Request ID to a unique number (shall be unique for client only)
   - Set the Protocol Version according `PRS_SOMEIP_00052`
   - Set the Interface Version according to the interface definition
   - Set the Message Type to ``REQUEST``  (i.e. ``0x00`` \ )
   - Set the Return Code to ``0x00`` 

   (`RS_SOMEIP_00007`)

   .. verify:: SOME/IP request message payload and header is correct
      :id: VC_PRS_SOMEIP_00920
      
      SOME/IP request message payload and header is correct as specified in this requirement.
   
.. sw_req:: PRS_SOMEIP_00921
   :id: PRS_SOMEIP_00921__COM
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERVICE_IF, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   To construct the payload of a request message, all input or inout arguments of the method shall be serialized according to the order of the arguments within the signature of the method.

   (`RS_SOMEIP_00028`, `RS_SOMEIP_00007`)
   
   .. note:: Status is changed to accepted because inout arguments are not implemented.

   .. verify:: The payload of a request message
      :id: VC_PRS_SOMEIP_00921
      
      Arguments of the method shall be serialized according to the order of the arguments.

.. sw_req:: PRS_SOMEIP_00923
   :id: PRS_SOMEIP_00923__COM
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERVICE_IF, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   To construct the payload of a response message, all output or inout arguments of the method shall be serialized according to the order of the arguments within the signature of the method.

   (`RS_SOMEIP_00028`, `RS_SOMEIP_00007`)
   
   .. note:: Status is changed to accepted because inout arguments are not implemented.
   
   .. verify:: The payload of a response message
      :id: VC_PRS_SOMEIP_00923
      
      Arguments of the method shall be serialized according to the order of the arguments.

.. sw_req:: PRS_SOMEIP_00925
   :id: PRS_SOMEIP_00925
   :status: verified
   :satisfied_by: SC_COM_BINDING, SC_COM_SIPGW_GATEWAY
   :safety_level: QM
   :securityrelevant: False
   
   For the SOME/IP notification message the server has to do the following for payload and header:

   - Construct the payload
   - Set the Message ID based on the event the server wants to send
   - Set the Length field to 8 bytes (for the part of the SOME/IP header after the length field) + length of the serialized payload
   - Set the Client ID to ``0x00`` . Set the Session ID according to [:need:`PRS_SOMEIP_00932`], [:need:`PRS_SOMEIP_00933`], and `PRS_SOMEIP_00521`. In case of active Session Handling the Session ID shall be incremented upon each transmission.
   - Set the Protocol Version according `PRS_SOMEIP_00052`
   - Set the Interface Version according to the interface definition
   - Set the Message Type to ``NOTIFICATION``  (i.e. ``0x02`` \ )
   - Set the Return Code to ``0x00`` 

   (`RS_SOMEIP_00004`)
   
   .. verify:: SOME/IP notification message payload and header is correct
      :id: VC_PRS_SOMEIP_00925
      
      SOME/IP notification message payload and header is correct as specified in this requirement.
   
.. sw_req:: PRS_SOMEIP_00926
   :id: PRS_SOMEIP_00926
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The payload of the notification message shall consist of the serialized data of the event.

   (`RS_SOMEIP_00004`)
   
   .. verify:: requirement itself
      :id: VC_PRS_SOMEIP_00926
      
      requirement itself

.. sw_req:: PRS_SOMEIP_00932
   :id: PRS_SOMEIP_00932
   :status: verified
   :satisfied_by: SC_COM_BINDING
   :safety_level: QM
   :securityrelevant: False
   
   In case Session Handling is not active, the Session ID shall be set to ``0x00`` .

   (`RS_SOMEIP_00027`)
   
   .. note:: Session Handling for events is handled by COM

   .. verify:: Session ID is correct when Session Handling is not active
      :id: VC_PRS_SOMEIP_00932

      Session ID is set to 0 when Session Handling is not active.
   
.. sw_req:: PRS_SOMEIP_00933
   :id: PRS_SOMEIP_00933
   :status: verified
   :satisfied_by: SC_COM_BINDING
   :safety_level: QM
   :securityrelevant: False
   
   In case Session Handling is active, the Session ID shall be set to a value within the range ``[0x1, 0xFFFF]`` .

   (`RS_SOMEIP_00027`)
   
   .. note:: Session Handling for events is handled by COM

   .. verify:: Session ID is correct when Session Handling is active
      :id: VC_PRS_SOMEIP_00933

      Session ID is set to a value between 0x1 and 0xFFFF when Session Handling is active.
   
.. sw_req:: PRS_SOMEIP_00934
   :id: PRS_SOMEIP_00934
   :status: verified
   :satisfied_by: SC_COM_BINDING
   :safety_level: QM
   :securityrelevant: False
   
   In case Session Handling is active, the Session ID shall be incremented according to the respective use case (detailed information about dedicated use cases is contained in separate specification items (e.g., `PRS_SOMEIP_00533`)).

   (`RS_SOMEIP_00027`)
   
   .. note:: Session Handling for events is handled by COM

   .. verify:: Session ID is incremented correctly when Session Handling is active
      :id: VC_PRS_SOMEIP_00934

      Session ID is incremented correctly as specified in PRS_SOMEIP_00533 and PRS_SOMEIP_00521.

.. sw_req:: PRS_SOMEIP_00938
   :id: PRS_SOMEIP_00938__COM
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   :securityrelevant: False
   
   The rules in Table `table_3a_payloadCompatibility`_ shall define the compatibility of changes of the payload format. For complex data types the rules shall be applied recursively. ``X``  denotes a compatible change, an empty cell denotes an incompatible change.

   (`RS_SOMEIP_00003`)
   
   .. verify:: the compatibility of the payload format
      :id: VC_PRS_SOMEIP_00938
      
      The rules in Table 4.13 shall define the compatibility of changes of the payload format.
   
Note:

This table is based on the specification of the SOME/IP protocol. As a rule of thumb, interfaces are compatible if the receiver of data finds all expected information on the expected locations.


.. _table_3a_payloadCompatibility:
   
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------+
   |                                                                                                                              | **Classes of Protocol / Serialization Capabilities**                                                                                                          |
   +------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------+--------------------------------------+----------------------------+-------------------------------------------------+
   |                                                                                                                              | **Serialization without length fields** | **Serialization with length fields** | **Serialization with TLV** | **Serialization with TLV and optional members** |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | **Change of Interface**                                                                                                      | **Provide**               | **Require** | **Provide**            | **Require** | **Provide**  | **Require** | **Provide**                       | **Require** |
   +==============================================================================================================================+===========================+=============+========================+=============+==============+=============+===================================+=============+
   | Add a struct member **not** to the end of the struct                                                                         |                           |             |                        |             | X            |             | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add a struct member to the end of the toplevel struct                                                                        | X                         |             | X                      |             | X            |             | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add a struct member to the end of a sub-struct                                                                               |                           |             | X                      |             | X            |             | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove struct member **not** from the end of the struct                                                                      |                           |             |                        |             |              | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove struct member from the end of the toplevel struct                                                                     |                           | X           |                        | X           |              | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove struct member from the end of a sub-struct                                                                            |                           |             |                        | X           |              | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Reorder struct members                                                                                                       |                           |             |                        |             | X            | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change the non-highest union member (redefine or remove)                                                                     |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add a new union member with previously unused type selector                                                                  |                           | X           |                        | X           |              | X           |                                   | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove union member with highest type selector                                                                               | X                         |             | X                      |             | X            |             | X                                 |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change of data type:                                                                                                         |                           |             |                        |             |              |             |                                   |             |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | - to a larger one (e.g. uint8 to uint16)                                                                                     |                           |             |                        |             |              |             |                                   |             |
   | - to a smaller one (e.g. uint16 to uint8)                                                                                    |                           |             |                        |             |              |             |                                   |             |
   | - to a semantically different one (e.g. integer to struct, integer to float, string to string with different character size) |                           |             |                        |             |              |             |                                   |             |
   | - byte order                                                                                                                 |                           |             |                        |             |              |             |                                   |             |
   | - number of dimensions of arrays                                                                                             |                           |             |                        |             |              |             |                                   |             |
   | - size of length field of array, struct or union type selector                                                               |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add new enumeration values                                                                                                   |                           | X           |                        | X           |              | X           |                                   | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change existing enumeration values                                                                                           |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove enumeration values                                                                                                    | X                         |             | X                      |             | X            |             | X                                 |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change length of fixed size string or array                                                                                  |                           |             | N/A                    | N/A         | N/A          | N/A         | N/A                               | N/A         |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Decrease maximum length of variable size string                                                                              | N/A                       | N/A         | X                      |             | X            |             | X                                 |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Increase maximum length of variable size string                                                                              | N/A                       | N/A         |                        | X           |              | X           |                                   | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change maximum length of variable size array                                                                                 | N/A                       | N/A         | X                      | X           | X            | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add argument **not** to the end of the argument list of a method request                                                     |                           |             |                        |             |              | X           | X                                 | X           |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Remove argument **not** from the end of the argument list of a method reponse                                                |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add argument to the end of the argument list of a method request                                                             |                           | X           |                        | X           |              | X           | X                                 | X           |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Remove argument from the end of the argument list of a method reponse                                                        |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove argument **not** from the end of the argument list of a method request                                                |                           |             |                        |             | X            |             | X                                 | X           |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Add argument **not** from the end of the argument list of a method response                                                  |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove argument from the end of the argument list of a method request                                                        | X                         |             | X                      |             | X            |             | X                                 | X           |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Add argument from the end of the argument list of a method response                                                          |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Reorder arguments of methods                                                                                                 |                           |             |                        |             | X            | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change optionality of argument                                                                                               | N/A                       | N/A         | N/A                    | N/A         | N/A          | N/A         |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change the return type of a method (e.g void to uint8)                                                                       |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add return codes of a method                                                                                                 |                           | X           |                        | X           |              | X           |                                   | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove return codes of a method                                                                                              | X                         |             | X                      |             | X            |             | X                                 |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change of the name of a service interface, method or event                                                                   | X                         | X           | X                      | X           | X            | X           | X                                 | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add event ot eventgroup                                                                                                      | X                         |             | X                      |             | X            |             | X                                 |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove event from eventgroup                                                                                                 |                           | X           |                        | X           |              | X           |                                   | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Add setter or getter to a field                                                                                              | X                         |             | X                      |             | X            |             | X                                 |             |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Remove notifier from a field                                                                                                 |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove setter or getter from a field                                                                                         |                           | X           |                        | X           |              | X           |                                   | X           |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Add notifier to a field                                                                                                      |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Extend service interface by new method, event or field                                                                       | X                         |             | X                      |             | X            |             | X                                 |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Remove method, event or field from a service interface                                                                       |                           | X           |                        | X           |              | X           |                                   | X           |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change Method ID or Event ID                                                                                                 |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+
   | Change data ID of argument                                                                                                   | N/A                       | N/A         | N/A                    | N/A         |              |             |                                   |             |
   |                                                                                                                              |                           |             |                        |             |              |             |                                   |             |
   | Reuse data ID of repviously removed argument                                                                                 |                           |             |                        |             |              |             |                                   |             |
   +------------------------------------------------------------------------------------------------------------------------------+---------------------------+-------------+------------------------+-------------+--------------+-------------+-----------------------------------+-------------+

.. sw_req:: PRS_SOMEIP_00944
   :id: PRS_SOMEIP_00944__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   Arrays with fixed length may start with an optional length field.

   (`RS_SOMEIP_00036`)
   
   .. verify:: Check if the value of Length Field of Array type is inserted in the head of array
      :id: VC_PRS_SOMEIP_00944
      
      Check if the value of Length Field of Array type is inserted in the head of array

.. sw_req:: PRS_SOMEIP_00948
   :id: PRS_SOMEIP_00948__COM
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   :securityrelevant: False
   
   UTF-8 strings shall be zero terminated with a "\0" character. This means they shall end with a 0x00 Byte.
   
   (`RS_SOMEIP_00038`)
   
   .. verify:: Check if UTF-8 strings are terminated with a "\0" character
      :id: VC_PRS_SOMEIP_00948
      
      Check if UTF-8 strings are terminated with a "\0" character


.. sw_req:: PRS_SOMEIP_00901
   :id: PRS_SOMEIP_00901__COM
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS, SC_COM_SIPGW_GATEWAY
   
   Return Codes in the Response Messages of methods shall be used to transport application errors and the response data of a method from the provider to the caller of a method.

   (`RS_SOMEIP_00008`)

   .. verify:: Verify that Return Code is set correctly in case of ApplicationError
      :id: VC_PRS_SOMEIP_00901
      
      Verify that Return Code is set correctly in case of ApplicationError
   
   **Note:**

   Please be aware that return codes of the Request and Response methods are not treated as errors from the point of view of SOME/IP. This means that the message type is still ``0x80``  if a request/response method exits with a return code not equal to ``0x00``  (message type is still ``0x80``  if ApplicationError of AUTOSAR ClientServerOperation is different from E_OK).

.. sw_req:: PRS_SOMEIP_00902
   :id: PRS_SOMEIP_00902__COM
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS, SC_COM_SIPGW_GATEWAY
   
   Explicit Error Messages shall be used to transport application errors and the response data or generic SOME/IP errors from the provider to the caller of a method.

   (`RS_SOMEIP_00008`)

   .. note:: Error Messages cannot be transmitted

   .. verify:: Error Messages shall be used to transport application error
      :id: VC_PRS_SOMEIP_00902
      
      Error Messages shall be used to transport application error.
   
.. sw_req:: PRS_SOMEIP_00903
   :id: PRS_SOMEIP_00903__COM
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS, SC_COM_SIPGW_GATEWAY
   
   If more detailed error information need to be transmitted, the payload of the Error Message (Message Type ``0x81`` \ ) shall be filled with error specific data, e.g. an exception string. Error Messages shall be sent instead of Response Messages.

   (`RS_SOMEIP_00008`)

   .. note:: Explicit Error Messages cannot be transmitted
   
   .. verify:: The payload of the Error Message
      :id: VC_PRS_SOMEIP_00903
      
      The payload of the Error Message (Message Type 0x81) shall be filled with error specific data.
   
      This can be used to handle all different application errors that might occur in the server. In addition, problems with the communication medium or intermediate components (e.g. switches) may occur, which have to be handled e.g. by means of reliable transport.

      All messages have a return code field in their header.

.. sw_req:: PRS_SOMEIP_00904
   :id: PRS_SOMEIP_00904__COM
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS, SC_COM_SIPGW_GATEWAY
   
   Only responses (Response Messages (message type ``0x80`` \ ) and Error Messages (message type 0x81)) shall use the return code field to carry a return code to the request (Message Type ``0x00`` \ ) they answer.

   (`RS_SOMEIP_00008`)
   
   .. verify:: The Return code shall be used if the message type is 0x80 or 0x81
      :id: VC_PRS_SOMEIP_00904
      
     The Return code shall be used if the message type is 0x80 or 0x81
   
.. sw_req:: PRS_SOMEIP_00905
   :id: PRS_SOMEIP_00905__COM
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS, SC_COM_SIPGW_GATEWAY
   
   All other messages than ``0x80``  and ``0x81``  shall set this field to ``0x00`` .

   (`RS_SOMEIP_00008`)
   
   .. verify:: Request messages shall set the message type to 0x00
      :id: VC_PRS_SOMEIP_00905
      
      Request messages shall set the message type to 0x00

.. sw_req:: PRS_SOMEIP_00190
   :id: PRS_SOMEIP_00190__COM
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS, SC_COM_SIPGW_GATEWAY
   
   For Request/Response methods the error message shall copy over the fields of the SOME/IP header (i.e. Message ID, Request ID, and Interface Version) but not the payload. In addition Message Type and Return Code have to be set to the appropriate values.

   (`RS_SOMEIP_00008`)

   .. verify:: In case of error message, the response shall copy over the SOME/IP header(i.e. Message ID, Request ID, and Interface Version) from the request. In addition it shall set the Message Type and Return Code accordingly.
      :id: VC_PRS_SOMEIP_00190
      
      In case of error message, the response shall copy over the SOME/IP header(i.e. Message ID, Request ID, and Interface Version) from the request. In addition it shall set the Message Type and Return Code accordingly.

.. sw_req:: PRS_SOMEIP_00201
   :id: PRS_SOMEIP_00201__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   A Data ID shall be unique within the direct members of a struct or arguments of a method.
  
   .. verify:: Data ID shall be unique at the same hierarchical level of the Struct datatype of a Struct or arguments of a method
      :id: VC_PRS_SOMEIP_00201

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member and is unique at the same level of the structure DataType

      .. note:: Please note that a Data ID does not need to be unique across different structs or methods.
      .. note:: Please note that neither the AUTOSAR Methodology nor AUTOSAR CP RTE, nor AUTOSAR AP ara::com support the definition or usage of optional method arguments at the time being.

.. sw_req:: PRS_SOMEIP_00202
   :id: PRS_SOMEIP_00202__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The length of a tag shall be two bytes.
   
   .. verify:: Verify that the length of the tag is two bytes
      :id: VC_PRS_SOMEIP_00202

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex structure member

.. sw_req:: PRS_SOMEIP_00203
   :id: PRS_SOMEIP_00203__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The lower significant part of the Data ID of the member shall be encoded in bits 7-0 of the second byte of the tag. The higher significant byte of the Data ID of the member shall be encoded in bits 3-0 of the first byte.

   .. verify:: requirement itself
      :id: VC_PRS_SOMEIP_00203

      - Configure a ServiceInterface containing elements using Structure as DataType.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
      - Ensure that TLV Data ID is configured for every structure member with a unique ID at the same level of the structure DataType.
      - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every structure member of primitive type before the payload value in the serialized data.
      - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes, followed by the length field and then the payload value, is received for every complex structure member.
      - Check if the lower significant part of the TLV Data ID of the member is encoded in bits 7-0 of the second byte of the tag. The higher significant part of the TLV Data ID of the member is encoded in bits 3-0 of the first byte.

.. sw_req:: PRS_SOMEIP_00204
   :id: PRS_SOMEIP_00204__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The tag shall consist of
   - reserved (Bit 7 of the first byte)
   - wire type (Bit 6-4 of the first byte)
   - Data ID (Bit 3-0 of the first byte and bit 7-0 of the second byte)

   .. verify:: requirement itself
      :id: VC_PRS_SOMEIP_00204

      - Configure a ServiceInterface containing elements using Structure as DataType.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
      - Ensure that TLV Data ID is configured for every structure member with a unique ID at the same level of the structure DataType.
      - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every structure member of primitive type before the payload value in the serialized data.
      - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by the length field and then the payload value, is received for every complex structure member.
      - Check if bit 7, which is reserved, is set as 0 in the first byte of the TLV Tag.
      - Check if the wire type is added in bits 6-4 of the first byte of the TLV Tag.
      - Check if the lower significant part of the Data ID of the member is encoded in bits 7-0 of the second byte of the tag. The higher significant part of the Data ID of the member is encoded in bits 3-0 of the first byte.

      Refer to the Figure `Tag Layout`_ for the layout of the tag. Bit 7 is the most significant bit of a byte, bit 0 is the least significant bit of a byte.

.. _`Tag Layout`:
.. figure:: img/SOME-IP-TLV-Tag-Layout.png


.. sw_req:: PRS_SOMEIP_00205
   :id: PRS_SOMEIP_00205__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The wire type shall determine the type of the following data of the member. The value shall be assigned as shown in table `table-3a-wire-types`_.
  
   .. verify:: Verify that the wire type in the Tag determines the type of the following data member
      :id: VC_PRS_SOMEIP_00205

      - Configure a ServiceInterface containing elements using Structure as DataType.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers to the ServiceInterface.
      - Ensure TLV Data ID is configured for every structure member with a unique id at the same level of the structure DataType.
      - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every structure member of primitive type before the payload value in the serialized data.
      - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by the length field and then the payload value is received for every complex structure member.
      - Check if the wire type is added in bits 6-4 of the first byte of the TLV Tag.
      - Check if the wire type gets encoded as 0 (8-bit), 1 (16-bit), 2 (32-bit), or 3 (64-bit) for primitive data members.
      - Check if the wire type gets encoded as 4, 5, 6, or 7 for complex data members.
      - Check if the wire type gets encoded as 4 when isDynamicLengthFieldSize is false or not configured.
      - Check if the wire type gets encoded as 5 or 6 or 7 in the serialized data when isDynamicLengthFieldSize is configured as True.
      - Check that the wire type value is set as 5 in the serialized data for complex data members when the data passed at runtime is between 0 to 255 bytes. The wire type is set as 6 when the data passed at runtime is between 256 to 65535 bytes. The wire type is set as 7 when the data passed at runtime is between 65536 to 4294967295 bytes.

.. _table-3a-wire-types:

   +---------------+------------------------------------------------------------------------------------------------------------------+
   | **Wire Type** | **Following Data**                                                                                               |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 0             | 8 Bit Data Base data type                                                                                        |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 1             | 16 Bit Data Base data type                                                                                       |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 2             | 32 Bit Data Base data type                                                                                       |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 3             | 64 Bit Data Base data type                                                                                       |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 4             | Complex Data Type: Array, Struct, String, Union with length field of static size (configured in data definition) |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 5             | Complex Data Type: Array, Struct, String, Union with length field size 1 byte (ignore static definition)         |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 6             | Complex Data Type: Array, Struct, String, Union with length field size 2 byte (ignore static definition)         |
   +---------------+------------------------------------------------------------------------------------------------------------------+
   | 7             | Complex Data Type: Array, Struct, String, Union with length field size 4 byte (ignore static definition)         |
   +---------------+------------------------------------------------------------------------------------------------------------------+

      .. note:: Wire type 4 ensures the compatibility with the current approach where the size of length fields is statically configured. This approach has the drawback that changing the size of the length field during evolution of interfaces is always incompatible. Thus, wire types 5, 6 and 7 allow to encode the size of the used length field in the transferred byte stream. A serializer may use this, if the statically configured size of the length field is not sufficient to hold the current size of the data struct.


.. sw_req:: PRS_SOMEIP_00206
   :id: PRS_SOMEIP_00206__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the wire type is set to 5, 6 or 7, the size of the length field defined in the data definition shall be ignored and the size of the length field shall be selected according to the wire type.
   
   .. verify:: When isDynamicLengthFieldSize is configured as true, the wire type is set to 5, 6 or 7 and the size of the length field defined in the data definition shall be ignored and shall be selected according to the wire type.
      :id: VC_PRS_SOMEIP_00206

      - Configure a ServiceInterface containing elements using Structure as DataType
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
      - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
      - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes is received for every struture member of primitive type before the payload value in the serialized data
      - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex structure member
      - Check if the wire type is added in the bits 6-4 of the first byte of TLV Tag	   
      - Check if wire type gets encoded as 5 or 6 or 7 in the serialized data, when isDynamicLengthFieldSize is configured as true.  
      - Check that the wiretype value is set as 5 in the serialized data for complex data member when the data passed at runtime is between 0 to 255 bytes. wiretype is set as 6 when the data passed at runtime is between 256 to 65535 bytes. wiretype is set as 7 when the data passed at runtime is between 65536 to 0 to 4294967295 bytes. 

      If a Data ID is configured for a member of a struct/argument of a method, a tag shall be inserted in the serialized byte stream.

      .. note:: Regarding the existence of Data IDs, refer to [:need:`PRS_SOMEIP_00230`] and [:need:`PRS_SOMEIP_00231`].

.. sw_req:: PRS_SOMEIP_00212
   :id: PRS_SOMEIP_00212__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the datatype of the serialized member/argument is a basic datatype (wire types 0-3) and a Data ID is configured, the tag shall be inserted directly in front of the member/argument. No length field shall be inserted into the serialized stream.
 
   .. verify:: For basic data member with a confugured TLV Data ID, the tag is inserted directly in front of the member/argument and no length field is added to the serialized stream.
     :id: VC_PRS_SOMEIP_00212

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex structure member
     - Check if the wire type is added in the bits 6-4 of the first byte of TLV Tag
     - Check if the wire type gets encoded as 0(8bit), 1(16 bit), 2(32 bit) or 3(64 bit) for primitive data members

.. sw_req:: PRS_SOMEIP_00213
   :id: PRS_SOMEIP_00213__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the datatype of the serialized member/argument is not a basic datatype (wire type 4-7) and a Data ID is configured, the tag shall be inserted in front of the length field.
   
   .. verify:: For complex data member with Data Id configured, the tag shall be inserted in front of the length field.
      :id: VC_PRS_SOMEIP_00213

   - Configure a ServiceInterface containing elements using Structure as DataType.
   - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers to the ServiceInterface.
   - Ensure that TLV Data ID is configured for every structure member with a unique ID at the same level of the structure DataType.
   - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every structure member of primitive type before the payload value in the serialized data, and no length field is added after the TLV Data ID.
   - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes, followed by a length field and then the payload value, is received for every complex structure member.
   - Check if the wire type is added in bits 6-4 of the first byte of the TLV Tag.
   - Check if the wire type is encoded as 0 (8-bit), 1 (16-bit), 2 (32-bit), or 3 (64-bit) for primitive data members.
   - Check if the wire type is encoded as 4, 5, 6, or 7 in the serialized data for complex data members.

.. sw_req:: PRS_SOMEIP_00214
   :id: PRS_SOMEIP_00214__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the datatype of the serialized member/argument is not a basic datatype and a Data ID is configured, a length field shall always be inserted in front of the member/argument.
   
   .. verify:: For complex data member with TLV Data Id configured, the length field shall always be inserted in front of member/argument.
      :id: VC_PRS_SOMEIP_00214

   - Configure a ServiceInterface containing a method.
   - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
   - Ensure that TLV Data ID is configured for every argument of the method, and the TLVDataIds are unique for every argument.
   - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every argument of primitive type.
   - Check in the serialized data if the TLV Data ID (along with wiretype) of 2 bytes, followed by the length field and then the payload value, gets appended for every argument of complex datatype.
   - Check if the wire type is added in bits 6-4 of the first byte of the TLV Tag.
   - Check if the wire type gets encoded as 0 (8-bit), 1 (16-bit), 2 (32-bit), or 3 (64-bit) for primitive data members.
   - Check if the wire type gets encoded as 4, 5, 6, or 7 in the serialized data for complex data members.

.. sw_req:: PRS_SOMEIP_00221
   :id: PRS_SOMEIP_00221__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The length field shall always contain the length up to the next tag of the struct.
  
   .. verify:: Verify that the length field contains the length up to the next tag of the Struct.
      :id: VC_PRS_SOMEIP_00221

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex structure member
     - Check that the length field shall always contain the length up to the next tag of the struct for complex data members.

.. sw_req:: PRS_SOMEIP_00208
   :id: PRS_SOMEIP_00208__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type struct, there shall be exactly one length field. The length field is added according to requirements [:need:`PRS_SOMEIP_00079`] and [:need:`PRS_SOMEIP_00370`].
   
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type struct
      :id: VC_PRS_SOMEIP_00208

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField is configured with value greater than zero
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type struct
     - Check that the length field shall always contain the length up to the next tag of the struct.

.. sw_req:: PRS_SOMEIP_00225
   :id: PRS_SOMEIP_00225__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type dynamic length string, there shall be exactly one length field. The length field is added according to requirements [:need:`PRS_SOMEIP_00089`], [:need:`PRS_SOMEIP_00090`], [:need:`PRS_SOMEIP_00093`], [:need:`PRS_SOMEIP_00094`] and [:need:`PRS_SOMEIP_00095`].
   
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type dynamic length string
      :id: VC_PRS_SOMEIP_00225

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField and sizeOfStringLengthField is configured with value greater than zero
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type dynamic length string
     - Check that the length field shall always contain the length up to the next tag of the struct.

.. sw_req:: PRS_SOMEIP_00224
   :id: PRS_SOMEIP_00224__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type fixed length string, there shall be exactly one length field corresponding to dynamic length strings.
   
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type fixed length string
      :id: VC_PRS_SOMEIP_00224

      - Configure a ServiceInterface containing elements using Structure as DataType
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
      - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
      - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField and sizeOfStringLengthField is configured with value greater than zero
      - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
      - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type fixed length string
      - Check that the length field shall always contain the length up to the next tag of the struct.

      .. note:: When serialized without tag, fixed length strings do not have a length field. For the serialization with tag, a length field is also required for fixed length strings in the same way as for dynamic length strings.

.. sw_req:: PRS_SOMEIP_00227
   :id: PRS_SOMEIP_00227__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type dynamic length array, there shall be exactly one length field. The length field is added according to requirements [:need:`PRS_SOMEIP_00376`], [:need:`PRS_SOMEIP_00107`], [:need:`PRS_SOMEIP_00377`] with a size of 8, 16 or 32 bit.
  
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type dynamic length array
      :id: VC_PRS_SOMEIP_00227

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField and sizeOfArrayLengthField is configured with value greater than zero
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type dynamic length array
     - Check that the length field shall always contain the length up to the next tag of the struct.

.. sw_req:: PRS_SOMEIP_00226
   :id: PRS_SOMEIP_00226__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type fixed length array, there shall be exactly one length field corresponding to dynamic length arrays.
   
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type fixed length array
      :id: VC_PRS_SOMEIP_00226

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField and sizeOfArrayLengthField is configured with value greater than zero
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type fixed length array
     - Check that the length field shall always contain the length up to the next tag of the struct.

.. sw_req:: PRS_SOMEIP_00228
   :id: PRS_SOMEIP_00228__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type union, there shall be exactly one length field. The length field is added according to requirements [:need:`PRS_SOMEIP_00119`], [:need:`PRS_SOMEIP_00121`] with a size of 8,16 or 32 bit.
   
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type union and the length field shall cover the size of the type field, data and padding bytes
      :id: VC_PRS_SOMEIP_00228

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfUnionLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField and sizeOfUnionLengthField is configured with value greater than zero
     - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
     - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type union
     - Check that the length field shall always contain the length up to the next tag of the struct.

.. sw_req:: PRS_SOMEIP_00229
   :id: PRS_SOMEIP_00229__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the member itself is of type union, the length field shall cover the size of the type field, data and padding bytes.
   
   .. verify:: For serialization with Tag, always length field is added before the payload value for every complex data member of type union and the length field shall cover the size of the type field, data and padding bytes
      :id: VC_PRS_SOMEIP_00229

      - Configure a ServiceInterface containing elements using Structure as DataType
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
      - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
      - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) and ensure that the sizeOfStructLengthField and sizeOfArrayLengthField is configured with value greater than zero 
      - Check in the serialized data, if the TLV Data ID (along with wiretype) of 2 bytes gets appended for every struture member of primitive type before the payload value in the serialized data and no length field is added after TLV Data ID.
      - Check in the serialized data if TLV Data ID (along with wiretype) of 2 bytes, followed by length field and then the payload value is received for every complex data member of type union
      - Check that the length field shall always cover the size of the type field, data and padding bytes up to the next tag of the struct.

      .. note:: For the serialization without tags, the length field of unions does not cover the type field (see [:need:`PRS_SOMEIP_00126`]). For the serialization with tags, it is required that the complete content of the serialized union is covered by the length field.

.. sw_req:: PRS_SOMEIP_00210
   :id: PRS_SOMEIP_00210
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False

   A member of a non-extensible (standard) struct which is of type extensible struct, shall be serialized according to the requirements for extensible structs.

   .. verify:: <VC Head>
      :id: VC_PRS_SOMEIP_00210

      <Verification criteria text>

.. sw_req:: PRS_SOMEIP_00211
   :id: PRS_SOMEIP_00211
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   A member of an extensible struct which is of type non-extensible (standard) struct, shall be serialized according to the requirements for standard structs.

   .. verify:: <VC Head>
      :id: VC_PRS_SOMEIP_00211

      <Verification criteria text>

.. sw_req:: PRS_SOMEIP_00222
   :id: PRS_SOMEIP_00222
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The alignment of variable length data according to [:need:`PRS_SOMEIP_00611`] shall always be 8 bit.

   .. verify:: <VC Head>
      :id: VC_PRS_SOMEIP_00222

      <Verification criteria text>

**Rationale:**
When alignment greater 8 bits is used, the serializer may add padding bytes after variable length data. The padding bytes are not covered by the length field. If the receiver does not know the Data ID of the member, it also does not know that it is variable length data and that there might be padding bytes.

.. sw_req:: PRS_SOMEIP_00241
   :id: PRS_SOMEIP_00241__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The size of the length field for arrays, structs, unions and string shall be greater than 0 in the configuration
   
   .. verify:: For TLV enabled Structs with isDynamicLengthFieldSize set to false, the size of the length fields is taken from the configuration and must be greater than zero.
      :id: VC_PRS_SOMEIP_00241

      - Configure a ServiceInterface containing elements that use Structure as DataType.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
      - Ensure that TLV Data ID is configured for every structure member with a unique ID at the same level of the structure DataType.
      - Configure ApSomeipTransformationProps with isDynamicLengthFieldSize set to False.
      - Ensure that sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, and sizeOfUnionLengthField are configured based on the data type of the members, with a value greater than zero.
      - Verify that when the wiretype received is 4, the length field is determined based on the configured size of the length field (sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, sizeOfUnionLengthField), and the length field value is read correctly.

**Rationale:**
The TLV serialization requires the usage of length fields. When wire type 4 is used, the length field size must be statically configured. When wire types 5-7 (dynamic length field size) are used, the static configuration of the length field size must also be present since not all length fields are preceded by a tag, e.g. structs contained in an array or the top-level struct contained in a SOME/IP event. Not using length fields here would result in ambiguities.

.. sw_req:: PRS_SOMEIP_00242
   :id: PRS_SOMEIP_00242__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The configured size of the length field for arrays, structs, unions and strings shall be identical.
   
   .. verify:: The deserializer of wire type 4 determines the size of the length field based on the configured size of the length field for arrays, structs, unions, and strings, and hence they should be identical.
      :id: VC_PRS_SOMEIP_00242

     - Configure a ServiceInterface containing elements using Structure as DataType.
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
     - Ensure that TLV Data ID is configured for every structure member with a unique ID at the same level of the structure DataType.
     - Configure ApSomeipTransformationProps with isDynamicLengthFieldSize set to True.
     - Check that when the wiretype received is 4, the length field shall be determined based on the configured size of the length field (sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, sizeOfUnionLengthField), and the length field value is read correctly.
     - Check if an unknown TLV ID is received from the bus, the deserializer shall skip the unknown data member based on the value passed in the length field for complex data members.

**Rationale:**
In case of an unknown member or argument, the deserializer cannot determine the actual datatype of the member/argument when wire type 4 is used.

.. sw_req:: PRS_SOMEIP_00243
   :id: PRS_SOMEIP_00243__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The size of the length field shall be configured for the top-level struct or method request/response. All arrays, unions, structs and strings used within a struct or all arguments within a method shall inherit the size of the length field from the top-level definition.
   
   .. verify:: The deserializer for wire type 4 uses the size of the length field based on the configured size of the length field for arrays, structs, unions, and strings at the top-level struct.
      :id: VC_PRS_SOMEIP_00243

      - Configure a ServiceInterface containing a method.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
      - Ensure that TLV Data ID is configured for every argument of the method, and the TLVDataIds are unique for every argument.
      - Check that when the wiretype received is 4, the length field shall be determined based on the configured size of the length field (sizeOfArrayLengthField, sizeOfStringLengthField, sizeOfStructLengthField, sizeOfUnionLengthField) at the top-level struct, and the length field value is read correctly.
      - Check if an unknown TLV id is received from the bus, the deserializer shall skip the unknown argument based on the value passed in the length field for complex arguments.

**Rationale:**
In case of an unknown member or argument, the deserializer needs to know the size of the length field when wire type 4 is used. The easiest way is that the size of the length field is then only defined at the top-level element.

.. sw_req:: PRS_SOMEIP_00216
   :id: PRS_SOMEIP_00216__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The serializer shall not include optional members/arguments in the serialized byte stream if they are marked as not available.
   
   .. verify::  The serializer shall exclude optional members/arguments in the serialized byte stream when marked as not available
      :id: VC_PRS_SOMEIP_00216

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) 
     - Ensure that the parameter sizeOfStructLengthField and sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is configured with value greater than zero
     - Configure one of the data members as optional in the structure
     - Check in the serialized data, if the optional member is marked as not available, then the corresponding Tag and the payload data is also not sent

.. sw_req:: PRS_SOMEIP_00223
   :id: PRS_SOMEIP_00223__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   The deserializer shall ignore optional members/arguments which are not available in the serialized byte stream.
  
   .. verify:: The deserializer shall ignore optional members/arguments which are not available in the serialized byte stream.
      :id: VC_PRS_SOMEIP_00223

     - Configure a ServiceInterface containing elements using Structure as DataType
     - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping which refers the ServiceInterface
     - Ensure TLV Data ID is configured for every structure member with unique id at the same level of the structure DataType
     - Configure ApSomeipTransformationProps with sizeOfStructLengthField and sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping)      
     - Configure one of the data member as optional in the structure data type
     - Ensure that the deserializer shall ignore the optional data member which is not available on the serialized byte stream

.. sw_req:: PRS_SOMEIP_00217
   :id: PRS_SOMEIP_00217__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the deserializer reads an unknown Data ID (i.e. not contained in its data definition), it shall skip the unknown member/argument by using the information of the wire type and length field.
  
   .. verify:: Deserializer shall skip unknown data members
      :id: VC_PRS_SOMEIP_00217

      - Configure a ServiceInterface containing an event using a Structure as DataType and a method.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
      - Ensure that TLV Data ID is configured for every argument of the method, and the TLVDataIds are unique for every argument. Also, ensure that TLV Data ID is configured for every Struct member of the event and is unique at the same level of the Struct.
      - Verify that when the deserializer receives an unknown Tag for a Struct, it shall skip the corresponding data member by reading the value of the length field and wire type.
      - Verify that when the deserializer receives an unknown Tag for an argument, it shall skip the corresponding argument by reading the value of the length field and wire type.

.. sw_req:: PRS_SOMEIP_00218
   :id: PRS_SOMEIP_00218__COM
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the deserializer cannot find a required (i.e. non-optional) member/argument defined in its data definition in the serialized byte stream, the deserialization shall be aborted and the message shall be treated as malformed.
   
   .. verify:: If a non-optional and required data member is not received by the deserializer, the deserialization shall be aborted, and the message shall be treated as malformed.
      :id: VC_PRS_SOMEIP_00218

      - Configure a ServiceInterface containing an event using a Structure as DataType and a method.
      - Configure TlvDataIdDefinition in TransformationPropsToServiceInterfaceElementMapping, which refers to the ServiceInterface.
      - Check that when the deserializer does not receive a known data member (with a tag) or an unknown argument, the deserialization is aborted with a malformed message.

.. sw_req:: PRS_SOMEIP_00220
   :id: PRS_SOMEIP_00220__COM
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_COM_GEN_SERIALIZERS

   If the serialization with tags will be introduced for an existing service interface where tags have not been used, the major interface version shall be incremented and used to indicate this.
   
   .. verify:: The major interface version shall be incremented to indicate if the serialization with tags will be introduced for an existing service interface where tags have not been used
      :id: VC_PRS_SOMEIP_00220

      .. note:: The receiver only handles received messages that match all configured values of Message ID, Protocol Version, Interface Version and Message-Type (see [:need:`PRS_SOMEIP_00195`]).


**Examples for serializing structures with tags**

.. _`Example 01 for serializing structures with tags`:
.. figure:: img/SOME-IP-Serializing-Structures-With-Tags_Ex1.png

.. _`Example 02 for serializing structures with tags`:
.. figure:: img/SOME-IP-Serializing-Structures-With-Tags_Ex2.png

.. _`Example 03 for serializing structures with tags`:
.. figure:: img/SOME-IP-Serializing-Structures-With-Tags_Ex3.png

.. note::
   In the examples Figure `Example 01 for serializing structures with tags`_, Figure `Example 02 for serializing structures with tags`_ and Figure `Example 03 for serializing structures with tags`_ the top-level struct has a length field because it is assumed that the size of the length field is statically configured. According to [:need:`PRS_SOMEIP_00243`], the size of length field is configured for the top-level struct and is passed on to the sub elements. Thus, the top-level struct itself has a length field due to [:need:`PRS_SOMEIP_00925`] and [:need:`PRS_SOMEIP_00926`].
   When the size of the length field is not statically configured (i.e. using wire types 5-7), the top-level struct would not have a length field.

**Example for serialization of arguments with tags**

.. _`Example for serializing arguments with tags`:
.. figure:: img/SOME-IP-Serializing-Arguments-With-Tags.png

.. note::
   In the example Figure `Example for serializing arguments with tags`_ there is no additional length field between the end of the SOME/IP header and the first tag. This would be redundant to the message length field in the SOME/IP header.
