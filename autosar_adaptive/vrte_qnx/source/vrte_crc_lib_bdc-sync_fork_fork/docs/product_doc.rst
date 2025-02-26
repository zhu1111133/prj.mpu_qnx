#############################
Product Documentation CRC-Lib
#############################

*************
Introduction
*************

The purpose of the CRC-Lib is to provide synchronous services for cyclic redundancy checks.
Cyclic redundancy checks are error-detecting code commonly used for the detection of accidental changes to raw data.
The basis of the check value is the remainder of a polynomial division in the GF(2) finite field,
where the raw data stream is the dividend and the CRC polynomial is the divisor.
This principle is enhanced by manipulations of the input data stream and manipulation of the result
after the last step of the polynomial division.

The CRC library contains the following routines for CRC calculation:

- CRC8 SAEJ1850 referred to as SAE-J1850 8-bit CRC
- CRC8 0x2F polynomial
- CRC16 referred to as CCITT-FALSE 16-bit CRC
- CRC32 referred to as IEEE 802.3 Ethernet 32-bit CRC
- CRC32P4 CRC32 with 0x1F4ACFB13 polynomial
- CRC64 referred to as ECMA 64-bit CRC

The library is reused from AUTOSAR Classic.


************
Interaction
************

No special initialization or initial calls are needed for the library.

The CalculateCRC-function can directly be called.


*******************************
Features / Main Functionalities
*******************************

CRC supports re-entrant access to all its services. These are the services for cyclic redundancy check and for version information.
The following list gives an overview of the cyclic redundancy checks provided and their characteristics:

.. hint:: The divisor of the CRC calculation always starts with a leading 1 with respect to GF(2) finite field.
   Thus for the characteristics of the divisor, e.g. 0x11D, it is not required to mention the leading 1.
   The description of the CRC polynomial refers to the so called truncated polynomial,
   where the immanent leading 1 is not given, e.g. 0x1D.

- CRC8 routine based on the SAE-J1850 CRC8 Standard

  - CRC result width: 8 bits
  - Truncated polynomial: 0x1D
  - Initial value: 0xFF
  - Input data reflected: No
  - Result data reflected: No
  - XOR value: 0xFF

  The data stream input for the CRC calculation should be an uint8 array.

- CRC8 routine based on the (truncated) generator polynomial 0x2F

  - CRC result width: 8 bits
  - Truncated polynomial: 0x2F
  - Initial value: 0xFF
  - Input data reflected: No
  - Result data reflected: No
  - XOR value: 0xFF

  The data stream input for the CRC calculation should be an uint8 array.

- CRC16 routine based on the CCITT-FALSE CRC16 Standard

  - CRC result width: 16 bits
  - Truncated polynomial: 0x1021
  - Initial value: 0xFFFF
  - Input data reflected: No
  - Result data reflected: No
  - XOR value: 0x0000 => No XOR operation is required

  The data stream input for the CRC calculation should be an uint8 array. The specification assumes big byte endianness.
  As a consequence for all systems with little byte endianness, the byte series have to be manipulated to get the proper result.

- CRC32 routine based on the IEEE-802.3 CRC32 Ethernet Standard

  - CRC result width: 32 bits
  - Truncated polynomial: 0x04C11DB7
  - Initial value: 0xFFFFFFFF
  - Input data reflected: Yes
  - Result data reflected: Yes
  - XOR value: 0xFFFFFFFF

  The data stream input for the CRC calculation should be an uint8 array. The specification assumes big byte endianness.
  As a consequence for all systems with little byte endianness, the byte series have to be manipulated to get the proper result.
  The user does not have to manipulate the input data stream (e.g. reflection) as it is already done by the implementation or by the hardware.

- CRC32P4 routine based on the 32-bit CRC with 0x1F4ACFB13 polynomial

  - CRC result width: 32 bits
  - Truncated polynomial: 0xF4ACFB13
  - Initial value: 0xFFFFFFFF
  - Input data reflected: Yes
  - Result data reflected: Yes
  - XOR value: 0xFFFFFFFF

  The data stream input for the CRC calculation should be an uint8 array. The specification assumes big byte endianness. As a consequence
  for all systems with little byte endianness, the byte series have to be manipulated to get the proper result.
  The user does not have to manipulate the input data stream (e.g. reflection) as it is already done by the implementation.

