#!/bin/bash

rm -rf update_clone
rm -rf update_clone.zip

echo "copy zip file"
cp /home/ige1szh/temp/update_clone.zip .
unzip -d update_clone update_clone.zip

echo "updating master package"
rm -rf package/WAVE3.3_P/*
cd update_clone/
unzip app_1 -d master
mv master/artefact_0 ../package/WAVE3.3_P/clone

echo "updating slave package"
cd ..
rm -rf package/WAVE3.3_S/*
cd update_clone/
unzip app_2 -d slave
mv slave/artefact_0 ../package/WAVE3.3_S/clone

echo "cleanup files"
cd ..
rm -rf update_clone
rm -rf update_clone.zip
