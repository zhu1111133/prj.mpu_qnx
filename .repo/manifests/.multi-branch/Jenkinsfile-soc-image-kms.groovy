// Required variables: NODE_LABEL
// Optional variables: BUILD_ON_UBUNTU_CLONE_MACHINE, CLEAN_BUILD, CCACHE, CREATE_SNAPSHOT, UPLOAD
import java.text.SimpleDateFormat;
import java.util.Calendar;
import java.util.Date;
import java.util.GregorianCalendar;
artifactoryCredentials = MULTI_BRANCH__GERRIT_USER_CREDENTIALS
dockerOptions=(env.DOCKER_IMAGE_REBUILD && DOCKER_IMAGE_REBUILD.toBoolean()) ? "--no-cache " : ""
image = null
cleanBuild = env.CLEAN_BUILD && CLEAN_BUILD.toBoolean()
build_type = env.BUILD_TYPE
buildCommand_kms_post_sign = "./build_all_plusqnx.sh -o post_sign -S rbxc -C zeekr -P dhu"
buildCommand_kms_vip_sign = "./build_all_plusqnx.sh -o vip -S rbxc -C zeekr -P dhu"
buildDate = new Date().format("yyyy-MM-dd")
buildId = "0" // TODO: add generation of build id
buildId = "${BUILD_ID}"
enableCcache = env.CCACHE && CCACHE.toBoolean()
numberOfBuildsToKeep = (JOB_NAME.contains("daily") ? /* 3 months */ 31 * 3 :
    (JOB_NAME.contains("hourly") ? /* one week */ 24 * 7 : /* changes */ 5)).toString()

mirror = "/var/zeekr-dhu/mirror"
repoWorkspace = "/home/cmg1szh/workspace/${MULTI_BRANCH__BRANCH_MANGLED}"
entryDir = "/home/cmg1szh/workspace/"
infraBranch = "zeekr-dhu/usr/rse2hi/infrastructure_XC_CT_ZEEKR"
SFTP_SYNC_JOB_NAME = "sync-image-sftp"
BUILD_ID = "${params.BUILD_ID}" ?: "${env.GERRIT_REFNAME}".minus("refs/tags/")
BUILD_ID_MANGLED = BUILD_ID.replaceAll("/", "__")
MAIN_VERSION="${BUILD_ID}"
PROJECT_ID="ZEEKR_DHU_000001"
artifactoryRootDir=(JOB_NAME.contains("daily") ? "daily" :
    (JOB_NAME.contains("hourly") ? "hourly" : "change-verification"))
JenkinsJobDir = (JOB_NAME.contains("changes") ? "../.." : "..")
buildVersionPath=''
artifactoryRepo='zeekr-dhu'

sgh7SFTPHost='hz-c-00037.sgh.apac.bosch.com'
sgh7SFTPRootDir='ZEEKR-DHU'

ssh_proxy="\'ProxyCommand=connect -s %h %p\'"

autoLinkSFTPHost='180.169.233.183'
autoLinkSFTPRootDir='/AutoLink-Bosch/Bosch_release_ZEEKR_DHU'
sync2Sgh7SFTP=null 
sync2AutolinkSFTP=null
LABEL = "soc_image_kms"
image_filename = "all_images_8295"
artifactoryServer = ""
artifactoryParams = ""
Date date = new Date();
SimpleDateFormat sdf = new SimpleDateFormat("yyyy-MM");
SimpleDateFormat sdf2 = new SimpleDateFormat("yyyy-MM-dd");
sdf.setTimeZone(TimeZone.getTimeZone("GMT+8"));
sdf2.setTimeZone(TimeZone.getTimeZone("GMT+8"));
YEAR_MONTH_LONG=sdf.format(date);
DATE_LONG=sdf2.format(date)
numberOfBuildRetry=3
TARGET_PRODUCT = env.TARGET_PRODUCT ?: error("No TARGET_PRODUCT provided")

