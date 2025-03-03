#!/bin/bash
YEAR_MONTH_LONG=$(date +%Y-%m)
DATE_LONG=$(date +%Y-%m-%d)

function export_sock5(){
export SOCKS5_SERVER='sftp-v-proxy.szh.internet.bosch.com:1080'
export SOCKS5_USER='zme2szh_ftp'
export SOCKS5_PASSWD='zme2szh!@'
export ssh_proxy='ProxyCommand=connect -s %h %p'
export AutoLinkRootDir=AutoLink-Bosch/Bosch_release_GAC/Daily/${MANIFEST_BRANCH}/$YEAR_MONTH_LONG/
export AutoLink_account='gwmBosch'
export AutoLink_host='180.169.233.183'
export AutoLink_pass='wse@dx'

}

function main() {
  if [ ! $1 ]; then
    MANIFEST_BRANCH='rb-gac-avnt_pcs01_maindev'
  else
   MANIFEST_BRANCH=$1
   echo ${MANIFEST_BRANCH}
  fi
  echo ${MANIFEST_BRANCH}
  export_sock5
  echo "start"
  WORKSPACE=`pwd`
  echo ${WORKSPACE}
  sshpass -p wse@dx sftp -o "$ssh_proxy"  -o UserKnownHostsFile=/dev/null -o StrictHostKeyChecking=no gwmBosch@180.169.233.183 <<EOF
    lcd ${WORKSPACE}/../../out_artifacts/
    mkdir ${AutoLinkRootDir}
    mkdir ${AutoLinkRootDir}/${DATE_LONG}
    put -Pr ${WORKSPACE}/../../out_artifacts/*  ${AutoLinkRootDir}/${DATE_LONG}/
        bye

EOF


}
main $@
