##############################################
Delegated requirements from other documents
##############################################

'PRS_SOMEIPSD_00155' -> Not existing, remove from our sources!

.. sw_req:: PRS_SOMEIPSD_00158
   :id: PRS_SOMEIPSD_00158
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   
   The Session-ID (SOME/IP header) shall start with 1 and be 1 even after wrapping.

   (`RS_SOMEIPSD_00001`_)
   
   .. verify:: Session-ID (SOME/IP header) starts with 1
      :id: VC_PRS_SOMEIPSD_00158
      
      The Session-ID (SOME/IP header) starts with 1 even after wrapping.

.. sw_req:: PRS_SOMEIPSD_00159
   :id: PRS_SOMEIPSD_00159
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   
   The Session-ID (SOME/IP header) shall not be set to 0.

   (`RS_SOMEIPSD_00001`_)
   
   .. verify:: Session-ID (SOME/IP header) is not set to 0
      :id: VC_PRS_SOMEIPSD_00159
      
      The Session-ID (SOME/IP header) is not set to 0.

.. sw_req:: PRS_SOMEIP_00065
   :id: PRS_SOMEIP_00065
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The following basic datatypes as shown in Table `table_3a_suppDataTypes`_ shall be supported:

   (`RS_SOMEIP_00030`_, `RS_SOMEIP_00031`_, `RS_SOMEIP_00032`_)
   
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
   :id: PRS_SOMEIP_00077
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The SOME/IP implementation shall not automatically insert dummy/padding data.

   (`RS_SOMEIP_00033`_)
   
   .. verify:: Serialized struct doesn't contain dummy/padding data automatically inserted
      :id: VC_PRS_SOMEIP_00077
      
      Check that the serialized struct doesn't contain dummy/padding data automatically inserted

.. sw_req:: PRS_SOMEIP_00079
   :id: PRS_SOMEIP_00079
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   An optional length field of 8, 16 or 32 Bit may be inserted in front of the Struct depending on the configuration.

   (`RS_SOMEIP_00033`_, `RS_SOMEIP_00040`_)
   
   .. verify:: Check if the struct length field is inserted
      :id: VC_PRS_SOMEIP_00079
      
      Check if the struct length field is inserted
      SOME/IP event message of struct datatype are sent correctly

.. sw_req:: PRS_SOMEIP_00089
   :id: PRS_SOMEIP_00089
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   Strings with dynamic length shall start with a length field. The length is measured in Bytes.

   (`RS_SOMEIP_00039`_)
   
   .. verify:: Check if the value of LengthField of String type is inserted at serialization
      :id: VC_PRS_SOMEIP_00089
      
      Check if the value of LengthField of String type is inserted at serialization

.. sw_req:: PRS_SOMEIP_00090
   :id: PRS_SOMEIP_00090
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The length field is placed before the BOM, and the BOM is included in the length.

   (`RS_SOMEIP_00039`_)
   
   .. verify:: Check if the value of LengthField of String type is placed before BOM and included in LengthField
      :id: VC_PRS_SOMEIP_00090
      
      Check if the value of LengthField of String type is placed before BOM and included in LengthField

.. sw_req:: PRS_SOMEIP_00091
   :id: PRS_SOMEIP_00091
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   String are terminated with a "\0".

   (`RS_SOMEIP_00039`_)
   
   .. verify:: String is terminated with "\0"
      :id: VC_PRS_SOMEIP_00091
      
      String is terminated with "\0"
   
**Note:**

The maximum number of bytes of the string (including termination with "\0") shall also be derived from the data type definition.

