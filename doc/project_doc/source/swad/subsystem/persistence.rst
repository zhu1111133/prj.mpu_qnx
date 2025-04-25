.. include:: /swad/common_includes.txt

Persistency
~~~~~~~~~~~~~~~~~

Persistency is a storage module responsible for storing data in ADCU.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470420/Persistency_Sequence.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

* The R core sends configuration words and other information to the A core, which is sent to the Exe_EincServer through the Variant module using INC Wrapper, and then to the Exe_EinServer module. Other modules actively obtain from the Exe_VarintServer module.
* The Calibration module is the calibration function of the vehicle production line. It sends the calibration data to ARACOM_Gateway, forwards it to Exe_VariantServer, and calls ARA_PER to write it to the partition. This part is mainly the storage of the camera's external parameters. (The camera's internal parameter storage is stored by the Camera servers through ARACOM_Gateway).
* General storage in Activity will be sent to Exe_VariantServer through ARACOM_Gateway for storage.
* Exe_OTAClient will obtain some version number information.
* Exe_MDiag will read and write diagnostic information.

For more detail design information,please refer to SWCDD_MidTrim_VariantService_.