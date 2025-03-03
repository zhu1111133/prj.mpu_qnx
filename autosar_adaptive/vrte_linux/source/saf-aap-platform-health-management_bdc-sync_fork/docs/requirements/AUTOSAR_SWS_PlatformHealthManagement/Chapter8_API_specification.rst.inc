*****************
API specification
*****************


API Header files
================

This section describes the header files of the ``ara::phm``  API.

The generated header files provide the generated types for `Supervised Entity`_ and `Health Channel`_.


.. _chap_3a_Supsed_Entity__31252fc2:

`Supervised Entity`_
--------------------

For each `Supervised Entity`_, a separate namespace is generated.

Namespaces are used to separate the definition of services from each other to prevent name conflicts and they allow to
use reasonably short names. It is recommended to define the namespace unique, e.g. by using the company domain name.

.. sw_req:: Namespace of generated header files for a Supervised Entity
   :id: SWS_PHM_01005
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented by tooling

   Based on the `ImplementationProps.symbol`_ attributes of the ordered :ref:`SymbolProps<ARMetaClass_SymbolProps>`
   aggregated by :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>`, the C++ namespace of a
   `Supervised Entity`_ shall be:


   .. code-block::

      namespace ara {
      namespace phm {

      namespace supervised_entities {

      namespace <PhmSupervisedEntityInterface.namespace[0].symbol> {
      namespace <PhmSupervisedEntityInterface.namespace[1].symbol> {
      namespace <...> {
      namespace <PhmSupervisedEntityInterface.namespace[n].symbol> {

      namespace <PhmSupervisedEntityInterface.shortName> {
      ...
      } // namespace <PhmSupervisedEntityInterface.shortName>

      } // namespace <PhmSupervisedEntityInterface.namespace[n].symbol>
      } // namespace <...>
      } // namespace <PhmSupervisedEntityInterface.namespace[1].symbol>
      } // namespace <PhmSupervisedEntityInterface.namespace[0].symbol>

      } // namespace supervised_entities

      } // namespace phm
      } // namespace ara

   with all namespace names converted to lower-case letters. These namespaces are taken from `PortInterface.namespace`_
   attribute configured under :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>`. Also, see
   "Namespace" under "Service Interface" chapter in [`DOC_TPS_2d_ManifestSpecification`_].

   (`RS_PHM_00002`_)

So an example namespace could be e.g.

``ara::phm::supervised_entities::oem:body::headlights::low_beam``

with low_beam being the name of the `Supervised Entity`_ and body, headlights and low_beam are namespaces used to
organize and uniquely identify the `Supervised Entity`_.

.. sw_req:: Folder structure for Supervised Entity files
   :id: SWS_PHM_01020
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented by tooling

   The generated header files defined by [:need:`SWS_PHM_01002`] shall be located within the folder:


   .. code-block::

      <folder>/ara/phm/supervised_entities/<namespace[0]>/.../<namespace[n]>/

   where:

   ``<folder>``  is the start folder for the ``ara::phm``  header files specific for a project or platform vendor,

   ``<namespace[0]>``  ... ``<namespace[n]>``  are the namespace names as defined in [:need:`SWS_PHM_01005`].

   (`RS_PHM_00001`_)

.. sw_req:: Generated header files for Supervised Entity
   :id: SWS_PHM_01002
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented by tooling

   The `Platform Health Management`_ shall provide one *Supervised Entity header file* for each
   :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>` defined in the input by using the file
   name ``<name>.h`` , where ``<name>``  is the
   :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>`.\ `Referrable.shortName`_

   (`RS_PHM_00001`_)

So effectively, for each `Supervised Entity`_, there is a separate generated file. There can be several `Supervised
Entity`_ in the same namespace, which results with several files in the same folder.


.. _chap_3a_Health_Chael__c63c9791:

`Health Channel`_
-----------------

The generation of files/namespaces for `Health Channel`_ is similar to the one of `Supervised Entity`_.

.. sw_req:: Namespace of generated header files for a Health Channel
   :id: SWS_PHM_01113
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   Based on the `ImplementationProps.symbol`_ attributes of the ordered :ref:`SymbolProps<ARMetaClass_SymbolProps>`
   aggregated by :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`, the C++ namespace of the `Health
   Channel`_ shall be:


   .. code-block::

      namespace ara {
      namespace phm {
      namespace health_channels {

      namespace <PhmHealthChannelInterface.namespace[0].symbol> {
      namespace <PhmHealthChannelInterface.namespace[1].symbol> {
      namespace <...> {
      namespace <PhmHealthChannelInterface.namespace[n].symbol> {

      namespace <PhmHealthChannelInterface.shortName> {
      ...
      } // namespace <PhmHealthChannelInterface.shortName>

      } // namespace <PhmHealthChannelInterface.namespace[n].symbol>
      } // namespace <...>
      } // namespace <PhmHealthChannelInterface.namespace[1].symbol>
      } // namespace <PhmHealthChannelInterface.namespace[0].symbol>

      } // namespace health_channels

      } // namespace phm
      } // namespace ara

   with all namespace names converted to lower-case letters. These namespaces are taken from `PortInterface.namespace`_
   attribute configured under :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`. Also, see
   "Namespace" under "Service Interface" chapter in [`DOC_TPS_2d_ManifestSpecification`_].

   (`RS_PHM_00002`_)

So an example namespace could be e.g.

``ara::phm::health_channels::oem::drivetrain::wheels:pressure``

with ``pressure``  being the name of the `Health Channel`_ and oem, drivetrain and wheels are namespaces used to
organize and uniquely identify the `Health Channel`_.

.. sw_req:: Folder structure for Health Channel files
   :id: SWS_PHM_01114
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   The generated header files defined by [:need:`SWS_PHM_01002`] shall be located within the folder:


   .. code-block::

      <folder>/ara/phm/health_channels/<namespace[0]>/.../<namespace[n]>/

   where:

   ``<folder>``  is the start folder for the ``ara::phm``  header files specific for a project or platform vendor,

   ``<namespace[0]>``  ... ``<namespace[n]>``  are the namespace names as defined in [:need:`SWS_PHM_01113`].

   (`RS_PHM_00001`_)

.. sw_req:: Generated header files for Health Channel
   :id: SWS_PHM_01115
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   The `Platform Health Management`_ shall provide one *Health Channel header file* for each
   :ref:`HealthChannel<ARMetaClass_HealthChannel>` defined in the input by using the file name ``<name>.h`` , where
   ``<name>``  is the :ref:`HealthChannel<ARMetaClass_HealthChannel>`.\ `Referrable.shortName`_

   (`RS_PHM_00001`_)

So effectively, for each `Health Channel`_, there is a separate generated file. There can be several `Health Channel`_
in the same namespace, which results with several files in the same folder.


API Common Data Types
=====================

This chapter describes the standardized types provided by the ``ara::phm``  API. The ``ara::phm``  API is based on the
``ara::core``  types defined in [`DOC_SWS_2d_AdaptivePlatformCore`_].


Generated Types
---------------

This chapter describes the types used by `Platform Health Management`_ which are generated dependent on the input
configuration.

An Enumeration is not a plain primitive data type, but a structural description defined with a set of custom
identifiers known as *enumerators* representing the possible values. In C++, an enumeration is a first-class object and
can take any of these enumerators as a value.


