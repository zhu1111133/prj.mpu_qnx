.. 
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Diagnose Plugin/Adapter Generator
=================================


Dependencies
------------


CMD Version
~~~~~~~~~~~

- Python3 (tested with Python3.6 + Python3.7)


GUI Version
~~~~~~~~~~~

- Python3 (tested with Python3.6 + Python3.7)
- TKinter


Utilization CMD Version
-----------------------

The CMD Version just needs a Type and a Name, all dependencies are queried at runtime.

To generate a Custom Plugin called Foo:

.. code-block:: bash

   python3 generator.py -t Plugin -n Foo -c Custom


To generate a Core Plugin called Foo:


.. code-block:: bash

   python3 generator.py -t Plugin -n Foo -c Core

To generate a Custom Adapter called Foo:


.. code-block:: bash

   python3 generator.py -t Adapter -n Foo -c Custom


To generate a Core Adapter called Foo:

.. code-block:: bash

   python3 generator.py -t Adapter -n Foo -c Core


Showing help menu:


.. code-block:: bash

   python3 generator.py -h


Utilization GUI Version
-----------------------

To use the GUI version, execute:


.. code-block:: bash

   python3 generatorGUI.py


OPL
===
