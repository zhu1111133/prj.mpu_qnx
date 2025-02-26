#This script converts code coverage report files in lcov format to Cobertura's XML , a format supported by azure pipelines

import sys
from lcov_cobertura import LcovCobertura

COVERAGE_DIR=sys.argv[1]
LCOV_FILE=sys.argv[2]

with open(COVERAGE_DIR+LCOV_FILE, 'r') as file:
	LCOV_INPUT = file.read()
converter = LcovCobertura(LCOV_INPUT,demangle=True)
cobertura_xml = converter.convert()
with open(COVERAGE_DIR+'coverage.xml','w') as xml_file:
	xml_file.write(cobertura_xml)
