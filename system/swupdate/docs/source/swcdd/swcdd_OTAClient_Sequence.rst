OTAClient
~~~~~~~~~
OTA Update is processed in phases:

- Download vehicle package from OTA Server Backend, prepare vehicle package for UCM Master.
- Transfer each software package to target device.
- Process software package and invoke Nvidia Api to perform programming.
- Active the new software and check the new version.


OTA GetReady
#######################################
OTA GetReady Sequence

.. uml:: ../uml/detailedDesign/OTAClient/sd_GetReady.puml
.. toctree::
    :maxdepth: 1

OTA GetInfo
#######################################
OTA GetInfo Sequence

.. uml:: ../uml/detailedDesign/OTAClient/sd_GetInfo.puml
.. toctree::
    :maxdepth: 1

OTA EcuUpgrade
#######################################
OTA EcuUpgrade Sequence

.. uml:: ../uml/detailedDesign/OTAClient/sd_EcuUpgrade.puml
.. toctree::
    :maxdepth: 1

OTA EcuUpgradeResult
#######################################
OTA EcuUpgradeResult Sequence

.. uml:: ../uml/detailedDesign/OTAClient/sd_EcuUpgradeResult.puml
.. toctree::
    :maxdepth: 1

OTA EcuUpgradeFinish
#######################################
OTA EcuUpgradeFinish Sequence

.. uml:: ../uml/detailedDesign/OTAClient/sd_EcuUpgradeFinish.puml
.. toctree::
    :maxdepth: 1

OTA Activating
#######################################
OTA Activating Sequence

.. uml:: ../uml/detailedDesign/OTAClient/sd_Activating.puml
.. toctree::
    :maxdepth: 1
