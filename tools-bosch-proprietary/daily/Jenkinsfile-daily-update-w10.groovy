#!/usr/bin/env groovy
// -*- coding: utf-8 -*-

//####################################################################################################
//
//                    Jenkinsfile-daily-update-w10.groovy
//
//  Created by Nico Wald (nico.wald@de.bosch.com)
//  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
//
//  required parameters to be defined in job:
//    CLEAN_MIRROR - cleanup mirror
//    CLEAN_WS - clean workspace
//    CLEAN_PATHS - inactive workspace paths
//
//####################################################################################################
(main_id,main_manifest_branch,main_subdir,main_manifest_file,main_device,main_main,main_stoponerror,main_remainder) = env.AUTOSAR_CONFIGURATIONS.tokenize('\n,')

varMap = [:]
String varMapStructure = "ID \t:\t[Exec, Stop, Deploy, DOMAIN_BUILD_ID]"

pipeline {
    triggers {
        cron '15 21 * * *'
    }
    agent {
        label env.TEMPLATE_NODE+' && !swarm'
    }
    options {
        timestamps()
        timeout(time: 20, unit: 'HOURS')
        disableConcurrentBuilds()
        buildDiscarder(logRotator(numToKeepStr: '100'))
        skipStagesAfterUnstable()
    }
    stages {
        stage('Cleanup') {
            steps {
                script {
                    if (params.CLEAN_MIRROR) {
                        ws("${GMVCU_LOCAL_MIRROR}") {
                            cleanWs()
                        }
                    }
                    if (params.CLEAN_WS) {
                        bat "if exist C:\\DVCFG_Cache rmdir C:\\DVCFG_Cache /q /s"
                    }
                    def cleanpaths = env.CLEAN_PATHS.readLines()
                    for (cleanpath in cleanpaths) {
                        bat "if exist C:\\jenkins\\workspace\\${cleanpath} rmdir C:\\jenkins\\workspace\\${cleanpath} /q /s"
                    }
                }
            }
        }
        stage('Update Repo Mirror') {
            steps {
                ws("${GMVCU_LOCAL_MIRROR}") {
                    script {
                        def configurations = env.AUTOSAR_CONFIGURATIONS.readLines()
                        for (config in configurations) {
                            def (id,branch,subdir,manifest_file,device,stoponerror) = config.tokenize(',')
                            bat "repo init --mirror --no-repo-verify -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -b ${branch} -g autosar,boschtools || echo ignored"
                            bat "repo init --no-repo-verify -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -b ${branch} -g autosar,boschtools"
                            bat "repo sync --detach -j 4 --force-sync"
                        }
                    }
                }
            }
        }
        stage('Update Workspaces') {
            steps {
                script {
                    def configurations = env.AUTOSAR_CONFIGURATIONS.readLines()
                    for (config in configurations) {
                        def (id,branch,subdir,manifest_file,board,stoponerror) = config.tokenize(',')
                        varMap[(id)] = ['true', stoponerror]
                        AutosarBuildStage(id,branch,subdir,manifest_file,board,stoponerror)
                    }
                }
            }
        }
        stage('create snapshot') {
            steps {
                timeout(time: 6, unit: 'HOURS') {
                    waitUntil {
                        script {
                            try {
                                // create snapshot
                                if (env.TEMPLATE_NODE.startsWith("si-zeng") ) {
                                    build job: 'CI_BIaaS/DemandRequestNG', parameters: [string(name: 'Template', value: env.TEMPLATE_NODE), string(name: 'NumberOfClones', value: '0'), string(name: 'SnapshotType', value: 'new'), string(name: 'SnapshotToDelete', value: ''), string(name: 'SnapshotDescription', value: '')]
                                }
                                if (env.TEMPLATE_NODE.startsWith("si-z669") ) {
                                    build job: 'CI_BIaaS/DemandRequest', parameters: [string(name: 'TemplateVM', value: env.TEMPLATE_NODE), string(name: 'NumberOfClones', value: '0'), string(name: 'SnapshotName', value: 'new'), string(name: 'SnapshotToDelete', value: ''), string(name: 'SnapshotDescription', value: '')]
                                }
                                return true
                            }
                            catch (exc) {
                                sleep(time: 15, unit: 'MINUTES')
                                return false
                            }
                        }
                    }
                }
            }
        }
    }
    post {
        changed {
            node('master') {
                script {
                    if (currentBuild.currentResult != 'FAILURE') {
                        mail bcc: '', body: currentBuild.currentResult+'\n'+BUILD_URL, cc: '', from: 'noreply-biaas-cm_gmvcu@bosch.com', replyTo: '', subject: env.JOB_NAME, to: 'Nico.Wald@de.bosch.com,Christian.Harms@de.bosch.com,Bjorn.Pileryd@us.bosch.com'
                    }
                }
            }
        }
        failure {
            node('master') {
                mail bcc: '', body: currentBuild.currentResult+'\n'+BUILD_URL, cc: '', from: 'noreply-biaas-cm_gmvcu@bosch.com', replyTo: '', subject: env.JOB_NAME, to: 'Nico.Wald@de.bosch.com,Christian.Harms@de.bosch.com,Bjorn.Pileryd@us.bosch.com'
            }
        }
    }
}

