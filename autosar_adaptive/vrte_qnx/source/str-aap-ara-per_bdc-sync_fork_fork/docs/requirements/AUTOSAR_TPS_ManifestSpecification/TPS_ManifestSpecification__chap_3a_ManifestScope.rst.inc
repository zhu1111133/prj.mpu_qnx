Scope
=====

As mentioned before, the usage of a `Manifest`_ is limited to the *AUTOSAR adaptive platform*. This does not mean,
however, that all ARXML produced in a development project that targets the *AUTOSAR adaptive platform* is automatically
considered a `Manifest`_.

In fact, the *AUTOSAR adaptive platform* is usually not exclusively used in a vehicle project.

A typical vehicle will most likely be also equipped with a number of ECUs developed on the *AUTOSAR classic platform*
and the system design for the entire vehicle will therefore have to cover both ECUs built on top of the *AUTOSAR
classic platform* and those created on top of the *AUTOSAR adaptive platform*.

.. sw_req:: Manifest content may apply to different aspects of the AUTOSAR adaptive platform
   :id: PER_TPS_MANI_01019
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_ARA_PER

   `Manifest`_ content can apply to different aspects of the model. At the moment, `Manifest`_ content can roughly be
   divided into three focus areas:

   - Application-related `Manifest`_ content describes all aspects of the deployment of an application, including - but not
     limited to - the startup configuration and the configuration of service-oriented communication endpoints on application
     level.
   - Machine-related `Manifest`_ content describes the deployment of just a machine, i.e. without any application (including
     platform modules) running on the machine.
   - Service instance-related `Manifest`_ describes how service-oriented communication on transport layer level is bound to
     endpoints in the application and (in some cases) platform software.

   (`RS_MANI_00015`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01019

      Implicitly tested by BTs with manifests

