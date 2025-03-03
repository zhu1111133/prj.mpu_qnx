.. _IPC_DEPLOYMENT_ROLLOUT:

Rollout of IPC Deployment
*************************

This section will explain how to configure IPC deployment.

Lets assume the following simple Service Interface.

.. image:: images/ipc-deployment/hadl-example.PNG

In the example there is a ServiceInterface with an Event, a Method, and a Field. There are also two hadl components(AdaptiveApplicationSwComponentType arxml element equivalent): app1 and app2. app1 will provide the Service Interface, and app2 will require the Service Interface.

The next step is to create the User Defined Service Interface Deployment. The User Defined elements can be placed in a new arxml file. The new arxml file can be created as following:

.. image:: images/ipc-deployment/arxml-create-1.PNG

.. image:: images/ipc-deployment/arxml-create-2.PNG

Next step will be to open the newly created arxml with the xAAP Editor:

.. image:: images/ipc-deployment/open-arxml-with-editor.PNG

Next, right click on the Deployment package and create a User Defined Service Interface Deployment:

.. image:: images/ipc-deployment/select-user-define-deployment.PNG

Next, configure the User Defined Service Interface Deployment. The short name, ServiceInterface and the ServiceId of the Deployment must be set as following:

.. image:: images/ipc-deployment/deployment-config-1.PNG

Next, create the User Defined Event, Method and Field.

.. image:: images/ipc-deployment/deployment-config-2.PNG

.. image:: images/ipc-deployment/deployment-config-3.PNG

.. image:: images/ipc-deployment/deployment-config-4.PNG

For the User Defined Event configure the short name, Service Interface Event and the Event Id.

.. image:: images/ipc-deployment/event-config.PNG

For the User Defined Method configure the short name, Service Interface Method and the Method Id.

.. image:: images/ipc-deployment/method-config.PNG

For the User Defined Field configure the short name and the Service Interface Field.

.. image:: images/ipc-deployment/field-config-1.PNG

Because the Service Interface Field has a notfier, getter and setter, configuration must be done also for those by creating childs under User Defined Field.

.. image:: images/ipc-deployment/field-config-2.PNG

For the childs of Service Interface Field, the Event/Method should be left empty.

.. image:: images/ipc-deployment/field-config-3.PNG

.. image:: images/ipc-deployment/field-config-4.PNG

.. image:: images/ipc-deployment/field-config-5.PNG

Next step will be to create the Provided and Required User Instances (The "New AR element" button can also be used):

.. image:: images/ipc-deployment/create-provided-instance.PNG

.. image:: images/ipc-deployment/create-required-instance.PNG

The configuration of the Provided and Required User Instances should look like the following:

.. image:: images/ipc-deployment/provided-instance-config.PNG

.. image:: images/ipc-deployment/required-instance-config.PNG

Next step will be to map the Provided and Required User Instances to the correct processes. This is described in :ref:`COM_CLIENT_FLATBUFFER_ROLLOUT`
