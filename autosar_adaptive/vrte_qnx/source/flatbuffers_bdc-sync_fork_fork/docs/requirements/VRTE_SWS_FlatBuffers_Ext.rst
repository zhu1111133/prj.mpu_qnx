################################################
Additional Software Specification of FlatBuffers
################################################

************************************
Introduction and Functional Overview
************************************

This document describes the software requirements for the tool FlatBuffers (:term:`FB`) beyond the functionality,
interface, and semantics provided by Google's implementation.

The passing of the ``--vrte-extension`` flag to the :term:`flatc` executable shall instruct it to recognise custom
:term:`VRTE` extensions during the parsing stage, and generate appropriate output accordingly.


**************************
Acronyms and Abbreviations
**************************

The glossary below includes additional acronyms and abbreviations relevant to the :term:`FB` not already defined in the
system Requirements Specification (RS) document:

.. glossary::

   FC
      Functional Cluster

   fbs
      :term:`FB` schema

   ExtensionComment
      String of the format ``// <str> version <i32>.<i32>`` (where ``i32`` values are non-negative)

   FcInfo
      The collective name for the major version, minor version, and name of a :term:`FC`

   CRTP
      Curiously recurring template pattern


*********************
Related Documentation
*********************

`Google FlatBuffers tool documentation <https://google.github.io/flatbuffers/>`_ (FlatBuffers repository based on version 1.12.0)

`Google FlatBuffers grammar <https://google.github.io/flatbuffers/flatbuffers_grammar.html>`_ (FlatBuffers repository base on version 1.12.0)

`JSON Schema Specification <https://json-schema.org/specification.html>`_ (JSON Schema Specification)


**********************
Interface Requirements
**********************

.. sw_req:: Toggle extension support
   :id: VRTE_SWS_FLATBUFFERS_EXT_00001
   :status: obsolete
   :reject_reason: Implementation replaced by the vrte_fs_processor_cli package.
   :safety_level: QM
   :securityrelevant: no
   :satisfied_by:

   **Description**

   :term:`flatc` executable shall support toggling parsing and generation of :term:`VRTE` extension features.
   Passing ``--vrte-extension`` as a ``GENERATOR`` option shall enable the extension features.

   **Rationale**

   Control what symbols the generated C++ code defines, to aid in preventing linker errors.

   .. verify:: Run compiler with and without VRTE extensions enabled
      :id: VC_SWS_FLATBUFFERS_EXT_00001

      Pass ``--vrte-extension`` as ``GENERATOR`` argument to :term:`flatc`, and check that VRTE extension features are
      available, and vice-versa.


***********************
Functional Requirements
***********************

