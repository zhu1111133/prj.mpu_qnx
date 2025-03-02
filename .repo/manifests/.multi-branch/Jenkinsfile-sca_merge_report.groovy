@Library('built-in_quality') _

pipeline {
    agent {
        label nodeLabel()
    }
    options {
        // timeout(time: 5, unit: 'HOURS')
        timestamps()
    }
    stages {
        stage('Prepare') {
            steps {
                script {
                    setBuildDescription()
                    buildImage = docker.image("${DOCKER_REGISTRY}/${BUILD_IMAGE}")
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
        stage('Report') {
            steps {
                script {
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
                    buildImage.inside("--env USER_NAME=${userName} ${dockerMountOption}") {
                        sh 'sleep 5'
                        sh 'printenv'
                        stage('Collect Reports') {
                            def predecessors = readJSON(text: params.CONTEXT, returnPojo: true).predecessors
                            predecessors.each { job, buildInfo ->
                                copyArtifacts projectName: job,
                                    selector: specific("${buildInfo.build}"),
                                    target: 'predecessor_artifacts',
                                    filter: "upload/**/*.zip",
                                    optional: true
                            }
                            report_files = findFiles(glob: 'predecessor_artifacts/**/*.zip')
                            if (! report_files) {
                                error "Report file Not Found"
                            }
                            report_files.each {  f ->
                                unzip dir: "variant_report/${f.name}", zipFile: "${f.path}"
                            }
                        }
                        stage('Merge Reports') {
                            dir("tools-bosch-proprietary") {
                                checkout(changelog: false, poll: false, 
                                    scm: scmGit(
                                        userRemoteConfigs: [[credentialsId: env.MULTI_BRANCH__GERRIT_SSH_CREDENTIALS, url: 'cm_gerrit:projects/platform/adcc/tools-bosch-proprietary']],
                                        branches: [[name: 'rb-platform-adcc-maindev']], 
                                        extensions: [cloneOption(depth: 1, noTags: true, shallow: true), cleanBeforeCheckout(deleteUntrackedNestedRepositories: true)]
                                    )
                                )
                            }
                            REPORT_PATH = "merged_report"
                            REPORT_ARCHIVE_PATH = "upload/${SCA_TYPE}/${params.BUILD_ID}_${SCA_TYPE}_report.zip"
                            sh """#!/usr/bin/env bash
                                set -eux -o pipefail
                                readarray -d '' variant_report < <(find "variant_report" -name '${SPLUNK_REPORT_FILE_NAME}' -print0)
                                input_files=()
                                for file in "\${variant_report[@]}"; do
                                    input_files+=("--input_file" "\${file}")
                                done
                                ./tools-bosch-proprietary/sca_utils/merge_report.py "\${input_files[@]}" --merged_file "${REPORT_PATH}/${SPLUNK_REPORT_FILE_NAME}"
                            """
                            zip dir: "${REPORT_PATH}", zipFile: "${REPORT_ARCHIVE_PATH}"
                            archiveArtifacts artifacts: 'upload/**'
                            sh """
                                du -ahd1 "${REPORT_PATH}" | sort -rh
                                du -sh "${REPORT_ARCHIVE_PATH}"
                            """
                        }
                        stage('Upload to SCA_ARTIFACTORY') {
                            when_(env.UPLOAD_SCA_ARTIFACTORY && env.UPLOAD_SCA_ARTIFACTORY.toBoolean()) {
                                catchError(message: "${STAGE_NAME} failed", buildResult: 'UNSTABLE', stageResult: 'FAILURE', catchInterruptions: false) {
                                    dir("artifactory_scripts") {
                                        checkout(changelog: false, poll: false, 
                                            scm: scmGit(
                                                userRemoteConfigs: [[credentialsId: env.MULTI_BRANCH__GERRIT_SSH_CREDENTIALS, url: 'cm_gerrit:tools/artifactory_scripts']],
                                                branches: [[name: 'cm_systemteam_master_int']], 
                                                extensions: [cloneOption(depth: 1, noTags: true, shallow: true), cleanBeforeCheckout(deleteUntrackedNestedRepositories: true)]
                                            )
                                        )
                                    }
                                    SPLUNK_UPLOAD_FILE = "${REPORT_PATH}/${SPLUNK_REPORT_FILE_NAME}"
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
