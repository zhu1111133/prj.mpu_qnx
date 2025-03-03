Keys need to be injected via diag service.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
+--------+---------------------------------+--------------+--------------+-------------------+
|key id  |key name                         |location id   |location area |algorithm          |
+========+=================================+==============+==============+===================+
|0x01    |2701Key                          |0x02          |key store     |AES128             |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x01    |2701Key                          |0x03          |RPMB          |AES128             |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x02    |2711Key                          |0x02          |key store     |AES128             |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x02    |2711Key                          |0x03          |RPMB          |AES128             |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x03    |JTAG locking password            |0x01          | efuse        |AES128             |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x04    |Bosch Secure flash public key    |0x03          | RPMB         |RSA3072            |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x05    |OEM Secure flash public key      |0x03          | RPMB         |RSA3072            |
+--------+---------------------------------+--------------+--------------+-------------------+
|0x06    |KTK                              |0x01          | efuse        |AES128             |
+--------+---------------------------------+--------------+--------------+-------------------+

key injection sequence
^^^^^^^^^^^^^^^^^^^^^^^^
Sequence to inject keys into keystore area:

.. uml:: ../uml/key_injection/key_injection_detail_design_keystore.uml

- Setup the doip connection with the target ECU.
- Tester send the diagnostic command 1060 to enter Bosch session.
- Tester send the diagnostic command 2761 to do Bosch secure access unlock.
- Tester send the diagnostic command 2762 to do Bosch secure access unlock.
- Tester send the diagnostic command 3101FE24****** to execute key injection command.
- Diagnostic Service call interface InjectKey() provided by process Exe_SecManager for key injection.
- Exe_SecManager send the key data to SecurityService on MCU via EINC.
- SecurityService call api Crypto_GetKeyIdInImage to get the key id of keystore key encryption key.
- SecurityService call api to do aes_gcm encryption for key data using key id key.
- SecurityService call api Crypto_InstallKeyElement to store the key data into keystore.

Sequence to inject keys into efuse area:

.. uml:: ../uml/key_injection/key_injection_detail_design_efuse.uml

- Setup the doip connection with the target ECU.
- Tester send the diagnostic command 1060 to enter Bosch session.
- Tester send the diagnostic command 2761 to do Bosch secure access unlock.
- Tester send the diagnostic command 2762 to do Bosch secure access unlock.
- Tester send the diagnostic command 3101FE24****** to execute key injection command.
- Diagnostic Service call interface InjectKey() provided by process Exe_SecManager for key injection.
- Exe_SecManager call hb_efuse_get_lock_status to check the status of efuse bank.
- If the efuse bank has been locked, report key injection failed.
- If the efuse bank has not been locked, call hb_efuse_write to inject key to efuse area.
- after hb_efuse_write, call hb_efuse_lock to lock the related efuse bank.

Sequence to inject keys into RPMB area:

.. uml:: ../uml/key_injection/key_injection_detail_design_rpmb.uml

- Setup the doip connection with the target ECU.
- Tester send the diagnostic command 1060 to enter Bosch session.
- Tester send the diagnostic command 2761 to do Bosch secure access unlock.
- Tester send the diagnostic command 2762 to do Bosch secure access unlock.
- Tester send the diagnostic command 3101FE24****** to execute key injection command.
- Diagnostic Service call interface InjectKey() provided by process Exe_SecManager for key injection.
- Exe_SecManager call hb_st_key_store to inject key into rpmb area.


Get key status sequence
^^^^^^^^^^^^^^^^^^^^^^^^
Sequence to get key status:

.. uml:: ../uml/key_injection/get_key_status_detail_design.uml

- Setup the doip connection with the target ECU.
- Tester send the diagnostic command 1060 to enter Bosch session.
- Tester send the diagnostic command 22FDE2 to get the key injection status.
- Diagnostic Service call interface GetKeyInjectResult(<key_list>) provide by process Exe_SecManager to get the key staus for all the key in key_list.
- Exe_SecManager parse key list and get the key stauts accordingly.
- Exe_SecManager send the request to SecurityService on MCU to get the status of 2701key in keystore area.
- SecurityService send the request to hsm via IPC to get the status of 2701key in keystore area.
- Exe_SecManager call interface hb_st_key_info_read to get the status of 2701key from rpmb.
- Exe_SecManager send the request to SecurityService on MCU to get the status of 2702key in keystore area.
- SecurityService send the request to hsm via IPC to get the status of 2702key in keystore area.
- Exe_SecManager call interface hb_st_key_info_read to get the status of 2702key from rpmb.
- Exe_SecManager call hb_efuse_get_lock_status to get the efuse bank lock status.
- Exe_SecManager call interface hb_st_key_info_read to get the status of Bosch Secure flash public key from rpmb.
- Exe_SecManager call interface hb_st_key_info_read to get the status of OEM Secure flash public key from rpmb.
- Exe_SecManager call hb_efuse_get_lock_status to get the efuse bank lock status.
- Exe_SecManager send the key status list to Diagnostic
- Diagnostic send the diagnostic response to Tester

The payload of GetKeyInjectResult is 8 bytes, the meanning of each bytes is shown as below:

  +--------+-------------------------------------------------------+----------------------------+
  |bytes   |meanning                                               |Possible value              |
  +========+=======================================================+============================+
  |0x00    |status of 2701Key on keystore area                     |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x09 : einc error         |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x01    |status of 2701Key on rpmb area                         |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x02    |status of 2711Key on keystore area                     |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x09 : einc error         |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x03    |status of 2711Key on rpmb area                         |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x04    |status of JTAG locking password on efuse area          |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x05    |status of Bosch Secure flash public key on rpmb area   |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x06    |status of OEM Secure flash public key on rpmb area     |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
  |0x07    |status of KTK on efuse area                            |- 0x00 : kye exists         |
  |        |                                                       |- 0x04 : kye not exists     |
  |        |                                                       |- 0x0a : general error      |
  +--------+-------------------------------------------------------+----------------------------+
