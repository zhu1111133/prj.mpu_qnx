// Source file: /var/jenkins_home/workspace/chery-idc/.multi-branch/multi-branch-scanner@tmp/built-in_quality/.condaenv/lib/python3.8/site-packages/multi_branch/templates/repo-blueprint/build_id_to_alm-Jenkinsfile.groovy
import com.bosch.xc.ct.biq.StringUtils
import org.jenkinsci.plugins.workflow.libs.Library
library("built-in_quality")
setBuildDescription()

// This pipeline uploads build_ids based on available tags of current branch to RTC and RQM projects
//
// Copyright Robert Bosch GmbH 2022. All rights reserved.
//
// Optional variables: LABEL, RTC_PROJECTS, RQM_PROJECTS

@Library(['built-in_quality', 'built-in_quality__multi-branch']) _

manifestsDirectory = ".repo/manifests"
teamBranchConfigJSON = env.TEAM_BRANCH_CONFIG_JSON ? env.TEAM_BRANCH_CONFIG_JSON : "team_branch_config.json"
mergeFromBranchArgument = env.MERGE_FROM_BRANCH ? "--merge_from_branch ${MERGE_FROM_BRANCH}" : ''

CHANGELOG_TIMEZONE_PARAM = env.CHANGELOG_TIMEZONE ? "--timezone ${env.CHANGELOG_TIMEZONE}" : ''
CHANGELOG_TO = env.CHANGELOG_TO ?: null
CHANGELOG_FROM = env.CHANGELOG_FROM ?: null
LABEL = env.LABEL ? env.LABEL : MULTI_BRANCH__NODE
LINUX_BUILD_ENV = env.LINUX_BUILD_ENV ?: LINUX_BUILD_ENV
WINDOWS_BUILD_ENV = env.WINDOWS_BUILD_ENV ?: WINDOWS_BUILD_ENV
TAGS_RE_PARTNER = env.TAGS_RE_PARTNER ?: TAGS_RE_PARTNER

env.NODE=LINUX_BUILD_ENV
env.CLONE_CPU_CORES=16
env.CLONE_MEMORY_GB=64
label_linux = nodeLabel()



defaultNotifier {
    defaultPipeline(label: label_linux, timeoutTime: 20, timeoutUnit: 'HOURS') {
        stage('download code') {
            normalize_workspace('linux', MULTI_BRANCH__REPOSITORY_NAME, MULTI_BRANCH__MANIFEST_FILE, MULTI_BRANCH__BRANCH, 'boschtools')
        }
        withBuiltInQuality {
            stage('Create changelog') {
                when_(env.CREATE_CHANGELOG && CREATE_CHANGELOG.toBoolean()) {
                    if (!env.CHANGELOG_FROM) {
                        CHANGELOG_FROM = sh(script: "git -C ./.repo/manifests tag -l | grep ${TAGS_RE_PARTNER} | tail -n 2 | head -n 1", returnStdout: true).trim()
                    } else {
                        result = sh(script: "git -C ./.repo/manifests tag -l ${CHANGELOG_FROM}", returnStdout: true).trim()
                        if ( result ) {
                            sh(script: "echo ${CHANGELOG_FROM}", returnStdout: true)
                        } else {
                            error "Tag ${CHANGELOG_FROM} not exists!"
                        }
                    }

                    if (!env.CHANGELOG_TO) {
                        CHANGELOG_TO = sh(script: "git -C ./.repo/manifests describe --abbrev=0 --match ${TAGS_RE_PARTNER}", returnStdout: true).trim()
                        env.CHANGELOG_TO=sh(script: "echo ${CHANGELOG_TO}", returnStdout: true).trim()
                    } else {
                        result = sh(script: "git -C ./.repo/manifests tag -l ${CHANGELOG_TO}", returnStdout: true).trim()
                        if ( result ) {
                            sh(script: "echo ${CHANGELOG_TO}", returnStdout: true)
                            env.CHANGELOG_TO=sh(script: "echo ${CHANGELOG_TO}", returnStdout: true).trim()
                        } else {
                            error "Tag ${CHANGELOG_TO} not exists!"
                        }
                    }

                    def changelogs = [:] // e.g. [default.xml : default_static_changelog.html]

                    for (manifestFile in MULTI_BRANCH__GIT_REPO__MANIFESTS.split(",")) {
                        bash script: """
                            set -x
                            create_changelog ${MULTI_BRANCH__REPOSITORY_NAME} ${StringUtils.removePostfix(manifestFile, ".xml")}_static.xml\
                                --manifests_dir ${manifestsDirectory}\
                                --old ${CHANGELOG_FROM} --new ${CHANGELOG_TO}\
                                --format json html ${CHANGELOG_TIMEZONE_PARAM}
                        """
                        changelogs[manifestFile] = StringUtils.removePostfix(manifestFile, ".xml") + "_static_changelog.html"
                    }

                    publishHTML keepAll: false, // store only latest changelog, don't keep history to safe disk space
                        reportDir: "${manifestsDirectory}/changelogs",
                        reportFiles: changelogs.values().join(","),
                        reportTitles: changelogs.keySet().join(","),
                        reportName: 'Changelog'
                }
            }
          //markCurrentCloneOffline()
        }
        withCredentials([usernamePassword(credentialsId: 'jet1sgh_jira_token', passwordVariable: 'password', usernameVariable: 'username')]) {
            stage('generate_xlsx'){
                sh '''
                export PASSWD="$username:$password"
                #python3 tools-bosch-proprietary/ci/rqm_rtc/update_ticket.py .repo/manifests/changelogs/*_static_changelog.json
                python3 tools-bosch-proprietary/ticket/extract_id.py '.repo/manifests/changelogs/*_static_changelog.json' ticketid.txt
                ALLTICKET=\$(<ticketid.txt)
                export ALLTICKET
                
                python3 tools-bosch-proprietary/tool_api/jira_api.py apply_version --version ${CHANGELOG_TO}  --jira_user ${username} --jira_password  ${password}
                python3 tools-bosch-proprietary/tool_api/jira_api.py get_ticket --ticket \${ALLTICKET}  --jira_user ${username} --jira_password  ${password}
                python3 tools-bosch-proprietary/tool_api/jira_api.py update_ticket --ticket \${ALLTICKET} --version ${CHANGELOG_TO}  --jira_user ${username} --jira_password  ${password}
 
                
                '''
                stash name: "ticket_file" , includes: "autoupdate_ticket.html"
            }
        }
        
        markCurrentCloneOffline()
        
    }
}

def normalize_workspace(def build_env, def manifest_name, def manifest_file, def manifest_branch, def group) {
    retry(10) {
        if (build_env == 'windows') {
            if (params.CLEANWS) {
                cleanWs()
            }
            bat "repo init --no-repo-verify -u cm_gerrit:projects/taiji/manifests -m ${manifest_file} -b ${manifest_branch} -g ${group}"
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
            if (build_env == 'linux') {
                if (params.CLEANWS) {
                    cleanWs()
                }
            }
            sh """#!/usr/bin/env bash
                set -eux
                repo init -u ssh://cm_gerrit:${manifest_name} -m ${manifest_file} -b ${manifest_branch} -g ${group}
                repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
                repo sync --detach -j 8 -c --force-sync --quiet >/dev/null||{
                    repo forall -j 16 -c git rebase --abort >/dev/null 2>&1||true
                    exit 1
                }
            """
        }
    }
}

