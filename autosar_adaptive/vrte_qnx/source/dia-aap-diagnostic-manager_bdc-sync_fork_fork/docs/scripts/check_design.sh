#!/usr/bin/bash

echo -e "\nName clashes in plantuml files (Please make unique!):"
echo      "-----------------------------------------------------"
find docs libs src tests -name "*.plantuml" -exec basename {} \; | sort | uniq -c | grep -v '      1' | sed 's/^ *//'

echo -e "\nFiles with wrong extension - not '.plantuml' (Please fix):"
echo      "----------------------------------------------------------"
find docs libs src tests -name "*.rst" -exec grep '.. uml::' {} \; | grep -v 'plantuml' | sed 's#.*\.\. uml:: ##' | sed 's#.*/##'

echo -e "\nPlantuml files not referenced in a rst files:"
echo      "---------------------------------------------"
find docs libs src tests -name "*.plantuml" -exec basename {} \; | sort > .all_plantuml_files.txt
find docs libs src tests -name "*.rst" -exec grep '.. uml::' {} \;  | sed 's#.*\.\. uml:: ##' | sed 's#.*/##' | sort > .all_referenced_plantuml_files.txt
diff .all_plantuml_files.txt .all_referenced_plantuml_files.txt | grep "^<" | sed 's/< //'
rm .all_plantuml_files.txt .all_referenced_plantuml_files.txt

echo -e "\n"
