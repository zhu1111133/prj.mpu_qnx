#!/usr/bin/env groovy
// -*- coding: utf-8 -*-

//####################################################################################################
//
//                    Jenkinsfile-daily-update-UBUNTU_BUILD.groovy
//
//  Created by Nico Wald (nico.wald@de.bosch.com)
//  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
//
//  required parameters to be defined in job:
//    CLEAN_MIRROR - cleanup mirror
//    CLEAN_WS - clean workspace
//    CLEAN_PATHS - inactive workspace paths
//    CONFIGURATIONS - multi line definition of "<branch>,<subdir>,<manifest_file>,<device>,<stoponerror>"
//    TEMPLATE_NODE - host name to update
//
//####################################################################################################

pipeline {
    triggers {
        cron '15 21 * * *'
    }
    agent {
        label params.TEMPLATE_NODE+' && !swarm'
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
        stage('Update Workspaces') {
            steps {
                script {
                    def configurations = env.CONFIGURATIONS.readLines()
                    for (config in configurations) {
                        def (branch,subdir,manifest_file,device,stoponerror) = config.tokenize(',')
                        env.branch = branch
                        ws("/var/jenkins/workspace/${branch}/${subdir}") {
                            normalize_workspace(manifest_file, 'android,qnx,boschtools')
                            env.stoponerror = stoponerror
                            env.GM_P_TARGET_PRODUCT = device
                            sh '''#!/usr/bin/env bash
                                set -eux
                                unset WORKSPACE
                                unset BUILD_NUMBER
                                source ./tools-bosch-proprietary/ci/multi/enable_ccache.sh
                                ./ci||eval ! ${stoponerror}
                                ./ci test||eval ! ${stoponerror}
                                ./ci build-vts||true
                            '''
                        }
                    }
                    sh '''#!/usr/bin/env bash
                        set -eux
                        du -h -d 2 /var/jenkins/workspace
                        df -h
                    '''
                }
            }
        }
        stage('Create Snapshot') {
            when {
                anyOf {
                    environment name: 'SNAPSHOT', value: 'true';
                }
            }
            steps {
                timeout(time: 6, unit: 'HOURS') {
                    waitUntil {
                        script {
                            try {
                                // create snapshot
                                if (env.TEMPLATE_NODE.startsWith("si-zeng") ) {
                                    build job: 'CI_BIaaS/DemandRequestNG', parameters: [string(name: 'Template', value: env.TEMPLATE_NODE), string(name: 'NumberOfClones', value: '0'), string(name: 'SnapshotType', value: 'new'), string(name: 'SnapshotToDelete', value: ''), string(name: 'SnapshotDescription', value: '')]
                                }
                                if (env.TEMPLATE_NODE.startsWith("si-zosd") ) {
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

def normalize_workspace(def manifest, def group) {
    if (params.CLEAN_WS) {
        cleanWs()
    }
    sh """#!/usr/bin/env bash
        set -eux

        repo init -u ssh://cm_gerrit:projects/gmvcu/manifests -m ${manifest} -b ${branch} -g ${group} --reference=${GMVCU_LOCAL_MIRROR}
        repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
        repo sync --detach -j 8 -c --force-sync --quiet >/dev/null||{
            repo forall -j 16 -c git clean -fdx >/dev/null 2>&1||true
            repo sync --detach -j 8 -c --force-sync --quiet >/dev/null
        }
    """
}
