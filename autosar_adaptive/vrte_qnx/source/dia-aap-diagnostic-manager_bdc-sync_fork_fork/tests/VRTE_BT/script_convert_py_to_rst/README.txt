dia_convert_to_rst.py

Open the command line and use:
python dia_convert_to_rst.py

The script will create the .rst files for all test files in "folder_path" and "can_path" at the same location as the .py/.can file.
For all test functions for which the test design is not properly defined, a placeholder text is inserted into the .rst file. (defined in placeholderText.txt)

Furthermore a missing_test_design_report.rst file is created. It creates 3 tables which contains:
	- Test functions without Test Design and @MissingTestDesign decorator
	- Test functions without Test Design but with @MissingTestDesign decorator
	- Test functions with Test Design but also with @MissingTestDesign decorator

All generated .rst files will follow a 3-spaces long indentation. The 3-spaces indentation shall be kept all over the project in order to avoid formatting and parsing issues within the documentation generation process.