..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.


Component View
==============

.. uml:: ../model/uCore/component_uCore.plantuml
   :caption: Component Diagram for µCore


Software Architecture Overview
==============================

The µCore contains several managers, each of them is a :code:`singleton` and handles a specific support task.

- :code:`AdapterManager`
- :code:`ApplicationStateManager`
- :code:`ConfigurationManager`
- :code:`InterfaceManager`
- :code:`PluginManager`


µCore - Adapters & Plugins
==========================

.. uml:: ../model/uCore/component_uCoreAdapterPlugins.plantuml
   :caption: µCore Adapters & Plugins


µCore - Static Overview
=======================

Here we want to give a high level overview about the integration of a :code:`Plugin` and
:code:`Adapter` provided by µCore, platform or from a project.

.. uml:: ../model/uCore/ucore-static-view.plantuml
   :caption: µCore Static View


µCore - Current Startup Sequence
=================================

.. uml:: ../model/uCore/sequence_application_startup_01_load_internal_servers.plantuml
   :caption: µCore Sequence Diagram


µCore - Installation of Adapters
--------------------------------

.. uml:: ../model/uCore/sequence_application_startup_02_install_adapters.plantuml
   :caption: µCore Install Adapters


µCore - Installation of Plugins
-------------------------------

.. uml:: ../model/uCore/sequence_application_startup_03_install_plugins.plantuml
   :caption: µCore Install Plugins


µCore - Activation of Adapters
------------------------------

.. uml:: ../model/uCore/sequence_application_startup_04_activate_adapters.plantuml
   :caption: µCore Install Adapters

µCore - Activation of Plugins
-----------------------------

.. uml:: ../model/uCore/sequence_application_startup_05_activate_plugins.plantuml
   :caption: µCore Install Plugins


µCore - Application State Handling
==================================

.. uml:: ../model/ApplicationState/static_structure_application_state_overview.plantuml
   :caption: µCore Application State Class Overview


µCore - Context Management
==========================

.. uml:: ../model/ContextManagement/cd_contextmanagement.plantuml
   :caption: µCore Context Management Class Overview

.. uml:: ../model/ContextManagement/sd_contextmanagement_multiple_context_startup.plantuml
   :caption: µCore Multiple Context Startup Scenario

.. uml:: ../model/ContextManagement/sd_contextmanagement_multiple_context_shutdown.plantuml
   :caption: µCore Multiple Context Shutdown Scenario

.. uml:: ../model/ContextManagement/sd_contextmanagement_add_context_at_runtime.plantuml
   :caption: µCore Adding Contexts at Run-Time

.. uml:: ../model/ContextManagement/sd_contextmanagement_remove_context_at_runtime.plantuml
   :caption: µCore Removing Contexts at Run-Time