artifactorServersMapping = [
    "szh":  "https://rb-cmbinex-szh-p1.apac.bosch.com/artifactory",
    "fe":   "https://rb-cmbinex-fe-p1.de.bosch.com/artifactory"
]
pipeline {
    agent {
        node {
            label LABEL
        }
    }
    options {
        buildDiscarder(logRotator(numToKeepStr: numberOfBuildsToKeep))
        disableConcurrentBuilds()
        timeout(time: 12, unit: 'HOURS')
        timestamps()
        retry(numberOfBuildRetry)
    }
    environment {
        SYNC_SGH_SFTP = "${params.SYNC_SGH_SFTP}"
        SYNC_AUTOLINK_SFTP = "${params.SYNC_AUTOLINK_SFTP}"
        Jenkin_TYPE = "${params.Jenkin_TYPE}"
        MANIFEST_BRANCH = "${params.MANIFEST_BRANCH}"
        BUILD_ID_MANGLED = "${params.BUILD_ID_MANGLED}"
        ARTIFACTORY_SITE = "${params.ARTIFACTORY_SITE}"
    }
    stages {
        stage('Load library') {
            agent {
                node {
                    label 'master'
                }
            }
            steps {
                library('built-in_quality')
                setBuildDescription()
            }
        }
        stage('Checkout') {
            steps {
                //defaultSteps {
                //    measureHostPerformance(file: "checkout.csv") {
                //        repoCheckoutUpstreamManifest clean: cleanBuild,
                //            targetDir: repoWorkspace,
                //            reference: mirror,
                //            groups: ["android", "boschtools", "qnx"]
                //    }
                    // HACK: add sync to flush write caches and wait for the io-load to normalize
                    // otherwise docker start will fail with a tmimeout.
                    // This comes from the io-limitation of BIaaS
                    bash script: """
                            mkdir -p ${repoWorkspace}
                            cd ${repoWorkspace}
                            mkdir -p logs
                            repo init -u ssh://rbcm-gerrit.de.bosch.com:29418/projects/taiji/manifests/ -b ${MANIFEST_BRANCH} -m rb-zeekr-dhu-hqx424-pcs01.xml  -g sig
                            repo forall -j16 -c 'git reset --hard && git clean -xdf'
                            repo sync -c -q -j20
                            """
                    bash script: "set -x\nsync"
                //}
            }
        }//end of checkout
        stage('Download from Artifactory') {
            steps {
                script {
                    sync2Sgh7SFTP= env.SYNC_SGH_SFTP && SYNC_SGH_SFTP.toBoolean() 
                    sync2AutolinkSFTP= env.SYNC_AUTOLINK_SFTP && SYNC_AUTOLINK_SFTP.toBoolean()
                    buildVersionPath="builds/${MANIFEST_BRANCH}/${Jenkin_TYPE}/${BUILD_ID_MANGLED}"
                    sh """
                        echo ${Jenkin_TYPE}
                        echo ${MANIFEST_BRANCH}
                        echo ${BUILD_ID_MANGLED} 
                        echo ${ARTIFACTORY_SITE}
                        echo ${SYNC_SGH_SFTP}
                        echo ${SYNC_AUTOLINK_SFTP}
                        echo ${sync2Sgh7SFTP}
                        echo ${sync2AutolinkSFTP}
                        echo ${buildVersionPath}
                    """
                    if(!"${BUILD_ID_MANGLED}"){
                        return 0
                    }


                    if("${ARTIFACTORY_SITE}".matches("szh")) {
                        artifactoryRepo='zeekr-dhu-repos'
                    }
                    else { //if("${artifactorySite}".matches("fe")) {
                        withCredentials([
                            usernamePassword(credentialsId: 'cmg1szh',
                                usernameVariable: 'ARTIFACTORY_USER',
                                passwordVariable: 'ARTIFACTORY_PASSWORD')]) {
                            script {
                                artifactoryRepo='zeekr-dhu'
                                artifactoryServer = artifactorServersMapping["${ARTIFACTORY_SITE}"]
                                echo "${artifactoryServer}"
                                artifactoryServerFe = "https://rb-cmbinex-fe-p1.de.bosch.com/artifactory"
                                artifactoryParams = " -s ${artifactoryServer} -u ${ARTIFACTORY_USER} -p ${ARTIFACTORY_PASSWORD} "

                                sh """
                                    echo ${buildVersionPath}
                                    cd ${repoWorkspace}
                                    perl ${repoWorkspace}/tools-bosch-proprietary/artifactory/download_single_artifact.pl \
                                    -r ${artifactoryRepo} -c ${buildVersionPath}/${BUILD_ID_MANGLED}_${TARGET_PRODUCT}.tgz -o ${repoWorkspace} ${artifactoryParams}
                                    if [ ! -f "${BUILD_ID_MANGLED}_${TARGET_PRODUCT}.sig.tgz.sha256" -a -f "${BUILD_ID_MANGLED}_${TARGET_PRODUCT}.sig.tgz" ];then
                                        sha256sum ${BUILD_ID_MANGLED}_${TARGET_PRODUCT}.sig.tgz > ${BUILD_ID_MANGLED}_${TARGET_PRODUCT}.sig.tgz.sha256
                                    fi

                                    mkdir -p  ${image_filename}
                                    rm -rf ${image_filename}/*
                                    tar -xzf ${BUILD_ID_MANGLED}_${TARGET_PRODUCT}.tgz
                                    
                                    mkdir -p  ${repoWorkspace}/out_artifacts/
                                    rm -rf ${repoWorkspace}/out_artifacts/*	                                    
                                """
                            }
                        }
                    }
                    //else {
                    //    echo "Unsupported Artifactory site"
                    //    exit -1
                    //}
                }
            }
        }//end of download
        stage('Build') {
            steps {
                dir(repoWorkspace) {
                    defaultSteps(artifacts: null) {
                        //measureHostPerformance(file: "build.csv") {
                        script {
                            bash script: "mkdir -p logs"
                            bash script: """

                                #!/bin/bash -ex
                                export MAIN_VERSION=${MAIN_VERSION}
                                export PROJECT_ID=${PROJECT_ID}
                                export LD_LIBRARY_PATH=/opt/swsigningclientlib-16-x64/axis2c/lib
                                export AXIS2C_HOME=/opt/swsigningclientlib-16-x64/axis2c
                                ## proxy setting for connecting KMS server
                                export http_proxy=http://127.0.0.1:3128/
                                export FTP_PROXY=http://127.0.0.1:3128/
                                export ftp_proxy=http://127.0.0.1:3128/
                                export HTTPS_PROXY=http://127.0.0.1:3128/
                                export https_proxy=http://127.0.0.1:3128/
                                export no_proxy=localhost,127.0.0.1,127.*,172.*,192.168.*,10.*,de.bosch.com,apac.bosch.com,emea.bosch.com,us.bosch.com,rb-artifactory.bosch.com,bosch.tech,sourcecode01.de.bosch.com,sourcecode.socialcoding.bosch.com
                                export HTTP_PROXY=http://127.0.0.1:3128/
                                
                                
                                ${buildCommand_kms_post_sign}
                                ${buildCommand_kms_vip_sign}
                            """
                            bash script: "set -x\nsync"
                            }
                        //}
                    }
                }
            }
        }//end of stage Build
        stage('ZIP') {
            steps {
                dir(repoWorkspace) {
                    defaultSteps(artifacts: null) {
                        //measureHostPerformance(file: "build.csv") {
                        script {
                                def compressCommands = [
                                        compressDirectory(
                                        "all_images_8295",
                                        "out_artifacts/${BUILD_ID_MANGLED}.${TARGET_PRODUCT}.sig.tgz")]
                                bash script: """
                                        set -x
                                        rm -rf out_artifacts/*
                                        mkdir -p out_artifacts
                                        parallel ::: ${compressCommands.collect{"\"" + it + "\""}.join(" ")}

                                        cd ${repoWorkspace}/out_artifacts
                                        if [ ! -f "${BUILD_ID_MANGLED}.${TARGET_PRODUCT}.sig.tgz.sha256" -a -f "${BUILD_ID_MANGLED}.${TARGET_PRODUCT}.sig.tgz" ];then
                                        sha256sum ${BUILD_ID_MANGLED}.${TARGET_PRODUCT}.sig.tgz > ${BUILD_ID_MANGLED}.${TARGET_PRODUCT}.sig.tgz.sha256
                                        fi


                                        """                                            
                                bash script: "set -x\nsync"
                             }                            
                        //}
                    }
                }
            }
        }//end of stage ZIP
        stage('Upload ALL') {
            failFast false
            parallel {
                    stage('Upload to artifactory') {
                        steps {
                            when_(env.UPLOAD && UPLOAD.toBoolean()) {
                                dir(repoWorkspace) {
                                    defaultSteps(artifacts: null) {
                                        withCredentials([
                                            usernamePassword(credentialsId: 'cmg1szh',
                                            usernameVariable: 'ARTIFACTORY_USER',
                                            passwordVariable: 'ARTIFACTORY_PASSWORD')]) {
                                            script {
                                                    try {
                                                            echo "${ARTIFACTORY_SITE}"
                                                            artifactoryServer = artifactorServersMapping["${ARTIFACTORY_SITE}"]
                                                            echo "${artifactoryServer}"
                                                            artifactoryParams = " -s ${artifactoryServer} -u ${ARTIFACTORY_USER} -p ${ARTIFACTORY_PASSWORD} "
                                                            echo "${artifactoryParams}"
                                                        bash script: """
                                                            perl tools-bosch-proprietary/artifactory/deploy_folder_by_checksum.pl \\
                                                                -f -d -r zeekr-dhu \\
                                                                -c builds/${MULTI_BRANCH__BRANCH_MANGLED}/${Jenkin_TYPE}/${BUILD_ID_MANGLED} \\
                                                                -i out_artifacts  ${artifactoryParams}
                                                        """
                                                    } finally {
                                                          // Can't archive files from the container, therefore we need to copy them to the workspace
                                                        bash script: """
                                                            rm -rf Artifactory_log/
                                                            cp -r /home/cmg1szh/Artifactory_log/ .
                                                        """
                                                    }             
                                                }
                                        }//end of credi
                                    }
                                }
                            }
                        }
                    }//end of stage upload to artifactory
            }//end of para
        }//end of stage upload all
    }
}

def checkoutRepository(String repository, String directory) {
    // see https://www.jenkins.io/doc/pipeline/steps/workflow-scm-step/
    checkout changelog: false,
        poll: false,
        scm: [
            $class: 'GitSCM',
            branches: [[name: "*"]],
            doGenerateSubmoduleConfigurations: false,
            extensions: [
                [ $class: 'RelativeTargetDirectory', relativeTargetDir: directory],
                [ $class: 'CloneOption', shallow: true, noTags: true]
            ],
            submoduleCfg: [],
            userRemoteConfigs: [[url: repository]]
        ]
}

def compressDirectory(dir, archive) {
    "tar --use-compress-program='pigz -9 -k' -cf '${archive}' '${dir}'"
}
