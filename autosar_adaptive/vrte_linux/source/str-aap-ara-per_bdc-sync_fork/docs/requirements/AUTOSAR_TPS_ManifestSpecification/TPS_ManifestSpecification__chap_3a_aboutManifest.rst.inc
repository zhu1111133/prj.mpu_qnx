About Manifest
==============

This chapter shall clarify the definition of the term `Manifest`_ in the context of the *AUTOSAR adaptive platform*.

.. sw_req:: Definition of the term Manifest
   :id: TPS_MANI_01000
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   A *Manifest*\ _`Manifest` represents a piece of AUTOSAR model description that is created to support the configuration
   of an *AUTOSAR adaptive platform* product and which is uploaded to the *AUTOSAR adaptive platform* product, potentially
   in combination with other artifacts (like binary files) that contain executable code to which the `Manifest`_ applies.

   (`RS_MANI_00015`_)

   .. verify:: Implicit verification
      :id: VC_TPS_MANI_01000

      Implicitly verified by each BT test case using a manifest.

It is important to stress the fact that the usage of a `Manifest`_ is indeed strictly limited to the *AUTOSAR adaptive
platform* and that there is no use case to port the concept to the *AUTOSAR classic platform*.