Enumeration for `Checkpoint`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For each `Supervised Entity`_, an enumeration is generated containing the corresponding `Checkpoint`_.

.. sw_req:: Enumeration for Supervised Entity
   :id: SWS_PHM_00424
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented by tooling

   For each :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>`, there shall exist the
   corresponding type declaration as:


   .. code-block::

      enum class Checkpoints : uint32_t {
        <enumerator-list>
      };

   where `<enumerator-list>`_ are the enumerators as defined by [:need:`SWS_PHM_00425`].

   (`RS_PHM_00003`_, `RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09241`_)

.. sw_req:: Definition of enumerators of Supervised Entity
   :id: SWS_PHM_00425
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented by tooling

   For each :ref:`PhmCheckpoint<ARMetaClass_PhmCheckpoint>` contained in the
   :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>`, there shall exist the corresponding
   enumeration nested in the declaration defined by [:need:`SWS_PHM_00424`] as:


   .. code-block::

        <enumeratorLiteral> = <initializer><suffix>,

   where:

   - **<enumeratorLiteral>**
         is :ref:`PhmCheckpoint<ARMetaClass_PhmCheckpoint>`.\ `Referrable.shortName`_

   - **<initializer>**
         is the :ref:`PhmCheckpoint<ARMetaClass_PhmCheckpoint>`.\ `PhmCheckpoint.checkpointId`_

   - **<suffix>**
         shall be "U".


   (`RS_PHM_00003`_, `RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09241`_)

For example, this can generate:


.. code-block::

   enum class Checkpoints : uint32_t
   {
      Initializing = 0U,
      StartupTest = 1U,
      InitializingFinished = 2U
   };

.. sw_req:: Namespace for Checkpoint
   :id: SWS_PHM_00426
   :status: rejected
   :reject_reason:
      This requirement is valid, but should be implemented by tooling

   The enumeration containing `Checkpoint`_ specified in [:need:`SWS_PHM_00424`] shall be generated in the namespace of
   the corresponding :ref:`PhmSupervisedEntityInterface<ARMetaClass_PhmSupervisedEntityInterface>` described in
   [:need:`SWS_PHM_01005`].

   (`RS_PHM_00003`_, `RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09241`_)


Enumeration for `Health Status`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The generation for `Health Channel`_ is similar to the one of `Supervised Entity`_.

For each `Health Channel`_, an enumeration is generated containing the corresponding `Health Status`_.

.. sw_req:: Enumeration for Health Channel
   :id: SWS_PHM_01118
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   For each :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`, there shall exist the corresponding
   type declaration as:


   .. code-block::

      enum class HealthStatuses : uint32_t {
         <enumerator-list>
      };

   where `<enumerator-list>`_ are the enumerators as defined by [:need:`SWS_PHM_01119`]

   (`RS_PHM_00003`_, `RS_PHM_00102`_, `RS_PHM_09257`_)


.. sw_req:: Definition of enumerators of Health Channel
   :id: SWS_PHM_01119
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   For each :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>` contained in the
   :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>`, there shall exist the corresponding
   enumeration nested in the declaration defined by [:need:`SWS_PHM_01118`] as:


   .. code-block::

      <enumeratorLiteral> = <initializer><suffix>,

   where:

   - **<enumeratorLiteral>**
         is :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>`.\ `Referrable.shortName`_

   - **<initializer>**
         is the :ref:`PhmHealthChannelStatus<ARMetaClass_PhmHealthChannelStatus>`.\ `PhmHealthChannelStatus.statusId`_

   - **<suffix>**
         shall be "U".


   (`RS_PHM_00003`_, `RS_PHM_00102`_, `RS_PHM_09257`_)


For example, this can generate:


.. code-block::

   enum class HealthStatuses : uint32_t
   {
      Low = 0U,
      High = 1U,
      Ok = 2U,
      VeryLow = 3U,
      VeryHigh = 4U
   };

.. sw_req:: Enumeration for Health Channel
   :id: SWS_PHM_01129
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   The enumeration containing HealthStatus specified in [:need:`SWS_PHM_01118`] shall be generated in the namespace of
   the corresponding :ref:`PhmHealthChannelInterface<ARMetaClass_PhmHealthChannelInterface>` described in
   [:need:`SWS_PHM_01113`]

   (`RS_PHM_00003`_, `RS_PHM_00102`_, `RS_PHM_09257`_)


Non-generated types
-------------------

This section defines the types that are non-generated.


_`LocalSupervisionStatus`\ LocalSupervisionStatus
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01136
   :id: SWS_PHM_01136
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SC_ARA_PHM_LIB,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | LocalSupervisionStatus\ _`ara::phm::LocalSupervisionStatus`                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::phm                                                                                                                |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | uint32_t                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class LocalSupervisionStatus : uint32_t {...};``                                                                           |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Values:**          | kOK= 0\ _`ara::phm::LocalSupervisionStatus.kOK`                   | Supervision is active and no failure is present.              |
   +                      +-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | kFailed= 1\ _`ara::phm::LocalSupervisionStatus.kFailed`           | A failure was detected but still within tolerance/debouncing. |
   +                      +-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | kExpired= 2\ _`ara::phm::LocalSupervisionStatus.kExpired`         | A failure was detected and qualified.                         |
   +                      +-------------------------------------------------------------------+---------------------------------------------------------------+
   |                      | kDeactivated= 4\ _`ara::phm::LocalSupervisionStatus.kDeactivated` | Supervision is not active.                                    |
   +----------------------+-------------------------------------------------------------------+---------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/supervised_entity.h"                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Enumeration of local supervision status. Scoped Enumeration of uint32_t.                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------+


   (`RS_HM_09237`_)

   .. verify:: Local Supervision State Machine - State Definition
      :id: VC_SWS_PHM_01136

      Verify type definition (header file, namespace, enum class name, type and values) by using it


_`GlobalSupervisionStatus`\ GlobalSupervisionStatus
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Enumeration of global supervision status
   :id: SWS_PHM_01137
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SC_ARA_PHM_LIB,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                                                                 |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GlobalSupervisionStatus\ _`ara::phm::GlobalSupervisionStatus`                                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::phm                                                                                                                                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | uint32_t                                                                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class GlobalSupervisionStatus : uint32_t {...};``                                                                                                                                    |
   +----------------------+--------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Values:**          | kOK= 0\ _`ara::phm::GlobalSupervisionStatus.kOK`                   | All local supervisions are in status kOK or kDeactivated.                                                              |
   +                      +--------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kFailed= 1\ _`ara::phm::GlobalSupervisionStatus.kFailed`           | At least one local supervision is in status kFailed but none in status kExpired.                                       |
   +                      +--------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kExpired= 2\ _`ara::phm::GlobalSupervisionStatus.kExpired`         | At least one local supervision is in status kExpired but the time elapsed since reaching kExpired has not exceeded the |
   |                      |                                                                    | tolerance.                                                                                                             |
   +                      +--------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kStopped= 3\ _`ara::phm::GlobalSupervisionStatus.kStopped`         | At least one local supervision is in status kExpired and the time elapsed since reaching kExpired has exceeded the     |
   |                      |                                                                    | tolerance.                                                                                                             |
   +                      +--------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | kDeactivated= 4\ _`ara::phm::GlobalSupervisionStatus.kDeactivated` | Supervision is not active.                                                                                             |
   +----------------------+--------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/supervised_entity.h"                                                                                                                                                      |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Enumeration of global supervision status. Scoped Enumeration of uint32_t.                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_HM_09237`_)

   .. verify:: Enumeration of global supervision status
      :id: VC_SWS_PHM_01137

      Verify type definition (header file, namespace, enum class name, type and values) by using it


