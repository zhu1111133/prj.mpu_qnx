Design Decisions
================

.. des_dec:: Framework (De-)Inititialization
   :id: DD_SW_FW_INIT
   :status: accepted
   :relates_to: SC_ARA_CORE_InitializationFramework

        This is how :need:`SC_ARA_CORE_InitializationFramework` is used.

        Here is a static view:

        .. uml::

            component CoreTypes
            component AdaptiveProcess
            interface InitDeinit
            AdaptiveProcess . InitDeinit : uses
            InitDeinit - CoreTypes

        Here is a dynamic view for Initialize():

        .. uml::

            AdaptiveProcess -> CoreTypes: Initialize()
            CoreTypes -> CoreTypes: Enumerate shared objects in AdaptiveProcess which export\nara_core_fcinit and ara_core_fcdeinit functions.
            loop for each shared object
            CoreTypes -> SO : ara_core_fcinit()
            CoreTypes <- SO
            end
            CoreTypes --> AdaptiveProcess: OK

        Here is a dynamic view for Deinitialize():

        .. uml::

            AdaptiveProcess -> CoreTypes: Deinitialize()
            loop for each shared object
            CoreTypes -> SO : ara_core_fcdeinit()
            CoreTypes <- SO
            end
            CoreTypes --> AdaptiveProcess: OK

.. des_dec:: Abnormal Process Termination
   :id: DD_SW_FW_TERMINATION
   :status: accepted
   :relates_to: SC_ARA_CORE_AbortHandler

        This is how :need:`SC_ARA_CORE_AbortHandler` is used.

        Here is a static view:

        .. uml::

            component CoreTypes
            component AdaptiveProcess
            interface Abort
            AdaptiveProcess . Abort : uses
            Abort - CoreTypes

        Here is a dynamic view:

        .. uml::

            opt
                AdaptiveProcess -> CoreTypes: SetAbortHandler()
                CoreTypes -> CoreTypes: Store abort handler
                CoreTypes -> AdaptiveProcess: return old abort handler
            end
            ...
            AdaptiveProcess -> AdaptiveProcess: Unrecoverable error encountered
            AdaptiveProcess -> CoreTypes: Abort()
            CoreTypes -> stderr: Print passed-in error message
            CoreTypes <- stderr:
            opt
            CoreTypes -> CoreTypes: Call installed abort handler
            end
            CoreTypes -> std: abort()

.. des_dec:: Future::then Implementation
   :id: DD_SW_FW_FUTURE_THEN
   :status: verified
   :relates_to: SC_ARA_CORE_Future

        This is how :need:`SC_ARA_CORE_Future`::then() is used.

        Here is a static view:

        .. uml::

            component CoreTypes
            component AdaptiveProcess

            interface Future
            AdaptiveProcess . Future : uses
            Future - CoreTypes

        Here is a dynamic view:

        .. uml:: future-then.puml
