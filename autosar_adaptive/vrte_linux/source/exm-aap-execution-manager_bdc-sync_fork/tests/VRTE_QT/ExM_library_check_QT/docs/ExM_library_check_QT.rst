ExM_library_check_QT
=================================================

.. test_spec:: ExM_library_check_QT
   :id: TS_QT_EXM_LIBRARY_CHECK
   :status: accepted
   :tests: SWS_EM_EXT_180750

    This test verifies that the ExM binaries only link against allowed libraries for safety

    **Test Case Design**

    This test checks whether only ASIL-C certified libraries are used in the executable of the execution manager. The used libraries are read using LDD and compared with a list of allowed libraries.

    The allowed libraries are the following:

        * libc
        * libm
        * libExMConfig
        * librb-aralog
        * librb-ecucfg-small
        * librb-dlt
        * librb-json-parser

    This test is done for 2 variants:

        1. standalone
            * libc
            * libm
            * libExMConfig
        2. platform
            * libc
            * libm
            * libExMConfig
            * librb-aralog
            * librb-ecucfg-small
            * librb-dlt
            * librb-json-parser

   **Test Steps**

        1. Check the dependencies for the exm daemon (exmd)

        Expected Result:

            * The list obtained from ldd and the allowed list of libraries match for exmd

        2. heck the dependencies for an application liking against all of the provided library.

        Expected Result:

            * The list obtained from ldd and the allowed list of libraries match for libraries

