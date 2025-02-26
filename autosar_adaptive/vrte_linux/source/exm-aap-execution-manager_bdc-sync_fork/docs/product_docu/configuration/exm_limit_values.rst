.. _`exm_limit_values`:

*********************************
Execution management limit values
*********************************

.. note::
    The following table shows the current hard coded limits for several elements

.. warning::
    Most of those limits have not been tested, and therefore it cannot be guaranteed, that the Execution Management will properly handle those limit values.

+---------------------------------------------+------------+--------------+--------------------------------------------------------------------------------+
| Area                                        | Min value  | Max value    | comments                                                                       |
+=============================================+============+==============+================================================================================+
| Modelled Processes                          |     0      | 80 (!)       | Current restriction to 40! See :ref:`known_restrictions<known_restrictions>`   |
+---------------------------------------------+------------+--------------+--------------------------------------------------------------------------------+
| Function Groups                             |     0      | 40 (!)       | Maximum value never tested.                                                    |
+---------------------------------------------+------------+--------------+--------------------------------------------------------------------------------+
| FunctionGroupStates per FunctionGroup       |     0      | 20 (!)       | Maximum value never tested.                                                    |
+---------------------------------------------+------------+--------------+--------------------------------------------------------------------------------+
| Processes per FunctionGroupState            |     0      | 80 (!)       | Maximum value never tested.                                                    |
+---------------------------------------------+------------+--------------+--------------------------------------------------------------------------------+