- CRC64 routine based on the ECMA 182 Standard document

  - CRC result width: 64 bits
  - Truncated polynomial: 0x42F0E1EBA9EA3693
  - Initial value: 0xFFFFFFFFFFFFFFFF
  - Input data reflected: Yes
  - Result data reflected: Yes
  - XOR value: 0xFFFFFFFFFFFFFFFF

  The data stream input for the CRC calculation should be an uint8 array. The specification makes no assumption about endianness.
  As a consequence for all systems with little endian byte order, if the data stream is not an uint8 array,
  the caller has to swap the byte order to big endian to get the proper result.
  The user does not have to manipulate the input data stream (e.g. reflection) as it is already done by the implementation or by the hardware.


********
API List
********

Failure Detection Rate
======================

A failure to detect is in the context of a crc calculation a change in the bit values, example:

Original data (byte): 10000100

Changed data (byte):  100001\ **1**\ 0

For analysis of the power of CRC routines it is useful to distinguish general bit failures types from specific value
dependent failures, like the loss of leadings zeros. All not detectable failures are multiples of the crc polynomial.

The bit failure types are classified into the classes:

- Single Bit Failures

  - one bit in the data stream has changed
  - all single bit failures are detected

- Two Bit Failures

  - two bits in the data stream have changed
  - Smallest polynomial multiple described by a leading and a ending bit,
  - calculation via bit filter theory
  - For good odd polynomials, the hemming distance of the two bit failure is 2 :sup:`n` - 1
  - For good even polynomials, the hemming distance is of the two bit failure is 2 :sup:`n - 1` - 1

- Failure Bursts

  - more than two bits in the data stream have changed
  - Smallest polynomial multiple described by a leading and a ending bit,
  - calculation not for all polynomials solvable

As the detection rate for failure bursts is low and not in all cases predictable,
CRC check is **not** a suitable method for failure burst detection.


Crc_CalculateCRC8
=================

+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Service name**  | Crc_CalculateCRC8                                                                                                             |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Syntax**        | ``uint8 Crc_CalculateCRC8(uint8 const * Crc_DataPtr, uint32 Crc_Length, uint8 Crc_StartValue8, boolean Crc_IsFirstCall)``     |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Sync/Async**    | Synchronous                                                                                                                   |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Reentrancy**    | Reentrant                                                                                                                     |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Parameters**    | Crc_DataPtr      | Pointer to the beginning of the input data stream.                                                         |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_Length       | Length of the data stream.                                                                                 |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_StartValue8  | Start value, is either the initial value, given by constant CRC_INITIAL_VALUE8 or the result of the        |
|                   |                  | last CRC calculation.                                                                                      |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_IsFirstCall  | If it is set to TRUE, the start value is ignored and set to the standard start value.                      |
|                   |                  |                                                                                                            |
|                   |                  | Otherwise the start value is used to continue calculating from this value.                                 |
|                   |                  |                                                                                                            |
|                   |                  | This means it is possible to divide the input into several parts and hand them in piecewise.               |
|                   |                  |                                                                                                            |
|                   |                  | To continue a calculation, the former result                                                               |
|                   |                  | is committed as start-value and Crc_IsFirstCall is set to FALSE.                                           |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Return value**  | uint8            | 8  bit result of CRC calculation.                                                                          |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Description**   | Crc_CalculateCRC8 provides the CRC8 routine based on the SAE-J1850 CRC8 Standard.                                             |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+


Crc_CalculateCRC8H2F
====================

