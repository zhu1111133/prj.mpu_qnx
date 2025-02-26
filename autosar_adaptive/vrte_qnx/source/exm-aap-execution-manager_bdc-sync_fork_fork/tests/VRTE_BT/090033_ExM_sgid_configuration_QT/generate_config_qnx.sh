#!/bin/bash

rm $1/arxml/$2-QNX/execution_manifests/process_E_ExecutionManifest.arxml
cp $1/arxml/generic/process_E_ExecutionManifest_qnx.arxml $1/arxml/$2-QNX/execution_manifests/process_E_ExecutionManifest.arxml

for i in {383..000..-1}
do
   sed -i '/<SD GID="gid">2500<\/SD>/a \\t\t\t\t\t<SD GID="sgid">3'"$i"'<\/SD>' $1/arxml/$2-QNX/execution_manifests/process_E_ExecutionManifest.arxml
   echo "$PATH"
done