def normalize_workspace(def manifest_file, def group, def branch) {
    if (params.CLEAN_WS) {
        cleanWs()
    }
    bat "repo init --no-repo-verify -u cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -b ${branch} -g ${group} --reference=${GMVCU_LOCAL_MIRROR}"
    bat 'repo forall --ignore-missing -j 16 -c cmd.exe /c "git reset --hard --quiet || echo"'
    try {
        bat 'repo sync --detach --force-sync'
    }
    catch (exc) {
        cleanWs()
        bat "repo init --no-repo-verify -u cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -b ${branch} -g ${group} --reference=${GMVCU_LOCAL_MIRROR}"
        bat 'repo sync --detach --force-sync'
    }
}

def AutosarBuildStage(def id, def branch, def subdir, def manifest_file, def board, def stoponerror) {
    stage("${id} Autosar build stage") {
        def SUBJECT = "AUTOSAR"
        def TARGET_DOMAIN = "${SUBJECT}-${id}"
        def DOMAIN_BUILD_ID = VersionNumber([
            versionNumberString: "${TARGET_DOMAIN}-${branch}" ]);
        def WSDIR = "C:/jenkins/workspace/${branch}/${board}"
        def ShortDir  = "W:"
        withEnv(["DOMAIN_BUILD_ID=${DOMAIN_BUILD_ID}"]) {
            try {
                varMap[(id)][2] = '-1'
                varMap[(id)][3] = "DOMAIN_BUILD_ID=${DOMAIN_BUILD_ID}"
                ws("${WSDIR}/vcu/autosar/VIP_Target_Bosch/lib/platform_lib") {
                    cleanWs()
                }
                ws("${WSDIR}") {
                    normalize_workspace("${manifest_file}", 'autosar,boschtools', "${branch}")
                    bat 'SUBST W: /D||echo'
                    bat "SUBST W: ${WSDIR}"
                }
                ws("${ShortDir}/vcu/autosar/VIP_Build") {
                    bat "cmd /c build.bat -o hsm -g -t RELEASE"
                    if (params.AUTOSAR_BM) {
                        bat "cmd /c build.bat -o bm -g -t RELEASE"
                        bat "cmd /c build.bat -o bl -g -t RELEASE"
                    }
                    bat "cmd /c build.bat --unittest"
                    bat "cmd /c build.bat --board ${board} -g -t RELEASE"
                }
            }
            catch (exc) {
                handle_exception(exc, id, "FAILED=${DOMAIN_BUILD_ID}")
            }
        }
    } // stage Autosar build stage
}

def handle_exception (def EXC, def DOMAIN, def MESSAGE) {
    echo EXC.getMessage()
    varMap[(DOMAIN)][3] = MESSAGE
    if ( ! varMap[(DOMAIN)][1].toBoolean()) {
        varMap[(DOMAIN)][2] =  '0'
    }
    else {
        varMap[(DOMAIN)][2] =  '-1'
        currentBuild.result = 'FAILURE'
        error "Failed in ${DOMAIN}"
    }
}
