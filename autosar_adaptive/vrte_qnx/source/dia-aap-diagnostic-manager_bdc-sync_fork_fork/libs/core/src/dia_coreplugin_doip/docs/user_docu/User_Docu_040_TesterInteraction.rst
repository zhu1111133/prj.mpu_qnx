..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Tester Interaction
==================

In case the underlying message protocol (e.g. :term:`UDS`) does not allow multiple concurrent request,
we need to reject a new incoming request incase a request is currently processed. This handling is
depicted within the sequence :ref:`label_sequence_testerSendsRequestBeforeResponse`.

.. _label_sequence_testerSendsRequestBeforeResponse:
.. uml:: ../model/sequence_testerSendsRequestBeforeResponse.plantuml
   :caption: DoIP Tester Interaction on Multiple Concurrent Requests.