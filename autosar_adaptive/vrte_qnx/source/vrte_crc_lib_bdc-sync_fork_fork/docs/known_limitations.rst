#################
Known Limitations
#################


*************
Known Defects
*************

None


**************************
Incomplete Functionalities
**************************

``Crc_CalculateCRC16ARC`` is not implemented.

*********************
Permanent Limitations
*********************

The library is designed with C++ linkage in mind. Although a C-compatible header is included,
the correctness of this must be verified by the user of the library - e.g. verify that the
C types match in size and alignment with the C++ types.