_`SupervisedEntity`\ SupervisedEntity
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SupervisedEntity Class
   :id: SWS_PHM_01132
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SC_ARA_PHM_LIB,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +---------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**           | class                                                                                                                                                     |
   +---------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**         | SupervisedEntity\ _`ara::phm::SupervisedEntity`                                                                                                           |
   +---------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**          | namespace ara::phm                                                                                                                                        |
   +---------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**         | ``template <typename EnumT>``                                                                                                                             |
   |                     |                                                                                                                                                           |
   |                     | ``class SupervisedEntity {...};``                                                                                                                         |
   +---------------------+----------------------------------------------------------------------------------------------+------------------------------------------------------------+
   | **Template param:** | typename EnumT\ _`ARCppTemplateParam_SWS_PHM_01132.ara::phm::SupervisedEntity.typenameEnumT` | An enum type that contains a list of checkpoint identifier |
   +---------------------+----------------------------------------------------------------------------------------------+------------------------------------------------------------+
   | **Header file:**    | #include "ara/phm/supervised_entity.h"                                                                                                                    |
   +---------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**    | SupervisedEntity Class.                                                                                                                                   |
   +---------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_, `RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: SupervisedEntity Class
      :id: VC_SWS_PHM_01132

      For a configured RPortPrototype of a Supervised Entity, create an object of the class "SupervisedEntity" and then call the method "ReportCheckpoint()" by passing the
      checkpoint ID as a parameter. The SW build should pass without any issues.


_`HealthChannel`\ HealthChannel
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01122
   :id: SWS_PHM_01122
   :status: obsolete
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**           | class                                                                                                                                           |
   +---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**         | HealthChannel\ _`ara::phm::HealthChannel`                                                                                                       |
   +---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**          | namespace ara::phm                                                                                                                              |
   +---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**         | ``template <typename EnumT>``                                                                                                                   |
   |                     |                                                                                                                                                 |
   |                     | ``class HealthChannel {...};``                                                                                                                  |
   +---------------------+-------------------------------------------------------------------------------------------+-----------------------------------------------------+
   | **Template param:** | typename EnumT\ _`ARCppTemplateParam_SWS_PHM_01122.ara::phm::HealthChannel.typenameEnumT` | An enum type that contains health status Identifier |
   +---------------------+-------------------------------------------------------------------------------------------+-----------------------------------------------------+
   | **Header file:**    | #include "ara/phm/health_channel.h"                                                                                                             |
   +---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**    | HealthChannel Class.                                                                                                                            |
   +---------------------+-------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_, `RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


_`RecoveryAction`\ RecoveryAction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01140
   :id: SWS_PHM_01140
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +------------------+------------------------------------------------+
   | **Kind:**        | class                                          |
   +------------------+------------------------------------------------+
   | **Symbol:**      | RecoveryAction\ _`ara::phm::RecoveryAction`    |
   +------------------+------------------------------------------------+
   | **Scope:**       | namespace ara::phm                             |
   +------------------+------------------------------------------------+
   | **Syntax:**      | ``class RecoveryAction {...};``                |
   +------------------+------------------------------------------------+
   | **Header file:** | #include "ara/phm/recovery_action.h"           |
   +------------------+------------------------------------------------+
   | **Description:** | RecoveryAction abstract class.                 |
   +------------------+------------------------------------------------+


   (`RS_PHM_00003`_)

    .. verify:: VC_SWS_PHM_01140
      :id: VC_SWS_PHM_01140

      #. Derive a class from ara::phm::RecoveryAction, in which implement the RecoveryHandler() method.
      #. Construct an object of the derived class
      #. The software build should pass without any issues.


_`HealthChannelAction`\ HealthChannelAction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01139
   :id: SWS_PHM_01139
   :status: obsolete
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +---------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**           | class                                                                                                                                              |
   +---------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**         | HealthChannelAction\ _`ara::phm::HealthChannelAction`                                                                                              |
   +---------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**          | namespace ara::phm                                                                                                                                 |
   +---------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**         | ``template <typename EnumT>``                                                                                                                      |
   |                     |                                                                                                                                                    |
   |                     | ``class HealthChannelAction {...};``                                                                                                               |
   +---------------------+-------------------------------------------------------------------------------------------------+--------------------------------------------------+
   | **Template param:** | typename EnumT\ _`ARCppTemplateParam_SWS_PHM_01139.ara::phm::HealthChannelAction.typenameEnumT` | An enum type that contains checkpoint identifier |
   +---------------------+-------------------------------------------------------------------------------------------------+--------------------------------------------------+
   | **Header file:**    | #include "ara/phm/health_channel_action.h"                                                                                                         |
   +---------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**    | HealthChannelAction abstract class.                                                                                                                |
   +---------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


_`TypeOfSupervision`\ TypeOfSupervision
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01138
   :id: SWS_PHM_01138
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | TypeOfSupervision\ _`ara::phm::TypeOfSupervision`                                                                        |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::phm                                                                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | uint32_t                                                                                                                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class TypeOfSupervision : uint32_t {...};``                                                                       |
   +----------------------+----------------------------------------------------------------------------+---------------------------------------------+
   | **Values:**          | AliveSupervision= 0\ _`ara::phm::TypeOfSupervision.AliveSupervision`       | Supervision is of type AliveSupervision.    |
   +                      +----------------------------------------------------------------------------+---------------------------------------------+
   |                      | DeadlineSupervision= 1\ _`ara::phm::TypeOfSupervision.DeadlineSupervision` | Supervision is of type DeadlineSupervision. |
   +                      +----------------------------------------------------------------------------+---------------------------------------------+
   |                      | LogicalSupervision= 2\ _`ara::phm::TypeOfSupervision.LogicalSupervision`   | Supervision is of type LogicalSupervision.  |
   +----------------------+----------------------------------------------------------------------------+---------------------------------------------+
   | **Header file:**     | #include "ara/phm/recovery_action.h"                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Enumeration of type of supervision. Scoped Enumeration of uint32_t.                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: VC_SWS_PHM_01138
      :id: VC_SWS_PHM_01138

      Covered by code review


Daisy Chaining Related Types (Non-generated)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

`Daisy chaining`_ is not supported in this AUTOSAR release.


Error and Exception Types
^^^^^^^^^^^^^^^^^^^^^^^^^

_`chap_3a_ErrorExceptionTypes`\ The ara::phm API does not explicitly make use of C++ exceptions. The AUTOSAR
implementer is free to provide an exception-free implementation or an implementation that uses Unchecked Exceptions.
The implementer is however not allowed to define Checked Exceptions.

ara::phm API builds upon a clean separation of exception types into Unchecked Exceptions and Checked Exceptions.

The former ones (i.e., Unchecked Exceptions) can basically occur in *any* ara::phm API call, are not formally modeled
in the Manifest, and are fully implementation specific.

The latter ones (i.e., Checked Exceptions) are not used by Health Management API.


E2E Related Data Types
^^^^^^^^^^^^^^^^^^^^^^

The usage of E2E communication protection for Health Management is not standardized.


API Reference
=============


