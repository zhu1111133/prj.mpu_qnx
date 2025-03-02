@Library(['built-in_quality', 'built-in_quality__multi-branch','built-in_quality_GLOBAL']) _
setBuildDescription()

ARCHIVE_DIRS = (env.ARCHIVE_DIRS ?: error("No ARCHIVE_DIRS provided")).split(",")
ARTIFACTORY_CREDENTIALS = env.ARTIFACTORY_CREDENTIALS ?: MULTI_BRANCH__GERRIT_USER_CREDENTIALS
ARTIFACTORY_SITE = env.ARTIFACTORY_SITE ?: "fe"
//AUTOSAR_JOBS = env.AUTOSAR_JOBS.split("\n")
BUILD_HLOS = (env.BUILD_HLOS ?: "true").toBoolean()
BUILD_TYPE = env.BUILD_TYPE ?: error("No BUILD_TYPE provided")
//BUILD_QNX = (env.BUILD_QNX ?: "true").toBoolean()
CCACHE = (env.CCACHE ?: "true").toBoolean()
CLEAN = (env.CLEAN ?: "false").toBoolean()
COMPILER_WARNING = (env.COMPILER_WARNING ?: "false").toBoolean()
COVERITY = (env.COVERITY ?: "false").toBoolean()
COVERITY_CONFIG = "coverity-config/coverity_runner-multi.yaml"
COVERITY_CREDENTIALS_ID = env.COVERITY_CREDENTIALS_ID ?: env.MULTI_BRANCH__GERRIT_USER_CREDENTIALS
COVERITY_DESKTOP_OUTPUT_FILE = "coverity/coverity_desktop.log"
CREATE_HAL_SDK = (env.CREATE_HAL_SDK ?: "false").toBoolean()
CREATE_KERNEL_SDK = (env.CREATE_KERNEL_SDK ?: "false").toBoolean()
CREATE_QNX_SDK = (env.CREATE_QNX_SDK ?: "false").toBoolean()
UPLOAD_MULTI = (env.UPLOAD_MULTI ?: "false").toBoolean()
ARTIFACTORY_PATH = env.ARTIFACTORY_PATH
artifactoryRootDir=(JOB_NAME.contains("daily") ? "daily" :
    (JOB_NAME.contains("hourly") ? "hourly" : "changes"))
// jobs which base names only differ in the ending '-coverity' use the same workspace
CUSTOM_WORKSPACE_DIR = nodeWorkspace(job: removePostfix(env.JOB_BASE_NAME, '-coverity'))
DOCKER_IMAGE = env.DOCKER_IMAGE // if empty, use default image in ci/build_all_plusqnx_docker.sh
DOCKER_REGISTRY = env.DOCKER_REGISTRY ?: "xc-ci1-docker-repos.rb-cmbinex-fe-p1.de.bosch.com"
DOCKER_REGISTRY_CREDENTIALS = env.DOCKER_REGISTRY_CREDENTIALS ?: MULTI_BRANCH__GERRIT_USER_CREDENTIALS
FETCH_SCC = (env.FETCH_SCC ?: "false").toBoolean()
FETCH_SCC_ARTIFACTORY_IN_GROOVY = (env.FETCH_SCC_ARTIFACTORY_IN_GROOVY ?: "false").toBoolean()
IMAGE_DIR = env.IMAGE_DIR ?: error("IMAGE_DIR not given")
JENKINS_API_CREDENTIALS = env.JENKINS_API_CREDENTIALS ?: MULTI_BRANCH__JENKINS_API_TOKEN_CREDENTIALS
LABEL = nodeLabel()
MULTI_ARCHIVE = (env.MULTI_ARCHIVE ?: "false").toBoolean()
PRODUCT = env.PRODUCT ?: "8295"
PROJECT = env.PROJECT ?: "dhu"
PROJECT_ID = "jetour_000001"
SCC_DIR = "scc"
REPO_WS_DIR = "repo_ws"
TOOLS_ENV_FILE = "LINUX/android/vendor/bosch/tools-bosch-shared/ci/tools.env"
SYNC_SOC_SDK = (env.SYNC_SOC_SDK ?: "false").toBoolean()
// never enable upload on coverity only jobs
UPLOAD = (env.UPLOAD ?: "false").toBoolean() && (removePostfix(env.JOB_BASE_NAME, '-coverity') == env.JOB_BASE_NAME)
UPLOAD_COVERITY_LOGS = (env.UPLOAD_COVERITY_LOGS ?: "false").toBoolean()
QNXLM_LICENSE_FILE = env.QNXLM_LICENSE_FILE ?: "6287@rb-lic-qnxlm-cap.de.bosch.com"
QNX_LICENSE_CHECK = (env.QNX_LICENSE_CHECK ?: "false").toBoolean()
VERBOSE = (env.VERBOSE ?: "false").toBoolean()
INTEGRATION_ENV = env.INTEGRATION_ENV ?: "true"
// derived variables
//AUTOSAR_LOCKS = AUTOSAR_JOBS_FILTERED.collect { "${UPSTREAM_JOB}#${UPSTREAM_BUILD}-${it}" }
BUILD_ID_MANGLED = BUILD_ID.replaceAll("/", "__")

