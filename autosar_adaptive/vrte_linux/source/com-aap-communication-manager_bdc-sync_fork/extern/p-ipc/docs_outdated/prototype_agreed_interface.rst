Prototype of the agreed interface
====================================

The source code is under: ``./src/transport_prototype/``.

Open Points
--------------------------

- The Rx side still doesn't implement a Rx notification callback.
- The Rx polling mechanism doesn't support empy mailbox.


Example code
--------------------------

Sender:

.. literalinclude:: ../tests/example/node_a.cpp
  :language: c++
  :linenos:


Receiver:

.. literalinclude:: ../tests/example/node_b.cpp
  :language: c++
  :linenos:



Doxygen documentation
--------------------------

.. doxygenindex::
   :project: P-IPC
