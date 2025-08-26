.. test_spec:: AliveSupervision_IsRunningWithTwoClientsForFourCycles_AtLeastFourCheckpointsReportedAndNoErrorLogsArePrinted
   :id: TS_COMPONENT_SUPERVISIONHANDLER_FOUR_CLIENTS_PASS
   :status: accepted
   :tests: SC_STM_SUPERVISION_HANDLER,
           SC_PLUGIN_INTERFACE_PHMREPORTER

      The component test performs tests for the following supervisions.

         Alive-Supervision

            #. Start the Alive-Supervision with two registered clients.

               Check if the "alive" checkpoint is periodically reported to the PHM.

.. test_spec:: AliveSupervision_IsRunningWhileTheFirstOfTwoClientsIsForcefullyStoppedAfterTwoCycles_CheckpointReportingStopsAfterTwoOrThreeCyclesAndErrorLogsPrinted
   :id: TS_COMPONENT_SUPERVISIONHANDLER_FIRST_CLIENT_STOPPEN
   :status: accepted
   :tests: SC_STM_SUPERVISION_HANDLER,
           SC_PLUGIN_INTERFACE_PHMREPORTER

      The component test performs tests for the following supervisions.

         Alive-Supervision

            #. Start the Alive-Supervision with two registered clients and forcefully stop the first client.

               Check if the Alive-Supervision stops the reporting of the "alive" checkpoint to the PHM.

.. test_spec:: AliveSupervision_IsRunningWhileTheSecondOfTwoClientsIsForcefullyStoppedAfterTwoCycles_CheckpointReportingStopsAfterTwoOrThreeCyclesAndErrorLogsPrinted
   :id: TS_COMPONENT_SUPERVISIONHANDLER_SECOND_CLIENT_STOPPEN
   :status: accepted
   :tests: SC_STM_SUPERVISION_HANDLER,
           SC_PLUGIN_INTERFACE_PHMREPORTER

      The component test performs tests for the following supervisions.

         Alive-Supervision

            #. Start the Alive-Supervision with two registered clients and forcefully stop the second client.

               Check if the Alive-Supervision stops the reporting of the "alive" checkpoint to the PHM.
