##################
service_deployment
##################

.. sw_comp:: service_deployment
    :id: SC_COM_SERVICE_DEPLOYMENT
    :status: accepted

    The service_deployment component takes care of creation and configuration of the content of proxies and skeletons.
    Given that creation and configuration depends on the binding type (deployment), which is configured at configuration time, dedicated implementations for the different deployments are provided.
    E.g. there's a dedicated implementation for IPC and SOME/IP.

    Content creation happens via Factory classes.
    Those factories are generic templated code depending on the element's data type.

    Detailed Design: :doc:`../../detailed_design/service_deployment/detailed_design`

****************
Design Decisions
****************

.. toctree::
    :maxdepth: 1

    ../design_decisions/design_decision_factory.rst

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_SERVICE_DEPLOYMENT" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_SERVICE_DEPLOYMENT" in tests
   :style: table
   :columns: id;status
