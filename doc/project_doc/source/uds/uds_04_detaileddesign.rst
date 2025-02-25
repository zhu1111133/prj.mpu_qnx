.. _uds-detail-design:

Detailed design
===============

.. hint::
    This page shall be used to describe the internal architecture of the
    SW component composed out of SW units. One shall not repeat but add all relevant details.
    Decisions taken in the construction phase shall be documented, too.

    Notes: Object models (attributes and set of operations) can be
    helpful, as well as class level state charts and pseudo code where
    applicable. Explain or reference Design Patterns if used.

This section contains details to a level needed that all important
detail design decisions are taken and the implementation can be started.
Within these given boundaries, the developer is free to make own
decisions.

.. _uds-static-design:

Static design
-------------

.. hint::
    This chapter shall describe the internal structure of the component by its SW units.

.. uml::
    :caption: Static design

    skinparam monochrome true

    package "Sample SW Component" {
        class "main.c" as main
        class "data.c" as data
        class "algo.c" as algo
        class "boundary.c" as boundary
    }

.. _uds-dynamic-design:

Dynamic design
--------------

.. hint::
    This section shall describe the dynamic behavior (e.g. algorithms, state machines..)
    of the SW units.

.. uml::
    :caption: Activity Diagram

    skinparam monochrome true

    start
    :KeyBehavior1;
    if (condition) then (yes)
        :KeyBehavior2;
    else (no)
        :KeyBehavior3;
    endif
    stop

.. uml::
    :caption: Sequence Diagram

    skinparam monochrome true

    actor "Actor 1" as actor1
    participant "main 1" as main
    actor1 -> main : invoke()
    main -> boundary: get data()
    boundary --> data: store()
    main --> algo: process()
    algo --> data: get data()
    algo --> boundary: output()

