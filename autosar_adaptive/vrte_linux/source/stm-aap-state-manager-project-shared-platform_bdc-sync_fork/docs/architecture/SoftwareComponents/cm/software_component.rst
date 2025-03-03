****************
ComponentManager
****************

.. sw_comp:: ComponentManager
    :id: SC_STM_CM
    :status: accepted

        This component manages internal states of Components. Interacts with Appliactions.

        **Detailed Design**

        * follow this :ref:`link<cm_detailed_design-reference-label>`
   

.. des_dec:: ComponentManager interactions
    :id: DD_STM_CM
    :status: accepted
    :relates_to:  SC_STM_CM

    This is how :need:`SC_STM_CM` , :need:`SC_STM_EH`, :need:`SC_STM_FGM`, :need:`SC_STM_CM` and `ara::PER` interact.


        Here is the static view:

        .. uml::

            package STM{
              component SM
              component EH
              interface ComponentStateRequestIF as CSR
              interface ComponentStateStatusIF as CSS
              interface RequestStateIF as RS
              component CM
              component DiagnosticMonitor as DIAM
            }

            package Application{           
              component AdaptiveApplication as AA
            }

            RS - EH : Trigger
            SM -- EH : RequestState
            EH - CM : handleEvent
            CM - CSR : ComponentStateRequest
            CSR )- AA : ComponentStateRequest
            AA - CSS : ComponentStateStatus
            CSS )-- CM : ComponentStateStatus
            CM -- DIAM : ComponentStateRequestFailed

 
    Here is the dynamic view:

    .. uml:: ../../SequenceDiagrams/external/04_21_01_Influence_Internal_States_CM.puml