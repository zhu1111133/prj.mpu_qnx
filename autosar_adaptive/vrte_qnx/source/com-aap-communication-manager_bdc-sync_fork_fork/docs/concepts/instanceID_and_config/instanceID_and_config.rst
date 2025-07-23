***************************************
Concept: Instance ID and configuration
***************************************

There are several options on how to use instance identifiers (instID) in ``ara::com``.


Instance ID as pure identifier
===============================
The first, most obvious use, is to deliver a pure instance identifier, i.e. some ID for the instance to be used.
Then, the Proxy or Skeleton class needs to look up this Id in some config registry / config file to get the right configuration.
This applies both for a skeleton ctor and a proxy FindService call.

Instance ID as configuration container
=======================================
As an alternative, it would be possible to view the instance ID as some kind of container for storing / referencing the full configuration for this particular instance.

In case of skeleton construction, this would allow for "static configuration" in the sense that the service configuration is coded explicitly into the application.

.. code:: C++

    int myAppMain() {
        ServiceIPCConfig myConfig("name", 213, );
        InstanceId myInstance("my instance name", ID, myConfig);
        Skeleton mySkeleton(myInstance);
    }

With instance specifier, the instance ID with the right config could be read out immediately.
For finding services, one could still apply the same concept, with the limitation that identifiers handed into the Find call are incomplete, i.e. have no configuration referenced.
When specific instances are returned, the config information should be added, either within the searching app, or in the SD daemon, passing on config information from the service provider.

The last idea would allow for true service discovery in the sense that no information of a used service needs to be available up front (except for a service ID), it will all be loaded during SD.
