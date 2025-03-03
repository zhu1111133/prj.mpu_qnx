*****************************
Configuration and Integration
*****************************

As the STM configuration is based on ARXML an isolated description of the ARXML configuration items is hard to understand without knowing about the general configuration handling in xAAP.

Therefore the ARXML configuration is **not** placed under this mandatory **Configuration and Integration** chapter but can be found in the subchapters:

- :ref:`StateMachine configuration documentation<state_machine_configuration_docu>`
- :ref:`GenericModuleInstantiation configuration<generic_module_instantiation_config>`
- :ref:`STM specific ARXML configuration items<stm_specific_arxml_configuration_items-reference-label>`
- :ref:`How-To<how_to-reference-label>` section.

Every new project can take the platform reference implementation as a starting point. 
The business logic configuration as well as the provided and required interfaces are configurable via ARXML. This enables the customer to deploy his own business logic.