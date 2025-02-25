.. _swcdd-use-cases:

Use Cases
=========

.. TIP::

    The use cases should describe what other actors (user, other
    applications, testers, …) expect from the subsystem and they shall
    consider the standard (non-error) behavior as well as expected error
    cases and if available also critical behavior which may cause
    instable behavior (e.g. race conditions, non-standard situations
    which need to be analyzed in detail). Possible misuse of the object
    of this document has to be discovered, documented and escalated to
    the responsible head of department. Use unique namings for the use
    cases and reuse it in later chapters too, where the use cases will
    be reflected (dynamic description). See Example below. The use cases
    shall be grouped by the defined architecture driving groups of
    requirements.

    **Tailoring:** The number of use cases can differ with respect to
    the criticality as identified by the risk management and/or SWAD.
    With this number of use cases also the number of dynamic
    descriptions differ (see later sections of the template).

Description of all major use cases derived from the architecture driving
groups of requirements and Design Quality Attributes with respect to the
criticality of the subsystem/SWCDD as identified by the risk management
and/or SWAD. The use cases will be referenced in later chapters of this
document (e.g. Dynamic) and can be used as input for test
specifications.

.. include:: swcdd_key_injection_01_Usecases.rst
.. include:: swcdd_secure_update_01_Usecases.rst
.. include:: swcdd_efuse_01_Usecases.rst
.. include:: swcdd_secure_compiler_option_01_Usecases.rst
.. include:: swcdd_secure_access_01_Usecases.rst
.. include:: swcdd_kms_tool_mcu_01_Usecases.rst
.. include:: swcdd_jtag_protection_01_Usecases.rst
.. include:: swcdd_secure_lifecycle_01_Usecases.rst

