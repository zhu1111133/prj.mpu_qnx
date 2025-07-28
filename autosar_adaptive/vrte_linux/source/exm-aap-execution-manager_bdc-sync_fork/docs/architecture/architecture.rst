#####################
Software Architecture
#####################

********
Overview
********

.. uml:: diagrams/component_diagrams/overview.puml
 :scale: 70 %


.. needflow:: Package overview
    :filter: is_need and (type == "package" or type == "sw_bin" or type == "pub_if")
    :link_types: includes
    :show_link_names:
    :scale: 80%
    :config: lefttoright

**************
Build Packages
**************

.. toctree::
    :maxdepth: 1

    sub_chapters/build_packages.rst

********
Binaries
********

.. toctree::
    :maxdepth: 1

    sub_chapters/binaries.rst

******************
Public Interfaces
******************

.. toctree::
    :maxdepth: 1

    sub_chapters/public_interfaces.rst

***********************
Data Model Dependencies
***********************

.. toctree::
    :maxdepth: 1

    sub_chapters/data_model_dependencies.rst

******************
Traceability
******************

.. needflow:: EXM Software Architecture
   :filter: is_need and (type == "package" or type == "sw_bin" or type == "des_dec" or type == "pub_if" or type == "sw_comp")
   :link_types: includes, relates_to, realized_by
   :show_link_names:
   :scale: 70%
   :config: lefttoright

*****************************
Binary External Dependencies
*****************************

.. uml:: diagrams/component_diagrams/binary-external-dependencies-exm.puml
    :scale: 70 %

*********************
Software Components
*********************

.. toctree::
    :maxdepth: 1
    
    ../../deliverables/src/app_launcher/docs/application-launcher.rst
    ../../deliverables/src/app_worker/docs/application-worker.rst
    ../../deliverables/src/config_loader/docs/config-loader.rst
    ../../deliverables/src/exclt/docs/execution-client.rst
    ../../deliverables/src/execution_manager_base/docs/execution-manager-base.rst
    ../../deliverables/src/execution_manager_full/docs/execution-manager-full-arch.rst
    ../../deliverables/src/fds/docs/file-descriptor-server.rst
    ../../deliverables/src/function_group_channel/docs/functional-group-channel.rst
    ../../deliverables/src/function_group_client/docs/function-group-client.rst
    ../../deliverables/src/function_group_controller/docs/functional-group-controller.rst
    ../../deliverables/src/function_group_manager/docs/functional-group-manager.rst
    ../../deliverables/src/ldr/docs/loader.rst
    ../../deliverables/src/log/docs/log.rst
    ../../deliverables/src/manifest_front_end/docs/manifest-front-end.rst
    ../../deliverables/src/prd_qnx/docs/process-driver-qnx.rst
    ../../deliverables/src/prd_base/docs/process-driver-base.rst
    ../../deliverables/src/prd_linux/docs/process-driver-linux.rst
    ../../deliverables/src/process_state_client/docs/process_state_client.rst
    ../../deliverables/src/process_state_notifier/docs/process_state_notifier.rst
    ../../deliverables/src/rep/docs/reporter.rst
    ../../deliverables/src/state_client/docs/state-client.rst
    ../../deliverables/src/thclt/docs/thread-client.rst
    ../../deliverables/src/utils/docs/utils-arch.rst
    ../../deliverables/src/ara_exec_execution_client/docs/ara_exec_execution_client_arch.rst

****************************
Software Component Diagrams
****************************

.. toctree::
    :maxdepth: 1

    diagrams/component_diagrams/component-diagrams.rst

*********************
Sequence Diagrams
*********************

.. toctree::
    :maxdepth: 1

    diagrams/sequence-diagrams/sequence-diagrams.rst

********
Concepts
********

.. toctree::
    :maxdepth: 1

    concepts/concepts.rst