.. sw_req:: Parse Functional Cluster Information
   :id: VRTE_SWS_FLATBUFFERS_EXT_00011
   :status: obsolete
   :reject_reason: Implementation replaced by the vrte_fs_processor_cli package.
   :safety_level: QM
   :securityrelevant: no
   :satisfied_by:

   **Description**

   If :term:`VRTE` extensions are enabled, :term:`flatc` executable shall parse comments in any provided :term:`fbs`
   input files of the format ``// <FC> version <major>.<minor>`` into :term:`FcInfo`, rather than ignoring them as
   regular comments.

   Such a comment is known as an :term:`ExtensionComment` (this term is only applicable when :term:`VRTE` extensions are
   enabled).
   It has the form ``// <str> version <i32>.<i32>`` which has the semantics of ``// <FC> version <major>.<minor>`` and
   the constraints described below:

   - ``FC``: a string consisting only of upper-case characters from the Latin alphabet (``[A-Z]``)
   - ``major``: an integer in the range ``0..2147483647`` inclusive (equivalent to non-negative range of ``std::int32_t``)
   - ``minor``: an integer in the range ``0..2147483647`` inclusive (equivalent to non-negative range of ``std::int32_t``)

   Example: ``// STR version 3.4`` -> ``{FC: "STR", major: 3, minor: 4}``

   If any of these constraints are violated, :term:`flatc` executable shall output a diagnostic message, and terminate
   compilation unsuccessfully.

   **Rationale**

   Backwards-compatible way of providing additional :term:`FC` information in a :term:`fbs` file.

   .. verify:: Provide fbs files with varying inputs with VRTE extensions enabled
      :id: VC_SWS_FLATBUFFERS_EXT_00011

      1. Create multiple :term:`fbs` files, each with a different set of :term:`FC` information that violates the
      constraints in a different way.
      2. Pass the :term:`fbs` files to `:term:`flatc` with :term:`VRTE` extensions enabled.
      3. Check that all :term:`fbs` files cause :term:`flatc` to output a diagnostic message and terminate unsuccessfully.


.. sw_req:: Limit Parsing to Single Functional Cluster
   :id: VRTE_SWS_FLATBUFFERS_EXT_00012
   :status: obsolete
   :reject_reason: Implementation replaced by the vrte_fs_processor_cli package.
   :safety_level: QM
   :securityrelevant: no
   :satisfied_by:

   **Description**

   Each :term:`fbs` file parsed by :term:`flatc` executable shall contain exactly one :term:`ExtensionComment` if
   :term:`VRTE` extensions are enabled (otherwise these are treated as regular comments, of which there may be as many
   as desired).

   If zero or more than one :term:`ExtensionComment` exists in a single :term:`fbs` file, :term:`flatc` executable shall
   output a diagnostic message, and terminate compilation unsuccessfully.

   **Rationale**

   Simplify parsing.

   .. verify:: Check multiple or no extension comments causes error when VRTE extensions are enabled
      :id: VC_SWS_FLATBUFFERS_EXT_00012

      1. Create two :term:`fbs` files, one with two and one with zero :term:`ExtensionComment` entries.
      2. Pass both to :term:`flatc` executable separately with :term:`VRTE` extensions enabled.
      3. Check that :term:`flatc` outputs a diagnostic message and terminates unsuccessfully for both files.


.. sw_req:: Functional Cluster Information Base Class
   :id: SWS_FLATBUFFERS_EXT_00013
   :status: verified
   :safety_level: ASIL-B
   :securityrelevant: False
   :satisfied_by: SC_FLATBUFFERS

   **Description**

   The :term:`flatbuffers-lib` library shall provide the following class.

   +--------------------+-------------------------------------------------------------+
   | **Declaration:**   | ``template <typename T> struct FcBase;``                    |
   +--------------------+-------------------------------------------------------------+
   | **Namespace:**     | ``::flatbuffers::vrte``                                     |
   +--------------------+-------------------------------------------------------------+
   | **Header file:**   | ``#include <flatbuffers/vrte.h>``                           |
   +--------------------+-------------------------------------------------------------+
   | **Public Member:** | ``static constexpr std::int32_t versionMajor() noexcept;``  |
   +--------------------+-------------------------------------------------------------+
   | **Public Member:** | ``static constexpr std::int32_t versionMinor() noexcept;``  |
   +--------------------+-------------------------------------------------------------+
   | **Public Member:** | ``static constexpr const char * name() noexcept;``          |
   +--------------------+-------------------------------------------------------------+

   The member functions shall be implemented in terms of ``T`` which shall expose the following member
   functions in a way that is visible to ``FcBase<T>``:

   +-------------+--------------------------------------------------------------+
   | **Member:** | ``static constexpr std::int32_t _versionMajor() noexcept;``  |
   +-------------+--------------------------------------------------------------+
   | **Member:** | ``static constexpr std::int32_t _versionMinor() noexcept;``  |
   +-------------+--------------------------------------------------------------+
   | **Member:** | ``static constexpr const char * _name() noexcept;``          |
   +-------------+--------------------------------------------------------------+

   **Rationale**

   The intent is to have the equivalent of an abstract base class. Since we need ``constexpr`` functionality, and
   ``virtual`` functions cannot currently be ``constexpr``, using :term:`CRTP` is the next best option.

   .. verify:: Check base class API uses template parameter
      :id: VC_SWS_FLATBUFFERS_EXT_00013

      Create a type that fulfills the requirements of ``T`` and instantiate ``FcBase`` with ``T``.

      Check that ``versionMajor``, ``versionMinor``, and ``name`` functions all exist on ``FcBase<T>`` as documented
      above.

      Check that for each of the 3 functions ``fn``, calling ``FcBase<T>::fn()`` is equivalent to calling ``T::_fn()``.


.. sw_req:: Generate Functional Cluster Information
   :id: SWS_FLATBUFFERS_EXT_00014
   :status: obsolete
   :reject_reason: Implementation replaced by the vrte_fs_processor_cli package.
   :safety_level: QM
   :securityrelevant: no
   :satisfied_by:

   **Description**

   If :term:`flatc` executable generates C++ output from a :term:`fbs` file with :term:`VRTE` extensions
   enabled, and the :term:`fbs` file contains an :term:`ExtensionComment`, then :term:`flatc` shall
   generate a C++ class encapsulating the parsed :term:`FcInfo` as part of the C++ output.

   The class ``T`` shall have the following design:

   +---------------------+--------------------------------------------------------------+
   | **Namespace:**      | ``::flatbuffers::vrte``                                      |
   +---------------------+--------------------------------------------------------------+
   | **Base Class:**     | ``public ::flatbuffers::vrte::FcBase<T>``                    |
   +---------------------+--------------------------------------------------------------+
   | **Friend**          | ``::flatbuffers::vrte::FcBase<T>``                           |
   +---------------------+--------------------------------------------------------------+
   | **Private Member:** | ``static constexpr std::int32_t _versionMajor() noexcept;``  |
   +---------------------+--------------------------------------------------------------+
   | **Private Member:** | ``static constexpr std::int32_t _versionMinor() noexcept;``  |
   +---------------------+--------------------------------------------------------------+
   | **Private Member:** | ``static constexpr const char * _name() noexcept;``          |
   +---------------------+--------------------------------------------------------------+

   The member functions shall return the appropriate information from :term:`FcInfo`.

   The name of the class itself shall be the :term:`FC` name from `:term:`FcInfo` (also returned by
   ``_name()``). It is not the concern of :term:`flatc` if this symbol clashes with other globally defined
   system macros (although this is thought to be unlikely).

   **Rationale**

   Verify runtime information (such as versions) against C++ compile time information, ensure ABI
   compatibility between generated binary data and generated C++ runtime deserializer.

   .. verify:: Check Functional Cluster Information with VRTE extensions enabled and disabled
      :id: VC_SWS_FLATBUFFERS_EXT_00014

      1. Create two :term:`fbs` files, one with a :term:`ExtensionComment` and one without.
      2. Pass both to :term:`flatc` with :term:`VRTE` extensions enabled and generate C++ output.
      3. Check that only generated C++ output from :term:`fbs` file with :term:`ExtensionComment` has the functional
         cluster information.
      4. Check that the API is correct, and that the values returned match the ones from the :term:`fbs` file.


