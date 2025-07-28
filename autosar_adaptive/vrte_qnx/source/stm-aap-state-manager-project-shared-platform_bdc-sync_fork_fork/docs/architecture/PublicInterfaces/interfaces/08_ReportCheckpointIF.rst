######################################
InterfacePlugin ReportCheckpoint
######################################

.. sw_comp:: Interface_PHMReporter
    :id: SC_PLUGIN_INTERFACE_PHMREPORTER
    :status: accepted

    This component instantiates an interface towards PlatformHealthManagement (PHM). It sends 
    configured checkpoints (depending on incoming event) to PHM.

    .. uml::

        component SupervisedEntity
        interface  PHMReporter
        PHMReporter . SupervisedEntity : ReportCheckpoint(EnumT checkpointId))

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::eh::PhmReporter`

.. des_dec:: Interface_ReportCheckpoint Interactions
    :id: DD_PLUGIN_INTERFACE_PHMREPORTER
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_PHMREPORTER

    This is how :need:`SC_PLUGIN_INTERFACE_PHMREPORTER` and ara::phm::SupervisedEntity interact.

    Here is a static view:

    .. uml::

        package PHM{           
        component [librb-phm]
        interface SupervisedEntity
        }
        package STM{
        component PHMReporter
        }
        PHMReporter . SupervisedEntity : -
        SupervisedEntity - [librb-phm]


    Here is a dynamic view:

    .. uml::

        box STM
            participant EH
            participant PHMReporter
        end box
        box PHM
            participant SupervisedEntity
        end box

        EH -> PHMReporter: event
        PHMReporter -> SupervisedEntity: ReportCheckpoint


For more details please refer to the following sections:

- :ref:`Alive supervision concept<alive_supervision_concept>`
- :ref:`Distribution design decision<alive_toke_distribution_design_decision-reference-label>`.
