.. test_spec:: Validate whether Crc_CalculateCRC functions work as specified
   :id: TS_BT_CALCULATE_CRC
   :status: accepted
   :tests: SWS_CRC_00002, SWS_CRC_00003, SWS_CRC_00014, SWS_CRC_00015, SWS_CRC_00016, SWS_CRC_00019,
           SWS_CRC_00020, SWS_CRC_00030, SWS_CRC_00031, SWS_CRC_00032, SWS_CRC_00041, SWS_CRC_00042,
           SWS_CRC_00043, SWS_CRC_00044, SWS_CRC_00052, SWS_CRC_00053, SWS_CRC_00054, SWS_CRC_00055,
           SWS_CRC_00056, SWS_CRC_00057, SWS_CRC_00058, SWS_CRC_00059, SWS_CRC_00061, SWS_CRC_00062,
           SWS_CRC_00063, SWS_CRC_00064
   :satisfied_by: TR_BT_CALCULATE_CRC8, TR_BT_CALCULATE_CRC8H2F, TR_BT_CALCULATE_CRC16, TR_BT_CALCULATE_CRC32, TR_BT_CALCULATE_CRC32P4, TR_BT_CALCULATE_CRC64


   **Test Design**

      This test verifies that the function Crc_CalculateCRC functions work as specified

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``CalculateCRC`` function is called with data bytes {00, 00, 00, 00}
      - Scenario 2: ``CalculateCRC`` function is called with data bytes {F2, 01, 83}
      - Scenario 3: ``CalculateCRC`` function is called with data bytes {0F, AA, 00, 55}
      - Scenario 4: ``CalculateCRC`` function is called with data bytes {00, FF, 55, 11}
      - Scenario 5: ``CalculateCRC`` function is called with data bytes {33, 22, 55, AA, BB, CC, DD, EE, FF}
      - Scenario 6: ``CalculateCRC`` function is called with data bytes {92, 6B, 55}
      - Scenario 7: ``CalculateCRC`` function is called with data bytes {FF, FF, FF, FF}
      - Scenario 8: ``CalculateCRC`` function is called with a nullptr ``Crc_DataPtr``
      - Scenario 9: ``CalculateCRC`` function is called, split into two calls

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Parametrized Scenarios

        Scenarios 1 to 8 are parametrized, where the variables parameters are the enum ``func`` representing the function name to be called, and the array
        ``expectedRetVals`` representing the expected return values for scenarios 1 to 7 for the given function:

        ================  ==============================================================================================================================================
        func              expectedRetVals
        ================  ==============================================================================================================================================
        CalculateCRC8     { 0x59, 0x37, 0x79, 0xB8, 0xCB, 0x8C, 0x74 }
        CalculateCRC8H2F  { 0x12, 0xC2, 0xC6, 0x77, 0x11, 0x33, 0x6C }
        CalculateCRC16    { 0x84C0, 0xD374, 0x2023, 0xB8F9, 0xF53F, 0x0745, 0x1D0F }
        CalculateCRC32    { 0x2144DF1C, 0x24AB9D77, 0xB6C9B287, 0x32A06212, 0xB0AE863D, 0x9CDEA29B, 0xFFFFFFFF }
        CalculateCRC32P4  { 0x6FB32240, 0x4F721A25, 0x20662DF8, 0x9BD7996E, 0xA65A343D, 0xEE688A78, 0xFFFFFFFF }
        CalculateCRC64    { 0xF4A586351E1B9F4B, 0x319C27668164F1C6, 0x54C5D0F7667C1575, 0xA63822BE7E0704E6, 0x701ECEB219A8E5D5, 0x5FAA96A9B59F3E4E, 0xFFFFFFFF00000000 }
        ================  ==============================================================================================================================================


      - Scenario 1: ``Crc_CalculateCRC`` function is called with data bytes {00, 00, 00, 00}

        #. Call Crc_CalculateCRC with data bytes {00, 00, 00, 00}

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 4, 0, true);``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x00, 0x00, 0x00, 0x00}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[0]}}``

      - Scenario 2: ``Crc_CalculateCRC`` function is called with data bytes {F2, 01, 83}

        #. Call Crc_CalculateCRC with data bytes {F2, 01, 83}

           **Description**

              Call function ``{{func}}`` with arguments ``(dataPtr, 3, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0xF2, 0x01, 0x83}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[1]}}``

      - Scenario 3: ``Crc_CalculateCRC`` function is called with data bytes {0F, AA, 00, 55}

        #. Call Crc_CalculateCRC with data bytes {0F, AA, 00, 55}

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 4, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x0F, 0xAA, 0x00, 0x55}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[2]}}``

      - Scenario 4: ``Crc_CalculateCRC`` function is called with data bytes {00, FF, 55, 11}

        #. Call Crc_CalculateCRC with data bytes {00, FF, 55, 11}

           **Description**

              Call``{{func}}`` with arguments ``(dataPtr, 4, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x00, 0xFF, 0x55, 0x11}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[3]}}``

      - Scenario 5: ``Crc_CalculateCRC`` function is called with data bytes {33, 22, 55, AA, BB, CC, DD, EE, FF}

        #. Call Crc_CalculateCRC with data bytes {33, 22, 55, AA, BB, CC, DD, EE, FF}

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 9, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[4]}}``

      - Scenario 6: ``Crc_CalculateCRC`` function is called with data bytes {92, 6B, 55}

        #. Call Crc_CalculateCRC with data bytes {92, 6B, 55}

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 3, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x92, 0x6B, 0x55}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[5]}}``

      - Scenario 7: ``Crc_CalculateCRC`` function is called with data bytes {FF, FF, FF, FF}

        #. Call Crc_CalculateCRC with data bytes {FF, FF, FF, FF}

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 4, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0xFF, 0xFF, 0xFF, 0xFF}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[6]}}``

      - Scenario 8: ``Crc_CalculateCRC`` function is called with a nullptr ``Crc_DataPtr``

        #. Call Crc_CalculateCRC with a nullptr

           **Description**

              Call ``{{func}}`` with arguments ``(nullptr, 0, 0, true)``

           **Expected Result**

              Function returns the hexadecimal value ``0``

      - Scenario 9: ``CalculateCRC`` function is called, split into two calls

        #. Call Crc_CalculateCRC with the data bytes {33, 22, 55, AA}

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 4, 0, true)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}``

           **Expected Result**

              Function succeeds and returns result ``firstCallResult``

        #. Call Crc_CalculateCRC with the 5 data bytes {BB, CC, DD, EE, FF}, using the result from the previous call as start value

           **Description**

              Call ``{{func}}`` with arguments ``(dataPtr, 5, firstCallResult, false)``, where ``dataPtr`` contains the hexadecimal
              data bytes ``{0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}``

           **Expected Result**

              Function returns the hexadecimal value ``{{expectedRetVals[4]}}``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtCalculateCRC`` and execute ``run.sh``

         **Expected Result**
              .. code::

                 Execution of the binary 'BtCalculateCRC' with filter 'BtCalculateCRC8' was successful
                 Execution of the binary 'BtCalculateCRC' with filter 'BtCalculateCRC8H2F' was successful
                 Execution of the binary 'BtCalculateCRC' with filter 'BtCalculateCRC16' was successful
                 Execution of the binary 'BtCalculateCRC' with filter 'BtCalculateCRC32' was successful
                 Execution of the binary 'BtCalculateCRC' with filter 'BtCalculateCRC32P4' was successful
                 Execution of the binary 'BtCalculateCRC' with filter 'BtCalculateCRC64' was successful

            - File ``BtCalculateCRC_CRC8.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCalculateCRC_CRC8H2F.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCalculateCRC_CRC16.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCalculateCRC_CRC32.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCalculateCRC_CRC32P4.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtCalculateCRC_CRC64.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)

            - File ``BtCalculateCRC_CRC8_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
            - File ``BtCalculateCRC_CRC8H2F_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
            - File ``BtCalculateCRC_CRC16_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
            - File ``BtCalculateCRC_CRC32_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
            - File ``BtCalculateCRC_CRC32P4_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
            - File ``BtCalculateCRC_CRC64_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