SupervisedEntity API
--------------------

`SupervisedEntity`_ API can be used to report `Checkpoint`_\ s or to query the status of a `SupervisedEntity`_.


SupervisedEntity::SupervisedEntity
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01123
   :id: SWS_PHM_01123
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_IPC,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                   |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | SupervisedEntity(const ara::core::InstanceSpecifier &instance)\                                                                            |
   |                      | _`SWS_PHM_01123.ara::phm::SupervisedEntity::SupervisedEntity`                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::phm::SupervisedEntity                                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit SupervisedEntity (const ara::core::InstanceSpecifier &instance);``                                                              |
   +----------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+
   | **Parameters (in):** | instance\ _`ARCppParam_SWS_PHM_01123.ara::phm::SupervisedEntity::SupervisedEntity.instance` | instance specifier of the supervised entity. |
   +----------------------+---------------------------------------------------------------------------------------------+----------------------------------------------+
   | **Header file:**     | #include "ara/phm/supervised_entity.h"                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Creation of a SupervisedEntity.                                                                                                            |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09240`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: VC_SWS_PHM_01123
      :id: VC_SWS_PHM_01123

      #. Create an instance of the class "SupervisedEntity" where the instance specifier is known by the Platform Health Management.
      #. Call a public interface of the "SupervisedEntity" class (e.g. ReportCheckpoint())


Note that additionally process Identification information is necessary. This has to be obtained by the constructor.

.. sw_req:: SWS_PHM_01212
   :id: SWS_PHM_01212
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SC_ARA_PHM_LIB,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +------------------+----------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                       |
   +------------------+----------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | SupervisedEntity(const SupervisedEntity &se)\ _`SWS_PHM_01212.ara::phm::SupervisedEntity::SupervisedEntity`    |
   +------------------+----------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::SupervisedEntity                                                                               |
   +------------------+----------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::SupervisedEntity (const ara::phm::SupervisedEntity &se)=delete;``                                  |
   +------------------+----------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/supervised_entity.h"                                                                         |
   +------------------+----------------------------------------------------------------------------------------------------------------+
   | **Description:** | The copy constructor for SupervisedEntity shall not be used.                                                   |
   +------------------+----------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09240`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: VC_SWS_PHM_01212
      :id: VC_SWS_PHM_01212

      Covered by code review

.. sw_req:: SWS_PHM_01214
   :id: SWS_PHM_01214
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SC_ARA_PHM_LIB,
      SB_EXE_RB-PHMD,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_IPC,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | SupervisedEntity(SupervisedEntity &&se)\ _`SWS_PHM_01214.ara::phm::SupervisedEntity::SupervisedEntity`                     |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::SupervisedEntity                                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::SupervisedEntity (ara::phm::SupervisedEntity &&se) noexcept;``                                                 |
   +-----------------------+---------------------------------------------------------------------------------+------------------------------------------+
   | **Parameters (in):**  | se\ _`ARCppParam_SWS_PHM_01214.ara::phm::SupervisedEntity::SupervisedEntity.se` | The SupervisedEntity object to be moved. |
   +-----------------------+---------------------------------------------------------------------------------+------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/supervised_entity.h"                                                                                     |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move constructor for SupervisedEntity.                                                                                     |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09240`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: VC_SWS_PHM_01214
      :id: VC_SWS_PHM_01214

      #. Create an instance of the class "SupervisedEntity" were the instance specifier is known by the Platform Health Management.
      #. Move construct a second instance of the SupervisedEntity class by passing the reference of the previously created object.
      #. Call the public interfaces of the "SupervisedEntity" class (e.g. ReportCheckpoint()) using the move constructed object
      #. Verify that the public interfaces are executed successfully.
      #. Call the public interfaces of the "SupervisedEntity" class (e.g. ReportCheckpoint()) using the first object (source object)
      #. Verify that the public interfaces are not executed successfully.



SupervisedEntity::ReportCheckpoint
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`SupervisedEntity.ReportCheckpoint`

.. sw_req:: Report checkpoint
   :id: SWS_PHM_01127
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_IPC,
      SC_BOSCH_VRTE_SAF_TIMERS,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ReportCheckpoint(EnumT checkpointId)\ _`SWS_PHM_01127.ara::phm::SupervisedEntity::ReportCheckpoint`                          |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::SupervisedEntity                                                                                             |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ReportCheckpoint (EnumT checkpointId) noexcept;``                                                                     |
   +-----------------------+-----------------------------------------------------------------------------------------------------+------------------------+
   | **Parameters (in):**  | checkpointId\ _`ARCppParam_SWS_PHM_01127.ara::phm::SupervisedEntity::ReportCheckpoint.checkpointId` | checkpoint identifier. |
   +-----------------------+-----------------------------------------------------------------------------------------------------+------------------------+
   | **Return value:**     | None                                                                                                                         |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/supervised_entity.h"                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Reports an occurrence of a Checkpoint.                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: Report checkpoint
      :id: VC_SWS_PHM_01127

      Verify interface definition (header file and class member function) by using it


SupervisedEntity::~SupervisedEntity
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SupervisedEntity Destructor
   :id: SWS_PHM_01211
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_IPC,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +-----------------------+---------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**           | ~SupervisedEntity()\ _`SWS_PHM_01211.ara::phm::SupervisedEntity::SupervisedEntity`    |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::SupervisedEntity                                                      |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**           | ``~SupervisedEntity () noexcept;``                                                    |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/supervised_entity.h"                                                |
   +-----------------------+---------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of a SupervisedEntity.                                                     |
   +-----------------------+---------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09240`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: Verify SupervisedEntity destructor
      :id: VC_SWS_PHM_01211

      Covered by code review


SupervisedEntity::Operator=
^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SupervisedEntity Copy operator
   :id: SWS_PHM_01213
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SC_ARA_PHM_LIB,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +------------------+-------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                        |
   +------------------+-------------------------------------------------------------------------------------------------+
   | **Symbol:**      | operator=(const SupervisedEntity &se)\ _`SWS_PHM_01213.ara::phm::SupervisedEntity::operator`    |
   +------------------+-------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::SupervisedEntity                                                                |
   +------------------+-------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::SupervisedEntity& operator= (const ara::phm::SupervisedEntity &se)=delete;``        |
   +------------------+-------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/supervised_entity.h"                                                          |
   +------------------+-------------------------------------------------------------------------------------------------+
   | **Description:** | The copy assignment operator for SupervisedEntity shall not be used.                            |
   +------------------+-------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09240`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: Verify SupervisedEntity Copy operator
      :id: VC_SWS_PHM_01213

      Covered by code review

