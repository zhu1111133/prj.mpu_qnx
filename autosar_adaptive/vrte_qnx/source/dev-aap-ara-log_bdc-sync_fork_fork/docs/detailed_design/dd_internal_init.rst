Internal (De-)Initialization Details
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: diagrams/dd_internal_init.puml
.. uml:: diagrams/dd_internal_deinit.puml

.. note::
    It is acceptable for ``ara::core::Deinitialize()`` to be used even inside a signal handler. The reasoning is when using
    the LOG service, certain resources allocated inside the process context are used. In order for them to be correctly
    handled when application exits, e.g., from receiving a signal like SIGTERM, invocation of ``ara::core::Deinitialize()``
    is necessary to cleanup the allocated resources in a graceful manner.
