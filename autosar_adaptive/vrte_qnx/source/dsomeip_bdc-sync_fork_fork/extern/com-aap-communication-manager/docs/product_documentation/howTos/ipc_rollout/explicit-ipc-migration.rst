.. _EXPLICIT_IPC_MIGRATION:

**********************************************
Migration to explicit IPC including local IAM
**********************************************

*Implicit IPC* was developed to easily provide communication functionality for VRTE. However, to enable local AIM *explicit IPC* is required.
It implements communication as intended by AUTOSAR adaptive and distinguishes between design time (usage of *instance specifier*) 
and  deployment or run time (usage of *instance identifier*).

When migrating from implicit to explicit IPC you need to: 

#. re-factor code from instance identifier to instance specifier
   
   (both, on client/proxy and server/skeleton side)
   
   For implicit IPC only InstanceIdentifiers were supported, for Explicit IPC both InstanceIdentifiers and InstanceSpecifiers are 
   supported. We recommend the latter as this leaves deployment decisions to the integrator where they should be taken and not 
   fixing them in the application code.
  
#. provide a deployment (mapping) from instance specifier to instance identifier

   Main effort for platform developers is to provide the deployments for all tests-cases.
#. provide grants for a subject (process,application) to an object (interface)

.. note::
   
   *Recommendation*: Introduce explicit IPC together with local IAM.
   
   There is a global switch to enable/disable local IAM. When the customer enables local IAM, explicit IPC 
   communication without grants is blocked. 

The next section `Refactoring example`_ shows a small example how to refactor code from instance identifier to 
instance specifier. In the section :ref:`INSTANCE_SPECIFIER` you will find more details on how to derive the instance 
specifier from the AUTOSAR model. The deployment (mapping) of instance specifier with instance identifiers is described 
in :ref:`IPC_DEPLOYMENT_ROLLOUT` and there is more information on 
`local IAM <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Security/iam-common/latest/index.html>`_ and 
`Configuration of grants <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Security/iam-common/latest/docs/FC_doumentation/integration_hints.html#configuration-of-grants>`_ 
(tbd.).


Refactoring example
===================

Assuming the following interface definition:

.. code-block:: 

    package com.example{
        interface TestExample namespace com.example {
            ...
        }

Due to function overloading, you just change the instance identifier to instance specifier.

**Refactoring example** from implicit to explicit IPC on proxy side (class ``TestExampleProxy`` will be generated):

.. code-block:: c++

    /**
    * Here some code snippets for implicit IPC usage with InstanceIdentifier
    * * Proxy
    * */

    ara::core::InstanceIdentifier instance("1234"); 
    auto serviceHandles = TestExampleProxy::FindService(instance);

    if (!serviceHandles.empty()){
        TestExampleProxy exampleProxy(serviceHandles[0]);
        ...
    }
    else{
        /*error handling, no service found*/
    }


.. code-block:: c++

    /**
    * Here some code snippets for explicit IPC usage with InstanceSpecifier
    * Proxy
    */

    ara::core::InstanceSpecifier specifier("com/example/TestExample");
    auto serviceHandles = TestExampleProxy::FindService(specifier);

    if (!serviceHandles.empty()){
        TestExampleProxy exampleProxy(serviceHandles[0]);
        ...
    }
    else{
        /*error handling, no service found*/
    }

For proxy implementation you need to change the instance identifier to instance specifier. For simplicity, we only handle the 
first element of *serviceHandles*.

**Refactoring example** from implicit to explicit IPC on server side (class ``TestExampleSkeleton`` will be generated, ``TestExample`` is derived from it):

.. code-block:: c++

    /**
    * Here some code snippets for implicit IPC usage with InstanceIdentifier
    * Skeleton
    */

    TestExample testExample(ara::com::InstanceIdentifier("1234"));

    testExample.OfferService();
    ...

.. code-block:: c++

    /**
    * Here some code snippets for implicit IPC usage with InstanceSpecifier
    * Skeleton
    */

    TestExample testExample(ara::com::InstanceSpecifier("com/example/TestExample")); // attention: an instance specifier could have multiple bindings

    testExample.OfferService();
    ...

Same on server side, you need to change the instance identifier to instance specifier.

Multiple bindings
=================

The current implementation supports multiple skeleton instances for one interface and multiple instantiation of an AUTOSAR software component. Not yet supported 
is the case that the same skeleton instance offers an interface as multiple provided service instances. The most likely use-case of this would be to offer a service 
to IPC and SOME/IP at the same time. If the instance specifier maps to multiple instances we only take the first one.

If both bindings, SOME/IP and IPC, should be available for one service, there are several alternatives:

Alterative 1:
    use SOME/IP only, also for local IPC communication.

Alterative 2:
    Instantiate the skeleton twice with different instance specifier (or identifier). Map one to SOME/IP and the other to IPC.
