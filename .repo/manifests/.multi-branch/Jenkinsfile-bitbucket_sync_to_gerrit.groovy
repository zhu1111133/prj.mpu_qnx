import groovy.json.JsonSlurper
//LABEL = env.LABEL ?: BUILD_ON



REPO_WS_DIR = "repo_ws"
manifestsDirectory = ".repo/manifests"



pipeline {
    agent {
        node {
            label "SGHKVM0034.apac.bosch.com"
        }
    }

    stages {
        stage("Sync bitbucket to bsw gerrit") {
            steps {
                dir(REPO_WS_DIR) {
                    script {
                        bsw_dev_branch= env.bsw_dev_branch
                        //bsw_gerrit_server_name=(env.bsw_gerrit_server_name ?: MULTI_BRANCH__GERRIT_SERVER_NAME) + ":"
                        bsw_gerrit_server_name=(env.bsw_gerrit_server_name) + ":"
                        bsw_gerrit_server_name=(env.bsw_gerrit_server_name)
                        bsw_remote_name = "boschGerrit"
                        bitbucket_server_name=env.bitbucket_server_name
                        bitbucket_remote_name = env.bitbucket_remote ?: "origin"
                        sync_projects=env.sync_projects
                        println "$sync_projects"
                        
                        
                        //获取对象类型：
                        println sync_projects.getClass()
                        //获取对象属性：
                        println sync_projects.getProperties()
                        
                        // 将单引号替换为双引号
                        def jsonString = sync_projects.replaceAll("'", '"')
                        
                        // 使用 JsonSlurper 解析
                        def jsonSlurper = new JsonSlurper()
                        def sync_projects_result = jsonSlurper.parseText(jsonString)
                        
                        
                        sync_projects_result.each { project ->
                            project.each { key, value ->
                                println "Project: ${key}"
                                println "value:${value}"
                                def params = value.split(',')
                                def sync_type = params[0].trim()       // 同步类型
                                def source_repo = params[1].trim()     // 源仓库
                                def source_branch = params[2].trim()   // 源分支
                                def target_repo = params[3].trim()     // 目标仓库
                                def target_branch = params[4].trim()   // 目标分支
                                local_path = bitbucket_project.replace('/', '_')
                                // 打印各个参数，或者根据需求进行操作
                                println "Project: ${key}"
                                println "  Sync Type: ${sync_type}"
                                println "  Source Repo: ${source_repo}"
                                println "  Source Branch: ${source_branch}"
                                println "  Target Repo: ${target_repo}"
                                println "  Target Branch: ${target_branch}"
                                if (sync_type == 'sync_to_gerrit') {
                                    //mcubin
                                    sync_code(bitbucket_remote_name,bitbucket_server_name, target_repo, target_branch, key)
                                    push_to_bosch(bsw_remote_name,bsw_gerrit_server_name, source_repo, source_branch, key)
                                } else if (sync_type == 'sync_to_bitbucket') {
                                    //gerrit
                                    sync_code(bsw_remote_name,bsw_gerrit_server_name, source_repo, source_branch, key)
                                    push_to_bosch(bitbucket_remote_name,bitbucket_server_name, target_repo, target_branch, key)
                                }
                                
                            }
                        }

                    }
                }
            }
        }
    }
}



def sync_code(def remote_name, def server, def project, def branch, def local_path) {
    retry(1) {
        script {
        sh """#!/usr/bin/env bash
            set -eux
            export HTTP_PROXY=http://127.0.0.1:3128/
            export DCONF_PROFILE=osd_proxy
            export http_proxy=http://127.0.0.1:3128/
            export FTP_PROXY=http://127.0.0.1:3128/
            export ftp_proxy=http://127.0.0.1:3128/
            export HTTPS_PROXY=http://127.0.0.1:3128/
            export https_proxy=http://127.0.0.1:3128/
            export no_proxy=localhost,127.0.0.1,127.*,172.*,192.168.*,10.*,de.bosch.com,apac.bosch.com,emea.bosch.com,us.bosch.com,rb-artifactory.bosch.com,bosch.tech
            export HTTP_PROXY=http://127.0.0.1:3128/
            echo $server
            echo $project
            echo $branch
            echo $local_path
            
            if [[ -d ${local_path} ]]; then
                echo "${local_path} exists."
                cd ${local_path}
                git fetch  ${remote_name} ${branch}
                git checkout ${branch}
                git reset --hard ${remote_name}/${branch}
                git clean -xdf 
                git pull ${remote_name} ${branch}

            else
                mkdir -p ${local_path}
                cd ${local_path}
                git init
                echo "git remote add ${remote_name} ${server}/${project}"
                git remote add ${remote_name} ${server}/${project}
                git fetch ${remote_name} ${branch}
                git checkout ${branch}
                git reset --hard ${remote_name}/${branch}
                scp -p -P 29418 cmg1szh@rbcm-gerrit.de.bosch.com:hooks/commit-msg ".git/hooks/"
            fi
            
        """
        }
    }
}

def push_to_bosch(def remote_name, def server, def project, def branch, def local_path) {
    retry(1) {
        script {
        sh """#!/usr/bin/env bash
            set -eux
            export HTTP_PROXY=http://127.0.0.1:3128/
            export DCONF_PROFILE=osd_proxy
            export http_proxy=http://127.0.0.1:3128/
            export FTP_PROXY=http://127.0.0.1:3128/
            export ftp_proxy=http://127.0.0.1:3128/
            export HTTPS_PROXY=http://127.0.0.1:3128/
            export https_proxy=http://127.0.0.1:3128/
            export no_proxy=localhost,127.0.0.1,127.*,172.*,192.168.*,10.*,de.bosch.com,apac.bosch.com,emea.bosch.com,us.bosch.com,rb-artifactory.bosch.com,bosch.tech
            export HTTP_PROXY=http://127.0.0.1:3128/
            
            pushd ${local_path}

            if git remote | grep -q "${remote_name}"; then
                echo "Remote ${remote_name} exists."
            else
                echo "Remote ${remote_name} does not exist."
                git remote add ${remote_name} ${server}/${project}
            fi

            git push ${remote_name} HEAD:${branch}

            popd
        """
        }
    }
}