BUILD_QNX = (env.BUILD_QNX ?: "false").toBoolean()
BUILD_ANDROID = (env.BUILD_ANDROID ?: "false").toBoolean()
BUILD_ANDROID_QNX = (env.BUILD_ANDROID_QNX ?: "false").toBoolean()
BUILD_META = (env.BUILD_META ?: "false").toBoolean()
BUILD_BOOT = (env.BUILD_BOOT ?: "false").toBoolean()
MULTI_BRANCH__IS_CHANGE_VERIFICATION= (env.MULTI_BRANCH__IS_CHANGE_VERIFICATION ?: "false").toBoolean()
KASAN_VERSION = (env.KASAN_VERSION ?: "false").toBoolean()
RUN_KASAN = (env.RUN_KASAN ?: "false").toBoolean()
BUILD_LINUX = (env.BUILD_LINUX ?: "true").toBoolean()
GCC_VERSION = env.GCC_VERSION ?: "gcc_12.2"
OTA_PACKAGE = (env.OTA_PACKAGE ?: "false").toBoolean()
NEED_DISK_IMG = (env.NEED_DISK_IMG ?: "false").toBoolean()
NEED_OTAPKG = (env.NEED_OTAPKG ?: "false").toBoolean()
NEED_RECOVER_IMG = (env.NEED_RECOVER_IMG ?: "false").toBoolean()
QTD_ENABLE = ((env.ACORE_CUSTOMER == "zeekr") ? "false" : (env.QTD_ENABLE ?: "false")).toBoolean()
CONAN_BSW_SDK = (env.CONAN_BSW_SDK ?: "false").toBoolean()
ACORE_KMS_BUILD = (env.ACORE_KMS_BUILD ?: "false").toBoolean()
BUILD_FIRMWARE = (env.BUILD_FIRMWARE ?: "false").toBoolean()
VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER = env.VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER
SYSTEM_SUPPLIER_IDENTIFIER = env.SYSTEM_SUPPLIER_IDENTIFIER
TARGET_SYSTEM = env.TARGET_SYSTEM ?: "linux"
echo "Parameters: " + params.collect {param -> "${param.key}=${param.value}" }.join(", ")
echo "Variables: " +
    "ARCHIVE_DIRS=${ARCHIVE_DIRS}, " +
    "ARTIFACTORY_CREDENTIALS=${ARTIFACTORY_CREDENTIALS}, " +
    "ARTIFACTORY_SITE=${ARTIFACTORY_SITE}, " +
    "BUILD_ID_MANGLED=${BUILD_ID_MANGLED}, " +
    "BUILD_HLOS=${BUILD_HLOS}, " +
    "BUILD_TYPE=${BUILD_TYPE}, " +
    "BUILD_QNX=${BUILD_QNX}, " +
    "CCACHE=${CCACHE}, " +
    "CLEAN=${CLEAN}, " +
    "COVERITY=${COVERITY}, " +
    "COVERITY_CONFIG=${COVERITY_CONFIG}, " +
    "COVERITY_CREDENTIALS_ID=${COVERITY_CREDENTIALS_ID}, " +
    "COVERITY_DESKTOP_OUTPUT_FILE=${COVERITY_DESKTOP_OUTPUT_FILE}, " +
    "COMPILER_WARNING=${COMPILER_WARNING}, " +
    "UPLOAD_MULTI=${UPLOAD_MULTI}, " +
    "ACORE_CUSTOMER=${ACORE_CUSTOMER}, " +
    "CUSTOM_WORKSPACE_DIR=${CUSTOM_WORKSPACE_DIR}, " +
    "DOCKER_IMAGE=${DOCKER_IMAGE}, " +
    "DOCKER_REGISTRY=${DOCKER_REGISTRY}, " +
    "DOCKER_REGISTRY_CREDENTIALS=${DOCKER_REGISTRY_CREDENTIALS}, " +
    "FETCH_SCC=${FETCH_SCC}, " +
    "IMAGE_DIR=${IMAGE_DIR}, " +
    "JENKINS_API_CREDENTIALS=${JENKINS_API_CREDENTIALS}, " +
    "LABEL=${LABEL}, " +
    "MULTI_ARCHIVE=${MULTI_ARCHIVE}, " +
    "PRODUCT=${PRODUCT}, " +
    "PROJECT=${PROJECT}, " +
    "SCC_DIR=${SCC_DIR}, " +
    "TOOLS_ENV_FILE=${TOOLS_ENV_FILE}, " +
    "UPLOAD=${UPLOAD}, " +
    "UPLOAD_COVERITY_LOGS=${UPLOAD_COVERITY_LOGS}, " +
    "QNX_LICENSE_CHECK=${QNX_LICENSE_CHECK}, " +
    "QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE}, " +
    "VERBOSE=${VERBOSE}"


// A map of archive file names pointing to directories.
// Stages are adding entries, at the end of the pipeline all given directories
// will be compressed and archives will be placed in the upload directory.
// All files in the upload directory will be archived as artifacts.
// The upload job will then upload these files to Artifactory.
archives = [:]

// docker image names (read from tools.env and used to pull images up-front)

FQ_COVERITY_IMAGE = null

//xc-ct-cn-docker.rb-cmbinex-szh-p1.apac.bosch.com/platform-adcc/platform-adcc_osd7:0.8
//xc-ct-cn-docker-repos.rb-cmbinex-fe-p1.de.bosch.com/platform-adcc/platform-adcc_osd7:0.8
ARTIFACTORY_SERVER=env.ARTIFACTORY_SERVER?:"rb-cmbinex-fe-p1.de.bosch.com"
XC_CI1_DOCKER_REGISTRY=env.DOCKER_REGISTRY?:"xc-ct-cn-docker-repos."+ARTIFACTORY_SERVER
//BUILD_IMAGE_REGISTRY=env.BUILD_IMAGE_REGISTRY?:
FQ_BUILD_IMAGE=env.FQ_BUILD_IMAGE?:XC_CI1_DOCKER_REGISTRY+"/"+BUILD_IMAGE

