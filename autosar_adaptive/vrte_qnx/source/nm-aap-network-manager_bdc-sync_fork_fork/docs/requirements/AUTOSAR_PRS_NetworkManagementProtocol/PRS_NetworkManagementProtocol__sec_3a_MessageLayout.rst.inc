NM Message Layout
=================

   
   +-----------------------+------------------------------------------------------------------------------------+
   | **Parameter**         | **Description**                                                                    |
   +=======================+====================================================================================+
   | 01 NmNidPosition      | Defines the position of the source node identifier (if used) within the NM message |
   +-----------------------+------------------------------------------------------------------------------------+
   | 02 NodeId             | Node identifier of local node                                                      |
   +-----------------------+------------------------------------------------------------------------------------+
   | 03 NmCbvPosition      | Defines the position of the Control Bit Vector (if used) within the NM message     |
   +-----------------------+------------------------------------------------------------------------------------+
   | 04 UserDataEnabled    | Enables/disables user data support                                                 |
   +-----------------------+------------------------------------------------------------------------------------+
   | 05 UserDataLength     | Specifies the length (in bytes) of the user data information in the NM message     |
   +-----------------------+------------------------------------------------------------------------------------+
   | 06 PnEnabled          | Enables/disables support of partial networking                                     |
   +-----------------------+------------------------------------------------------------------------------------+
   | 07 PnInfoOffset       | Offset of the PN request information in the NM message                             |
   +-----------------------+------------------------------------------------------------------------------------+
   | 08 PnInfoLength       | Length of the PN request information in the NM message                             |
   +-----------------------+------------------------------------------------------------------------------------+

