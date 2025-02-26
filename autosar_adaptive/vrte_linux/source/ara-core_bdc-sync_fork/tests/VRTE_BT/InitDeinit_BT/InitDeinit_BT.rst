###################################
Initialize/Deinitialize Binary Test
###################################

.. test_spec:: InitDeinit Binary Test
    :id: TS_BINARY_INITDEINIT
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_10001, SWS_CORE_10002, SB_CORE-TYPES-LIB

    **Test Design:**

        We create an application with two example function cluster libraries and simulate Initialization and Deinitialization for different scenarios.

    **Test Case 'Invoke ara::core::Initialize':**
	
		**Expected Result:**
		The initialization framework is invoked without any error and the function cluster initialization functions are found.

    **Test Case 'Invoke ara::core::Deinitialize':**

        **Expected Result:**
        The de-initialization framework is invoked without any error.        
		
.. test_spec:: InitializationFramework Binary Test
    :id: TS_BINARY_InitializationFramework
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_10001, SWS_CORE_10002, SWS_AUTOSAR_CORETYPES_EXT_222736, SWS_AUTOSAR_CORETYPES_EXT_222462, SWS_AUTOSAR_CORETYPES_EXT_222559,
            SWS_AUTOSAR_CORETYPES_EXT_222464, SWS_AUTOSAR_CORETYPES_EXT_222648, SWS_AUTOSAR_CORETYPES_EXT_222465, SWS_AUTOSAR_CORETYPES_EXT_222590,
            SWS_AUTOSAR_CORETYPES_EXT_222558, SWS_AUTOSAR_CORETYPES_EXT_222567, SWS_AUTOSAR_CORETYPES_EXT_222662, SWS_AUTOSAR_CORETYPES_EXT_222564,
            SWS_AUTOSAR_CORETYPES_EXT_222384, SWS_AUTOSAR_CORETYPES_EXT_222663, SWS_AUTOSAR_CORETYPES_EXT_222589, SWS_AUTOSAR_CORETYPES_EXT_222565,
			SB_CORE-TYPES-LIB
	
	**Test Design:**

        We create an application with two example function cluster libraries and simulate initialization for different scenarios.

	**Test Case 'InitializationFramework':**
	
		**Expected Result:**
		Check that initialize/deinitialize calls the custom init functions under all conditions or return value of the custom init functions only once.
		
	**Test Case 'InitializationFramework_multiple_call':**
	
		**Expected Result:**
		Check that initialize/deinitialize calls the custom init functions under all conditions or return value of the custom init functions only once.
		
	**Test Case 'InitializationFramework_first_call':**
	
		**Expected Result:**
		Check that custom Init functions are called on first call to the API.
		
	**Test Case 'InitializationFramework_custom_call':**
	
		**Expected Result:**
		Check that a custom declared init function is called when ara::core::Initialize is called.
		
	**Test Case 'InitializationFramework_one_initialize_call':**
	
		**Expected Result:**
		Check that if the right symbol for a function is exposed in a shared object, this function is called.
		
	**Test Case 'InitializationFramework_same_signature_call':**
	
		**Expected Result:**
		Check that the same API signature can be used across different shared objects.
		
	**Test Case 'InitializationFramework_success_call':**
	
		**Expected Result:**
		Check that if you load a shared object after ara::core::Initialize has already been called, then the custom deinit function of that shared object is not called when Deinitialize() is called.
	
	**Test Case 'InitializationFramework_error_call':**
	
		**Expected Result:**
		 Check that the errors from a custom init function are propagated out in the ara::core:Initialize Result object.
	
	**Test Case 'InitializationFramework_deinit_call_once':**
	
		**Expected Result:**
		Check that in sequential call to the custom deinit functions, if one functions fails, then the other custom deinit functions are not called anymore.
	
	**Test Case 'InitializationFramework_signal_call':**
	
		**Expected Result:**
		Check that such signal exists and that a logic is in place that tries to load the dependent init functions then before calling again to the function that had the need.
	
	**Test Case 'InitializationFramework_error_message_call':**

        **Expected Result:**		
		Check that such signal exists and that initialization is interrupted with an error message in the Result.