buildinfo_mcu ="" 
buildinfo_acore_mcu = ""
buildtag_mcu = ""
acore_file_name = "${BUILD_ID_MANGLED}_${ACORE_CUSTOMER}_${ACORE_VARIANT}_${BUILD_TYPE}_${TARGET_SYSTEM}"
def mcu_path = ""
ACORE_VARIANT_LOWER = ACORE_VARIANT.toLowerCase()
def customer_varient = ACORE_CUSTOMER + "_" + ACORE_VARIANT_LOWER
if (TARGET_SYSTEM == 'qnx') {
    output_base_dir = "chipcode/j6e_sdk_qnx/out/${BUILD_TYPE}-qnx-64/"
    mcu_path = "mcubin_qnx/" + ACORE_CUSTOMER + "_" + ACORE_VARIANT_LOWER
    println mcu_path
} else if (TARGET_SYSTEM == 'linux') {
    output_base_dir = "chipcode/j6e_sdk/out/${BUILD_TYPE}-${GCC_VERSION}-64/"
    mcu_path = "mcubin/" + ACORE_CUSTOMER + "_" + ACORE_VARIANT_LOWER
    println mcu_path
} else {
    output_base_dir = 'unknown'
}



pipeline {
    agent {
        node {
            customWorkspace CUSTOM_WORKSPACE_DIR
            label ACORE_KMS_BUILD ? 'ACORE_KMS_BUILD' : LABEL
        }
    }
    options {
        timeout(time: 12, unit: 'HOURS')
        timestamps()
    }
    stages {
        stage('Prepare node') {
            steps {
                defaultSteps {
                    prepareNode()
                }
            }
        }
        stage('Checkout') {
            steps {
                defaultSteps {
                    repoCheckoutUpstreamManifest targetDir: "repo_ws", clean: CLEAN
                }
            }
        }
        stage('Pull docker image') {
            steps {
                when_(!areDockerImagesPresent()) { // sets FQ_BUILD_IMAGE and FQ_COVERITY_IMAGE as side effect
                    defaultSteps {
                        script {
                            pullImage(FQ_BUILD_IMAGE)
                            if (COVERITY) {
                                pullImage(FQ_COVERITY_IMAGE)
                            }
                        }
                    }
                }
            }
        }
        // stage('QNX license check') {
        //     steps {
        //         when_(QNX_LICENSE_CHECK) {
        //             defaultSteps {
        //                 dir("repo_ws") {
        //                     // license will be blocked for 30 mins
        //                     dockerRun(script: """
        //                         source qnx/qnx-sdp/qnxsdp-env.sh
        //                         export QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE}
        //                         echo 'int main(){}' | qcc -x c -
        //                     """)
        //                 }
        //             }
        //         }
        //     }
        // }
        stage('buildinfo') {
            steps {
                
                    defaultSteps {
                       dir("repo_ws") { // run in repo_ws for dockerRun to work
                        script {
                          catchError(buildResult: 'SUCCESS', stageResult: 'FAILURE') {
                             if (TARGET_SYSTEM?.trim() == 'qnx') {
                                  echo "Target system is QNX, retrieving build information..."
                                  buildinfo_mcu = sh(script:'./tools-bosch-proprietary/rcore/getmcubuildinfo.sh mcubin_qnx/${ACORE_CUSTOMER}_${ACORE_VARIANT,,}/build_version_info.h', returnStdout: true).trim()
                             
                             }
                             else
                             {
                                  buildinfo_mcu = sh(script:'./tools-bosch-proprietary/rcore/getmcubuildinfo.sh mcubin/${ACORE_CUSTOMER}_${ACORE_VARIANT,,}/build_version_info.h', returnStdout: true).trim()
                             
                             }
                            buildinfo_acore_mcu = "buildinfo_${acore_file_name}_${buildinfo_mcu}"
                             buildtag_mcu = sh(script: 'grep RCORE_TAG mcubin/${ACORE_CUSTOMER}_${ACORE_VARIANT,,}/build_version_info.h | sed \'s/RCORE_TAG//\'', returnStdout: true).trim()

                            
                            sh """
                                set -ex
                                
                                echo "${buildinfo_mcu}"
                                echo "${buildinfo_acore_mcu}"
                                echo "${buildtag_mcu}"
                                
                            """
                            
                            }
                          }
                        }
                    }
                
            }
        }//buildinfo                        
        stage('Build system target') {
          steps {
            defaultSteps {
                when_(BUILD_LINUX) {
                  withCredentials([usernamePassword(credentialsId: "randong_pincode", usernameVariable: 'pincode_user', passwordVariable: 'pincode_code')]) {
                    dir("repo_ws") {
                        script {
                            def buildOptions = NEED_DISK_IMG ?["-D"] : []
                            if (QTD_ENABLE)
                                 buildOptions = buildOptions + " -Q enable "
                            if (NEED_OTAPKG)
                                 buildOptions = buildOptions + " -O"
                            if (NEED_RECOVER_IMG)
                                 buildOptions = buildOptions + " -R "
                            if (BUILD_FIRMWARE)
                                 buildOptions = buildOptions + " -F"  
                         
                            def buildCommand = getBuildCommand(
                                                    module: "all",
                                                    variant:"${ACORE_VARIANT}",
                                                    type:"${BUILD_TYPE}",
                                                    hardware:"${ACORE_HARDWARE}",
                                                    scenario:"${ACORE_SCENARIO}",
                                                    options: buildOptions
                                                )
                            try {
                            if (COVERITY) {
                                
                            } else {
                                  RunBuildCommand(script: buildCommand)
                                  
                                  archives["acore_image"] = "${output_base_dir}/target/product/img_packages"
                                  archives["acore_image_symbols"] = "${output_base_dir}/target/product/symbols"
                                  sh """
                                   set -exu
                                   echo "startacore_image"
                                   acore_image_path="${output_base_dir}/target/product/img_packages/"
                                   mkdir -p "\${acore_image_path}/version/"
                                   cp  -rf  ${mcu_path}//build_version_info.h   "\${acore_image_path}/version/"
                                   cp -rf buildinfo.txt  "\${acore_image_path}/version/"
                                   cp -rf buildinfo.txt  "${buildinfo_acore_mcu}"
                                """
                                  if (NEED_OTAPKG) {                                  
                                  archives["hr_ota_packages"]="${pwd()}/${output_base_dir}/target/product/ota_packages"
                                  sh """
                                   set -exu
                                   echo "starthr_ota_packages"
                                   ota_image_path="${output_base_dir}/target/product/ota_packages/"
                                   mkdir -p "\${ota_image_path}/version/"
                                   cp  -rf  ${mcu_path}/build_version_info.h   "\${ota_image_path}/version/"
                                """
                                  }
                                  
                                   latest_folder=getLatestFolder()
                                 sh """
                                   set -exu
                                   echo  ${latest_folder}
                                   cp ${output_base_dir}/log/package.log  ${latest_folder}/
                                   
                                   
                                """
                                  archives["build_log"] = "${pwd()}/${latest_folder}"

                            }
                            }catch (Exception ex) {
                               //print e
                               latest_folder=getLatestFolder()
                               //archives["error_log"] = latest_folder
                               // archiveArtifacts artifacts: "upload/**"
                               archiveArtifacts artifacts: "${latest_folder}/**", followSymlinks: false
                               currentBuild.result='FAILURE'
                               error("failed build.")
                            }
                        }
                        
                    }
                }
              }
            }
          }
        }//end of build LINUX
        stage('OTA_PACKAGE') {
          steps {
            defaultSteps {
                when_(OTA_PACKAGE) {
                    dir("repo_ws") {
                        script {
                            //def buildCommand = "tools/package_generate/package_generate -A ${output_base_dir}/target/product/img_packages/"
                            def workspace = pwd()
                            
                            def buildCommand = " tools/package_generate/package_generate -A ${pwd()}/${output_base_dir}/target/product/img_packages/  -E  ${pwd()}/3rdparty/firmware/eth_switch/${customer_varient}/release/ -O j6epkg" //update.zip
                            def buildCommand_rsa = " tools/package_generate/package_rsa_generate -P  tools/package_generate/testdata/openssl_oem3k_priv.pem  -S ./j6epkg/update.zip -O j6epkg" //update.rsa
                            try {
                                 dockerRun(script: buildCommand,filename:"jenkins_build_bosch_otapackage")                                  
                                 dockerRun(script: buildCommand_rsa,filename:"jenkins_build_bosch_otapackage_rsa")      
                                  archives["bosch_ota_package"] = "${pwd()}/j6epkg"
                                  sh """
                                   set -exu
                                   bosch_ota_package_path="j6epkg/"
                                   echo "start_bosch_ota_packages"
                                   mkdir -p "\${bosch_ota_package_path}/version/"
                                   cp  -rf ${mcu_path}/build_version_info.h   "\${bosch_ota_package_path}/version/"
                                """
                            
                            }catch (Exception ex) {
                               print ex
                               currentBuild.result='FAILURE'
                               error("Docker run failed with an exception.")                               
                               //archiveArtifacts artifacts: "${latest_folder}/**", followSymlinks: false
                            }
                        }
                        
                    }
                }
            }
          }
        }//
        stage('QTD_KEY_UPLOAD') {
            steps {
                when_(QTD_ENABLE) {
                    defaultSteps {
                       dir("repo_ws") { // run in repo_ws for dockerRun to work
                        script {
                          catchError(buildResult: 'SUCCESS', stageResult: 'FAILURE') {
                            def uploadDir = "${pwd()}/QTD_KEY/"
                            withCredentials([usernamePassword(credentialsId: "J6E_INT_PACKAGE_PASSWORD_CREDENTIAL_ID", usernameVariable: 'INT_USER', passwordVariable: 'INT_PASSWORD')]) {
                            
                                sh """#!/usr/bin/env bash
                                    set -eu +x
                                    mkdir -p ${uploadDir}
                                    if [ -f "chipcode/j6e_sdk_qnx/build_tools/hobot_tools/keys/qtd_keys/ec_private_key.pem" ]; then
                                        cd chipcode/j6e_sdk_qnx/build_tools/hobot_tools/keys/qtd_keys/
                                        zip -rP ${INT_PASSWORD} ${uploadDir}/QTD_only_for_int.zip ./*
                                    fi
                                """
                            

                        }

                            archives["QTD_key"] = "${uploadDir}"
                            }
                          }
                        }
                    }
                }
            }
        }//stage bsw confile
        //build_archive_file  
        //stage('build archive file') {
            //steps {
                //when_(MULTI_ARCHIVE) {
                    //script {
                        //build_archive_file()
                    //}
                //}
            //}
        //}
          stage('CONAN_BSW_SDK') {
            steps {
                when_(CONAN_BSW_SDK) {
                    defaultSteps {
                       dir("repo_ws") { // run in repo_ws for dockerRun to work
                        script {
                          catchError(buildResult: 'SUCCESS', stageResult: 'FAILURE') {
                            def uploadDir = "${pwd()}/CONAN_BSW_SDK"

                            sh """
                                
                                mkdir -p ${uploadDir}
                            """
                            // finally archive sdk file

                            archives["conan_bsw_sdk"] = "${pwd()}/${output_base_dir}/target/deploy/asw/"
                            }
                          }
                        }
                    }
                }
            }
        }//stage bsw confile       
        stage('Compiler warning') {
            steps {
                when_(COMPILER_WARNING) {
                    script {
                        catchError(message: "${STAGE_NAME} failed", buildResult: 'SUCCESS', stageResult: 'FAILURE', catchInterruptions: false) {
                            stage('Pull SCA Docker Image') {
                                catchError(message: "${STAGE_NAME} failed", buildResult: 'SUCCESS', stageResult: 'FAILURE', catchInterruptions: false) {
                                    def maxRetries = 5
                                    def delay = 1
                                    def isRetry = false
                                    buildImage = docker.image("${SCA_DOCKER_REGISTRY}/${SCA_BUILD_IMAGE}")
                                    retry(maxRetries) {
                                        if (isRetry) { sleep time: delay, unit: 'MINUTES' } else { isRetry = true }
                                        withDockerRegistry([url: "https://${SCA_DOCKER_REGISTRY}", credentialsId: SCA_DOCKER_REGISTRY_CREDENTIALS]) {
                                            buildImage.pull()
                                        }
                                    }
                                }
                            }
                            def userName = "${sh(script: 'id -un', returnStdout: true).trim()}"
                            def userHome = "${sh(script: 'echo \$HOME', returnStdout: true).trim()}"
                            def dockerMountOption = ""
                            if (fileExists("${userHome}/.gitconfig")) {
                                dockerMountOption = "-v \"${userHome}/.gitconfig:/home/${userName}/.gitconfig\" ${dockerMountOption}"
                            }
                            if (fileExists("${userHome}/.gitconfig.d")) {
                                dockerMountOption = "-v \"${userHome}/.gitconfig.d:/home/${userName}/.gitconfig.d\" ${dockerMountOption}"
                            }
                            if (fileExists("${userHome}/.ssh/known_hosts")) {
                                dockerMountOption = "-v \"${userHome}/.ssh/known_hosts:/home/${userName}/.ssh/known_hosts\" ${dockerMountOption}"
                            }
                            CURRENT_WS = "${env.WORKSPACE}/repo_ws"
                            def COMPILER_WARNING_LOG = "${CURRENT_WS}/${BUILD_ID}_compiler_warning.log"
                            def COMPILER_WARNINGS_REPORT_DIR = "${CURRENT_WS}/tools-bosch-proprietary/compiler-warnings/reports/compiler_warnings"
                            def DATASTORE_PATH = "${CURRENT_WS}/tools-bosch-proprietary/sca_tools/compiler_warning/sca_tools_compiler_warning.json"
                            buildImage.inside("--env USER_NAME=${userName} ${dockerMountOption}") {
                                sh 'sleep 5'
                                sh 'printenv'
                                stage('Generate Compiler Warning') {
                                    dir("${CURRENT_WS}") {
                                        sh """#!/usr/bin/env bash
                                            set -eu
                                            touch ${COMPILER_WARNING_LOG}
                                            pushd ${latest_folder}
                                            pwd
                                            find . -type f -name "*.log" | while read log_file
                                                do
                                                    echo "Processing file: \$log_file"
                                                    cat "\$log_file" >> ${COMPILER_WARNING_LOG}
                                                    echo -e "\n================================ End of \$(basename "\$log_file") ================================\n" >> ${COMPILER_WARNING_LOG}
                                                done
                                            echo "All log files have been merged into ${COMPILER_WARNING_LOG}"
                                            popd
                                            set -eux
                                            /usr/bin/python3 tools-bosch-proprietary/compiler-warnings/new_sca_tools.py compiler_warnings \
                                                -cf ${CURRENT_WS}/CODEOWNERS.txt \
                                                -cl ${COMPILER_WARNING_LOG} \
                                                -pr "${CURRENT_WS}" \
                                                -rd ${COMPILER_WARNINGS_REPORT_DIR} \
                                                --datastore_path ${DATASTORE_PATH}
                                            mkdir -p upload/compiler_warning
                                            cp ${COMPILER_WARNINGS_REPORT_DIR}/compiler_warnings.csv upload/compiler_warning/${BUILD_ID}_compiler_warning_report.csv
                                        """
                                        archiveArtifacts artifacts: 'upload/compiler_warning/**'
                                    }
                                }
                                stage('Upload to SCA_ARTIFACTORY') {
                                    when_(env.UPLOAD_SCA_ARTIFACTORY && env.UPLOAD_SCA_ARTIFACTORY.toBoolean()) {
                                        dir("${CURRENT_WS}") {
                                            SPLUNK_UPLOAD_FILE = "${COMPILER_WARNINGS_REPORT_DIR}/${SPLUNK_REPORT_FILE_NAME}"
                                            SPLUNK_UPLOAD_DIR = "${SCA_ARTIFACTORY_DOMAIN}/${params.BUILD_ID}"
                                            withCredentials([usernamePassword(credentialsId: "${SCA_ARTIFACTORY_CREDENTIALS}", usernameVariable: 'SCA_ARTIFACTORY_USER', passwordVariable: 'SCA_ARTIFACTORY_PASSWORD')]) {
                                                sh """#!/usr/bin/env bash
                                                    set -eux
                                                    perl artifactory_scripts/artifactory/deploy_file.pl \
                                                        -s ${SCA_ARTIFACTORY_URL} \
                                                        -r ${SCA_ARTIFACTORY_REPO} \
                                                        -u \${SCA_ARTIFACTORY_USER} \
                                                        -p \${SCA_ARTIFACTORY_PASSWORD} \
                                                        -i ${SPLUNK_UPLOAD_FILE} \
                                                        -c ${SPLUNK_UPLOAD_DIR} \
                                                        -force
                                                """
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }    
        
        stage('Archive') {
            steps {
                when_(MULTI_ARCHIVE||SYNC_SOC_SDK||UPLOAD) {
                    defaultSteps {
                       dir("repo_ws") { // run in repo_ws for dockerRun to work
                        script {
                            def uploadDir = "${pwd()}/upload"
                            
                            bash script: """
                                rm -rf ${uploadDir}/*
                                mkdir -p ${uploadDir}
                                mkdir -p "${uploadDir}/${BUILD_TYPE}_ota"
                                cp -rf "${buildinfo_acore_mcu}"  "${uploadDir}/"
                            """

                            
                                // create a list of compression commands
                                def compressCommands = archives.
                                    collect { k,v ->
                                        // SCC should have not the build type in its name (identical file for all builds)
                                        //def filename = "${BUILD_ID_MANGLED}${v != SCC_DIR ? "_${BUILD_TYPE}" : ""}${k ? "_" : ""}${k}.tgz"
                                        def filename = "${acore_file_name}${k ? "_" : ""}${k}${k == "acore_image" && ACORE_KMS_BUILD ? "_sig" : ""}${QTD_ENABLE ?"_qtd" : ""}"

                                        def filename_tgz = filename +  ".tgz"                                        
                                            
                                        if (k == 'hr_ota_packages') {
                                            // If the key is 'acore_image_ota_packages', copy the directory to uploadDir
                                            //bash script: """
                                            // cp -rf ${v}/* "${uploadDir}"/"${BUILD_TYPE}"_ota/
                                            //"""
                                            "bash -c \"mkdir -p ${uploadDir}/${filename}/ \"" 
                                            "bash -c \"cp -rf ${v}/* ${uploadDir}/${filename}/ \""    
                                        
                                        } else {
                                            // Otherwise, compress the directory
                                            compressDirectory("${v}", "${uploadDir}/${filename_tgz}")
                                        }
                                    }

                                if (VERBOSE) {
                                    echo "compressCommands=${compressCommands}"
                                }

                                // run the commands in parallel in a container
                                // container provides the "parallel" tool to run compression commands in parallel
                                //"\n".join(compressCommands) if compressCommands else ""
                                dockerRun(script: unindent("""
                                    parallel <<EOF
                                    ${compressCommands.join("\n")}
                                    EOF
                                    """),
                                    dockerParams: "--volume ${uploadDir}:${uploadDir}:rw ${FETCH_SCC ? "--volume ${SCC_DIR}:${SCC_DIR}:ro" : ""}")
                            
                            if (KASAN_VERSION){
                                bash script: """
                                    cd ${uploadDir}/
                                    ls
                                    ls | xargs -i mv -f {} kasan-{}
                                    ls
                                """
                            }
                            
                            
                            // finally archive the files for uploading
                            archiveArtifacts artifacts: "upload/**"
                            }
                        }
                    }
                }
            }
        }//stage achive
      
    }
    post {
        failure {
            script{
                if (KASAN_VERSION) {
                    currentBuild.result = "NOT_BUILT"
                }
            }
        }
        cleanup {
            markCurrentCloneOffline()
        }
    }
}

def compressDirectory(dir, archive) {
    // don't store the path in the archive
    // see https://stackoverflow.com/questions/18681595/tar-a-directory-but-dont-store-full-absolute-paths-in-the-archive
    if ("${dir}".endsWith("all_images_8295")) {
        "bash -c \"cd ${dir}/.. && tar --use-compress-program='pigz -9 -k' -cf ${archive} all_images_8295\""
    }
    else{
        "bash -c \"cd ${dir} && tar --use-compress-program='pigz -9 -k' -cf ${archive} *\""
    }
}

def areDockerImagesPresent() {
    def result = bash script: """
        echo FQ_BUILD_IMAGE=\${FQ_BUILD_IMAGE}
        echo FQ_COVERITY_IMAGE=\${FQ_COVERITY_IMAGE}
    """, capture: true

    FQ_BUILD_IMAGE = result.output.trim().split("\n").find { it.startsWith("FQ_BUILD_IMAGE=")}.split("=").last()
    FQ_COVERITY_IMAGE = result.output.trim().split("\n").find { it.startsWith("FQ_COVERITY_IMAGE=")}.split("=").last()

    if (VERBOSE) {
        echo "FQ_BUILD_IMAGE=${FQ_BUILD_IMAGE}"
        echo "FQ_COVERITY_IMAGE=${FQ_COVERITY_IMAGE}"
    }

    return (isDockerImagePresent(FQ_BUILD_IMAGE) && (!COVERITY || isDockerImagePresent(FQ_COVERITY_IMAGE)))
}


def pullImage(image) {
    if (!isDockerImagePresent(image)) {
        withCredentials([
                usernamePassword(credentialsId: DOCKER_REGISTRY_CREDENTIALS,
                    usernameVariable: 'DOCKER_USER',
                    passwordVariable: 'DOCKER_PASSWORD')]) {
            def registry = image.split("/").first()
            
            bash script: "docker login -u ${DOCKER_USER} -p ${DOCKER_PASSWORD} ${registry}"
            def short_image_name = image.minus("${registry}/")
            bash script: "docker pull ${image}"
            bash script: "docker tag  ${image}  ${short_image_name} "
        }

    }
}

def coverityCapture(p=[:]) {
    def buildCommand = p.get("buildCommand")
    def dockerParams = p.get("dockerParams", "")
    def scriptFile = p.get("filename","_script_.sh")

    writeFile file: scriptFile, text: "set -exu\n${buildCommand}"

    try {
        coverityRunner(cmd:
            "capture " +
            "-v --config ${COVERITY_CONFIG} " +
            "--scan-path ./ "+
            "--build-command \"/bin/bash ./${scriptFile}\"", dockerParams: dockerParams)
    } finally {
        sh "rm ${scriptFile}"
    }
}

def getDockerParams(p=[:]) {
    p.get("dockerParams", "") + " " +
        " --volume ${directoryUtils.getSharedCacheDir()}:${directoryUtils.getSharedCacheDir()}:rw,z"
}

def getDockerRunParams() {
    [
        "--volume ${directoryUtils.getSharedCacheDir()}:${directoryUtils.getSharedCacheDir()}:rw,z"
    ].join(' ')
}

def coverityRunner(p=[:]) {
    def cmd = p.get("cmd")
    def returnStatus = p.get("returnStatus", false)

    coverityUtils.withCoverity(credentials: COVERITY_CREDENTIALS_ID) {
        bash script: "./run_docker_coverity_runner.sh ${cmd} -- ${getDockerParams(p)}", returnStatus: returnStatus
    }
}
def RunBuildCommand(p = [:]) {
    
    def script = p.get("script")
    def scriptFile = p.get("filename","_script_.sh")
    //def scriptFile = "_script_.sh"

    // write script to file to allow quotes inside the script
    writeFile file: scriptFile, text: "set -exu\n${script}"
    try {
        bash script: """
            export INTEGRATION_ENV="true" 
            export DOCKER_IMAGE=${DOCKER_IMAGE}
            export buildinfo_mcu=${buildinfo_mcu}
            export buildtag_mcu=${buildtag_mcu}
            export VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER=${VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER}
            export SYSTEM_SUPPLIER_IDENTIFIER=${SYSTEM_SUPPLIER_IDENTIFIER}
            echo ${buildinfo_mcu}
            echo ${buildtag_mcu}
            if [ "$ACORE_KMS_BUILD" = true ]; then
              export PART_BUILD_WITH_KMS_KEYS=y
              echo "ACORE_KMS_BUILD is: $ACORE_KMS_BUILD"
            else
              echo "ACORE_KMS_BUILD is: $ACORE_KMS_BUILD"
            fi
            QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE} \
            # ./build_docker.sh  ./${scriptFile}
            #echo 'echo =======ok=======' > "${scriptFile}"
            cat "${scriptFile}"
            chmod +x "${scriptFile}"
            ./${scriptFile}
        """
    } finally {
        sh "rm ${scriptFile}"
    }
}

def dockerRun(p = [:]) {
    def dockerImage = p.get("dockerImage", DOCKER_IMAGE)
    def params = p.get("dockerParams", "") + " " + getDockerRunParams()
    def script = p.get("script")
    def scriptFile = p.get("filename","_script_.sh")
    //def scriptFile = "_script_.sh"

    // write script to file to allow quotes inside the script
    writeFile file: scriptFile, text: "#!/usr/bin/bash\nset -exu\n${script}"

    echo "Running inside container:\n${script}"

    try {
        def currentDir = "${pwd()}"  
        bash script: """
            #!/usr/bin/bash
            set -exu
            cd "${currentDir}"
            export INTEGRATION_ENV="true" 
            export DOCKER_IMAGE=${DOCKER_IMAGE}
            QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE} 
            chmod +x "${scriptFile}" 
            ##echo 'echo =======ok=======' > "${scriptFile}"
            cat "${scriptFile}"
            ./build_docker.sh  ${pwd()}/${scriptFile}
            
        """
    } finally {
        sh "rm ${scriptFile}"
    }
}

def isDockerImagePresent(image) {
    return sh(script: "docker image inspect ${image}", returnStatus: true) == 0
}

def buildEnviornment(script) {
    if (CCACHE) {
        withCcache(script)
    } else {
        script
    }
}

def withCcache(script) {
    def ccacheDir = "${directoryUtils.getSharedCacheDir()}/.ccache"
    unindent("""
    mkdir -p ${ccacheDir}
    export USE_CCACHE=1
    export CCACHE_DIR='${ccacheDir}'
    export CCACHE_EXEC=/usr/bin/ccache
    ccache -M 100G
    ccache --show-stats
    ${script}
    ccache --show-stats
    """)
}

def getBuildCommand(p = [:]) {
    def buildScript = ACORE_KMS_BUILD ? './kms_build.sh' : './build.sh'
    withCredentials([usernamePassword(credentialsId: "randong_pincode", usernameVariable: 'pincode_user', passwordVariable: 'pincode_code')]) {
                 if (ACORE_KMS_BUILD) {
                     buildScript = buildScript + " -p " + pincode_code
                 }
                 if (TARGET_SYSTEM == 'qnx') {
                     buildScript = buildScript + " -P ${ACORE_CUSTOMER}_${TARGET_SYSTEM}"
                 } else if (TARGET_SYSTEM == 'linux') {
                     buildScript = buildScript + " -P " + ACORE_CUSTOMER 
                 }
    }
    ([
        buildScript,
        "-v", p.get("variant"),
        "-t", p.get("type"),
        "-b", p.get("hardware"),
        "-m", p.get("module"),
        "-s", p.get("scenario")
    ] + p.get("options", [])).join(" ")
    
}


def fetchSccImages() {
    // wait on all autosar jobs to be finished
    lock(extra: AUTOSAR_LOCKS.collect{[resource: it]}) {
        echo "${AUTOSAR_JOBS} completed, fetching artifacts"
    }

    def versionInfo = []

    // setup the SCC_DIR
    SCC_DIR = "${pwd()}/${SCC_DIR}" // Make SCC_DIR an absolute path
    directoryUtils.deleteDirectory(dir: SCC_DIR)
    directoryUtils.createDir(dir: SCC_DIR)

    // for each autosar build matching the AUTOSAR_MODE (release or debug)
    AUTOSAR_JOBS_FILTERED.each { appVariant ->
        directoryUtils.deleteDirectory(dir: "autosar_ws")
        dir("autosar_ws") {
            // copy artifacts of autosar build
            copyArtifacts projectName: appVariant,
                selector: specific("${findSuccessfulSiblingBuild(appVariant)}"),
                target: pwd(),
                flatten: true

            // find zip file and version info
            def appVariantVersionInfo = readJSON(file: findFiles(glob: '*.json')[0].name, returnPojo: true)
            def sccZipFile = findFiles(glob: '*.zip').find { !it.name.endsWith("Debug_files.zip") }.name

            // unzip the zip file
            unzip zipFile: sccZipFile, dir: pwd()

            // copy the files, referenced in the version info, to the SCC_DIR
            for (i in appVariantVersionInfo) {
                def filename = i.containsKey("FileName") ? i.get("FileName") : i.get("File Name")
                sh "cp UpdateCM/${filename} ${SCC_DIR}/"
                versionInfo.add(i)
            }
        }
    }

    // create version.txt, listing all firmware files of all builds
    def versionText = convertJsonToTxt(versionInfo)

    // write the version files
    writeFile file: "${SCC_DIR}/version.txt", text: versionText
    writeJSON file: "${SCC_DIR}/version.json", json: versionInfo

    if (VERBOSE) {
        echo "versionInfo=${versionInfo}"
        echo versionText
        sh "ls -al ${SCC_DIR}"
    }

    // archives["scc_${AUTOSAR_MODE}"] = SCC_DIR #No need to J6E
}

def findSuccessfulSiblingBuild(name) {
    def result = httpRequest httpMode: 'GET', authentication: JENKINS_API_CREDENTIALS,
        validResponseCodes: '200',
        url: "${JOB_URL.split("/")[0..-2].join("/")}/${name}/api/json"
    def resultData = readJSON text: result.getContent()
    def buildDetails = null

    for (build in resultData.builds) {
        buildDetails = getBuild(build.url)
        if (isSiblingBuild(buildDetails)) {
            break;
        }
    }

    if (buildDetails?.result == "SUCCESS") {
        return buildDetails.number
    } else {
        error("No successful build ${name} for ${UPSTREAM_JOB}#${UPSTREAM_BUILD} found.")
    }
}

def getBuild(buildUrl) {
    def result = httpRequest httpMode: 'GET', authentication: JENKINS_API_CREDENTIALS,
        validResponseCodes: '200',
        url: "${buildUrl}/api/json"
    readJSON text: result.getContent()
}

def isSiblingBuild(buildData) {
    return buildData.actions.find { it.get("_class") == "hudson.model.CauseAction" }?.
        causes.find {
            it._class == "org.jenkinsci.plugins.workflow.support.steps.build.BuildUpstreamCause" &&
            it.upstreamProject == UPSTREAM_JOB &&
            it.upstreamBuild == UPSTREAM_BUILD.toInteger()
        } != null
}

@NonCPS
def unindent(s) {
    s.split("\n").collect { it.trim() }.join("\n")
}

@NonCPS
def convertJsonToTxt(versionInfo) {
    def columns = versionInfo[0].keySet().collectEntries {
        ["${it}": Math.max(it.length(), maxValueLength("${it}", versionInfo)) + 3 + 3 /* 3 spaces left and right */]
    }
    def title = columns.inject("|"){ r,v -> r + v.key.center(v.value) + "|"}
    def separator = "-" * title.length()
    def versionText = separator + "\n" + title + "\n" + separator

    for (v in versionInfo) {
        versionText += columns.inject("\n|"){r,w -> r + v[w.key].toString().center(w.value) + "|"}
        versionText += "\n" + separator
    }
    return versionText + "\n"
}

@NonCPS
def maxValueLength(name, values) {
    values.inject(0, { r,i -> r = Math.max(r, "${i[name]}".length())})
}

@NonCPS
def removePostfix(String s, String postfix) {
    s.endsWith(postfix) ? s.substring(0, s.length() - postfix.length()) : s
}
// TODO: How to handle big log files from build commands?
// bash script: command
    // captureFile: "logs/${JOB_BASE_NAME}-all.log",
    // captureFileErr: "logs/${JOB_BASE_NAME}-err.log",
    // compress: true,
    // archive: true





def build_archive_file() {
    stage('Archive_file') {
        defaultSteps {
            when_(MULTI_ARCHIVE) {
                dir("repo_ws") {                    
                        script {
                            def buildCommand = getBuildCommand(object: "none")
                        
                            if (COVERITY) {
                                coverityCapture(buildCommand: buildCommand)
                            } else {
                                //dockerRun(script: buildCommand)
                                bash script: """
                                 set -x
                                 echo "build_archive_file"               
                                """
                            }

                            archives[""] = "${pwd()}/${IMAGE_DIR}"

                            ARCHIVE_DIRS.each {
                                archives[it.trim()] = "${pwd()}/${it.trim()}"
                            }

                        }
                }                   
            }
        }
    }
}

// Define the function to get the latest folder
def getLatestFolder() {
    // Execute the shell command and capture the output
    def latestFolder = sh(
        script: """
            target_dir="${output_base_dir}/log"
            latest_folder=\$(ls -1d \$target_dir/202*-*-* | sort -r | head -n 1)
            echo \$latest_folder
        """,
        returnStdout: true
    ).trim()
    
    // Check if the folder was retrieved successfully
    if (!latestFolder) {
        error "Failed to retrieve the latest folder."
    }
    
    return latestFolder
}

