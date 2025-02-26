Serialization Format
====================

One aspect that the definition of a `Manifest`_ has in common with other AUTOSAR model content is the standardized
serialization format.

.. sw_req:: Serialization format of the Manifest in AUTOSAR
   :id: PER_TPS_MANI_01020
   :status: accepted
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   The standardized serialization format of `Manifest`_ content in AUTOSAR is ARXML.

   Consequently, `Manifest`_ model content can be validated against the AUTOSAR XML Schema.

   (`RS_MANI_00015`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01020

      Implicitly verified by all test cases using ARXML manifests.

An important consequence of [:need:`PER_TPS_MANI_01020`] is that there is no limitation to just one \`\`manifest file''
a.k.a. \`\`the manifest''.

Content may be distributed among several physical files according to the rules given in the specification of the
AUTOSAR Generic Structure Template `DOC_TPS_2d_GenericStructureTemplate`_.

.. sw_req:: Serialization format of Manifest content on a machine
   :id: PER_TPS_MANI_01021
   :status: rejected
   :reject_reason: Not directly relevant to persistency
   :safety_level: QM
   :securityrelevant: TrueFalse

   The serialization format used to actually upload a manifest on a machine may be freely chosen by a platform supplier.

   However, the content and semantics of the original ARXML `Manifest`_ needs to be **fully preserved**.

   (`RS_MANI_00015`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01021

      <Verification criteria text>

It can be expected that in many cases the best option for the upload of the `Manifest`_ will still be ARXML because a
custom format obviously has to support the full complexity of the `Manifest`_ meta-model.

.. _`Example usage of several manifest files within one software delivery`:

.. .. figure:: img/AR_MetaModel_DOC_ManifestExample_DeploymentDiagram.png

..    Example usage of several manifest files within one software delivery

Please note that the meta-model foresees the existence of references from manifest-related meta-classes to
design-related meta-classes.

These references are created for the sake of clarity but it is not mandatory that the content of the reference actually
needs to be resolvable.

In terms of the AUTOSAR modeling approach, this translates to a decoration of these references with the stereotype
«atpUriDef». More information can be found in `DOC_TPS_2d_GenericStructureTemplate`_.

If the referenced meta-classes contain information that is relevant for the manifest level then this information is
replicated on the manifest level (such that the manifest-level model does not have to rely on the availability of
design-level information).

