@Library('built-in_quality') _
pipeline {
    agent {
        label nodeLabel()
    }
    options {
        timeout(time: 5, unit: 'HOURS')
        timestamps()
    }
    stages {
        stage('Prepare') {
            steps {
                script {
                    setBuildDescription()
                    buildImage = docker.image("${DOCKER_REGISTRY}/${BUILD_IMAGE}")
                    PROJECT_ROOT = "${env.WORKSPACE}/repo_ws"
                    UT_BUILD_LOG = "${PROJECT_ROOT}/${params.BUILD_ID}_ut.log"
                }
            }
        }
        stage('Pull Docker Image') {
            steps {
                catchError(message: "${STAGE_NAME} failed", buildResult: 'UNSTABLE', stageResult: 'FAILURE', catchInterruptions: false) {
                    script {
                        def maxRetries = 5
                        def delay = 1
                        def isRetry = false
                        retry(maxRetries) {
                            if (isRetry) { sleep time: delay, unit: 'MINUTES' } else { isRetry = true }
                            withDockerRegistry([url: "https://${DOCKER_REGISTRY}", credentialsId: DOCKER_REGISTRY_CREDENTIALS]) {
                                buildImage.pull()
                            }
                        }
                    }
                }
            }
        }
        stage('UT') {
            steps {
                script {
                    def userName = "${sh(script: 'id -un', returnStdout: true).trim()}"
                    // def userName = "wjt1sgh"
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
                    if (fileExists("/var/jenkins/shared/cache/repo-mirror")) {
                        dockerMountOption = "-v \"/var/jenkins/shared/cache/repo-mirror:/var/jenkins/shared/cache/repo-mirror\" ${dockerMountOption}"
                    }
                    buildImage.inside("--env USER_NAME=${userName} ${dockerMountOption}") {
                        sh 'sleep 5'
                        sh 'printenv'
                        stage('Checkout') {
                            dir("${PROJECT_ROOT}") {
                                repoCheckoutBaseline()
                                sh '''
                                    /opt/coco-7.2.0/bin/cocolic --license-server=rb-lic-coco.de.bosch.com:49344
                                    /opt/coco-7.2.0/bin/cocolic --check
                                '''
                            }
                        }
                        stage('Build') {
                            dir("${PROJECT_ROOT}") {
                                sh """#!/usr/bin/env bash
                                    set -eux
                                    set -e -o pipefail
                                    cd unittest
                                    ./do_build_unitest.sh -P jetour 2>&1 | tee ${UT_BUILD_LOG}
                                """
                            }
                        }
                        stage('Execute') {
                            dir("${PROJECT_ROOT}") {
                                sh """#!/usr/bin/env bash
                                    set -eux
                                    set -e -o pipefail
                                    cd unittest
                                    export LD_LIBRARY_PATH=${PROJECT_ROOT}/prebuild/fdbus/jetour/linux_x86_64/release/lib/
                                    /usr/bin/python3 ../tools-bosch-proprietary/unittest/unittest.py execute --domain BSW --platform linux --workspace build/_linux_x86_bin_/unitest --endwith _UT
                                """
                            }
                        }
                        stage('Export Report') {
                            dir("${PROJECT_ROOT}") {
                                sh """#!/usr/bin/env bash
                                    set -eux
                                    set -e -o pipefail
                                    cd unittest
                                    export LD_LIBRARY_PATH=${PROJECT_ROOT}/prebuild/fdbus/jetour/linux_x86_64/release/lib/
                                    /usr/bin/python3 ../tools-bosch-proprietary/unittest/unittest.py report --domain BSW --platform linux --workspace build/_linux_x86_bin_/unitest --endwith _UT
                                """
                                REPORT_PATH = "${PROJECT_ROOT}/unittest/build/_linux_x86_bin_/unitest"
                                REPORT_ARCHIVE_PATH = "upload/ut/${params.BUILD_ID}_ut_report.zip"
                                zip dir: "${REPORT_PATH}", zipFile: "${REPORT_ARCHIVE_PATH}"
                                archiveArtifacts artifacts: 'upload/**'
                            }
                        }
                    }
                }
            }
        }
    }
}
