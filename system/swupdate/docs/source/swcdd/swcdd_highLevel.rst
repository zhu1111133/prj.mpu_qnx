========================================================
OTA Update Sequence
========================================================
OTA Update is processed in phases:

- Download vehicle package from OTA Server Backend, prepare vehicle package for UCM Master.
- Transfer each software package to target device.
- Process software package and invoke HR lib api to perform programming.
- Active the new software and check the new version.

--------------------------------------------
OTA Update Full Sequence
--------------------------------------------

.. uml:: ../uml/highLevelDesign/sd_OTA_Full_Sequence.puml
.. toctree::
    :maxdepth: 1

--------------------------------------------
Lion to Bosch Sequence
--------------------------------------------

.. uml:: ../uml/highLevelDesign/sd_Lion_to_Bosch.puml
.. toctree::
    :maxdepth: 1

--------------------------------------------
LiteApp Sequence
--------------------------------------------

.. uml:: ../uml/highLevelDesign/sd_OTA_LiteApp_to_OTAClient.puml
.. toctree::
    :maxdepth: 1


--------------------------------------------
OTAClient Interface
--------------------------------------------

.. uml:: ../uml/highLevelDesign/sd_OTAClient_Interface.puml
.. toctree::
    :maxdepth: 1


========================================================
Doip Update Sequence
========================================================

--------------------------------------------
Doip Full Sequence
--------------------------------------------
Doip Full Sequence

.. uml:: ../uml/highLevelDesign/sd_DOIP_Full_Sequence.puml
.. toctree::
    :maxdepth: 1


========================================================
FLA Update Sequence
========================================================
FLA is responsible for the upgrade of Ethernet.

--------------------------------------------
FLA Sequence
--------------------------------------------

.. uml:: ../uml/highLevelDesign/sd_FLA_Sequence.puml
.. toctree::
    :maxdepth: 1


========================================================
UCM Update Sequence
========================================================
UCM is responsible for the upgrade of A core and R core.

--------------------------------------------
UCM Sequence
--------------------------------------------

.. uml:: ../uml/highLevelDesign/sd_UCM_Sequence.puml
.. toctree::
    :maxdepth: 1


.. ========================================================
.. OTA Client Error Code
.. ========================================================
.. ##########################################

.. .. include:: ../uml/highLevelDesign/error_code.md
..     :parser: markdown

