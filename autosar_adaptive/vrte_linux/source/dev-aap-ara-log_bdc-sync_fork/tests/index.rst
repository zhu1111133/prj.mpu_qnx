*****
Tests
*****

.. toctree::
   :maxdepth: 1

   VRTE_UT/unit-tests.rst
   VRTE_SCT/component-tests.rst
   VRTE_BT/binary-tests.rst

Setup
=====

This repository uses `pytest` as the test driver.

.. code-block:: bash
   :caption: Installing pytest
   :linenos:

   pip3 install -U pytest

Execution
=========

`pytest` can be started in the tests directory through the command line exectuable.

.. code-block:: bash
   :caption: Execute pytest
   :linenos:

   cd tests
   pytest
