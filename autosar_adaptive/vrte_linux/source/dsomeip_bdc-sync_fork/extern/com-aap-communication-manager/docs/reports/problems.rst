Problems
=========

Wrong Status
-------------------------------------------------------------------------------

Requirement has the wrong status.
It is not one of: ``new/changed``, ``in clarification``, ``accepted``, ``rejected``, ``obsolete``, ``implemented``, ``verified``

.. needtable::
    :filter:  status != 'new/changed' and status != 'accepted' and status != 'in clarification' and status != 'rejected' and status != 'obsolete' and status != 'implemented' and status != 'verified'
    :types: sw_req

Safety Level missing
-------------------------------------------------------------------------------

All accepted/implemented/verified requirements without a Safety Level

.. needtable::
    :filter: (status == 'accepted' or status == 'implemented' or status == 'verified') and safety_level == ''
    :types: sw_req
    :style: table


Architecture Element Missing
-------------------------------------------------------------------------------

All implemented/verified requirements without an architecture element

.. needtable::
    :filter: (status == 'implemented' or status == 'verified') and len(satisfied_by)==0
    :types: sw_req
    :style: table

Test Missing
----------------------------------------------------

All architecture elements without test

.. needtable::
   :filter: len(tests_back)==0
   :types: sw_bin, sw_comp
   :style: table




Requirement ToDo tags
----------------------------------------------------

todo_chili
^^^^^^^^^^

.. needtable::
    :filter: "todo_chili" in tags
    :types: sw_req

todo_404
^^^^^^^^^^

.. needtable::
    :filter: "todo_404" in tags
    :types: sw_req

todo_const
^^^^^^^^^^

.. needtable::
    :filter: "todo_const" in tags
    :types: sw_req

Requirements not 'todo_<team>' tag and not in 'new/changed'
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. needtable::
    :filter:  ("todo_const" and "todo_404" and "todo_chili") not in tags and status != 'new' and status != 'new/changed'
    :types: sw_req