.. sw_req:: SupervisedEntity move operator
   :id: SWS_PHM_01215
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SB_PHM-LIB,
      SB_EXE_RB-PHMD,
      SC_ARA_PHM_LIB,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_IPC,
      PUB_ARA_PHM_SUPERVISEDENTITY

   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator=(SupervisedEntity &&se)\ _`SWS_PHM_01215.ara::phm::SupervisedEntity::operator`                            |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::SupervisedEntity                                                                                   |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::SupervisedEntity& operator= (ara::phm::SupervisedEntity &&se) noexcept;``                              |
   +-----------------------+-------------------------------------------------------------------------+------------------------------------------+
   | **Parameters (in):**  | se\ _`ARCppParam_SWS_PHM_01215.ara::phm::SupervisedEntity::operator.se` | The SupervisedEntity object to be moved. |
   +-----------------------+-------------------------------------------------------------------------+------------------------------------------+
   | **Return value:**     | SupervisedEntity &                                                      | The moved SupervisedEntity object.       |
   +-----------------------+-------------------------------------------------------------------------+------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                           |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/supervised_entity.h"                                                                             |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move assignment operator for SupervisedEntity.                                                                     |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09254`_, `RS_PHM_09240`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: Verify SupervisedEntity move operator
      :id: VC_SWS_PHM_01215

      #. Create two instances of the class "SupervisedEntity" where the instance specifiers are known by the Platform Health Management.
      #. Move assign the second instance of the SupervisedEntity class by passing the reference of the first object.
      #. Call the public interfaces of the "SupervisedEntity" class (e.g. ReportCheckpoint()) using the move assigned object
      #. Verify that the public interfaces are executed successfully.
      #. Call the public interfaces of the "SupervisedEntity" class (e.g. ReportCheckpoint()) using the first object (source object)
      #. Verify that the public interfaces are not executed successfully.


HealthChannel API
-----------------


HealthChannel::HealthChannel
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: HealthChannel Constructor
   :id: SWS_PHM_00457
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec


   +----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | HealthChannel(const ara::core::InstanceSpecifier &instance)\ _`SWS_PHM_00457.ara::phm::HealthChannel::HealthChannel`             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::phm::HealthChannel                                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit HealthChannel (const ara::core::InstanceSpecifier &instance);``                                                       |
   +----------------------+---------------------------------------------------------------------------------------+------------------------------------------+
   | **Parameters (in):** | instance\ _`ARCppParam_SWS_PHM_00457.ara::phm::HealthChannel::HealthChannel.instance` | instance specifier of the health channel |
   +----------------------+---------------------------------------------------------------------------------------+------------------------------------------+
   | **Header file:**     | #include "ara/phm/health_channel.h"                                                                                              |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Creation of a HealthChannel.                                                                                                     |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


Note that additionally process Identification information is necessary. This has to be obtained by the constructor.

.. sw_req:: SWS_PHM_01222
   :id: SWS_PHM_01222
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +------------------+---------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                |
   +------------------+---------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | HealthChannel(const HealthChannel &channel)\ _`SWS_PHM_01222.ara::phm::HealthChannel::HealthChannel`    |
   +------------------+---------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::HealthChannel                                                                           |
   +------------------+---------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::HealthChannel (const ara::phm::HealthChannel &channel)=delete;``                            |
   +------------------+---------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/health_channel.h"                                                                     |
   +------------------+---------------------------------------------------------------------------------------------------------+
   | **Description:** | The copy constructor for HealthChannel shall not be used.                                               |
   +------------------+---------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


.. sw_req:: SWS_PHM_01224
   :id: SWS_PHM_01224
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HealthChannel(HealthChannel &&channel)\ _`SWS_PHM_01224.ara::phm::HealthChannel::HealthChannel`                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannel                                                                                               |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::HealthChannel (ara::phm::HealthChannel &&channel) noexcept;``                                                   |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------------+
   | **Parameters (in):**  | channel\ _`ARCppParam_SWS_PHM_01224.ara::phm::HealthChannel::HealthChannel.channel` | The HealthChannel object to be moved. |
   +-----------------------+-------------------------------------------------------------------------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                    |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel.h"                                                                                         |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move constructor for HealthChannel.                                                                                         |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


HealthChannel::ReportHealthStatus
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`HealthChannel.ReportHealthStatus`

.. sw_req:: SWS_PHM_01128
   :id: SWS_PHM_01128
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec


   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ReportHealthStatus(EnumT healthStatusId)\ _`SWS_PHM_01128.ara::phm::HealthChannel::ReportHealthStatus`                                                                                          |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannel                                                                                                                                                                   |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``void ReportHealthStatus (EnumT healthStatusId) noexcept;``                                                                                                                                    |
   +-----------------------+--------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   | **Parameters (in):**  | healthStatusId\ _`ARCppParam_SWS_PHM_01128.ara::phm::HealthChannel::ReportHealthStatus.healthStatusId` | The identifier representing the Health Status. The mapping is implementation specific. |
   +-----------------------+--------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   | **Return value:**     | None                                                                                                                                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel.h"                                                                                                                                                             |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Reports a Health Status.                                                                                                                                                                        |
   +-----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)



HealthChannel::~HealthChannel
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01221
   :id: SWS_PHM_01221
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec


   +-----------------------+------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                     |
   +-----------------------+------------------------------------------------------------------------------+
   | **Symbol:**           | ~HealthChannel()\ _`SWS_PHM_01221.ara::phm::HealthChannel::HealthChannel`    |
   +-----------------------+------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannel                                                |
   +-----------------------+------------------------------------------------------------------------------+
   | **Syntax:**           | ``~HealthChannel () noexcept;``                                              |
   +-----------------------+------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                     |
   +-----------------------+------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel.h"                                          |
   +-----------------------+------------------------------------------------------------------------------+
   | **Description:**      | Destructor of a HealthChannel.                                               |
   +-----------------------+------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


HealthChannel::Operator=
^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_PHM_01223
   :id: SWS_PHM_01223
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +------------------+------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                       |
   +------------------+------------------------------------------------------------------------------------------------+
   | **Symbol:**      | operator=(const HealthChannel &channel)\ _`SWS_PHM_01223.ara::phm::HealthChannel::operator`    |
   +------------------+------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::HealthChannel                                                                  |
   +------------------+------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::HealthChannel& operator= (const ara::phm::HealthChannel &channel)=delete;``        |
   +------------------+------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/health_channel.h"                                                            |
   +------------------+------------------------------------------------------------------------------------------------+
   | **Description:** | The copy assignment operator for HealthChannel shall not be used.                              |
   +------------------+------------------------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


.. sw_req:: SWS_PHM_01225
   :id: SWS_PHM_01225
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator=(HealthChannel &&channel)\ _`SWS_PHM_01225.ara::phm::HealthChannel::operator`                                 |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannel                                                                                          |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::HealthChannel& operator= (ara::phm::HealthChannel &&channel) noexcept;``                                   |
   +-----------------------+--------------------------------------------------------------------------------+---------------------------------------+
   | **Parameters (in):**  | channel\ _`ARCppParam_SWS_PHM_01225.ara::phm::HealthChannel::operator.channel` | The HealthChannel object to be moved. |
   +-----------------------+--------------------------------------------------------------------------------+---------------------------------------+
   | **Return value:**     | HealthChannel &                                                                | The moved HealthChannel object.       |
   +-----------------------+--------------------------------------------------------------------------------+---------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                               |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel.h"                                                                                    |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move assignment operator for HealthChannel.                                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00102`_, `RS_PHM_09257`_, `RS_PHM_00001`_, `RS_PHM_00002`_)


RecoveryAction API
------------------


