##############
Software Tests
##############

.. important::

    Due to the nature of the data-type classes implemented in ``core-types``, **please note** the following points -

    1. Since each member/interface of a data-type class has its own Requirement specified, the **Unit Tests for the data-types also function as Binary Tests**.

    2. The modelled SW Components are **only** logical collections of individual data-type classes, since the units do not directly interact with one another. Hence, **Unit Tests for the data-types also function as Component Tests**.

    3. Please refer to the Component & Binary Test Specifications for a more detailed overview.


.. toctree::
   :maxdepth: 2
   :caption: Adaptive Platform Core Tests

   VRTE_UT/unit-tests.rst
   VRTE_CT/component-tests.rst
   VRTE_BT/binary-tests.rst
