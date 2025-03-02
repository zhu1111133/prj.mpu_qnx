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
                    QAC_BIN_PATH = '/opt/Perforce/Helix-QAC-2023.2/common/bin'
                    PROJECT_ROOT = "${env.WORKSPACE}/repo_ws"
                    DATASTORE_PATH = 'tools-bosch-proprietary/sca_tools/qac/sca_tools_qac.json'
                    QAC_PROJECT_PATH = "tools-bosch-proprietary/sca_tools/qac_output/${DATASTORE_TARGET}"
                    COMMON_OPTION = "--project_root ${PROJECT_ROOT} --datastore_path ${DATASTORE_PATH} --datastore_target ${DATASTORE_TARGET} --qac_project_path ${QAC_PROJECT_PATH} --qac_bin_path ${QAC_BIN_PATH}"

                    BASELINE_ROOT = "${env.WORKSPACE}/qac_baseline"
                    LOCAL_BASELINE_PATH = "${BASELINE_ROOT}/${DATASTORE_TARGET}"
                    COMPILE_COMMANDS_JSON = "compile_commands.json"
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
        stage('Repo Checkout') {
            steps {
                dir("${PROJECT_ROOT}") {
                    repoCheckoutBaseline()
                    sh '''
                        sed -i 's| bd | "\${HR_TOP_DIR}/build.sh" |' customers/jetour_qnx/scripts/platform_build.sh
                        sed -i 's| \$HR_TOP_DIR/build.sh docker | "\${HR_TOP_DIR}/build.sh" |' customers/jetour_qnx/scripts/platform_build.sh
                    '''
                }
            }
        }
        stage('QAC') {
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
                        stage('Download QAC Baseline') {
                            dir("${PROJECT_ROOT}") {
                                withCredentials([usernamePassword(credentialsId: env.MULTI_BRANCH__USER_CREDENTIALS, usernameVariable: 'ARTIFACTORY_USER', passwordVariable: 'ARTIFACTORY_PASSWORD')]) {
                                    sh """
                                        perl ./artifactory_scripts/artifactory/download_single_artifact.pl -r platform-adcc-repos -c "QAC_BASELINE/BSW/${MULTI_BRANCH__BRANCH_MANGLED}/${DATASTORE_TARGET}/qac_baseline.zip" -o "${BASELINE_ROOT}" -mode update -s "https://rb-cmbinex-fe-p1.de.bosch.com:443/artifactory" -u "\${ARTIFACTORY_USER}" -p "\${ARTIFACTORY_PASSWORD}"
                                    """
                                }
                                unzip dir: "${LOCAL_BASELINE_PATH}", zipFile: "${BASELINE_ROOT}/qac_baseline.zip"
                            }
                        }
                        stage('Creating Project') {
                            dir("${PROJECT_ROOT}") {
                                sh """
                                    ${SCA_TOOLS_CMD} qac create ${COMMON_OPTION} --helper_set_baseline ${LOCAL_BASELINE_PATH} --maximum_parallel_workers 20
                                """
                            }
                        }
                        stage('Find changed files') {
                            dir("${PROJECT_ROOT}") {
                                sh label: 'Merge compile_commands.json', script: """
                                    find "./chipcode/j6e_sdk_qnx/out/" -type f -path '*/build/*/compile_commands.json' -print -exec bash -c 'jq -s "add|unique" "\$@" > "${COMPILE_COMMANDS_JSON}"' 'bash' '{}' '+'
                                """
                                sh """
                                    . chipcode/j6e_sdk_qnx/build_tools/Compiler/qnx800/qnxsdp-env.sh
                                    ${SCA_TOOLS_CMD} find_includes --project_root ${PROJECT_ROOT} --from_list filelist.txt --compile_commands "${COMPILE_COMMANDS_JSON}" --output_file changed_files.txt
                                """
                            }
                        }
                        stage('Analyze Project') {
                            dir("${PROJECT_ROOT}") {
                                // When the analysis is not completely successful(some files analysis failed), the qac command will exit with a non-zero code to avoid false positives in subsequent reports.
                                // Even in this case, we need the pipeline to continue to execute to ensure that we always have a report available.
                                catchError(message: "${STAGE_NAME} failed", buildResult: 'SUCCESS', stageResult: 'FAILURE', catchInterruptions: false) {
                                    sh """
                                        ${SCA_TOOLS_CMD} qac analyze ${COMMON_OPTION} --analyze_list changed_files.txt
                                    """
                                }
                                sh label: 'Workaround for QAC analysis hard error', script: """#!/usr/bin/env bash
                                    set -eux -o pipefail
                                    cp -af ${QAC_PROJECT_PATH}/sca_tools/logs/analysis/analysis.lock ${QAC_PROJECT_PATH}/sca_tools/logs/analysis/analysis.lock.bak
                                    sed -i -E 's/"qac_failures": \\[\\{.*\\}\\]/"qac_failures": \\[\\]/' ${QAC_PROJECT_PATH}/sca_tools/logs/analysis/analysis.lock
                                """
                            }
                        }
                        stage('Export Report') {
                            dir("${PROJECT_ROOT}") {
                                sh """
                                    ${SCA_TOOLS_CMD} qac export_analysis ${COMMON_OPTION} --ignore_failures --reuse_analyze_list
                                """
                            }
                        }
                        stage('filter_qaview') {
                            dir("${PROJECT_ROOT}") {
                                catchError(message: "${STAGE_NAME} failed", buildResult: 'FAILURE', stageResult: 'FAILURE', catchInterruptions: false) {
                                    sh """
                                        ${SCA_TOOLS_CMD} qac filter_qaview ${COMMON_OPTION} -f9 0 -f8 0 -f7 0 -f6 0 -f5 0 -f4 0 -f3 0 -f2 0
                                    """
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    post {
        unsuccessful {
            catchError(message: "${STAGE_NAME} failed", buildResult: 'SUCCESS', stageResult: 'FAILURE', catchInterruptions: false) {
                script {
                    dir("${PROJECT_ROOT}") {
                        REPORT_PATH = "${QAC_PROJECT_PATH}/sca_tools/export"
                        REPORT_ARCHIVE_PATH = "upload/qac/variant/${VARIANT_BUILD_ID}_qac_report.zip"
                        zip dir: "${REPORT_PATH}", zipFile: "${REPORT_ARCHIVE_PATH}"
                        archiveArtifacts artifacts: 'upload/**'
                        sh """
                            du -ahd1 "${REPORT_PATH}" | sort -rh
                            du -sh "${REPORT_ARCHIVE_PATH}"
                        """
                    }
                }
            }
        }
    }
}
