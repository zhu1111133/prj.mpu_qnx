#! /bin/bash

path=`find ../../../../../vendor/ -name 3rdparty`
PATH_3RDPARTY_PRD=$path/oem_configuration/prd/config/

mkdir -p $PATH_3RDPARTY_PRD

cd ../build/

# seperate PRD_xx.xml and prd.xml
cp output/PRD*.xml $PATH_3RDPARTY_PRD
cp output/prd.xml $PATH_3RDPARTY_PRD
cp output/prd_recovery.xml $PATH_3RDPARTY_PRD