+-------------------+--------------------------------------------------------------------------------------------------------------------------------+
| **Service name**  | Crc_CalculateCRC8H2F                                                                                                           |
+-------------------+--------------------------------------------------------------------------------------------------------------------------------+
| **Syntax**        | ``uint8 Crc_CalculateCRC8H2F(uint8 const * Crc_DataPtr, uint32 Crc_Length, uint8 Crc_StartValue8, boolean Crc_IsFirstCall)``   |
+-------------------+--------------------------------------------------------------------------------------------------------------------------------+
| **Sync/Async**    | Synchronous                                                                                                                    |
+-------------------+--------------------------------------------------------------------------------------------------------------------------------+
| **Reentrancy**    | Reentrant                                                                                                                      |
+-------------------+------------------+-------------------------------------------------------------------------------------------------------------+
| **Parameters**    | Crc_DataPtr      | Pointer to the beginning of the input data stream.                                                          |
+-------------------+------------------+-------------------------------------------------------------------------------------------------------------+
|                   | Crc_Length       | Length of the data stream.                                                                                  |
+-------------------+------------------+-------------------------------------------------------------------------------------------------------------+
|                   | Crc_StartValue8  | Start value, is either the initial value, given by constant CRC_INITIAL_VALUE8 or the result of the         |
|                   |                  | last CRC calculation.                                                                                       |
+-------------------+------------------+-------------------------------------------------------------------------------------------------------------+
|                   | Crc_IsFirstCall  | If it is set to TRUE, the start value is ignored and set to the standard start value.                       |
|                   |                  |                                                                                                             |
|                   |                  | Otherwise the start value is used to continue calculating from this value.                                  |
|                   |                  |                                                                                                             |
|                   |                  | This means it is possible to divide the input into several parts and hand them in piecewise.                |
|                   |                  |                                                                                                             |
|                   |                  | To continue a calculation, the former result                                                                |
|                   |                  | is committed as start-value and Crc_IsFirstCall is set to FALSE.                                            |
+-------------------+------------------+-------------------------------------------------------------------------------------------------------------+
| **Return value**  | uint8            | 8  bit result of CRC calculation.                                                                           |
+-------------------+------------------+-------------------------------------------------------------------------------------------------------------+
| **Description**   | Crc_CalculateCRC8H2F provides the CRC8 routine based (truncated) generator polynomial 0x2F.                                    |
+-------------------+--------------------------------------------------------------------------------------------------------------------------------+


Crc_CalculateCRC16
==================

+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Service name**  | Crc_CalculateCRC16                                                                                                            |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Syntax**        | ``uint16 Crc_CalculateCRC16(uint8 const * Crc_DataPtr, uint32 Crc_Length, uint16 Crc_StartValue16, boolean Crc_IsFirstCall)`` |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Sync/Async**    | Synchronous                                                                                                                   |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Reentrancy**    | Reentrant                                                                                                                     |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Parameters**    | Crc_DataPtr      | Pointer to the beginning of the input data stream.                                                         |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_Length       | Length of the data stream.                                                                                 |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_StartValue16 | Start value, is either the initial value, given by constant CRC_INITIAL_VALUE16 or the result of the       |
|                   |                  | last CRC calculation.                                                                                      |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_IsFirstCall  | If it is set to TRUE, the start value is ignored and set to the standard start value.                      |
|                   |                  |                                                                                                            |
|                   |                  | Otherwise the start value is used to continue calculating from this value.                                 |
|                   |                  |                                                                                                            |
|                   |                  | This means it is possible to divide the input into several parts and hand them in piecewise.               |
|                   |                  |                                                                                                            |
|                   |                  | To continue a calculation, the former result                                                               |
|                   |                  | is committed as start-value and Crc_IsFirstCall is set to FALSE.                                           |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Return value**  | uint16           | 16 bit result of CRC calculation.                                                                          |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Description**   | Crc_CalculateCRC16 provides the CRC16 routine based on the CCITT-FALSE CRC16 Standard.                                        |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Restrictions**  | The implementation is based on the assumption of a big byte endianness.                                                       |
|                   |                                                                                                                               |
|                   | In case of a big byte endianness, the pointer to an input data stream "Crc_DataPtr" is also realizable                        |
|                   | as a cast pointer to an uint16 data stream.                                                                                   |
|                   |                                                                                                                               |
|                   | In case of little byte endianness the usage of a cast pointer will lead to a wrong result                                     |
|                   | as the byte sequence is not correct.                                                                                          |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+


