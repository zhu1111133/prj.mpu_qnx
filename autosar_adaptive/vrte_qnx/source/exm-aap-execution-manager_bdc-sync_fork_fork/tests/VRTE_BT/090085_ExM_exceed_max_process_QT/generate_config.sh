#!/bin/bash

find $1/arxml/$2/execution_manifests -name 'process_*' -delete 
rm $1/arxml/$2/machine_manifest/FunctionGroupsConfig.arxml
rm $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
cp $1/arxml/generic/FunctionGroupsConfig.arxml $1/arxml/$2/machine_manifest/
cp $1/arxml/generic/qt_adaptive_machine.arxml $1/arxml/$2/machine_manifest/
for i in {001..200}
do
   cp $1/arxml/generic/process_A_ExecutionManifest.arxml $1/arxml/$2/execution_manifests/
   mv $1/arxml/$2/execution_manifests/process_A_ExecutionManifest.arxml $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/process_A/process_'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/<ARGUMENT>001<\/ARGUMENT>/<ARGUMENT>'"${i}"'<\/ARGUMENT>/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i '/<CONTAINED-PROCESS-REFS>/a \\t\t\t\t\t\t<CONTAINED-PROCESS-REF DEST="PROCESS">/xaap/Processes/'"process_$i"'</CONTAINED-PROCESS-REF>' $1/arxml/$2/machine_manifest/FunctionGroupsConfig.arxml
   sed -i '/<LOG-SINK-REFS>/a \\t\t\t\t\t<LOG-SINK-REF DEST="DLT-LOG-SINK">/xaap/qt_am/Machine_qt_am_LogAndTraceInstantiation_'"process_$i"'_DLTLogChannel_Console</LOG-SINK-REF>' $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
   sed -i '/<LOG-SINK-REFS>/a \\t\t\t\t\t<LOG-SINK-REF DEST="DLT-LOG-SINK">/xaap/qt_am/Machine_qt_am_LogAndTraceInstantiation_'"process_$i"'_DLTLogChannel_Network</LOG-SINK-REF>' $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
   sed -i '/<APPLICATIONS>/a \\t\t\t\t<DLT-APPLICATION>\n\t\t\t\t  <SHORT-NAME>DltApplication_P'"$i"'<\/SHORT-NAME>\n\t\t\t\t    <APPLICATION-DESCRIPTION>'"process_$i"' DLTLogChannel<\/APPLICATION-DESCRIPTION>\n\t\t\t\t    <APPLICATION-ID>P'"$i"'<\/APPLICATION-ID>\n\t\t\t\t  <\/DLT-APPLICATION>' $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
   sed -i '/<\/DLT-ECU>/a \\t\t\t<DLT-APPLICATION-TO-PROCESS-MAPPING>\n\t\t\t  <SHORT-NAME>DltApplication_PROATo'"process_$i"'Mapping<\/SHORT-NAME>\n\t\t\t  <DLT-APPLICATION-REF DEST="DLT-APPLICATION">/xaap/qt_am/qt_am_machine_Machine_qt_am_LogAndTraceInstantiation_DltEcu/DltApplication_P'"$i"'<\/DLT-APPLICATION-REF>\n\t\t\t  <PROCESS-REF DEST="PROCESS">/xaap/Processes/'"process_$i"'<\/PROCESS-REF>\n\t\t\t</DLT-APPLICATION-TO-PROCESS-MAPPING> ' $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
   sed -i '/<\/DLT-ECU>/a \\t\t\t<DLT-LOG-SINK>\n\t\t\t  <SHORT-NAME>Machine_qt_am_LogAndTraceInstantiation_'"process_$i"'_DLTLogChannel_Network<\/SHORT-NAME>\n\t\t\t  <CATEGORY>DLT_LOGSINK_REMOTE<\/CATEGORY>\n\t\t\t  <DEFAULT-LOG-THRESHOLD>INFO<\/DEFAULT-LOG-THRESHOLD>\n\t\t\t  <NON-VERBOSE-MODE>false<\/NON-VERBOSE-MODE>\n\t\t\t<\/DLT-LOG-SINK> ' $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
   sed -i '/<\/DLT-ECU>/a \\t\t\t<DLT-LOG-SINK>\n\t\t\t  <SHORT-NAME>Machine_qt_am_LogAndTraceInstantiation_'"process_$i"'_DLTLogChannel_Console<\/SHORT-NAME>\n\t\t\t  <CATEGORY>DLT_LOGSINK_CONSOLE<\/CATEGORY>\n\t\t\t  <DEFAULT-LOG-THRESHOLD>INFO<\/DEFAULT-LOG-THRESHOLD>\n\t\t\t  <NON-VERBOSE-MODE>false<\/NON-VERBOSE-MODE>\n\t\t\t<\/DLT-LOG-SINK> ' $1/arxml/$2/machine_manifest/qt_adaptive_machine.arxml
   echo "$PATH"
done