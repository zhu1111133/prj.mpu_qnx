Service Deployment detailed design
########################################

E2E protection for S2S events
*************************************

Provide S2S E2E protectors for send s2s events.
================================================

The following diagram illustrates sequence that provides S2S E2E protectors to S2S events when createSkeleton is executed.
S2S E2E protectors is created by genrator code that generated from arxml.

.. uml:: s2s_e2e_create_skeleton.puml

Provide S2S E2E checkers for recieve s2s events.
================================================

The following diagram illustrates sequence that provides S2S E2E checkers to S2S events when createProxy is executed.
S2S E2E checkers is created by genrator code that generated from arxml.

.. uml:: s2s_e2e_create_proxy.puml