Crc_CalculateCRC32
==================

+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Service name**  | Crc_CalculateCRC32                                                                                                            |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Syntax**        | ``uint32 Crc_CalculateCRC32(uint8 const * Crc_DataPtr, uint32 Crc_Length, uint32 Crc_StartValue32, boolean Crc_IsFirstCall)`` |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Sync/Async**    | Synchronous                                                                                                                   |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Reentrancy**    | Reentrant                                                                                                                     |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Parameters**    | Crc_DataPtr      | Pointer to the beginning of the input data stream.                                                         |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_Length       | Length of the data stream.                                                                                 |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_StartValue32 | Start value, is either the initial value, given by constant CRC_INITIAL_VALUE32 or the result of the       |
|                   |                  | last CRC calculation.                                                                                      |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_IsFirstCall  | If it is set to TRUE, the start value is ignored and set to the standard start value.                      |
|                   |                  |                                                                                                            |
|                   |                  | Otherwise the start value is used to continue calculating from this value.                                 |
|                   |                  |                                                                                                            |
|                   |                  | This means it is possible to divide the input into several parts and hand them in piecewise.               |
|                   |                  |                                                                                                            |
|                   |                  | To continue a calculation, the former result                                                               |
|                   |                  | is committed as start-value and Crc_IsFirstCall is set to FALSE.                                           |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Return value**  | uint32           | 32 bit result of CRC calculation.                                                                          |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Description**   | Crc_CalculateCRC32 provides the CRC32 routine based on the IEEE-802.3 CRC32 Ethernet Standard.                                |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Restrictions**  | The implementation is based on the assumption of a big byte endianness.                                                       |
|                   |                                                                                                                               |
|                   | In case of a big byte endianness, the pointer to an input data stream "Crc_DataPtr" is also realizable                        |
|                   | as a cast pointer to an uint32 data stream.                                                                                   |
|                   |                                                                                                                               |
|                   | In case of little byte endianness the usage of a cast pointer will lead to a wrong result                                     |
|                   | as the byte sequence is not correct.                                                                                          |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+



Crc_CalculateCRC32P4
====================

+-------------------+---------------------------------------------------------------------------------------------------------------------------------+
| **Service name**  | Crc_CalculateCRC32P4                                                                                                            |
+-------------------+---------------------------------------------------------------------------------------------------------------------------------+
| **Syntax**        | ``uint32 Crc_CalculateCRC32P4(uint8 const * Crc_DataPtr, uint32 Crc_Length, uint32 Crc_StartValue32, boolean Crc_IsFirstCall)`` |
+-------------------+---------------------------------------------------------------------------------------------------------------------------------+
| **Sync/Async**    | Synchronous                                                                                                                     |
+-------------------+---------------------------------------------------------------------------------------------------------------------------------+
| **Reentrancy**    | Reentrant                                                                                                                       |
+-------------------+------------------+--------------------------------------------------------------------------------------------------------------+
| **Parameters**    | Crc_DataPtr      | Pointer to the beginning of the input data stream.                                                           |
+-------------------+------------------+--------------------------------------------------------------------------------------------------------------+
|                   | Crc_Length       | Length of the data stream.                                                                                   |
+-------------------+------------------+--------------------------------------------------------------------------------------------------------------+
|                   | Crc_StartValue32 | Start value, is either the initial value, given by constant CRC_INITIAL_VALUE32 or the result of the         |
|                   |                  | last CRC calculation.                                                                                        |
+-------------------+------------------+--------------------------------------------------------------------------------------------------------------+
|                   | Crc_IsFirstCall  | If it is set to TRUE, the start value is ignored and set to the standard start value.                        |
|                   |                  |                                                                                                              |
|                   |                  | Otherwise the start value is used to continue calculating from this value.                                   |
|                   |                  |                                                                                                              |
|                   |                  | This means it is possible to divide the input into several parts and hand them in piecewise.                 |
|                   |                  |                                                                                                              |
|                   |                  | To continue a calculation, the former result                                                                 |
|                   |                  | is committed as start-value and Crc_IsFirstCall is set to FALSE.                                             |
+-------------------+------------------+--------------------------------------------------------------------------------------------------------------+
| **Return value**  | uint32           | 32 bit result of CRC calculation.                                                                            |
+-------------------+------------------+--------------------------------------------------------------------------------------------------------------+
| **Description**   | Crc_CalculateCRC32P4 provides the CRC32 routine based on the 0x1F4ACFB13 polynomial                                             |
+-------------------+---------------------------------------------------------------------------------------------------------------------------------+
| **Restrictions**  | Crc_CalculateCRC32P4 provides the CRC32 routine for E2E Profile 4 (32−bit 0xF4ACFB13 polynomial CRC calculation).               |
|                   | The calculation method has to be configured in the configuration container CrcGeneral by defining the parameter Crc32P4Mode.    |
|                   | Details can be found in the chapter about the configuration interface.                                                          |
+-------------------+---------------------------------------------------------------------------------------------------------------------------------+