RecoveryAction::RecoveryAction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: RecoveryAction Constructor
   :id: SWS_PHM_01141
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SC_BOSCH_VRTE_SAF_RECOVERY,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | RecoveryAction(const ara::core::InstanceSpecifier &instance)\ _`SWS_PHM_01141.ara::phm::RecoveryAction::RecoveryAction`                                            |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::phm::RecoveryAction                                                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit RecoveryAction (const ara::core::InstanceSpecifier &instance);``                                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------+--------------------------------------------------------------------------+
   | **Parameters (in):** | instance\ _`ARCppParam_SWS_PHM_01141.ara::phm::RecoveryAction::RecoveryAction.instance` | instance specifier to the PPortPrototype of a PhmRecoveryActionInterface |
   +----------------------+-----------------------------------------------------------------------------------------+--------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/recovery_action.h"                                                                                                                               |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Creation of an RecoveryAction.                                                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

    .. verify:: Verify RecoveryAction Constructor
      :id: VC_SWS_PHM_01141

      #. Derive a class from ara::phm::RecoveryAction and define the RecoveryHandler method
      #. Create an instance of the derived class providing the instance specifier of the State Management process which is known by the Platform Health Management.
      #. Call the public interfaces of the RecoveryAction class, using the derived class object
      #. Verify that the public interfaces don't return error codes to prove successful construction of the RecoveryAction instance

Note that additionally process Identification information is necessary. This has to be obtained by the constructor.

.. sw_req:: RecoveryAction Move Constructor
   :id: SWS_PHM_01149
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SC_BOSCH_VRTE_SAF_RECOVERY,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | RecoveryAction(RecoveryAction &&ra)\ _`SWS_PHM_01149.ara::phm::RecoveryAction::RecoveryAction`                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::RecoveryAction                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::RecoveryAction (ara::phm::RecoveryAction &&ra) noexcept;``                                               |
   +-----------------------+-----------------------------------------------------------------------------+----------------------------------------+
   | **Parameters (in):**  | ra\ _`ARCppParam_SWS_PHM_01149.ara::phm::RecoveryAction::RecoveryAction.ra` | The RecoveryAction object to be moved. |
   +-----------------------+-----------------------------------------------------------------------------+----------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/recovery_action.h"                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move constructor for RecoveryAction.                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify RecoveryAction Move Constructor
      :id: VC_SWS_PHM_01149

      #. Derive a class from ara::phm::RecoveryAction and define the RecoveryHandler method
      #. Create an instance of the derived class providing the instance specifier of the State Management process which is known by the Platform Health Management.
      #. Move construct a second instance of the derived class using the first instance.
      #. Call the public interfaces of the RecoveryAction class, using the move constructed object
      #. Verify that the public interfaces don't return error codes to prove successful move construction of the RecoveryAction instance
      #. Call the public interfaces of the RecoveryAction class, using the source object
      #. Verify that the public interfaces return error codes to prove that the source object is invalidated

.. sw_req:: RecoveryAction Copy Constructor
   :id: SWS_PHM_01150
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +------------------+------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | RecoveryAction(const RecoveryAction &)\ _`SWS_PHM_01150.ara::phm::RecoveryAction::RecoveryAction`    |
   +------------------+------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::RecoveryAction                                                                       |
   +------------------+------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::RecoveryAction (const ara::phm::RecoveryAction &)=delete;``                              |
   +------------------+------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/recovery_action.h"                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------+
   | **Description:** | The copy constructor for RecoveryAction shall not be used.                                           |
   +------------------+------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify RecoveryAction Copy Constructor
      :id: VC_SWS_PHM_01150

      Covered by code review


RecoveryAction::Operator=
^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: RecoveryAction Move Operator
   :id: SWS_PHM_01151
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SC_BOSCH_VRTE_SAF_RECOVERY,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator=(RecoveryAction &&ra)\ _`SWS_PHM_01151.ara::phm::RecoveryAction::operator`                            |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::RecoveryAction                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::RecoveryAction& operator= (ara::phm::RecoveryAction &&ra) &noexcept;``                             |
   +-----------------------+-----------------------------------------------------------------------+----------------------------------------+
   | **Parameters (in):**  | ra\ _`ARCppParam_SWS_PHM_01151.ara::phm::RecoveryAction::operator.ra` | The RecoveryAction object to be moved. |
   +-----------------------+-----------------------------------------------------------------------+----------------------------------------+
   | **Return value:**     | RecoveryAction &                                                      | The moved RecoveryAction object.       |
   +-----------------------+-----------------------------------------------------------------------+----------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                       |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/recovery_action.h"                                                                           |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move assignment operator for RecoveryAction.                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify RecoveryAction Move Operator
      :id: VC_SWS_PHM_01151

      #. Derive a class from ara::phm::RecoveryAction and define the RecoveryHandler method
      #. Create two instances of the derived class providing the instance specifiers of the State Management process which is known by the Platform Health Management.
      #. Move assign the second instance of the derived class using the first instance.
      #. Call the public interfaces of the RecoveryAction class, using the move assigned object
      #. Verify that the public interfaces don't return error codes to prove successful move assignment of the RecoveryAction instance
      #. Call the public interfaces of the RecoveryAction class, using the source object
      #. Verify that the public interfaces return error codes to prove that the source object is invalidated

.. sw_req:: RecoveryAction Copy Operator
   :id: SWS_PHM_01152
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +------------------+-------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                  |
   +------------------+-------------------------------------------------------------------------------------------+
   | **Symbol:**      | operator=(const RecoveryAction &)\ _`SWS_PHM_01152.ara::phm::RecoveryAction::operator`    |
   +------------------+-------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::RecoveryAction                                                            |
   +------------------+-------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::RecoveryAction& operator= (const ara::phm::RecoveryAction &)=delete;``        |
   +------------------+-------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/recovery_action.h"                                                      |
   +------------------+-------------------------------------------------------------------------------------------+
   | **Description:** | The copy assignment operator for RecoveryAction shall not be used.                        |
   +------------------+-------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify RecoveryAction Copy Operator
      :id: VC_SWS_PHM_01152

      Covered by code review


RecoveryAction::~RecoveryAction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: RecoveryAction Destructor
   :id: SWS_PHM_01145
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +-----------------------+---------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                        |
   +-----------------------+---------------------------------------------------------------------------------+
   | **Symbol:**           | ~RecoveryAction()\ _`SWS_PHM_01145.ara::phm::RecoveryAction::RecoveryAction`    |
   +-----------------------+---------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::RecoveryAction                                                  |
   +-----------------------+---------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~RecoveryAction () noexcept;``                                        |
   +-----------------------+---------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                        |
   +-----------------------+---------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/recovery_action.h"                                            |
   +-----------------------+---------------------------------------------------------------------------------+
   | **Description:**      | Destructor for RecoveryAction.                                                  |
   +-----------------------+---------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify RecoveryAction Destructor
      :id: VC_SWS_PHM_01145

      Covered by code review


RecoveryAction::RecoveryHandler
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`RecoveryAction.RecoveryHandler`

.. sw_req:: RecoveryHandler API
   :id: SWS_PHM_01142
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                 |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | RecoveryHandler(const ara::exec::ExecutionErrorEvent &executionError, TypeOfSupervision supervision)\                                                                                    |
   |                      | _`SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler`                                                                                                                               |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::phm::RecoveryAction                                                                                                                                                           |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void RecoveryHandler (const ara::exec::ExecutionErrorEvent &executionError, ara::phm::TypeOfSupervision                                                                        |
   |                      | supervision)=0;``                                                                                                                                                                        |
   +----------------------+------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+
   | **Parameters (in):** | executionError\ _`ARCppParam_SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler.executionError` | Information on detected error, shall give further information for error recovery. |
   +                      +------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+
   |                      | supervision\ _`ARCppParam_SWS_PHM_01142.ara::phm::RecoveryAction::RecoveryHandler.supervision`       | The type of local supervision which failed.                                       |
   +----------------------+------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/recovery_action.h"                                                                                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | RecoveryHandler to be invoked by PHM.                                                                                                                                                    |
   |                      |                                                                                                                                                                                          |
   |                      | The handler invocation needs to be enabled before by a call of RecoveryAction::Offer.                                                                                                    |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify RecoveryHandler API
      :id: VC_SWS_PHM_01142

      Covered by code review


