According to Autosar specification and the customer requirement, applications can be started in different modes, which might represent part of the complete functionality. 
These modes correspond to specific functions of the application. 

We can take for example, an End-of-Line (EoL) programming mode, a Swupdate mode, a HIL mode and a HOL mode.

- System modes represent the function in which the HW+ ECU will be provide in one or more (virtual) ignition cycles, will influence whole ECU ,include MCU and SOC domain
- System mode is a dynamic concept, will have special behavior and influence on software logic and peripheral
- The transitions between the system modes are triggered by request which can be Configuration words, restart entry etc.
- When a system behavior need reboot  we can call it as a system mode, otherwise treat it as a system state.


The overall diagram as below pic:

.. image:: /img/system_mode_management/system_mode_transition.png
