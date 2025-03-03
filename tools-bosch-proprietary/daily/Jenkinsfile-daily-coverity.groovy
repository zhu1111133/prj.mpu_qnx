#!/usr/bin/env groovy
// -*- coding: utf-8 -*-

//####################################################################################################
//                                    daily_coverity_pipeline.groovy
//
// Jenkins declarative pipeline for running Coverity static code analysis on GM-VCU project.
//
// This pipeline expects the parameters AUTOSAR_CONFIGURATION, MULTI_CONFIGURATION and BUILD_ID
// to be set. It will runs Coverity for the Autosar (Windows) and the Multi (Linux) build.
// It offers the parameter DRY_RUN to run the pipeline without running any Coverity commands.
// This can be used for shorter turn around times during pipeline development.
//
// Copyright Robert Bosch Car Multimedia GmbH 2020. All rights reserved.
//####################################################################################################

def CREDENTIALS_ID() { "0b3cb0d8-49d9-4bca-a931-b65acdf10e44" }

// ---------------------------------------------------------------------------------------------------
// Autosar scripted stage
// ---------------------------------------------------------------------------------------------------

def AutosarCoverityStage(String id, String branch, String subdir, String manifest_file, String board) {
    //node ("WINDOWS_BUILD && swarm && " + "${branch}") {
    node ("WINDOWS_BUILD && coverity ") {
        def tools_bosch_proprietary = "${env.WORKSPACE}\\tools-bosch-proprietary"
        // TODO: why don't we build in the default workspace? We do a clean checkout on Windows anyway.
        def WORKSPACE_DIR = "D:/AutoSAR/Coverity_${branch}/${board}"
        def WORKSPACE_DIR_SUBST  = "W:"
        def misra_config_file = "${WORKSPACE_DIR}\\LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\coverity-config\\MISRA_c2012_CM_gmvcu.config"

        stage("${id} checkout") {
            ws("${WORKSPACE_DIR}") {
                normalize_workspace("${manifest_file}", 'autosar,boschtools', "${branch}")
                // release W:\ from previous run
                bat "if exist W:\\ SUBST W: /D "
                // workspace W:\ is leading to an exception, see https://issues.jenkins-ci.org/browse/JENKINS-43283
                // therefore we map the parent folder to W:\, so that the substituted workspace is not the root folder
                bat "SUBST W: ${WORKSPACE_DIR}"
            }
            // checkout the tools-bosch-proprietary repo to have the cov-runner script available
            // from the branch we are using for the pipeline
            checkout scm
        }
        stage("${id} coverity") {
            ws("${WORKSPACE_DIR}") {
                withCredentials([
                    usernamePassword(
                        credentialsId: CREDENTIALS_ID(),
                        passwordVariable: 'COVERITY_PASSWORD',
                        usernameVariable: 'COVERITY_USER')]) {
                    try {
                        bat """
                            cd /d ${WORKSPACE_DIR_SUBST}\\
                            call "C:\\Program Files\\Anaconda3\\Scripts\\activate.bat"
                            set AUTOSAR_BM=${params.AUTOSAR_BM.toString()}
                            set CLEAN_BUILD=true
                            set RELEASE_MODE=false
                            set AUTOSAR_APP=true
                            set AUTOSAR_BLU=false
                            set UTOSAR_BL=true
                            set AUTOSAR_BM=true
                            set AUTOSAR_HSM=true
                            set AUTOSAR_HSMU=true
                            set AUTOSAR_HEX2CM=true
                            set AUTOSAR_GEN_DNL=true
                            set COLLECT_DNL_FILE=true
                            if exist coverity rmdir coverity /q /s
                            python -u ${tools_bosch_proprietary}\\daily\\cov-runner.py ${params.DRY_RUN ? "--dry-run" : ""} --domain autosar --branch ${branch} --variant ${board} --misra-config ${misra_config_file} ${tools_bosch_proprietary}\\daily\\build_autosar.cmd ${board} %RELEASE_MODE% > coverity_autosar_${BUILD_ID}_${board}_log.txt 2>&1
                        """
                    } finally {
                        archiveArtifacts artifacts: "coverity_autosar_${BUILD_ID}_${board}_log.txt"
                    }
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------
// Multi scripted stage
// ---------------------------------------------------------------------------------------------------

def MultiCoverityStage(String id, String branch, String subdir, String manifest_file, String device, String android_variant, String qnx_variant, String secure_boot, String soc_list) {
    //node ("UBUNTU_BUILD && swarm && " + "${branch}") {
    node ("UBUNTU_BUILD && coverity") {
        def tools_bosch_proprietary = "${env.WORKSPACE}/tools-bosch-proprietary"
        def WORKSPACE_DIR = "/home/cmg1szh/workspace/Coverity_${branch}"

        stage("${id} checkout") {
            ws("${WORKSPACE_DIR}") {
                normalize_workspace("${manifest_file}", 'all', "${branch}")
            }
            // checkout the tools-bosch-proprietary repo to have the cov-runner script available
            // from the branch we are using for the pipeline
            checkout scm
        }
        stage("${id} coverity") {
            ws("${WORKSPACE_DIR}") {
                withCredentials([
                    usernamePassword(
                        credentialsId: CREDENTIALS_ID(),
                        passwordVariable: 'COVERITY_PASSWORD',
                        usernameVariable: 'COVERITY_USER')]) {
                    try {
                        sh """#!/usr/bin/env bash
                            set -eux

                            LOCAL_WORKSPACE=$WORKSPACE
                            unset WORKSPACE
                            unset BUILD_NUMBER
                            export GM_P_TARGET_PRODUCT=${device}
                            export GM_P_TARGET_BUILD_VARIANT=${android_variant}
                            export GM_P_QNX_TARGET_BUILD_VARIANT=${qnx_variant}
                            export SECURE_BOOT=${secure_boot}
                            export SOC_LIST=${soc_list}
                            source ${tools_bosch_proprietary}/ci/multi/enable_ccache.sh
                            export MAIN_VERSION=${BUILD_ID}
                            rm -rf ${WORKSPACE_DIR}/LINUX/android/out/
                            ${tools_bosch_proprietary}/daily/cov-runner.py ${params.DRY_RUN ? "--dry-run" : ""} --domain multi --branch ${branch} --variant ${device} ./build_all_plusqnx.sh -m new -o all -v userdebug -p 8155 > coverity_multi_${BUILD_ID}_log.txt 2>&1
                        """
                    } finally {
                        archiveArtifacts artifacts: "coverity_multi_${BUILD_ID}_log.txt" // files needed by Synopsis support: coverity/build-log.txt, coverity/output/analysis-log.txt"
                    }
                }
            }
        }
    }
}

// TODO: move to a library or in a python script?
def normalize_workspace(def manifest_file, def group, def branch) {
    retry(10) {
        if (env.NODE_LABELS.contains('WINDOWS_BUILD')) {
            if (params.CLEANWS) {
                cleanWs()
                bat "if exist C:\\DVCFG_Cache rmdir C:\\DVCFG_Cache /q /s"
            }
            bat "repo init --no-repo-verify -u cm_gerrit:projects/gwm/v35/manifests -m ${manifest_file} -b %MANIFESTS_REVISION% -g ${group}"
            bat 'repo forall --ignore-missing -j 16 -c cmd.exe /c "git reset --hard --quiet || echo"'
            bat 'repo forall -j 16 -c cmd.exe /c "git clean -fdx || echo"'
            try {
                bat "repo sync -j 16 -c -q --detach --force-sync "
            }
            catch (exc) {
                cleanWs()
                throw exc
            }
        }
        else {
            if (env.NODE_LABELS.contains('UBUNTU_BUILD')) {
                sh 'sudo /opt/Symantec/symantec_antivirus/rtvscand -k shutdown||true'
                if (params.CLEANWS) {
                    cleanWs()
                }
                sh '''#!/usr/bin/env bash
                    set -eux
                    # Clean folders that are explicityly specified to delete before repo init / repo sync
                    # This is a way to resolve issues such as repo refusing to delete repositories that are removed from the manifest, without performing a full clean
                    if [ -n "${CLEAN_WS_PATHS:-}" ] ; then
                        echo "Cleaning workspace paths specified by CLEAN_WS_PATHS parameter"
                        for cleanpath in "${CLEAN_WS_PATHS}"; do
                            rm -rf ${cleanpath}
                        done
                    fi
                '''
            }
            // Currently only set the repo manifest path by branch name
            // Ecarx use project own ,others use the same as GWM/GAC
            def manifestRepoPath = ''
            if("${branch}".contains('rb-ecarx')) {
                manifestRepoPath = 'cm_gerrit:projects/ecarx/dhu/manifests'
            } else {
                manifestRepoPath = 'cm_gerrit:projects/gwm/v35/manifests'
            }
            sh """#!/usr/bin/env bash
                set -eux
                repo init -u ${manifestRepoPath} -m ${manifest_file} -b ${MANIFESTS_REVISION} -g ${group} --reference=${params.gwm_local_mirror}
                repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
                repo sync --detach -j 16 -c --force-sync --quiet >/dev/null||{
                    repo forall -j 16 -c git clean -fdx >/dev/null 2>&1||true
                    exit 1
                }
            """
        }
    }
}

// ---------------------------------------------------------------------------------------------------
// Declarative pipeline
// ---------------------------------------------------------------------------------------------------

pipeline {
    agent none
    parameters {
        // Parameters passed from calling job (TODO: remove default values):
        // TODO: BUILD_ID is a name clash with Jenkins variable, see https://rb-jmaas.de.bosch.com/CM_GMVCU/env-vars.html/
        text(name: "AUTOSAR_CONFIGURATIONS",
            defaultValue: "",
            description: "List of build variants for Autosar. Each variant is a comma separated list, e.g. 'MidB1,rb_my23_es10,gmvcu,bosch_vcu_aosp_restricted_static.xml,MidB1,true,true'")
        text(name: "MULTI_CONFIGURATIONS",
            defaultValue: "",
            description: "List of build variants for Multi. Each variant is a comma separated list, e.g. 'RB_ES10,rb_my23_es10,gmvcu,bosch_vcu_aosp_static.xml,msmnile_gvmq,true,true,true'")
        string(name: 'BUILD_ID',
            defaultValue: "",
            description: "The build id of the triggering build, e.g. 'rb_my23_es10_2020.09.3'")
        booleanParam(name: "DRY_RUN", defaultValue: false, description: "Suppress Coverity commands (in order to test the pipeline)")
        // TODO: clarify which variables are really required here (are they provided by the triggering job?)
        booleanParam(name: 'AUTOSAR_BM', description: "Enable build of Boot Manager")
        booleanParam(name: 'CLEANWS', description: "Clean workspace before build", defaultValue: 'True')
    }
    options {
        timestamps()
        buildDiscarder(logRotator(numToKeepStr: '100'))
        parallelsAlwaysFailFast()
        //disableConcurrentBuilds()
    }
    environment {
        MANIFESTS_REVISION = "refs/tags/${params.BUILD_ID}"
    }
    stages {
        stage('Set Build Name') {
            agent {
                label "UBUNTU_MISC && !swarm"
            }
            steps {
                buildName "${BUILD_ID}"
            }
        }
        stage('Coverity') {
            steps {
                script {
                    def varBuild = [:]

                    // analyze Autosar configurations
                    def configurations = params.AUTOSAR_CONFIGURATIONS.readLines()
                    for (config in configurations) {
                        def (id,branch,subdir,manifest_file,board,stoponerror,coverity) = config.tokenize(',')
                        if (coverity.toBoolean()) {
                            varBuild[(id)] = {AutosarCoverityStage(id,branch,subdir,manifest_file,board)}
                        }
                    }
                    // analyze Multi configurations
                    configurations = params.MULTI_CONFIGURATIONS.readLines()
                    for (config in configurations) {
                        def (id,branch,subdir,manifest_file,device,android_variant,qnx_variant,secure_boot,soc_list,stoponerror,coverity) = config.tokenize(',')
                        if (coverity.toBoolean()) {
                            varBuild[(id)] = {MultiCoverityStage(id,branch,subdir,manifest_file,device,android_variant,qnx_variant,secure_boot,soc_list)}
                        }
                    }
                    // build the configurations if any
                    if (varBuild.size() > 0) {
                        parallel varBuild
                    }
                }
            }
        }
    }
    post {
        fixed {
            node('master') {
                mail to: env.RECIPIENTS,
                from: 'git_auto.cm_admin@cn.bosch.com',
                subject: currentBuild.currentResult+': '+currentBuild.fullDisplayName,
                body: currentBuild.currentResult+'\n'+BUILD_URL
                //office365ConnectorSend (
                //    webhookUrl: "https://outlook.office.com/webhook/ace2157a-ad48-4ea2-ac02-357e524b76fc@0ae51e19-07c8-4e4b-bb6d-648ee58410f4/JenkinsCI/a9afbbcdd9fa4276bc3520fa880e4ab4/13bd54ad-bab9-49a4-b9ca-67a0e0b4e278",
                //    status: currentBuild.currentResult,
                //    color: '00ff00',
                //    message: "${JOB_NAME} - ${BUILD_DISPLAY_NAME}<br>Pipeline duration: ${currentBuild.durationString.minus(' and counting')}"
                //)
            }
        }
        regression {
            node('master') {
                mail to: env.RECIPIENTS,
                from: 'git_auto.cm_admin@cn.bosch.com',
                subject: currentBuild.currentResult+': '+currentBuild.fullDisplayName,
                body: currentBuild.currentResult+'\n'+BUILD_URL
                //office365ConnectorSend (
                //    webhookUrl: "https://outlook.office.com/webhook/ace2157a-ad48-4ea2-ac02-357e524b76fc@0ae51e19-07c8-4e4b-bb6d-648ee58410f4/JenkinsCI/a9afbbcdd9fa4276bc3520fa880e4ab4/13bd54ad-bab9-49a4-b9ca-67a0e0b4e278",
                //    status: currentBuild.currentResult,
                //    color: 'ff0000',
                //    message: "${JOB_NAME} - ${BUILD_DISPLAY_NAME}<br>Pipeline duration: ${currentBuild.durationString.minus(' and counting')}"
                //)
            }
        }
    }
}
