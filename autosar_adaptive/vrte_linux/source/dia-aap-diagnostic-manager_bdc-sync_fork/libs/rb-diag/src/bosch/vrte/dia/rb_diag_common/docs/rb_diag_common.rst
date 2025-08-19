..
    Copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
    ============== -- H1
    -------------- -- H2
    ~~~~~~~~~~~~~~ -- H3
    ^^^^^^^^^^^^^^ -- H4

rb_diag_common
==============

.. sw_comp:: rb_diag_common
    :id: SC_rb_diag_common
    :status: accepted

    This component provides common functionality required by all components of the :need:`SB_rb_diag` library. For example interfaces for flatcfg access and logging.

Design Decisions
----------------

.. des_dec:: Make FlatCfgFactory::getFlatCfg function multi thread safe by introducing locking.
    :id: DD_rb_diag_common_01
    :status: accepted
    :relates_to: SC_rb_diag_common

    Make FlatCfgFactory::getFlatCfg function multi thread safe by introducing locking mechanism.

.. des_dec:: Generate flatcfg headers without dependency to arxml
    :id: DD_rb_diag_common_02
    :status: accepted
    :relates_to: SC_rb_diag_common

    The generated flatbuffer header files only depend on the structure part of the flatcfg DSL and not on the data contained in the model. Therefore we can generate the header independent from the arxml files.

FlatCfg Detailed Design
-----------------------

.. toctree::
    :maxdepth: 1

    FlatCfg