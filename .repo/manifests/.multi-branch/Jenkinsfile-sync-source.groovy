if (env.DRY_RUN == "true") {
    env.dry_run_prefix = "echo [Dry-run] "
} else {
    env.dry_run_prefix = ""
}
println("dry_run_prefix=" + env.dry_run_prefix)

pipeline {
    agent {
        label "${LABEL}"
    }
    options {
        ansiColor('xterm')
        buildDiscarder logRotator(numToKeepStr: '100')
        disableConcurrentBuilds()
        timestamps()
        timeout(time: 3, unit: 'HOURS')
    }

    stages {
        stage('Clean workspace') {
            when { environment name: 'CLEAN_WS', value: 'true' }
            steps {
                cleanWs()
            }
        }

        stage('Checkout') {
            steps {
                dir("repo_ws") {
                    sh """
                        repo init -u ${MULTI_BRANCH__REPOSITORY} -b ${MULTI_BRANCH__BRANCH} -m ${MULTI_BRANCH__MANIFEST_FILE} --reference=$HOME/mirror -g sync
                        repo forall -j8 -c 'git rebase --abort' || true
                        repo forall -j8 -c 'git reset -q --hard && git clean -xdf'
                        repo sync -cdqj8 --force-sync --optimized-fetch --force-remove-dirty
					"""
                }
            }
        }

        stage('Download tools') {
            steps {
                dir("repo_ws") {
                    checkout scmGit(branches: [[name: '*/master']], extensions: [[$class: 'RelativeTargetDirectory', relativeTargetDir: 'integration-tools']], userRemoteConfigs: [[url: 'cm_gerrit:common/cx/integration-tools']])
                }
            }
        }

        stage('Sync source') {
            steps {
                dir("repo_ws") {
                    retry(2) {
                        sh """
	            			repo forall -g sync -pvc "bash ${WORKSPACE}/repo_ws/integration-tools/sync_code/zeekr/Jenkinsfile-sync-source.sh"
			            """
                    }
                    script {
                        if (params.DRY_RUN) {
                            currentBuild.result = "NOT_BUILT"
                        }
                    }
                }
            }
        }

        stage('Verify') {
            when { not { environment name: 'DRY_RUN', value: 'true' } }
            steps {
                dir("repo_ws") {
                    retry(2) {
                        sh """
				            repo forall -g sync -c 'echo \$REPO__TOPIC'|sort -u|xargs -i python ${WORKSPACE}/repo_ws/integration-tools/sync_code/zeekr/ssh_gerrit_repo_verify.py -o cmg1szh -t {}
			            """
                    }
                }
            }
        }
    }

    post {
        failure {
            emailext(
                    to: "${MULTI_BRANCH__FAILURE_RECIPIENTS}",
                    subject: "[ZEEKR] SYNC source code with zeekr failly",
                    body: "${BUILD_URL}"
            )
        }
    }
}
