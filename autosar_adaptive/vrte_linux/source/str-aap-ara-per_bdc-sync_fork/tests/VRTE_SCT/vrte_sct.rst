###############
Component Tests
###############

.. needtable::
   :types: test_spec
   :style: table
   :columns: id;title;status;tests;satisfied_by
   :filter: section_name == "Component Tests"


.. Include all test specifications here
.. Unfortunately include does not support globbing, so every file has to be included separately

.. include:: AraPer/testspec.rst.inc
.. include:: FileStorage/testspec.rst.inc
.. include:: update_and_install/testspec.rst.inc
.. include:: Utils_FileSystem_Helper/Utils_FileSystemHelper.rst.inc
.. include:: WorkTransaction/WorkTransaction_File.rst.inc
.. include:: WorkTransaction/WorkTransaction_Folder.rst.inc
