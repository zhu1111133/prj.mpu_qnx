Internal De/Initialization Details
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: dd_internal_init.puml
.. uml:: dd_internal_deinit.puml

``ara::core::Deinitialize()`` should be used even in signal handler. Reason is when using logging framework, resources are used, and for them to be correctly handled when application exits, e.g., SIGTERM, adding ``ara::core::Deinitialize()`` should taken care of resources.