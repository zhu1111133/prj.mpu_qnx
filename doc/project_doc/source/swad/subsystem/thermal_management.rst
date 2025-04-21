.. include:: /swad/common_includes.txt

.. Thermal Management in Subsystem and components:


Thermal Management
~~~~~~~~~~~~~~~~~~

Thermal Management Overview
***************************
**Thermal Management is FUSA component with ASIL B and responsible for the following tasks:**
    * Hardware protection due to critical thermal conditions
    * Operate fan due to critical thermal conditions
    * Provide temperature information
    * Inform thermal state to other components, eg. Diagnosis, FCT 

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/327489333/Thermal_Architecture.png
   :alt: Thermal Management Overview
   :align: center
   :width: 9.0in

Thermal Management will cyclically collect temperature. According to thermal state change
    * It will request LCM to peroform main domain shutdown or recover
    * It will operate fan
    * It will inform FCT and Diagnosis components thermal state

For more detail design information,please refer to SWCDD_MidTrim_Thermal_.