ARA_COM detailed design
================================

Instance Identifier
**********************

Users can create instance identifiers locally and use them for ``FindService`` calls on proxy side and construction on server side.
However, the expected deployment type (IPC / SOME/IP) and context (which Service?) is not known at the time of creation by the user.

The pipc service discovery, however, returns properly configured instance IDs from ``FindService`` calls and the user expects them to be comparable.

To make this possible, the instance identifier has an additional setDeploymentType function,
which allows the service classes (proxy / skeleton) to look up the deployment type and update the instance identifier accordingly.

Before this function was called, the deployment type of an instance identifier created with a string is ``UNKNOWN``.

To still allow comparison, the ``==`` is overloaded such that it tries to match ids with ``UNKNOWN`` type depending on the type it is compared with.

For further details, see the doxygen documentation.

.. doxygennamespace:: ara::com
   :project: VRTE
