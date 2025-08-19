###########################
Interaction
###########################

***************************
AUTOSAR Adaptive Platform
***************************

The Execution Management Functional Cluster is part of the AUTOSAR Adaptive platform. More precise is part of the Adaptive AUTOSAR Basis.

.. figure:: ./images/ap_functional_clusters.png

    Functional clusters in AUTOSAR Adaptive. Source `Link <https://www.autosar.org/standards/adaptive-platform/>`_.


******************************************
Interaction with other components
******************************************

- Depends on:
    - Operating system interface.
- Interacts with:
    - Function Cluster State Management
    - Function Cluster Update and Configuration Management
    - Spawned processes
    - Function Cluster Platform Health Management

.. uml:: diagrams/interaction_exm.puml


.. .. figure:: ./images/ExM_Interface_Actors.png

..    OUTDATED diagram! will be soon updated

******************************************
Re-used SW Component qualification
******************************************

(Status EXM 8.2.0)

List of relevant libraries, binaries and SW-Components re-used in the EXM code and impacting safety evaluation:

- Third-party library (dynamic, static) or binary: **NONE** (QM)
    - libraries used by the exm-daemon like FlatBuffers, or used for testing like GoogleTest are within the Software Tool Qualification scope.
- COTS (commercial off-the-shelf“): **NONE**
- Re-used code from the same company: **NONE**
- Open source Software: **NONE**
    - in the UT tests/common/ValidateVersionInfo.hpp the rapidjson library is still used and will be removed in #48074.
- Any other code or piece of SW, including configuration stuff, not developed internally: **NONE**

.. note::
    - The ExMConfig library and QNX library (used for the QNX security policy) are treated as SEOOC (*Safety element out of concept*)
    - They are not 3rd party libraries in the scope of the ISO 262626.
    - Information about the ExMConfig library can be read :ref:`here<exm-daemon-config>` and about the QNX security policy :ref:`here<qnx_secpol_usage>`.