Crc_CalculateCRC64
==================

+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Service name**  | Crc_CalculateCRC64                                                                                                            |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Syntax**        | ``uint64 Crc_CalculateCRC64(uint8 const * Crc_DataPtr, uint32 Crc_Length, uint64 Crc_StartValue64, boolean Crc_IsFirstCall)`` |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Sync/Async**    | Synchronous                                                                                                                   |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Reentrancy**    | Reentrant                                                                                                                     |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Parameters**    | Crc_DataPtr      | Pointer to the beginning of the input data stream.                                                         |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_Length       | Length of the data stream.                                                                                 |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_StartValue64 | Start value, is either the initial value, given by constant CRC_INITIAL_VALUE64 or the result of the       |
|                   |                  | last CRC calculation.                                                                                      |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
|                   | Crc_IsFirstCall  | If it is set to TRUE, the start value is ignored and set to the standard start value.                      |
|                   |                  |                                                                                                            |
|                   |                  | Otherwise the start value is used to continue calculating from this value.                                 |
|                   |                  |                                                                                                            |
|                   |                  | This means it is possible to divide the input into several parts and hand them in piecewise.               |
|                   |                  |                                                                                                            |
|                   |                  | To continue a calculation, the former result                                                               |
|                   |                  | is committed as start-value and Crc_IsFirstCall is set to FALSE.                                           |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Return value**  | uint64           | 64 bit result of CRC calculation.                                                                          |
+-------------------+------------------+------------------------------------------------------------------------------------------------------------+
| **Description**   | Crc_CalculateCRC64 provides the CRC64 routine based on the ECMA 182 Standard.                                                 |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+
| **Restrictions**  | The implementation makes no assumptions regarding endianness of the target system.                                            |
|                   |                                                                                                                               |
|                   | On big endian targets, an uint16 or uint32 pointer can be cast to an uint8 pointer and the resulting crc will be correct.     |
|                   |                                                                                                                               |
|                   | On little endian systems a pointer to data other than uint8 will lead to the wrong result,                                    |
|                   | because of the different byte order.                                                                                          |
+-------------------+-------------------------------------------------------------------------------------------------------------------------------+


*****************************
Configuration and Integration
*****************************

The module header ``Crc.h`` has to be included in the calling software and the library has to be included during linking.


*****************
Known Limitations
*****************

see :doc:`/docs/known_limitations`


.. ******
.. HowTos
.. ******

.. *Optional:
.. Description of the use cases, hints, best practices for the FC, i.e.
.. what the user has to do to configure and deploy the FC, for the typical
.. needs/expectations he can have. Make a sub-chapter for each how to.*

.. *************
.. Miscellaneous
.. *************

.. *Optional:
.. This chapter describes the miscellaneous information of the FC,
.. which are not part of the existing chapters. It can contain for example
.. an FAQ.*

.. *********
.. Glossary
.. *********

.. *Optional:
.. Add an alphabetically sorted list of component specific terms and abbreviations.
.. Use the sphinx ``.. glossary::`` directive for this purpose.*