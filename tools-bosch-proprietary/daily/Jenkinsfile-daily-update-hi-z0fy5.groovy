#!/usr/bin/env groovy
// -*- coding: utf-8 -*-

//####################################################################################################
//
//                    Jenkinsfile-daily-update-hi-z0fy5.groovy
//
//  Created by Nico Wald (nico.wald@de.bosch.com)
//  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
//
//  required parameters to be defined in job:
//    CLEANMIRROR - cleanup mirror
//    CLEAN_PATHS - inactive workspace paths
//    CONFIGURATIONS - multi line definition of "<branch>,<subdir>,<manifest_file>,<device>,<stoponerror>"
//
//####################################################################################################

pipeline {
    triggers {
        cron '15 21 * * *'
    }
    agent {
        label 'hi-z0fy5'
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
                    sh 'sudo /opt/Symantec/symantec_antivirus/rtvscand -k shutdown||true'
                    if (params.CLEAN_MIRROR) {
                        sh "rm -rf ${GMVCU_LOCAL_MIRROR}"
                    }
                    sh '''#!/usr/bin/env bash
                        set -eux
                        if [ -n "${CLEAN_PATHS:-}" ] ; then
                            echo "Cleaning workspace paths specified by CLEAN_PATHS parameter"
                            for cleanpath in "${CLEAN_PATHS}"; do
                                rm -rf /var/jenkins/workspace/${cleanpath}
                            done
                        fi
                    '''
                }
            }
        }
        stage('Update Repo Mirror') {
            steps {
                ws("${GMVCU_LOCAL_MIRROR}") {
                    script {
                        def configurations = env.CONFIGURATIONS.readLines()
                        for (config in configurations) {
                            def (branch,subdir,manifest_file,device,stoponerror) = config.tokenize(',')
                            sh """#!/usr/bin/env bash
                                set -eux
                                repo init --mirror -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -g all -b ${branch}||true
                                repo init -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest_file} -g all -b ${branch}
                                repo sync --detach -j 4 --force-sync
                            """
                        }
                    }
                }
            }
        }
        stage('update workspaces') {
            steps {
                script {
                    def configurations = env.CONFIGURATIONS.readLines()
                    for (config in configurations) {
                        def (branch,subdir,manifest_file,device,stoponerror) = config.tokenize(',')
                        lock("/var/jenkins/workspace/${branch}/${subdir}") {
                            ws("/var/jenkins/workspace/${branch}/${subdir}") {
                                normalize_workspace(branch, manifest_file, 'all')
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

def normalize_workspace(def branch, def manifest, def group) {
    sh '''#!/usr/bin/env bash
        set -eu

        # Clean folders that are explicityly specified to delete before repo init / repo sync
        # This is a way to resolve issues such as repo refusing to delete repositories that are removed from the manifest, without performing a full clean
        if [ -n "${CLEAN_WS_PATHS:-}" ] ; then
            echo "Cleaning workspace paths specified by CLEAN_WS_PATHS parameter"
            for cleanpath in "${CLEAN_WS_PATHS}"; do
                rm -rf ${cleanpath}
            done
        fi
    '''

    sh """#!/usr/bin/env bash
        set -eu

        repo init -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest} -b ${branch} -g ${group} --reference=${GMVCU_LOCAL_MIRROR}
        repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
        repo sync --detach -j 8 -f -c --force-sync --quiet >/dev/null||{
            repo forall -j 16 -c git clean -fdx >/dev/null 2>&1||true
            repo sync --detach -j 8 -f -c --force-sync --quiet >/dev/null
        }
    """
}