RecoveryAction::Offer
^^^^^^^^^^^^^^^^^^^^^

_`RecoveryAction.Offer`

.. sw_req:: Invocation of RecoveryHandler
   :id: SWS_PHM_01143
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                      |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Offer()\ _`SWS_PHM_01143.ara::phm::RecoveryAction::Offer`                                                     |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::phm::RecoveryAction                                                                                |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<void> Offer ();``                                                                         |
   +-------------------+---------------------------+-----------------------------------------------------------------------------------+
   | **Return value:** | ara::core::Result< void > | A Result, being either empty or containing an implementation specific error code. |
   +-------------------+---------------------------+-----------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/phm/recovery_action.h"                                                                          |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Enables potential invocations of RecoveryHandler.                                                             |
   +-------------------+---------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify Invocation of RecoveryHandler
      :id: VC_SWS_PHM_01143

      1. Call the method RecoveryHandler() from PHM process without the prior call to Offer() method from STM process.
      2. Verify that the call of RecoveryHandler() method fails as the service was not offered
      3. Invoke Offer() method from STM process to offer the Recovery handler service
      4. Verify that the further calls to RecoveryHandler() method from PHM process succeeds as the service was offered.


RecoveryAction::StopOffer
^^^^^^^^^^^^^^^^^^^^^^^^^

_`RecoveryAction.StopOffer`

.. sw_req:: Disable invocation of RecoveryHandler
   :id: SWS_PHM_01144
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +-------------------+----------------------------------------------------------------------+
   | **Kind:**         | function                                                             |
   +-------------------+----------------------------------------------------------------------+
   | **Symbol:**       | StopOffer()\ _`SWS_PHM_01144.ara::phm::RecoveryAction::StopOffer`    |
   +-------------------+----------------------------------------------------------------------+
   | **Scope:**        | class ara::phm::RecoveryAction                                       |
   +-------------------+----------------------------------------------------------------------+
   | **Syntax:**       | ``void StopOffer ();``                                               |
   +-------------------+----------------------------------------------------------------------+
   | **Return value:** | None                                                                 |
   +-------------------+----------------------------------------------------------------------+
   | **Header file:**  | #include "ara/phm/recovery_action.h"                                 |
   +-------------------+----------------------------------------------------------------------+
   | **Description:**  | Disables invocations of RecoveryHandler.                             |
   +-------------------+----------------------------------------------------------------------+


   (`RS_PHM_00003`_)

   .. verify:: Verify Disable invocation of RecoveryHandler
      :id: VC_SWS_PHM_01144

      #. Call the method RecoveryHandler() from PHM process with the prior call to Offer() method from STM process.
      #. Verify that the call of RecoveryHandler() method succeeds as the service was offered
      #. Invoke StopOffer() method from STM process to stop offering the Recovery handler service
      #. Verify that the further calls to RecoveryHandler() method from PHM process fails as the service was not offered anymore.

RecoveryAction::GetGlobalSupervisionStatus
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`RecoveryAction.GetGlobalSupervisionStatus`

.. sw_req:: Status of global supervision
   :id: SWS_PHM_01146
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +-------------------+-----------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                            |
   +-------------------+-----------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetGlobalSupervisionStatus()\ _`SWS_PHM_01146.ara::phm::RecoveryAction::GetGlobalSupervisionStatus` |
   +-------------------+-----------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::phm::RecoveryAction                                                                      |
   +-------------------+-----------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<ara::phm::GlobalSupervisionStatus> GetGlobalSupervisionStatus () const;``       |
   +-------------------+--------------------------------------------------------------------+--------------------------------+
   | **Return value:** | ara::core::Result< GlobalSupervisionStatus >                       | the global supervision status. |
   +-------------------+--------------------------------------------------------------------+--------------------------------+
   | **Header file:**  | #include "ara/phm/recovery_action.h"                                                                |
   +-------------------+-----------------------------------------------------------------------------------------------------+
   | **Description:**  | Returns the status of global supervision that the supervised entity belongs to.                     |
   +-------------------+-----------------------------------------------------------------------------------------------------+


   (`RS_PHM_00101`_, `RS_HM_09237`_, `RS_PHM_00001`_, `RS_PHM_00002`_)

   .. verify:: Status of global supervision
      :id: VC_SWS_PHM_01146

      For a supervised entity instance, verify that a call to GetGlobalSupervisionStatus() method of RecoveryAction class always
	  returns the current global supervision status of the supervised entity instance.


HealthChannelAction API
-----------------------


HealthChannelAction::HealthChannelAction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: HealthChannelAction APIs
   :id: SWS_PHM_01231
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | HealthChannelAction(const ara::core::InstanceSpecifier &instance)\                                                                                                                |
   |                      | _`SWS_PHM_01231.ara::phm::HealthChannelAction::HealthChannelAction`                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::phm::HealthChannelAction                                                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit HealthChannelAction (const ara::core::InstanceSpecifier &instance);``                                                                                                  |
   +----------------------+---------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Parameters (in):** | instance\ _`ARCppParam_SWS_PHM_01231.ara::phm::HealthChannelAction::HealthChannelAction.instance` | instance specifier to the PPortPrototype of a PhmHealthChannelActionInterface |
   +----------------------+---------------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/health_channel_action.h"                                                                                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Creation of an HealthChannelAction.                                                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


Note that additionally process Identification information is necessary. This has to be obtained by the constructor.

.. sw_req:: HealthChannelAction Move Constructor
   :id: SWS_PHM_01233
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | HealthChannelAction(HealthChannelAction &&hca)\ _`SWS_PHM_01233.ara::phm::HealthChannelAction::HealthChannelAction`                   |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannelAction                                                                                                   |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::HealthChannelAction (ara::phm::HealthChannelAction &&hca) noexcept;``                                                     |
   +-----------------------+-----------------------------------------------------------------------------------------+---------------------------------------------+
   | **Parameters (in):**  | hca\ _`ARCppParam_SWS_PHM_01233.ara::phm::HealthChannelAction::HealthChannelAction.hca` | The HealthChannelAction object to be moved. |
   +-----------------------+-----------------------------------------------------------------------------------------+---------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel_action.h"                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move constructor for HealthChannelAction.                                                                                             |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


.. sw_req:: HealthChannelAction Copy Constructor
   :id: SWS_PHM_01234
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                                 |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | HealthChannelAction(const HealthChannelAction &)\ _`SWS_PHM_01234.ara::phm::HealthChannelAction::HealthChannelAction`    |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::HealthChannelAction                                                                                      |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::HealthChannelAction (const ara::phm::HealthChannelAction &)=delete;``                                        |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/health_channel_action.h"                                                                               |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | The copy constructor for HealthChannelAction shall not be used.                                                          |
   +------------------+--------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