.. sw_req:: PRS_SOMEIP_00093
   :id: PRS_SOMEIP_00093
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   Dynamic length strings shall have a length field of 8, 16 or 32 Bits. This shall be determined by configuration.

   (`RS_SOMEIP_00039`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_PRS_SOMEIP_00093
      
      Configure a ServiceInterface containing an element using a String as DataType
      Consider S1 the size of the string
      Configure the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. sw_req:: PRS_SOMEIP_00094
   :id: PRS_SOMEIP_00094
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   If not configured the length of the length field that is added in front of the string is 32 Bits (default length of length field).

   (`RS_SOMEIP_00039`_, `RS_SOMEIP_00040`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a String as DataType
      :id: VC_PRS_SOMEIP_00094
      
      Configure a ServiceInterface containing an element using a String as DataType
      Consider S1 the size of the string
      Ensure that the parameter sizeOfStringLengthField (in TransformationPropsToServiceInterfaceElementMapping) is not configured
      Ensure that the parameter sizeOfStringLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if the first 4-Bytes of the serialized data contains the value of S1 (check the packet)
   
.. sw_req:: PRS_SOMEIP_00095
   :id: PRS_SOMEIP_00095
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The length of the Strings length field is not considered in the value of the length field; i.e. the length field does not count itself.

   (`RS_SOMEIP_00039`_)
   
   .. verify:: Check if that the length of the Length Field of the string does not include the length of the Length Field itself
      :id: VC_PRS_SOMEIP_00095
      
      Check if that the length of the Length Field of the string does not include the length of the Length Field itself

.. sw_req:: PRS_SOMEIP_00099
   :id: PRS_SOMEIP_00099
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The one-dimensional arrays with fixed length "n" shall carry exactly "n" elements of the same type. An optional length field may preceed the first element (see [:need:`PRS_SOMEIP_00944`].

   (`RS_SOMEIP_00035`_, `RS_SOMEIP_00036`_)
   
   .. verify:: Check if one-dimensional Array type Length Field is inserted
      :id: VC_PRS_SOMEIP_00099
      
      Check if one-dimensional Array type Length Field is inserted
      Check the serialized one-dimensional Array are sent correctly

.. sw_req:: PRS_SOMEIP_00101
   :id: PRS_SOMEIP_00101
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The serialization of multidimensional arrays follows the in-memory layout of multidimensional arrays in the programming language (row-major order).

   (`RS_SOMEIP_00028`_, `RS_SOMEIP_00035`_, `RS_SOMEIP_00036`_)
   
   .. verify:: Check if multi-dimensional Array is serialized correctly
      :id: VC_PRS_SOMEIP_00101
      
      Create an object of type multi-dimensional Array and serialize it
      Check in the serialized data if the Length Field of the multi-dimensional Array is inserted
      Check that the elements of the multi-dimensional Array are serialized correctly.

   
**Note:** If a length field is defined for a specific multidimensional fixed-length array, then this array is represented on the bus as a composite of a length field and n collections consisting each of a length field and m elements of the same data type.

The layout of [:need:`PRS_SOMEIP_00101`] is shown in Figure `Multidimensional array (fixed length)`_.

.. _`Multidimensional array (fixed length)`:

.. figure:: img/SOME-IP-Serial-Array-static-2dim.png
   
   Multidimensional array (fixed length)

.. sw_req:: PRS_SOMEIP_00107
   :id: PRS_SOMEIP_00107
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The length field shall have a length of 0, 8, 16 or 32 Bits. This shall be determined by configuration.

   (`RS_SOMEIP_00037`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a Vector as DataType
      :id: VC_PRS_SOMEIP_00107
      
      Configure a ServiceInterface containing an element using a Vector as DataType
      Consider S1 the size of the vector
      Configure the parameter sizeOfArrayLengthField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      Ensure that the parameter sizeOfArrayLengthField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if the first X-Bytes of the serialized data contains the value of S1 (check the packet)

.. sw_req:: PRS_SOMEIP_00118
   :id: PRS_SOMEIP_00118
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   A union shall be used to transport data with alternative data types over the network.

   (`RS_SOMEIP_00034`_)
   
   .. verify:: Check if integer type and string type can be sent as Variant type
      :id: VC_PRS_SOMEIP_00118
      
      Check if integer type and string type can be sent as Variant type

.. sw_req:: PRS_SOMEIP_00127
   :id: PRS_SOMEIP_00127
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The length of the type field shall be defined by configuration and shall be 32, 16, or 8 bits.

   (`RS_SOMEIP_00034`_)
   
   .. verify:: Configure a ServiceInterface containing elements using a Variant as DataType
      :id: VC_PRS_SOMEIP_00127
      
      Configure a ServiceInterface containing elements using a Variant as DataType
      Configure the parameter sizeOfUnionTypeSelectorField (in TransformationPropsToServiceInterfaceElementMapping) with a value X greater than 0
      Ensure that the parameter sizeOfUnionTypeSelectorField (in SomeipDataPrototypeTransformationProps) is not configured
      Check if length of type field of the serialized data is equal to the value of X (check the packet)

.. sw_req:: PRS_SOMEIP_00129
   :id: PRS_SOMEIP_00129
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The type field shall specify the data type of the data.

   (`RS_SOMEIP_00034`_)
   
   .. verify:: Check that Type Field of Variant specifies the type of data
      :id: VC_PRS_SOMEIP_00129
      
      Check that Type Field of Variant specifies the type of data

.. sw_req:: PRS_SOMEIP_00183
   :id: PRS_SOMEIP_00183
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   
   The notifier shall send an event message that transports the value of a field on change and follows the rules for events.

   (`RS_SOMEIP_00005`_, `RS_SOMEIP_00009`_)

   .. verify:: The notifier shall send an event message on value change.
      :id: VC_PRS_SOMEIP_00183
      
      After a value update, the notifier's data read at the subscriber's end, is the same data transmitted from the publisher.

.. sw_req:: PRS_SOMEIP_00300
   :id: PRS_SOMEIP_00300
   :status: new/changed
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   :safety_level: QM
   
   Bitfields shall be transported as unsigned datatypes uint8/uint16/uint32.

   .. note:: Autosar Bitfields according to the (Classic-)Autosar SoftwareComponent Template are not supported. The Specification of Language Binding for modeled AP data types does not describe the support of these Bitfields. Currently just C++ Bit-fields with a limit of max. 64 fields are supported.

   (`RS_SOMEIP_00033`_, `RS_SOMEIP_00030`_)
   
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

   (`RS_SOMEIP_00026`_)
   
   .. verify:: Configuration controls byte order of payload
      :id: VC_PRS_SOMEIP_00369
      
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteFirst, the data chunk's most significant byte is located at the lowest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to mostSignificantByteLast, the data chunk's most significant byte is located at the highest memory address.
      In case ApSomeipTransformationProps.byteOrder is set to opaque, the default configuration of the machine is applied.
      In case ApSomeipTransformationProps.byteOrder is undefined, the data chunk's most significant byte is located at the lowest memory address.

.. sw_req:: PRS_SOMEIP_00370
   :id: PRS_SOMEIP_00370
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The length field of the struct shall describe the number of bytes this struct occupies for SOME/IP transport.

   (`RS_SOMEIP_00033`_, `RS_SOMEIP_00040`_)
   
   .. verify:: Check if the Struct type size is set to Length Field
      :id: VC_PRS_SOMEIP_00370
      
      Check if the Struct type size is set to Length Field
      SOME/IP event message of struct datatype are sent correctly

.. sw_req:: PRS_SOMEIP_00375
   :id: PRS_SOMEIP_00375
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The layout of arrays with dynamic length shall be based on the layout of fixed length arrays.

   (`RS_SOMEIP_00037`_)
   
   .. verify:: Configure a ServiceInterface containing an element using a Vector as DataType
      :id: VC_PRS_SOMEIP_00375
      
      Configure a ServiceInterface containing an element using a Vector as DataType
      Check if the layout of serialized data is the same for Vector and Array (check the packet)
   
.. sw_req:: PRS_SOMEIP_00376
   :id: PRS_SOMEIP_00376
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   An optional length field at the beginning of an array should be used to specify the length of the array in Bytes.

   (`RS_SOMEIP_00037`_)
   
   .. verify:: Check if the value of Length Field of Vector type is inserted in the head of array
      :id: VC_PRS_SOMEIP_00376
      
      Check if the value of Length Field of Vector type is inserted in the head of array

.. sw_req:: PRS_SOMEIP_00377
   :id: PRS_SOMEIP_00377
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   The length does not include the size of the length field.

   (`RS_SOMEIP_00037`_)
   
   .. verify:: Check if that the Length Field of Vector type does not include the size of the Length Field
      :id: VC_PRS_SOMEIP_00377
      
      Check if that the Length Field of Vector type does not include the size of the Length Field

.. sw_req:: PRS_SOMEIP_00521
   :id: PRS_SOMEIP_00521
   :status: verified
   :satisfied_by: BP_DEP_ARA_SOMEIP, SC_COM_BINDING
   :safety_level: QM
   
   When the Session ID reaches 0xFFFF, it shall wrap around and start again with ``0x01`` 

   (`RS_SOMEIP_00012`_, `RS_SOMEIP_00027`_)

   .. note:: Session Handling for events is handled by COM
   
   .. verify:: Session ID is incremented correctly
      :id: VC_PRS_SOMEIP_00521

      Session ID wraps around to 0x01 when it reaches 0xFFFF.

.. sw_req:: PRS_SOMEIP_00705
   :id: PRS_SOMEIP_00705
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   Enumerations are not considered in SOME/IP. Enumerations shall be transmitted as unsigned integer datatypes.

   (`RS_SOMEIP_00030`_, `RS_SOMEIP_00033`_)
   
   .. verify:: Check if that the enum is sent as same as the primitive type
      :id: VC_PRS_SOMEIP_00705
      
      Check if that the enum is sent as same as the primitive type

.. sw_req:: PRS_SOMEIP_00730
   :id: PRS_SOMEIP_00730
   :status: verified
   :safety_level: QM
   :satisfied_by: BP_DEP_ARA_SOMEIP
   
   Since UDP-based SOME/IP messages are limited to 1400 bytes payload, the maximum length of a segment that is correctly aligned is 1392 bytes.

   (`RS_SOMEIP_00010`_, `RS_SOMEIP_00029`_, `RS_SOMEIP_00051`_)
   
   .. verify:: SOME/IP-TP segment payload size does not exceed the maximum length
      :id: VC_PRS_SOMEIP_00730
   
      SOME/IP-TP segment payload size does not exceed the maximum length as specified in this requirement.

.. sw_req:: PRS_SOMEIP_00900
   :id: PRS_SOMEIP_00900
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   
   If the length is less than the sum of the lengths of all struct members and no substitution for the missing data can be provided locally by the receiver, the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00033`_)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00900
      
      Check if correct message of Struct type is received.
      Next, check if malformed message of Struct type which has Length Field less than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00914
   :id: PRS_SOMEIP_00914
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   
   If the length of a string with variable length is greater than expected (expectation shall be based on the data type definition), the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00039`_)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00914
      
      Check if correct message of String type is received.
      Next, check if malformed message of String type which has Length Field greater than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00915
   :id: PRS_SOMEIP_00915
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   If the length of a union is greater than expected (expectation shall be based on the data type definition) only the bytes specified in the data type shall be interpreted and the other bytes shall be skipped based on the length field.

   (`RS_SOMEIP_00034`_)
   
   .. verify:: Check that the only interpreting the expected data
      :id: VC_PRS_SOMEIP_00915
      
      Check that the only interpreting the expected data

.. sw_req:: PRS_SOMEIP_00916
   :id: PRS_SOMEIP_00916
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   
   If the length of a union is less than expected (expectation shall be based on the data type definition) it shall depend on the inner data type whether valid data can be deserialized or the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00034`_)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00916
      
      Check if correct message of Variant type is received.
      Next, check if malformed message of Variant type which has Length Field less than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00917
   :id: PRS_SOMEIP_00917
   :status: new/changed
   :safety_level: QM
   
   If the length of a fixed length array is greater than expected (expectation shall be based on the data type definition) only the elements specified in the data type shall be interpreted and the other bytes shall be skipped based on the length field.

   (`RS_SOMEIP_00036`_)

   .. note:: In the current implementation de-serialization error occurs when the length of a fixed length array is greater than expected
   
   .. verify:: <VC Head>
      :id: VC_PRS_SOMEIP_00917
      
      <Verification criteria text>

.. sw_req:: PRS_SOMEIP_00918
   :id: PRS_SOMEIP_00918
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   
   If the length of a fixed length array is less than expected (expectation shall be based on the data type definition) and no substitution for the missing data can be provided locally by the receiver, the deserialization shall be aborted and the message shall be treated as malformed.

   (`RS_SOMEIP_00036`_)
   
   .. verify:: Received malformed messages are discarded
      :id: VC_PRS_SOMEIP_00918
      
      Check if correct message of Array type is received.
      Next, check if malformed message of Array type which has Length Field less than received data size is discarded.

.. sw_req:: PRS_SOMEIP_00920
   :id: PRS_SOMEIP_00920
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, BP_DEP_ARA_SOMEIP
   
   For the SOME/IP request message the client has to do the following for payload and header:

   - Construct the payload
   - Set the Message ID based on the method the client wants to call
   - Set the Length field to 8 bytes (for the part of the SOME/IP header after the length field) + length of the serialized payload
   - Optionally set the Request ID to a unique number (shall be unique for client only)
   - Set the Protocol Version according [:need:`PRS_SOMEIP_00052`]
   - Set the Interface Version according to the interface definition
   - Set the Message Type to ``REQUEST``  (i.e. ``0x00`` \ )
   - Set the Return Code to ``0x00`` 

   (`RS_SOMEIP_00007`_)

   .. verify:: SOME/IP request message payload and header is correct
      :id: VC_PRS_SOMEIP_00920
      
      SOME/IP request message payload and header is correct as specified in this requirement.
   
.. sw_req:: PRS_SOMEIP_00921
   :id: PRS_SOMEIP_00921
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERVICE_IF, SC_COM_GEN_SERIALIZERS
   
   To construct the payload of a request message, all input or inout arguments of the method shall be serialized according to the order of the arguments within the signature of the method.

   (`RS_SOMEIP_00028`_, `RS_SOMEIP_00007`_)
   
   .. note:: Status is changed to accepted because inout arguments are not implemented.

   .. verify:: The payload of a request message
      :id: VC_PRS_SOMEIP_00921
      
      Arguments of the method shall be serialized according to the order of the arguments.

.. sw_req:: PRS_SOMEIP_00923
   :id: PRS_SOMEIP_00923
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERVICE_IF, SC_COM_GEN_SERIALIZERS
   
   To construct the payload of a response message, all output or inout arguments of the method shall be serialized according to the order of the arguments within the signature of the method.

   (`RS_SOMEIP_00028`_, `RS_SOMEIP_00007`_)
   
   .. note:: Status is changed to accepted because inout arguments are not implemented.
   
   .. verify:: The payload of a response message
      :id: VC_PRS_SOMEIP_00923
      
      Arguments of the method shall be serialized according to the order of the arguments.

.. sw_req:: PRS_SOMEIP_00925
   :id: PRS_SOMEIP_00925
   :status: verified
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   For the SOME/IP notification message the server has to do the following for payload and header:

   - Construct the payload
   - Set the Message ID based on the event the server wants to send
   - Set the Length field to 8 bytes (for the part of the SOME/IP header after the length field) + length of the serialized payload
   - Set the Client ID to ``0x00`` . Set the Session ID according to [:need:`PRS_SOMEIP_00932`], [:need:`PRS_SOMEIP_00933`], and [:need:`PRS_SOMEIP_00521`]. In case of active Session Handling the Session ID shall be incremented upon each transmission.
   - Set the Protocol Version according [:need:`PRS_SOMEIP_00052`]
   - Set the Interface Version according to the interface definition
   - Set the Message Type to ``NOTIFICATION``  (i.e. ``0x02`` \ )
   - Set the Return Code to ``0x00`` 

   (`RS_SOMEIP_00004`_)
   
   .. verify:: SOME/IP notification message payload and header is correct
      :id: VC_PRS_SOMEIP_00925
      
      SOME/IP notification message payload and header is correct as specified in this requirement.
   
.. sw_req:: PRS_SOMEIP_00926
   :id: PRS_SOMEIP_00926
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   
   The payload of the notification message shall consist of the serialized data of the event.

   (`RS_SOMEIP_00004`_)
   
   .. verify:: requirement itself
      :id: VC_PRS_SOMEIP_00926
      
      requirement itself

.. sw_req:: PRS_SOMEIP_00932
   :id: PRS_SOMEIP_00932
   :status: verified
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   In case Session Handling is not active, the Session ID shall be set to ``0x00`` .

   (`RS_SOMEIP_00027`_)
   
   .. note:: Session Handling for events is handled by COM

   .. verify:: Session ID is correct when Session Handling is not active
      :id: VC_PRS_SOMEIP_00932

      Session ID is set to 0 when Session Handling is not active.
   
.. sw_req:: PRS_SOMEIP_00933
   :id: PRS_SOMEIP_00933
   :status: verified
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   In case Session Handling is active, the Session ID shall be set to a value within the range ``[0x1, 0xFFFF]`` .

   (`RS_SOMEIP_00027`_)
   
   .. note:: Session Handling for events is handled by COM

   .. verify:: Session ID is correct when Session Handling is active
      :id: VC_PRS_SOMEIP_00933

      Session ID is set to a value between 0x1 and 0xFFFF when Session Handling is active.
   
.. sw_req:: PRS_SOMEIP_00934
   :id: PRS_SOMEIP_00934
   :status: verified
   :satisfied_by: BP_DEP_ARA_SOMEIP
   :safety_level: QM
   
   In case Session Handling is active, the Session ID shall be incremented according to the respective use case (detailed information about dedicated use cases is contained in separate specification items (e.g., [:need:`PRS_SOMEIP_00533`]).

   (`RS_SOMEIP_00027`_)
   
   .. note:: Session Handling for events is handled by COM

   .. verify:: Session ID is incremented correctly when Session Handling is active
      :id: VC_PRS_SOMEIP_00934

      Session ID is incremented correctly as specified in PRS_SOMEIP_00533 and PRS_SOMEIP_00521.

.. sw_req:: PRS_SOMEIP_00938
   :id: PRS_SOMEIP_00938
   :status: accepted
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING
   
   The rules in Table `table_3a_payloadCompatibility`_ shall define the compatibility of changes of the payload format. For complex data types the rules shall be applied recursively. ``X``  denotes a compatible change, an empty cell denotes an incompatible change.

   (`RS_SOMEIP_00003`_)
   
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
   | - to a smaller one (e.g. uint16 to uint8                                                                                     |                           |             |                        |             |              |             |                                   |             |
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
   :id: PRS_SOMEIP_00944
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_GEN_SERIALIZERS
   
   Arrays with fixed length may start with an optional length field.

   (`RS_SOMEIP_00036`_)
   
   .. verify:: Check if the value of Length Field of Array type is inserted in the head of array
      :id: VC_PRS_SOMEIP_00944
      
      Check if the value of Length Field of Array type is inserted in the head of array

.. sw_req:: PRS_SOMEIP_00948
   :id: PRS_SOMEIP_00948
   :status: verified
   :safety_level: QM
   :satisfied_by: SC_COM_BINDING, SC_COM_GEN_SERIALIZERS
   
   UTF-8 strings shall be zero terminated with a "\0" character. This means they shall end with a 0x00 Byte.
   
   (`RS_SOMEIP_00038`_)
   
   .. verify:: Check if UTF-8 strings are terminated with a "\0" character
      :id: VC_PRS_SOMEIP_00948
      
      Check if UTF-8 strings are terminated with a "\0" character
