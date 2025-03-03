###############################
InterfacePlugin ECUResetRequest
###############################

.. sw_comp:: Interface_ResetRequest
    :id: SC_PLUGIN_INTERFACE_ECURESET_REQUEST
    :status: draft

    .. warning:: The StateMachine approach does not implement the interaction with DIA. The integration is planned for releases newer as r24-04.  

    This component instantiates an interface towards DiagnosticManagement. It forwards 
    requests of DM to a SpecialEventHandler , which realizes all project specific steps to 
    fulfill project specific requirements for a DiagnosticReset

    .. uml::

        component Interface_ECUResetRequest
        interface  EcuResetRequest
        Interface_ECUResetRequest . EcuResetRequest : RequestReset(ResetRequestType resetType, ara::core::Optional<std::uint8_t> id, const MetaInfo &metaInfo, CancellationHandler cancellationHandler)
        Interface_ECUResetRequest . EcuResetRequest : ExecuteReset(const MetaInfo &metaInfo, CancellationHandler cancellationHandler)
        Interface_ECUResetRequest . EcuResetRequest : EnableRapidShutdown(const MetaInfo &metaInfo, bool Enable)

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_ECUResetRequest`

.. des_dec:: Interface_ResetRequest Interactions
    :id: DD_PLUGIN_INTERFACE_RESET_REQUEST_INTERACTION
    :status: draft
    :relates_to: SC_PLUGIN_INTERFACE_ECURESET_REQUEST

    This is how :need:`SC_PLUGIN_INTERFACE_ECURESET_REQUEST` and ara::diag::EcuResetRequest interact.


        Here is a static view:

        .. uml::

            package DM{           
            component [librb-diag]
            interface EcuResetRequest
            }
            package STM{
            component Interface_ECUResetRequest
            component SEH_RR
            }
            EcuResetRequest . Interface_ECUResetRequest : -
             [librb-diag] - EcuResetRequest
            Interface_ECUResetRequest . SEH_RR : acceptEvent

 
    Here is a dynamic view:

    .. uml::

        box STM
            participant Interface_ECUResetRequest
        end box
        box DM
            participant EcuResetRequest
        end box

        EcuResetRequest -> Interface_ECUResetRequest: RequestReset(ResetRequestType resetType, ara::core::Optional<std::uint8_t> id, const MetaInfo &metaInfo, CancellationHandler cancellationHandler)
        Interface_ECUResetRequest --> EcuResetRequest: OK
        EcuResetRequest -> Interface_ECUResetRequest: ExecuteReset(const MetaInfo &metaInfo, CancellationHandler cancellationHandler)

    A single call to `EnableRapidShutdown` or `RequestReset` will be *non-blocking*, until the STM internal computation is finished.
    It immediately returns a future object and the caller can wait for the promise to be set.

    Multiple calls will be accepted all at once, but the mutex in those functions will block all but the first call until the first one is finished.

External view

.. uml:: ../../SequenceDiagrams/external/11_dia_stm_reset_request.puml
    
more detailed sequences you can find here: :ref:`link<reset_request-sequences-reference-label>`
