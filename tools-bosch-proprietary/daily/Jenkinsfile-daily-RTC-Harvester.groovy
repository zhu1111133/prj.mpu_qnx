#!/usr/bin/env groovy
// -*- coding: utf-8 -*-

//####################################################################################################
//                                    daily_RTC-Harverter_pipeline.groovy
// Copyright Robert Bosch Car Multimedia GmbH 2020. All rights reserved.
//####################################################################################################


(main_id,main_manifest_branch,main_subdir,main_manifest_file,main_device,main_main,main_stoponerror,main_coverity) = params.MULTI_CONFIGURATION.split(",")
//RB_ES12,rb_my23_es12,gmvcu,bosch_vcu_aosp.xml,msmnile_gvmq,true,true,true

pipeline {
    agent none
    environment {
        PASSWD = credentials('GM-High')
    }
    options {
        timestamps()
        buildDiscarder(logRotator(numToKeepStr: '100'))
        parallelsAlwaysFailFast()
        disableConcurrentBuilds()
    }
    stages {
        stage('filter and generate ticket file') {
            agent {
                label "UBUNTU_MISC && !swarm"
            }
            steps {
                script {
                    def WSDIR = "/var/jenkins/workspace/RTC-Harvester"
                    lock("${WSDIR}") {
                        ws("${WSDIR}") {
                            normalize_workspace(main_manifest_file, main_manifest_branch, 'boschtools')
                            sh '''#!/usr/bin/env bash
                                python3 tools-bosch-proprietary/ci/rqm_rtc/update_ticket.py --manifestsdir .repo/manifests
                            '''
                            stash name: "ticket_file" , includes: "tickets.xlsx"
                        }
                    }
                }
            }
        }
        stage('call importer tool to update the ticket') {
            agent {
                label "WINDOWS_BUILD && swarm"
            }
            steps {
                script {
                    def WSDIR = "C:/jenkins/workspace/RTC-Harvester"
                    lock("${WSDIR}") {
                        ws("${WSDIR}") {
                            normalize_workspace(main_manifest_file, main_manifest_branch, 'boschtools')
                            unstash  "ticket_file"
                            bat "tools-bosch-proprietary\\ci\\rqm_rtc\\EXPORT_TOOL\\rtcExportCommand.bat"
                        }
                    }
                }
            }
        }
    }
    post {
        failure {
            mail to: 'Hi_CM_GMVCU_SW_Integration_Jenkins@bcn.bosch.com',
                subject: "FAILURE: ${currentBuild.fullDisplayName}",
                body: "Something went wrong: ${env.BUILD_URL}"
        }
        fixed {
            mail to: 'Hi_CM_GMVCU_SW_Integration_Jenkins@bcn.bosch.com',
                subject: "FIXED: ${currentBuild.fullDisplayName}",
                body: "Back to normal: ${env.BUILD_URL}"
        }
    }
}


def normalize_workspace(def manifest_file, def manifest_branch, def group) {
    retry(10) {
        if (env.NODE_LABELS.contains('WINDOWS_BUILD')) {
            if (params.CLEANWS) {
                cleanWs()
            }
            bat "repo init --no-repo-verify -u cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -b ${manifest_branch} -g ${group}"
            bat 'repo forall --ignore-missing -j 16 -c cmd.exe /c "git reset --hard --quiet || echo"'
            try {
                bat "repo sync --detach --force-sync"
            }
            catch (exc) {
                cleanWs()
                throw exc
            }
        }
        else {
            if (env.NODE_LABELS.contains('UBUNTU_BUILD')) {
                if (params.CLEANWS) {
                    cleanWs()
                }
            }
            sh """#!/usr/bin/env bash
                set -eux
                repo init -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -b ${manifest_branch} -g ${group} --reference=${GMVCU_LOCAL_MIRROR}
                repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
                repo sync --detach -j 8 -c --force-sync --quiet >/dev/null||{
                    repo forall -j 16 -c git clean -fdx >/dev/null 2>&1||true
                    exit 1
                }
            """
        }
    }
}
