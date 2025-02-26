.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Structure of the Documentation
==============================

Each Plugin/Adapter shall contain it's own documentation. Therefore, a subfolder `doc` shall be 
used within the Plugin/Adapter folder.

| PLUGIN
| ├── docs
| │   ├── model
| │   ├── test_concepts
| │   └── user_docu
|         └── index.rst

Explanation of the Subfolders
=============================

model
-----

Diagrams like :term:`UML` shall be placed here.

UML Diagrams
~~~~~~~~~~~~

For naming convention we add the kind of diagram according to the :term:`UML` 2.5 specification.
We will use the abbreviation in the following format: <kind of diagram>[-<category>]-<description>.
The abbreviation is given in the following table.

.. list-table:: UML kind of diagram and it's abbreviation
   :widths: 25 75
   :header-rows: 1

   * - description
     - <Kind of diagram>
   * - class diagrams
     - "class" (no abbreviation available)
   * - activity diagrams
     - "activity" or "act"
   * - component diagrams
     - "component" or "cmp"
   * - deployment diagrams
     - "deployment" or "dep"
   * - interaction/sequence diagrams
     - "sequence" or "sd"
   * - package diagrams 
     - "package" or "pkg"
   * - state machine diagrams 
     - "statemachine" or "stm"


test_concepts
-------------

Here we will place Plugin/Adapter related test concepts.


user_docu
---------

User documentation for the Plugin/Adapter will be placed in this place. How to configure, interfaces 
and so on are described here.