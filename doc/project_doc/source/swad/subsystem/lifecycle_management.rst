.. include:: /swad/common_includes.txt

.. Lifecycle Management in Subsystem and components:

LifeCycle Management
~~~~~~~~~~~~~~~~~~~~

Lifecycle Management Overview
*****************************

Lifecycle Management is used to start-up and shutdown the system, device internal power-supply handling, application management and their respective states.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/225718086/LCM_Overview.png
   :alt: Lifecycle Management Overview
   :align: center


**MCU Domain:**
    **Service.PowerManager:**
        Power Manager is a service layer module which executes the Power up and Power down of peripheral in a specified sequence

    **Service.PowerStateController:**
        PowerStateController (PSC) handles
            * Start up and Shutdown of SoC
            * State of Health of SoC and
            * LCM related INC Communication with SoC

    **Service.EcuModeManager:**
        This Service modules is responsible for
            * Implementation the Autosar ECUM callouts
            * WDG supervision of ECUM states and Overall mode management of the SCC


**Main Domain:**
    **rb-exmd:**
        The Execution Management is responsible for all aspects of system execution management including platform initialization and start-up / shutdown of applications and their dependencies.

    **rb-stm:**
        The State Management (STM) is responsible for maintaining the state of an ECU and its components based on environmental and internal conditions.
        State Management interacts with the Execution Management to request Function Group and the Machine State to enter specific states that are determined by project requirements.

    **rb-phmd:**
        Platform Health Management is responsible to supervise the execution of applications, monitor their status, and to provide rule-based evaluation and triggering of respective actions.

For more detail design information,please refer to SWCDD_MidTrim_LCM_.

