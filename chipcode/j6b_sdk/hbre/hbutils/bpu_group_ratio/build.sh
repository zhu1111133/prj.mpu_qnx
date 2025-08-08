#!/bin/bash
echo "cp ${HR_TOP_DIR}/hbre/hbutils/bpu_group_ratio/    ${DEPLOY_APP_DIR}/utils/"
mkdir -p ${DEPLOY_APP_DIR}/utils/
cp -rf ${HR_TOP_DIR}/hbre/hbutils/bpu_group_ratio/    ${DEPLOY_APP_DIR}/utils/