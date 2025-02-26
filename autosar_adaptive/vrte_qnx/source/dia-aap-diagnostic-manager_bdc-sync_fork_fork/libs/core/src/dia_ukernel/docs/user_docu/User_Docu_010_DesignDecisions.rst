..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Plugin/Adapter based Approach
   :id: DD_dia_ukernel_01
   :status: accepted
   :relates_to: SC_dia_ukernel

   The extension of the µCore can be made via Plugins/Adapters. Thus the software needs to support loading of
   these extensions.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Context Management
   :id: DD_dia_ukernel_02
   :status: accepted
   :relates_to: SC_dia_ukernel

   We decided to use *Factory Design Pattern* to ensure that the :code:`ContextManager` and the **Context Management**
   in general does not need to get aware of any Plugin specific type.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.


.. des_dec:: Use factory method repository to decouple core diagnostics from external application SW
   :id: DD_dia_ukernel_03
   :status: accepted
   :relates_to: SC_dia_ukernel

   Decouple via overriding default core implementations. The diagnostics core provides a default or dummy function.
   The application has to overwrite it.
   * **Disadvantages:**
   - The application has to use exactly the function name which is used in the core.
   - A dummy implementation is needed within the core.
   - If the application does not overwrite the function, the dummy implementation is used which then does not provide the intended result.

   Decouple via factory method repository. The function name of the application is stored in the configuration tree
   and read from there. If a configuration entry is found, the method is registered in the factory method repository of the ukernel.
   It can then be found in the repository at any point in time and the function can be called via the core by any plugin.
   * **Advantages:**
   - The function name is flexible. If the application wants to change it, the core does not have to be changed, but only the configuration file.
   - No default implementation needed in the core.
   - The function implementation is out of scope of the diagnostics core.
   * **Disadvantages:**
   - The configuration file and configuration tree get larger.
   - The configured name might have a typo or be changed. This cannot be remarked by the compiler.
   - The code is a bit more complex.
   - If the factory method cannot be found in the factory method repository (because it has not been registered) or if an error occurred (e.g. because the factory method had been deleted or overwritten with another signature), the core needs a fallback solution.

   To be more flexible and to give every plugin the possibility to call the application function via the core, the factory method repository is chosen.
