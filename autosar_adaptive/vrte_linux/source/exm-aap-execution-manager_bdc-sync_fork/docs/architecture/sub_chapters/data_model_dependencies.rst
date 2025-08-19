.. ####### DATA MODEL DEPENDENCIES #######

============================================
BinaryPackage -> SWBinary -> PublicInterface
============================================

.. needflow:: Dependencies between STM binary packages, software binaries and public interfaces
   :filter: is_need and (type == "package" or type == "sw_bin" or type == "pub_if")
   :link_types: includes, relates_to, realized_by
   :show_link_names:
   :config: lefttoright
   :align: center

=======================
SwBinary -> SWComponent
=======================

.. needflow:: Dependencies between STM software binaries and software components
   :filter: is_need and (type == "sw_bin" or type == "sw_comp")
   :link_types: includes, relates_to, realized_by
   :show_link_names:
   :config: lefttoright
   :align: center

================================================
PublicInterface -> SWComponent -> DesignDesicion
================================================

.. needflow:: Dependencies between STM software components, design decisions and public interfaces
   :filter: is_need and (type == "pub_if" or type == "sw_comp" or type == "des_dec")
   :link_types: includes, relates_to, realized_by
   :show_link_names:
   :config: lefttoright
   :align: center
