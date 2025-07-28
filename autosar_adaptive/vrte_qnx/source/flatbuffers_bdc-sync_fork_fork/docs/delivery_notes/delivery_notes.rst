##############
Delivery Notes
##############

*****
4.5.5
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - update version requirements for google-test and ctc

*****
4.5.4
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - SCA warning fixes

*****
4.5.3
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Update build pipeline to use swe-aap-template v11.

*****
4.5.2
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.2.0)

*****
4.5.1
*****

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.1.1)

*****
4.5.0
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - CMake 3.21 is now the minimum version required.

*****
4.4.0
*****

- New features:

   - Target ``flatbuffers::lib`` (not currently used) renamed to ``vrte::flatbuffers`` to match other ``vrte::`` targets
     and official ``flatbuffers::flatbuffers`` target from Google's repository.
   - CMake options prefixed with ``FLATBUFFERS_LIB`` (not currently used) now prefixed with ``VRTE_FLATBUFFERS``.

- Defect fix:

   - None

- Minor:

   - None

*****
4.3.0
*****

- New features:

   - Target ``flatbuffers::lib`` can now be linked against instead of using variables.
   - CMake package is now versioned, with multiple versions being installable simultaneously.
   - Rollout of common CMake build options (see ``cmake/OptionVariables.cmake`` and ``tests/cmake/OptionVariables.cmake``).

- Defect fix:

   - None

- Minor:

   - None

*****
4.2.1
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Remove usage of ``__inline__`` (C++17 feature, incompatible with C++14 -Werror)

*****
4.2.0
*****

- New features:

   - Removed unnecessary functionality and static headers from ``flatbuffers-lib``. Only core functionality to read,
     write, and verify buffers is kept.

- Defect fix:

   - Members ``.rbegin()``, ``.rend()``, ``.crbegin()``, and ``.crend()`` in ``flatbuffers::Vector`` now return
     iterators pointing to the correct element (fixed off-by-one error).

- Minor:

   - Updated test framework to Pytatoo 4
   - Migrated ``flatbuffers-lib`` pipeline from Conan to swe-aap template
   - Covered all non-allocating functionality in static headers with UTs

*****
4.1.5
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated ara-dev version

*****
4.1.4
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Improved the ``flatc`` code generator to justify SCA violations in ``<fc>_flatcfg_generated.h``


*****
4.1.3
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Add support for SCA on flatbuffers-lib
   - Updated required test framework to Pytatoo 3.4
   - Improved the ``flatc`` code generator to reduce SCA violations in ``<fc>_flatcfg_generated.h``

*****
4.1.2
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Corrected initialisation of ``auto`` variables in the generated header.
   - Add spdx license file.

*****
4.1.1
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Further improvements to ``flatc`` code generator to reduce SCA violations in ``<fc>_flatcfg_generated.h``

*****
4.1.0
*****

- New features:

   - Improved ``flatc`` code generator to reduce SCA violations in ``<fc>_flatcfg_generated.h``
     - Removed generated ``enum`` string tables as these are unused and cause SCA violations

- Defect fix:

   - None

- Minor:

   - None

*****
4.0.4
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Introduced these delivery notes
   - Updated PR templates
   - Rolled out test framework
   - Migrated to conanfile layout used in other repos (with ``conanfile_base.py``)
   - Migrated to pytatoo 3.1.2

*****
Older
*****

For changes made before the version above, please take a look at the ``readme.md`` file, and failing that, the commit
history.