.. sw_req:: Functional Cluster Information Availability Detection
   :id: SWS_FLATBUFFERS_EXT_00015
   :status: obsolete
   :reject_reason: Implementation replaced by the vrte_fs_processor_cli package.
   :safety_level: QM
   :securityrelevant: no
   :satisfied_by:

   **Description**

   :term:`flatc` shall provide the user with the means to detect if :term:`FcInfo` is available at C++
   compile time by defining a macro.

   If the information is available, the macro ``FLATBUFFERS_VRTE_<FC>`` shall be defined as ``1``, where
   ``<FC>`` is the :term:`FC` name from :term:`FcInfo`.
   Otherwise, no macro shall be defined.

   **Rationale**

   Simplify conditional compilation, to aid in preventing linker errors.

   .. verify:: Check macro flag exists when VRTE extensions are enabled
      :id: VC_SWS_FLATBUFFERS_EXT_00015

      1. Create two :term:`fbs` files, one with a :term:`ExtensionComment` and one without.
      2. Pass both to :term:`flatc` with :term:`VRTE` extensions enabled, and generated C++ output.
      3. Check that only generated C++ output from :term:`fbs` file with :term:`ExtensionComment` defined the macro with
         the appropriate name and value.


.. sw_req:: Root type in fbs file shall contain fields corresponding to FC information
   :id: SWS_FLATBUFFERS_EXT_00016
   :status: obsolete
   :reject_reason: Implementation replaced by the vrte_fs_processor_cli package.
   :safety_level: QM
   :securityrelevant: no
   :satisfied_by:

   **Description**

   When :term:`VRTE` extensions are enabled, :term:`flatc` shall require that the root type in the provided :term:`fbs`
   file have the following fields:

   +-----------------+--------+----+
   | Name            | Type   | Id |
   +=================+========+====+
   | functionCluster | string | 0  |
   +-----------------+--------+----+
   | versionMajor    | int    | 1  |
   +-----------------+--------+----+
   | versionMinor    | int    | 2  |
   +-----------------+--------+----+

   The ``id`` need not be explicitly declared, it may be inferred from field declaration order.

   If any fields are not present, have incorrect type, or incorrect id, :term:`flatc` executable shall output a
   diagnostic message, and terminate compilation unsuccessfully.

   .. verify:: Check required fields are present when VRTE extensions are enabled
      :id: VC_SWS_FLATBUFFERS_EXT_00016

      1. Create three :term:`fbs` files for each field, one missing the field, one with the wrong type, and one with
         the wrong id.
      2. Pass them to :term:`flatc` executable (separately) with :term:`VRTE` extensions enabled.
      3. Check that :term:`flatc` outputs a diagnostic message and terminates unsuccessfully for all files.
