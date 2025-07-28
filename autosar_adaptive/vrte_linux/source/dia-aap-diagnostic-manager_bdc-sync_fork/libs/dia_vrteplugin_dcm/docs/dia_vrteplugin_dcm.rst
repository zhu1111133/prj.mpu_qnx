..
   Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrteplugin_dcm
====================================

.. sw_comp:: dia_vrteplugin_dcm
   :id: SC_dia_vrteplugin_dcm
   :status: accepted

   The component dia_vrteplugin_dcm interacts with core engine plugin and provides status of Diagnostic Conversation to :need:`SC_rb_diag_udsservices`.

Design Decisions
----------------

.. des_dec:: dia_vrteplugin_dcm implements ara::com interface to publish conversation status to ara::diag library
   :status: accepted
   :relates_to: SC_dia_vrteplugin_dcm

   The component :need:`SC_dia_vrteplugin_dcm` implements an ara::com service interface to publish Diagnostic Conversation status (activity status, current Diagnostic Session, active Security Level) to :need:`SC_rb_diag_udsservices`.
