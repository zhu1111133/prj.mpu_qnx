SW Update Detailed Design
==========================



OTA
---------------------------
OTA Update is processed in phases:

- Download vehicle package from OTA Server Backend, prepare vehicle package for UCM Master.
- Transfer each software package to target device.
- Process software package and invoke Nvidia Api to perform programming.
- Active the new software and check the new version.

.. toctree::
   :maxdepth: 1

   ota_sequence/OTA_Sequence.rst

UCMM
--------------------------
.. toctree::
   :maxdepth: 1

   ucmm/UCMM_Sequence.rst


UCM
--------------------------
.. toctree::
   :maxdepth: 1

   ucm/UCM_Sequence.rst


FLA
--------------------------
.. toctree::
   :maxdepth: 1

   flash_adapter/FLA_Sequence.rst



