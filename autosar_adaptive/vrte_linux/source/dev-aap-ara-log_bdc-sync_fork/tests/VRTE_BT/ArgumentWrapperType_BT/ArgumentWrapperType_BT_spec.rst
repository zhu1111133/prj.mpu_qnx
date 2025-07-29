ArgumentWrapperType Tests
=========================

.. test_spec:: BT_ArgumentWrapperType
    :id: TS_BINARY_ARGUMENTWRAPPERTYPE
    :status: accepted
    :tests: SWS_LOG_00201,SWS_LOG_00203, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF
    :satisfied_by: BT_ARGUMENTWRAPPERTYPE_RESULTS

    **Test Design**

        A wrapper Argument object with given arguments is created.

    **Test Scope**

        The Arg() API provided that helps create an Argument structure instance.

    **Tests:**

        :ref:`SWS_LOG_00201 <sws_log_00201.ara::log::Arg>`

    **1. Test Case: A wrapper object of the `Argument` structure is created successfully**

        **Expected Result:**
        *A wrapper object is created successfully for Arithmetic Types*

    **2. Test Case: A wrapper object of the `Argument` structure is created successfully**

        **Expected Result:**
        *A wrapper object is created successfully for Boolean Type*

    **3. Test Case: A wrapper object of the `Argument` structure is created successfully**

        **Expected Result:**
        *A wrapper object is created successfully for StringView and String Types*

    **4. Test Case: A wrapper object of the `Argument` structure is created successfully**

        **Expected Result:**
        *A wrapper object is created successfully for Span<byte> type*

    **Tests:**

        :ref:`SWS_LOG_00203 <sws_log_00201.ara::log::Arg>`

    **1. Test Case: Support logging for Argument structure with bool type attribute**

        **Expected Result:**
        *ara::core::Argument instance with bool type attributes written to LogStream*

    **2. Test Case: Support logging for Argument structure with stringview type attribute**

        **Expected Result:**
        *ara::core::Argument instance with stringview type attributes written to LogStream*

    **3. Test Case: Support logging for Argument structure with Span<Byte> type attribute**

        **Expected Result:**
        *ara::core::Argument instance with Span<Byte> type attributes written to LogStream*

    **4. Test Case: Support logging for Argument structure with unsigned integers type attributes**

        **Expected Result:**
        *ara::core::Argument instance with unsigned integers as attributes written to LogStream*

    **5. Test Case: Support logging for Argument structure with signed integers type attributes**

        **Expected Result:**
        *ara::core::Argument instance with signed integers as attributes written to LogStream*

    **6. Test Case: Support logging for Argument structure with float type attributes**

        **Expected Result:**
        *ara::core::Argument instance with float type as attributes written to LogStream*

    **7. Test Case: Support logging for Argument structure without name & unit attribute**

        **Expected Result:**
        *ara::core::Argument instance without name and unit attribute is written to LogStream*

    **8. Test Case: Support logging for Argument structure with temporary attribute**

        **Expected Result:**
        *ara::core::Argument instance with temporary attributes is written to LogStream*
