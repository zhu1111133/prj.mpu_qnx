@Library('built-in_quality') _

pipeline {
    agent {
        label nodeLabel()
    }

    options {
        // timeout(time: 5, unit: 'HOURS')
        timestamps()
    }
    environment {
        CMAKE_EXPORT_COMPILE_COMMANDS="ON"
    }

    stages {
        stage('Prepare') {
            steps {
                script {
                    setBuildDescription()
                    VARIANT_BUILD_ID = "${params.BUILD_ID}-${DATASTORE_TARGET}"

                    buildImage = docker.image("${DOCKER_REGISTRY}/${BUILD_IMAGE}")
                    SCA_TOOLS_CMD = 'sca_tools'
                    COVERITY_BIN_PATH = '/opt/Synopsys/Coverity-2024.06/bin'

                    PROJECT_ROOT = "${env.WORKSPACE}/repo_ws"
                    DATASTORE_PATH = 'tools-bosch-proprietary/sca_tools/coverity/sca_tools_coverity.json'
                    COVERITY_PROJECT_PATH = "tools-bosch-proprietary/sca_tools/coverity_output/${DATASTORE_TARGET}"
                    COMMON_OPTION = "--project_root ${PROJECT_ROOT} --datastore_path ${DATASTORE_PATH} --datastore_target ${DATASTORE_TARGET} --coverity_project_path ${COVERITY_PROJECT_PATH} --coverity_bin_path ${COVERITY_BIN_PATH}"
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

        stage('COVERITY') {
            steps {
                script {
                    // def userName = "${sh(script: 'id -un', returnStdout: true).trim()}"
                    def userName = "wjt1sgh"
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
                    if (fileExists("${userHome}/.qnx")) {
                        dockerMountOption = "-v \"${userHome}/.qnx:/home/${userName}/.qnx\" ${dockerMountOption}"
                    }
                    if (fileExists("/var/jenkins/shared/cache/repo-mirror")) {
                        dockerMountOption = "-v \"/var/jenkins/shared/cache/repo-mirror:/var/jenkins/shared/cache/repo-mirror\" ${dockerMountOption}"
                    }

                    buildImage.inside("--env USER_NAME=${userName} ${dockerMountOption}") {
                        sh 'sleep 5'
                        sh 'printenv'
                        stage('Repo Checkout') {
                            dir("${PROJECT_ROOT}") {
                                repoCheckoutBaseline()
                                sh '''
                                    sed -i 's| bd | "\${HR_TOP_DIR}/build.sh" |' customers/jetour_qnx/scripts/platform_build.sh
                                    sed -i 's| \$HR_TOP_DIR/build.sh docker | "\${HR_TOP_DIR}/build.sh" |' customers/jetour_qnx/scripts/platform_build.sh
                                '''
                                sh label: 'for coverity debug', script: '''#!/usr/bin/env bash
                                    set -eux -o pipefail
                                    sed -i 's|vrteb\\.sh.*|& --c "--trace-expand" --c "--trace-redirect=cmake_trace.txt"|' "chipcode/j6e_sdk_qnx/boschadpter/packages/diag/do_build.sh"
                                    sed -i '209s/TIMEOUT 10/TIMEOUT 100/' "autosar_adaptive/vrte_tool_r2408_qnx8/cmake/share/cmake-3.28/Modules/CMakeDetermineCompilerId.cmake"
                                    sed -i '210a \\
                                    message(WARNING \\
                                        "=============================================================\\\\n" \\
                                        "QNX_HOST=#\$ENV{QNX_HOST}#\\\\n" \\
                                        "QNX_TARGET=#\$ENV{QNX_TARGET}#\\\\n" \\
                                        "QNXLM_LICENSE_FILE=#\$ENV{QNXLM_LICENSE_FILE}#\\\\n"  \\
                                        "==== output 1 ===\\\\n\${output}\\\\n==== output 2 ===\\\\n" \\
                                        "==== result 1 ===\\\\n\${result}\\\\n==== result 2 ===\\\\n"  \\
                                        "=============================================================\\\\n"  \\
                                    )' "autosar_adaptive/vrte_tool_r2408_qnx8/cmake/share/cmake-3.28/Modules/CMakeDetermineCompilerId.cmake"
                                '''
                            }
                        }
                        stage('Creating Project') {
                            dir("${PROJECT_ROOT}") {
                                sh """
                                    ${SCA_TOOLS_CMD} coverity create ${COMMON_OPTION}
                                """
                            }
                        }
                        stage('Analyze Project') {
                            dir("${PROJECT_ROOT}") {
                                sh """
                                    ${SCA_TOOLS_CMD} coverity analyze ${COMMON_OPTION}
                                """
                            }
                        }
                        stage('Export Report') {
                            dir("${PROJECT_ROOT}") {
                                withCredentials([usernamePassword(credentialsId: COVERITY_CREDENTIALS, passwordVariable: 'COVERITY_PASSWORD', usernameVariable: 'COVERITY_USERNAME')]) {
                                    retry(3) {
                                        sh """
                                            ${SCA_TOOLS_CMD} coverity export_analysis ${COMMON_OPTION} --for_splunk
                                        """
                                    }
                                }
                                REPORT_PATH = "${COVERITY_PROJECT_PATH}/sca_tools/export"
                                REPORT_ARCHIVE_PATH = "upload/coverity/variant/${VARIANT_BUILD_ID}_coverity_report.zip"
                                zip dir: "${REPORT_PATH}", zipFile: "${REPORT_ARCHIVE_PATH}"
                                archiveArtifacts artifacts: 'upload/**'
                                sh """
                                    du -ahd1 "${REPORT_PATH}" | sort -rh
                                    du -sh "${REPORT_ARCHIVE_PATH}"
                                """
                            }
                        }
                        stage('Upload to Coverity') {
                            dir("${PROJECT_ROOT}") {
                                withCredentials([usernamePassword(credentialsId: COVERITY_CREDENTIALS, passwordVariable: 'COVERITY_PASSWORD', usernameVariable: 'COVERITY_USERNAME')]) {
                                    retry(3) {
                                        sh """
                                            ${SCA_TOOLS_CMD} coverity upload ${COMMON_OPTION}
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
