.. _`exm-autosar-config`:

.. warning:: chapter under construction...

***********************
Resource Groups
***********************

Within XAAP, the creation and configuration of resource groups is done in the Execution Manifests and Machine Manifest.

Execution Management supports the configuration of run-time budgets for Adaptive Application instances.

At run-time the OS ensures that the Application Instance, i.e. processes, mapped to the resource group have at least the minimum CPU budget. Likewise, the OS ensures that the processes in the group use no more than the maximum CPU time. Maximum values can be configured in the Execution and Machine Manifest.

Resource Group 0 is the OS System group – and is the group used by default for otherwise unallocated Application instances. Initially the System group has 100% of the available CPU time. Each "minimum" budget that is allocated to a new resource group subtracts from the time reserved for the System group.

.. note:: Unassigned Application Instances are implicitly part of the OS default System resource group and this in the same group as Execution Management itself.

Designing budgets therefore requires a balance between guaranteeing that enough time is available (the "minimum") and ensuring that CPU time is not wasted if a group does not consume minimum budget.


*****************************
Schedule and priority policy
*****************************

.. warning:: chapter under construction...

Setting scheduling policies and priorities can have a big impact on overall system behaviour, so change these parameters with care!


.. _`deploy-project-specific-config`:

*******************************************************
Deploying project specific configuration in the target
*******************************************************

XAAP Execution Management supports one mechanism for generation of the processed Execution Manifests files for use on the Target ECU: data-based configuration. The latter supports updates of the Adaptive Platform instance without rebuilding Execution Management through updates of the configuration data.

The Execution Management daemon ( exmd ) loads the configuration at runtime via FlatBuffers.

The processed configuration is contained within binary file(s). One binary file per configured Software Cluster.

.. note::

    Execution Management only starts registered Adaptive Applications. Failure to create and register an Instance object for each application instance will result in the application not being started.