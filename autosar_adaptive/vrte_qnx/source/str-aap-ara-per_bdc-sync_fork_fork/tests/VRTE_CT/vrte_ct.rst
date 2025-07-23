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
.. include:: SctConfig/testspec.rst.inc
.. include:: SctKeyValueStorage/testspec.rst.inc
.. include:: SctPersistency/testspec.rst.inc
.. include:: SctPipeline/testspec.rst.inc
.. include:: SctResourceManagement/testspec.rst.inc
.. include:: SctUpdateAndInstall/testspec.rst.inc
.. include:: Utils_FileSystem_Helper/Utils_FileSystemHelper.rst.inc
.. include:: WorkTransaction/WorkTransaction_File.rst.inc
.. include:: WorkTransaction/WorkTransaction_Folder.rst.inc
