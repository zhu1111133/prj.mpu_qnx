#!/bin/bash
for i in {2..3}
do
   cp $1/arxml/$2/execution_manifests/process_1_ExecutionManifest.arxml $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/_1/_'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/DefaultFG1/DefaultFG'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   echo "$PATH"
done

for i in {5..39}
do
   cp $1/arxml/$2/execution_manifests/process_4_ExecutionManifest.arxml $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/_4/_'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/DefaultFG4/DefaultFG'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   echo "$PATH"
done
