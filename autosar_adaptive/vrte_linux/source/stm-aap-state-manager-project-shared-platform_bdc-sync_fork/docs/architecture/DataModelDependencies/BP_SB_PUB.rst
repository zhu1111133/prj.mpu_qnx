===============
BP -> SB -> PUB
===============

.. needflow:: Dependencies between STM binary packages, software binaries and public interfaces
   :filter: is_need and (type == "package" or type == "sw_bin" or type == "pub_if")
   :link_types: includes, relates_to, realized_by
   :show_link_names:
   :config: lefttoright
   :align: center
