import glob

print(
'''
############
Binary Tests
############

.. needtable::
   :types: test_spec
   :style: table
   :columns: id;title;status;tests;satisfied_by
   :filter: section_name == "Binary Tests"
'''
    )

for ts in glob.glob('**/*.rst.inc'):
    print(".. include:: " + ts)