HealthChannelAction::Operator=
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: HealthChannelAction Move Operator
   :id: SWS_PHM_01235
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator=(HealthChannelAction &&hca)\ _`SWS_PHM_01235.ara::phm::HealthChannelAction::operator`                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannelAction                                                                                        |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::phm::HealthChannelAction& operator= (ara::phm::HealthChannelAction &&hca) &noexcept;``                              |
   +-----------------------+------------------------------------------------------------------------------+---------------------------------------------+
   | **Parameters (in):**  | hca\ _`ARCppParam_SWS_PHM_01235.ara::phm::HealthChannelAction::operator.hca` | The HealthChannelAction object to be moved. |
   +-----------------------+------------------------------------------------------------------------------+---------------------------------------------+
   | **Return value:**     | HealthChannelAction &                                                        | The moved HealthChannelAction object.       |
   +-----------------------+------------------------------------------------------------------------------+---------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                   |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel_action.h"                                                                                 |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move assignment operator for HealthChannelAction.                                                                          |
   +-----------------------+----------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


.. sw_req:: HealthChannelAction Copy Operator
   :id: SWS_PHM_01236
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                            |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Symbol:**      | operator=(const HealthChannelAction &)\ _`SWS_PHM_01236.ara::phm::HealthChannelAction::operator`    |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::phm::HealthChannelAction                                                                 |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``ara::phm::HealthChannelAction& operator= (const ara::phm::HealthChannelAction &)=delete;``        |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/phm/health_channel_action.h"                                                          |
   +------------------+-----------------------------------------------------------------------------------------------------+
   | **Description:** | The copy assignment operator for HealthChannelAction shall not be used.                             |
   +------------------+-----------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


HealthChannelAction::~HealthChannelAction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: HealthChannelAction Destructor
   :id: SWS_PHM_01232
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~HealthChannelAction()\ _`SWS_PHM_01232.ara::phm::HealthChannelAction::HealthChannelAction`    |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::phm::HealthChannelAction                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~HealthChannelAction () noexcept;``                                                  |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                       |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/phm/health_channel_action.h"                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor for HealthChannelAction.                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------+



HealthChannelAction::RecoveryHandler
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`HealthChannelAction.RecoveryHandler`

.. sw_req:: HealthChannelAction RecoveryHandler API
   :id: SWS_PHM_01237
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | RecoveryHandler(EnumT healthStatusId)\ _`SWS_PHM_01237.ara::phm::HealthChannelAction::RecoveryHandler`                                                                                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::phm::HealthChannelAction                                                                                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void RecoveryHandler (EnumT healthStatusId)=0;``                                                                                                                                         |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   | **Parameters (in):** | healthStatusId\ _`ARCppParam_SWS_PHM_01237.ara::phm::HealthChannelAction::RecoveryHandler.healthStatusId` | The identifier representing the Health Status. The mapping is implementation specific. |
   +----------------------+-----------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                               |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/health_channel_action.h"                                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | RecoveryHandler to be invoked by PHM.                                                                                                                                                              |
   |                      |                                                                                                                                                                                                    |
   |                      | The handler invocation needs to be enabled before by a call of HealthChannelAction::Offer.                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


HealthChannelAction::Offer
^^^^^^^^^^^^^^^^^^^^^^^^^^

_`HealthChannelAction.Offer`

.. sw_req:: HealthChannelAction Enable RecoveryHandler
   :id: SWS_PHM_01238
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                      |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Offer()\ _`SWS_PHM_01238.ara::phm::HealthChannelAction::Offer`                                                |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::phm::HealthChannelAction                                                                           |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<void> Offer ();``                                                                         |
   +-------------------+---------------------------+-----------------------------------------------------------------------------------+
   | **Return value:** | ara::core::Result< void > | A Result, being either empty or containing an implementation specific error code. |
   +-------------------+---------------------------+-----------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/phm/health_channel_action.h"                                                                    |
   +-------------------+---------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Enables potential invocations of RecoveryHandler.                                                             |
   +-------------------+---------------------------------------------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


HealthChannelAction::StopOffer
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`HealthChannelAction.StopOffer`

.. sw_req:: HealthChannelAction Disable RecoveryHandler
   :id: SWS_PHM_01239
   :status: obsolete
   :safety_level: QM
   :reject_reason: "Obsolete" requirement in AUTOSAR Spec

   +-------------------+---------------------------------------------------------------------------+
   | **Kind:**         | function                                                                  |
   +-------------------+---------------------------------------------------------------------------+
   | **Symbol:**       | StopOffer()\ _`SWS_PHM_01239.ara::phm::HealthChannelAction::StopOffer`    |
   +-------------------+---------------------------------------------------------------------------+
   | **Scope:**        | class ara::phm::HealthChannelAction                                       |
   +-------------------+---------------------------------------------------------------------------+
   | **Syntax:**       | ``void StopOffer ();``                                                    |
   +-------------------+---------------------------------------------------------------------------+
   | **Return value:** | None                                                                      |
   +-------------------+---------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/phm/health_channel_action.h"                                |
   +-------------------+---------------------------------------------------------------------------+
   | **Description:**  | Disables invocations of RecoveryHandler.                                  |
   +-------------------+---------------------------------------------------------------------------+


   (`RS_PHM_00003`_)


Forward supervision state (daisy-chain)
---------------------------------------

This feature is not supported by this AUTOSAR release.


API Errors
----------

The `Platform Health Management`_ cluster implements an error handling based on ``ara::core::Result``.

PhmErrc
^^^^^^^

.. sw_req:: Enumeration class for PHM error codes
   :id: SWS_PHM_01240
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
      SC_ARA_PHM_RECOVERY-NOTIFICATION,
      SB_PHM-RECOVERY-NOTIFICATION-LIB,
      PUB_ARA_PHM_RECOVERYACTION

   +----------------------+---------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                           |
   +----------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**          | PhmErrc                                                                               |
   +----------------------+---------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::phm                                                                    |
   +----------------------+---------------------------------------------------------------------------------------+
   | **Underlying type:** | ara::core::ErrorDomain::CodeType                                                      |
   +----------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class PhmErrc : ara::core::ErrorDomain::CodeType {...};``                      |
   +----------------------+--------------------------+------------------------------------------------------------+
   | **Values:**          | kServiceNotAvailable= 1  | Service not available. This could be due to communication  |
   |                      |                          | error. (e.g, communication with Phm daemon is broken)      |
   |                      +--------------------------+------------------------------------------------------------+
   |                      | kOfferFailed= 2          | Service could not be offered due to failure of             |
   |                      |                          | communication with Phm daemon.                             |
   +----------------------+--------------------------+------------------------------------------------------------+
   | **Header file:**     | #include "ara/phm/phm_error_domain.h"                                                 |
   +----------------------+---------------------------------------------------------------------------------------+
   | **Description:**     | Defines an enumeration class for the Platform Health Management error codes.          |
   +----------------------+---------------------------------------------------------------------------------------+

   .. verify:: Definition of PHM error codes
      :id: VC_SWS_PHM_01240

      Verify type definition (header file, namespace, enum class name, type and values) by using it

.. sw_req:: Numerical ID of PHM error domain
   :id: SWS_PHM_01241
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The numerical ID of the PhmErrorDomain shall be 0x8000’0000’0000’0602.c

   .. verify:: Numerical ID of PHM error domain
      :id: VC_SWS_PHM_01241

      Verify numerical ID by using it