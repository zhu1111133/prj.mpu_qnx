#!/bin/bash
for i in {2..10}
do
   cp $1/arxml/$2/execution_manifests/process_1_ExecutionManifest.arxml $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/_1/_'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   echo "$PATH"
done

for i in {12..50}
do
   cp $1/arxml/$2/execution_manifests/process_11_ExecutionManifest.arxml $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   sed -i 's/_11/_'"${i}"'/g' $1/arxml/$2/execution_manifests/process_${i}_ExecutionManifest.arxml
   echo "$PATH"
done
