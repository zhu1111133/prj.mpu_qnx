import java.text.SimpleDateFormat
import java.util.Calendar
import java.util.Date
import java.util.GregorianCalendar


Date date = new Date()
SimpleDateFormat sdfMonth = new SimpleDateFormat("yyyy-MM")
SimpleDateFormat sdfDay = new SimpleDateFormat("yyyy-MM-dd")
sdfMonth.setTimeZone(TimeZone.getTimeZone("GMT+8"))
sdfDay.setTimeZone(TimeZone.getTimeZone("GMT+8"))
timeYearMonth=sdfMonth.format(date)
timeYearMonthDay=sdfDay.format(date)

jobRootDir="platformadcc/sync-images-to-external"
workspaceRootDir="/home/cmg1szh/workspace/${jobRootDir}"
artifactsRootDir="${workspaceRootDir}/artifactory_images"
artifactoryScriptRepoName="artifactory_scripts"
manifestBranch = params.MANIFEST_BRANCH ?: error ("manifest branch not providered")
artifactsBranchPath="builds/${manifestBranch}/${JENKINS_BUILD_TYPE}/${params.SW_BUILD_ID}"
artifactoryServerList = [
    "fe":   "https://rb-cmbinex-fe-p1.de.bosch.com/artifactory",
    "hi":   "https://rb-cmbinex-hi-p1.de.bosch.com/artifactory",
    "szh":  "https://rb-cmbinex-szh-p1.apac.bosch.com/artifactory",
    "sghk":  "https://rb-cmbinex-sghk-p1.apac.bosch.com/artifactory"
]
artifactoryDownloadSite = artifactoryServerList["${artifactory_download_site}"]
artifactoryUploadSite = artifactoryServerList["${artifactory_upload_site}"]



numberOfBuildRetry=0
nodeLabel = params.RUNNIG_NODE_LABEL ?: node_label
as_artifactory_sub_dir = params.SYNC_EXTERNAL_TEST_DIR ? "fortestonly" : "${timeYearMonth}/${timeYearMonthDay}"
as_artifactory_upload_dir = "${as_artifactory_upload_root_path}/${manifestBranch}/${JENKINS_BUILD_TYPE}/${as_artifactory_sub_dir}"

artifactory_scritp_repo="tools/artifactory_scripts"
artifactory_scritp_repo_branch="cm_systemteam_master_int"

echo "Parameters: " + params.collect {param -> "${param.key}=${param.value}" }.join(", ")
echo "Variables: " +
    "artifactory_credential_id=${artifactory_credential_id}, " +
    "artifactory_download_site=${artifactory_download_site}, " +
    "artifactory_repo=${artifactory_repo}, " +
    "artifactory_scritp_repo=${artifactory_scritp_repo}, " +
    "artifactory_upload_site=${artifactory_upload_site}, " +
    "artifactoryServerList=${artifactoryServerList}," +
    "artifactsBranchPath=${artifactsBranchPath}, " +
    "artifactoryDownloadSite=${artifactoryDownloadSite}, " +
    "artifactoryUploadSite=${artifactoryUploadSite}, " +
    "as_artifactory_credential_id=${as_artifactory_credential_id}, " +
    "as_artifactory_repo=${as_artifactory_repo}, " +
    "as_artifactory_server=${as_artifactory_server}, " +
    "as_artifactory_sub_dir=${as_artifactory_sub_dir}, " +
    "as_artifactory_upload_dir=${as_artifactory_upload_dir}, " +
    "as_artifactory_upload_root_path=${as_artifactory_upload_root_path}, " +
    "manifest_branch=${manifest_branch}, " +
    "node_label=${node_label}, " +
    "nodeLabel=${nodeLabel}, " +
    "recipients=${recipients}, " +
    "timeYearMonth=${timeYearMonth}, " +
    "timeYearMonthDay=${timeYearMonthDay}, " +
    "workspaceRootDir=${workspaceRootDir} "

pipeline {
    agent {
        label nodeLabel
    }
    options {
        ansiColor('xterm')
        retry(numberOfBuildRetry)
    }

    environment {
        Jenkin_TYPE = "daily"
        MANIFEST_BRANCH = "rb-platform-adcc-maindev"
        BUILD_ID_MANGLED = "${params.BUILD_ID_MANGLED}"
        ARTIFACTORY_SITE = "${params.ARTIFACTORY_SITE}"
        
    }
    stages {
        stage('Prepare workspace') {
            steps {
                retry(numberOfBuildRetry){
                    script{
                        sh """
                            #!/bin/bash -ex
                            mkdir -p ${workspaceRootDir}
                            mkdir -p ${artifactsRootDir}
                        """
                   }
                }
            }
        }
        stage('Download artifactory images from bosch') {
            steps {
                retry(numberOfBuildRetry){
                    script{
                        // Make sure artifactor script tools existing
                        dir("${artifactsRootDir}"){
                            if(!fileExists("${artifactoryScriptRepoName}")){
                                sh """
                                    #!/bin/bash -ex
                                    git clone cm_gerrit:${artifactory_scritp_repo} ${artifactoryScriptRepoName}
                                """
                            }
                            withCredentials([usernamePassword(credentialsId: cmg1szh, passwordVariable: 'ARTIFACTORY_PASSWORD', usernameVariable: 'ARTIFACTORY_USER')]) {

                                // download acore images
                                sh """
                                    #!/bin/bash -ex
                                    perl ${artifactsRootDir}/${artifactoryScriptRepoName}/artifactory/download_single_artifact.pl -r ${artifactory_repo}-repos -c ${artifactsBranchPath}/${swSocImageName}  -s ${artifactoryDownloadSite} -u ${ARTIFACTORY_USER} -p ${ARTIFACTORY_PASSWORD} -o ${artifactsRootDir}
                                """
                            }
                        }
                    }
                }
            }
        }
        stage('Upload images to as artifactory') {
            when { expression { return params.SYNC_as_artifactory } }
            steps {
                retry(numberOfBuildRetry){
                    script{
                        dir("${artifactsRootDir}"){
                            withCredentials([usernamePassword(credentialsId: "${as_artifactory_credential_id}", passwordVariable: 'ARTIFACTORY_PASSWORD', usernameVariable: 'ARTIFACTORY_USER')]) {
                                
                               
                                withEnv(['http_proxy=http://127.0.0.1:3128',
                                    'FTP_PROXY=http://127.0.0.1:3128',
                                    'ftp_proxy=http://127.0.0.1:3128',
                                    'HTTPS_PROXY=http://127.0.0.1:3128',
                                    'https_proxy=http://127.0.0.1:3128',
                                    'HTTP_PROXY=http://127.0.0.1:3128',
                                    'no_proxy=localhost,127.0.0.1,127.*,172.*,192.168.*,10.*,de.bosch.com,apac.bosch.com,emea.bosch.com,us.bosch.com,rb-artifactory.bosch.com,bosch.tech,sourcecode01.de.bosch.com,sourcecode.socialcoding.bosch.com'
                                    ]) {
                                     
                                    jf "rt u ${swSocImageName} ${as_artifactory_repo}/${as_artifactory_upload_dir}/ --flat=true "
                                }
                            }
                        }
                    }
                }
            }
        }
        stage('clean up images') {
            when { expression { return params.CLEAN_UP_IMAGES } }
            steps {
                retry(numberOfBuildRetry){
                    script{
                        // clean up synced images to save disk
                        dir("${artifactsRootDir}"){
                            sh """
                                #!/bin/bash -ex
                                rm -rf ${swSocImageName}
                            """
                        }
                    }
                }
            }
        }
    }
}