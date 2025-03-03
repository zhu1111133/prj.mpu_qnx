######################
Persitency Handler
######################

.. sw_comp:: PersitencyHandler
    :id: SC_STM_PH
    :status: accepted


    This component interacts with FunctionCluster Persitency
    Calls set/get of AraPer in package librb_per to persist and get persisted value(s)
    Parameters: key, value 
        
.. des_dec:: PersitencyHandler Interactions
    :id: DD_STM_PH
    :status: accepted
    :relates_to:  SC_STM_PH
   

    This is how :need:`SC_STM_PH` and FunctionCluster Persitency interact.

    Here is a static view:

    .. uml::

        component PersitencyHandler
        interface AraPer
        PersitencyHandler . AraPer : set(key, value) 
        PersitencyHandler . AraPer : get(key) 

    Here is a dynamic view:

    .. uml:: ./persistencyhandler.puml