.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

================
InterfaceManager
================

The InterfaceManager is the central class for management of notifiers and listeners.

----------------------------------------
Static structure of ``InterfaceManager``
----------------------------------------

.. uml:: ../../model/InterfaceManagement/static_structure_interface_management.plantuml
   :caption: Static structure of InterfaceManager

The class diagram above shows the structure of the class ``InterfaceManager`` and its related classes.
The boxes in grey ( ``MyInterfaceListener`` , ``MyInterfaceNotifier`` , ``MyInterfaceListenerImpl`` and ``MyInterface`` )
are placeholders for classes which have to be created when using this Notifier-Listener-Concept. 

Hint: A special meaning has the placeholder class ``MyInterfaceListenerImpl``. If an abstract interface declares many pure virtual methods
this derived class can provide default implementations for all methods of their base class. Listener-Classes which are derived from 
such an 'Impl'-Class instead of its abstract base class only need to override methods they are interested in. This is a common pattern which is used at many places 
in DiagnosticManager to avoid superfluous and redundant implementations of methods with default behavior.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Methods and Functions for access ``InterfaceManager``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

There are methods in ``class InterfaceManager`` and similar functions directly in the namespace of ``ukernel`` to access the ``InterfaceManager``.
The functions in the namespace of ``ukernel`` are there for comfort reasons: get access on the singleton ``InterfaceManager`` and 
make use of its methods. In principle it would be possible to make the same at the locations where these functions are used but this
would blow up the code and increase the possibility of making mistakes.

.. table:: Some examples
   
  +------------------------------+--------------------------------------------------------------------------------------+
  | ``ukernel``                  | ``InterfaceManager``                                                                 |
  +==============================+======================================================================================+
  | ``queryInterface()``         | Determines pointer to singleton and calls ``InterfaceManager::queryInterface()``     |
  +------------------------------+--------------------------------------------------------------------------------------+
  | ``queryListener()``          | Determines pointer to singleton and calls ``InterfaceManager::queryListener()``      |
  +------------------------------+--------------------------------------------------------------------------------------+
  | ``setInterface()``           | Determines pointer to singleton and calls ``InterfaceManager::setInterface()``       |
  +------------------------------+--------------------------------------------------------------------------------------+
  | ...                          + ...                                                                                  +
  +------------------------------+--------------------------------------------------------------------------------------+

------------------------------------------------------------------------------------------
Notifier und Listener for two clients with different InstanceIdentifiers
------------------------------------------------------------------------------------------

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Class diagram of concrete Notifier-Listener usage
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The following class diagram shows the concrete usage of the Notifier-Listener concept above.

.. uml:: ../../model/InterfaceManagement/static_structure_TestListenerTestNotifier.plantuml
   :caption: Static structure of TestNotifier and TestListener

``ITestListener`` is derived from abstract class ``Listener``. It declares some pure virtual methods which have to be implemented from
the derived classes.

``TestNotifier`` is derived from template class ``Notifier`` with ``TListenerType == ITestListener`` and from class ``ITestListener`` . 
It implements all methods from abstract base class ``ITestListener`` . In the real source code a macro is used which implements a loop 
which calls the individual method for all listeners in the Listener-Repository.

.. code-block:: c++
   :caption: Content of macro DIA_M_ADD_NOTIFIER
   :linenos:
   
   #define DIA_M_ADD_NOTIFIER_NO_ARG( funcName )                                                  \
   void funcName() override                                                                       \
   {                                                                                              \
      std::list<void*> listenerRep { mListenerRep };                                              \
      for( std::list<void*>::iterator it { listenerRep.begin() }; it != listenerRep.end(); ++it ) \
      {                                                                                           \
         if( *it ) { convertListenerType( *it )->funcName(); }                                    \
      }                                                                                           \
   }

``TestListener`` is derived from abstract class ``ITestListener`` and implements all methods from abstract base class
``ITestListener``. Here the 'real' work related to the methods will be done. 

In this example ``Interface0`` and ``Interface1`` are pointers to ``ITestListener`` . They will be determined with a call of ``queryListener()`` . A call of ``queryListener()`` 
returns a pointer to a notifier instance which is stored in the notifier repository of ``InterfaceManager`` . The fact that ``TestNotifier`` is derived from the base class
``ITestListener`` and ``Interface0`` has also the type ``ITestListener`` makes it possible that ``Client0`` accesses ``Notifier0`` without knowledge about its concrete instance.

Therefore an access on ``vOnTestMethodNoArg()`` via ``Interface0`` will lead to a call of the method ``vOnTestMethodNoArg()`` of ``Notifier0`` (using the virtual table). 
In the example ``Notifier0`` is a ``TestNotifier`` and has already an instance of ``TestListener`` in its repository (``TestListener0``). Therefore finally the method
``vOnTestMethodNoArg()`` of ``TestListener0`` will be called.

Hint: The memory of the interface pointers must not be freed here (because they point to Notifier instances which are managed by the InterfaceManager) but after a call 
of ``unsetInterfaceNotifier()`` the pointer is no longer valid and should be set to ``nullptr``. 

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Sequence chart of concrete Notifier-Listener usage
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The following sequence chart shows how Notifier, Listener and Interfaces are used with and without InstanceIdentifier. 
The sequence chart is based on the Unittest ``UTNotifier::TwoNotifierInstancesWithDifferentListeners``. 

.. uml:: ../../model/InterfaceManagement/sequence_TwoNotifierInstancesWithDifferentListeners.plantuml
   :caption: Sequence chart of Notifier und Listener for two clients with different InstanceIdentifiers

The sequence shows in the 1st and 2nd step the setup of two notifiers and two listeners. 

``Notifier0`` makes use of the default signature of method ``InterfaceManager::setInterfaceNotifier<>()`` . 
In this case the InstanceIdentifier has the default value ``0`` . 
This is compatible to existing implementations before introduction of the InstanceIdentifier.

``Listener0`` makes use of the default signature of the function ``ukernel::setInterfaceListener<>()`` . 
In this case the InstanceIdentifier has the default value ``0`` .
This is compatible to existing implementations before introduction of the InstanceIdentifier.

``Notifier 1`` makes use of the signature with a specific InstanceIdentifier of method ``InterfaceManager::setInterfaceNotifier()`` . 
In the example case the InstanceIdentifier has the value ``1`` .

``Listener 1`` makes use of the signature with a specific InstanceIdentifier of function ``ukernel::setInterfaceListener()`` . 
In the example case the InstanceIdentifier has the value ``1`` .

The sequence shows in the 3rd and 4th step the setup of two interfaces. 
One with the default signature (InstanceIdentifier is ``0`` by default) and one with the specific InstanceIdentifier ``1`` .

The sequence shows in the 5th step a call of ``vOnTestMethodNoArg()`` of ``Interface0`` . 
Due to the fact that ``Interface0`` is assigned to InstanceIdentifier 0, ``Notifier0`` and ``Listener0`` will be used for the call sequence.

The sequence shows in the 6th step a call of ``vOnTestMethodNoArg()`` of ``Interface1`` . 
Due to the fact that ``Interface0`` is assigned to InstanceIdentifier 1, ``Notifier1`` and ``Listener1`` will be used for the call sequence.

The sequence shows in the 7th step how to cleanup the listeners and notifiers.

The 8th step shows that a cleanup of an non existing InstanceIdentifier returns a failure code.
