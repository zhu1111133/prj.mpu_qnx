@Library(['built-in_quality', 'built-in_quality__multi-branch','built-in_quality_GLOBAL','platform_adcc_jenkins_library']) _
setBuildDescription()
import java.text.SimpleDateFormat;  
import java.util.Calendar;  
import java.util.Date;  
import java.util.GregorianCalendar; 
import java.lang.String;
import groovy.lang.GString;
import java.util.TimeZone;  

Date date = new Date();
SimpleDateFormat sdf = new SimpleDateFormat("yyyy-MM");
SimpleDateFormat sdf2 = new SimpleDateFormat("yyyy-MM-dd");
SimpleDateFormat sdf3 = new SimpleDateFormat("yyyy-MM-dd_HHmmss");
sdf.setTimeZone(TimeZone.getTimeZone("GMT+8"));
sdf2.setTimeZone(TimeZone.getTimeZone("GMT+8"));
sdf3.setTimeZone(TimeZone.getTimeZone("GMT+8"));
YEAR_MONTH_LONG=sdf.format(date);
DATE_LONG=sdf2.format(date);
DATE_TIME_LONG=sdf3.format(date)
BUILD_TIMESTAMP=sdf3.format(date) + " CST";

ARCHIVE_DIRS = (env.ARCHIVE_DIRS ?: error("No ARCHIVE_DIRS provided")).split(",")
ARTIFACTORY_CREDENTIALS = env.ARTIFACTORY_CREDENTIALS ?: MULTI_BRANCH__GERRIT_USER_CREDENTIALS
ARTIFACTORY_SITE = env.ARTIFACTORY_SITE ?: "fe"
//AUTOSAR_JOBS = env.AUTOSAR_JOBS.split("\n")
BUILD_HLOS = (env.BUILD_HLOS ?: "true").toBoolean()
BUILD_TYPE = env.BUILD_TYPE ?: error("No BUILD_TYPE provided")
//BUILD_QNX = (env.BUILD_QNX ?: "true").toBoolean()
CCACHE = (env.CCACHE ?: "true").toBoolean()
CLEAN = (env.CLEAN ?: "false").toBoolean()
COMPILER_WARNING = (env.COMPILER_WARNING ?: "false").toBoolean()
COVERITY = (env.COVERITY ?: "false").toBoolean()
COVERITY_CONFIG = "coverity-config/coverity_runner-multi.yaml"
COVERITY_CREDENTIALS_ID = env.COVERITY_CREDENTIALS_ID ?: env.MULTI_BRANCH__GERRIT_USER_CREDENTIALS
COVERITY_DESKTOP_OUTPUT_FILE = "coverity/coverity_desktop.log"
CREATE_HAL_SDK = (env.CREATE_HAL_SDK ?: "false").toBoolean()
CREATE_KERNEL_SDK = (env.CREATE_KERNEL_SDK ?: "false").toBoolean()
CREATE_QNX_SDK = (env.CREATE_QNX_SDK ?: "false").toBoolean()
UPLOAD_MULTI = (env.UPLOAD_MULTI ?: "false").toBoolean()
ARTIFACTORY_PATH = env.ARTIFACTORY_PATH
artifactoryRootDir=(JOB_NAME.contains("daily") ? "daily" :
    (JOB_NAME.contains("hourly") ? "hourly" : "changes"))
CUSTOMER = env.CUSTOMER ?: "jetour"
// jobs which base names only differ in the ending '-coverity' use the same workspace
CUSTOM_WORKSPACE_DIR = nodeWorkspace(job: removePostfix(env.JOB_BASE_NAME, '-coverity'))
DOCKER_IMAGE = env.DOCKER_IMAGE // if empty, use default image in ci/build_all_plusqnx_docker.sh
DOCKER_REGISTRY = env.DOCKER_REGISTRY ?: "xc-ci1-docker-repos.rb-cmbinex-fe-p1.de.bosch.com"
DOCKER_REGISTRY_CREDENTIALS = env.DOCKER_REGISTRY_CREDENTIALS ?: MULTI_BRANCH__GERRIT_USER_CREDENTIALS
FETCH_SCC = (env.FETCH_SCC ?: "false").toBoolean()
FETCH_SCC_ARTIFACTORY_IN_GROOVY = (env.FETCH_SCC_ARTIFACTORY_IN_GROOVY ?: "false").toBoolean()
IMAGE_DIR = env.IMAGE_DIR ?: error("IMAGE_DIR not given")
JENKINS_API_CREDENTIALS = env.JENKINS_API_CREDENTIALS ?: MULTI_BRANCH__JENKINS_API_TOKEN_CREDENTIALS
LABEL = nodeLabel()
MULTI_ARCHIVE = (env.MULTI_ARCHIVE ?: "false").toBoolean()
PRODUCT = env.PRODUCT ?: "8295"
PROJECT = env.PROJECT ?: "dhu"
PROJECT_ID = "jetour_000001"
SCC_DIR = "scc"
REPO_WS_DIR = "repo_ws"
TOOLS_ENV_FILE = "LINUX/android/vendor/bosch/tools-bosch-shared/ci/tools.env"
SYNC_SOC_SDK = (env.SYNC_SOC_SDK ?: "false").toBoolean()
// never enable upload on coverity only jobs
UPLOAD = (env.UPLOAD ?: "false").toBoolean() && (removePostfix(env.JOB_BASE_NAME, '-coverity') == env.JOB_BASE_NAME)
UPLOAD_COVERITY_LOGS = (env.UPLOAD_COVERITY_LOGS ?: "false").toBoolean()
QNXLM_LICENSE_FILE = env.QNXLM_LICENSE_FILE ?: "6287@rb-lic-qnxlm-cap.de.bosch.com"
QNX_LICENSE_CHECK = (env.QNX_LICENSE_CHECK ?: "false").toBoolean()
VERBOSE = (env.VERBOSE ?: "false").toBoolean()
INTEGRATION_ENV = env.INTEGRATION_ENV ?: "true"
// derived variables
//AUTOSAR_LOCKS = AUTOSAR_JOBS_FILTERED.collect { "${UPSTREAM_JOB}#${UPSTREAM_BUILD}-${it}" }
BUILD_ID_MANGLED = BUILD_ID.replaceAll("/", "__")

BUILD_QNX = (env.BUILD_QNX ?: "false").toBoolean()
BUILD_ANDROID = (env.BUILD_ANDROID ?: "false").toBoolean()
BUILD_ANDROID_QNX = (env.BUILD_ANDROID_QNX ?: "false").toBoolean()
BUILD_META = (env.BUILD_META ?: "false").toBoolean()
BUILD_BOOT = (env.BUILD_BOOT ?: "false").toBoolean()
MULTI_BRANCH__IS_CHANGE_VERIFICATION= (env.MULTI_BRANCH__IS_CHANGE_VERIFICATION ?: "false").toBoolean()
KASAN_VERSION = (env.KASAN_VERSION ?: "false").toBoolean()
RUN_KASAN = (env.RUN_KASAN ?: "false").toBoolean()
BUILD_LINUX = (env.BUILD_LINUX ?: "true").toBoolean()
MULTI_BRANCH__REPOSITORY = env.MULTI_BRANCH__REPOSITORY
MULTI_BRANCH__MANIFEST_FILE = env.MULTI_BRANCH__MANIFEST_FILE
MULTI_BRANCH__BRANCH = env.MULTI_BRANCH__BRANCH
rcore_image_upload=true
build_userid="AAAAA"



echo "Parameters: " + params.collect {param -> "${param.key}=${param.value}" }.join(", ")
echo "Variables: " +
    "ARCHIVE_DIRS=${ARCHIVE_DIRS}, " +
    "ARTIFACTORY_CREDENTIALS=${ARTIFACTORY_CREDENTIALS}, " +
    "ARTIFACTORY_SITE=${ARTIFACTORY_SITE}, " +
    "BUILD_ID_MANGLED=${BUILD_ID_MANGLED}, " +
    "BUILD_HLOS=${BUILD_HLOS}, " +
    "BUILD_TYPE=${BUILD_TYPE}, " +
    "BUILD_QNX=${BUILD_QNX}, " +
    "CCACHE=${CCACHE}, " +
    "CLEAN=${CLEAN}, " +
    "COVERITY=${COVERITY}, " +
    "COVERITY_CONFIG=${COVERITY_CONFIG}, " +
    "COVERITY_CREDENTIALS_ID=${COVERITY_CREDENTIALS_ID}, " +
    "COVERITY_DESKTOP_OUTPUT_FILE=${COVERITY_DESKTOP_OUTPUT_FILE}, " +
    "COMPILER_WARNING=${COMPILER_WARNING}, " +
    "UPLOAD_MULTI=${UPLOAD_MULTI}, " +
    "CUSTOMER=${CUSTOMER}, " +
    "CUSTOM_WORKSPACE_DIR=${CUSTOM_WORKSPACE_DIR}, " +
    "DOCKER_IMAGE=${DOCKER_IMAGE}, " +
    "DOCKER_REGISTRY=${DOCKER_REGISTRY}, " +
    "DOCKER_REGISTRY_CREDENTIALS=${DOCKER_REGISTRY_CREDENTIALS}, " +
    "FETCH_SCC=${FETCH_SCC}, " +
    "IMAGE_DIR=${IMAGE_DIR}, " +
    "JENKINS_API_CREDENTIALS=${JENKINS_API_CREDENTIALS}, " +
    "LABEL=${LABEL}, " +
    "MULTI_ARCHIVE=${MULTI_ARCHIVE}, " +
    "PRODUCT=${PRODUCT}, " +
    "PROJECT=${PROJECT}, " +
    "SCC_DIR=${SCC_DIR}, " +
    "TOOLS_ENV_FILE=${TOOLS_ENV_FILE}, " +
    "UPLOAD=${UPLOAD}, " +
    "UPLOAD_COVERITY_LOGS=${UPLOAD_COVERITY_LOGS}, " +
    "QNX_LICENSE_CHECK=${QNX_LICENSE_CHECK}, " +
    "QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE}, " +
    "VERBOSE=${VERBOSE}"


// A map of archive file names pointing to directories.
// Stages are adding entries, at the end of the pipeline all given directories
// will be compressed and archives will be placed in the upload directory.
// All files in the upload directory will be archived as artifacts.
// The upload job will then upload these files to Artifactory.
archives = [:]

// docker image names (read from tools.env and used to pull images up-front)

FQ_COVERITY_IMAGE = null

//xc-ct-cn-docker.rb-cmbinex-szh-p1.apac.bosch.com/platform-adcc/platform-adcc_osd7:0.8
//xc-ct-cn-docker-repos.rb-cmbinex-fe-p1.de.bosch.com/platform-adcc/platform-adcc_osd7:0.8
ARTIFACTORY_SERVER=env.ARTIFACTORY_SERVER?:"rb-cmbinex-fe-p1.de.bosch.com"
XC_CI1_DOCKER_REGISTRY=env.DOCKER_REGISTRY?:"xc-ct-cn-docker-repos."+ARTIFACTORY_SERVER
//BUILD_IMAGE_REGISTRY=env.BUILD_IMAGE_REGISTRY?:
FQ_BUILD_IMAGE=env.FQ_BUILD_IMAGE?:XC_CI1_DOCKER_REGISTRY+"/"+BUILD_IMAGE



pipeline {
    agent {
        node {
            customWorkspace CUSTOM_WORKSPACE_DIR
            label LABEL
        }
    }
    options {
        timeout(time: 12, unit: 'HOURS')
        timestamps()
    }

    stages {
        stage('Prepare node') {
            steps {
                defaultSteps {
                    prepareNode()
                }
            }
        }

        stage('Checkout') {
            steps {
                defaultSteps {
                     //repoCheckoutUpstreamManifest targetDir: "repo_ws", clean: CLEAN
                     sh """#!/usr/bin/env bash
                     set -eux
                     mkdir -p repo_ws
                     cd repo_ws
                     rm -rf .repo/manifests
                     pwd
                     repo init -u  ${MULTI_BRANCH__REPOSITORY} -m ${MULTI_BRANCH__MANIFEST_FILE} -b ${MULTI_BRANCH__BRANCH} --repo-url=cm_gerrit:tools/git-repo --repo-branch=master_int
                     repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
                     repo sync -c -q -d -j2 --force-sync >/dev/null||{
                     repo forall -j 16 -c git rebase --abort >/dev/null 2>&1||true
                }
                     """
                }
            }
        }
         stage('process_upload_files') {
            steps {
                script {
                    unstash_image("APP_BIN_FILE","mcu/J6_MCU_ALL/J6M_MCU_Midtrim_A_V0.1.bin")
                    unstash_image("BL_BIN_FILE","sbl/J6_BootLoader_DEBUG.bin")
                }
            }
        }
        stage('Pull docker image') {
            steps {
                when_(!areDockerImagesPresent()) { // sets FQ_BUILD_IMAGE and FQ_COVERITY_IMAGE as side effect
                    defaultSteps {
                        script {
                            pullImage(FQ_BUILD_IMAGE)
                            if (COVERITY) {
                                pullImage(FQ_COVERITY_IMAGE)
                            }
                        }
                    }
                }
            }
        }
        // stage('QNX license check') {
        //     steps {
        //         when_(QNX_LICENSE_CHECK) {
        //             defaultSteps {
        //                 dir("repo_ws") {
        //                     // license will be blocked for 30 mins
        //                     dockerRun(script: """
        //                         source qnx/qnx-sdp/qnxsdp-env.sh
        //                         export QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE}
        //                         echo 'int main(){}' | qcc -x c -
        //                     """)
        //                 }
        //             }
        //         }
        //     }
        // }        
        stage('Build LINUX') {
          steps {
            defaultSteps {
                when_(BUILD_LINUX) {
                    dir("repo_ws") {
                        script {
                            def buildCommand = getBuildCommand(
                                                    module: "all",
                                                    customer:"${ACORE_CUSTOMER}",
                                                    variant:"${ACORE_VARIANT}",
                                                    type:"${BUILD_TYPE}",
                                                    hardware:"${ACORE_HARDWARE}",
                                                    scenario:"${ACORE_SCENARIO}"
                                                )
                            try {
                            if (COVERITY) {
                                
                            } else {
                                  RunBuildCommand(script: buildCommand)
                                  archives["acore_image"] = "${pwd()}/chipcode/j6e_sdk/out/${BUILD_TYPE}-gcc_11.4-64/target/product/img_packages"
                                  archives["acore_image"] = "${pwd()}/chipcode/j6e_sdk/out/release-gcc_11.4-64/target/product/img_packages"
                                  if(rcore_image_upload){
                                      sh"""
                                      mkdir -p ${pwd()}/rcore_image_upload_
                                      rm -rf ${pwd()}/rcore_image_upload_/*
                                      cp -rf ${pwd()}/chipcode/j6e_sdk/out/release-gcc_11.4-64/target/product/img_packages/MCU_Cluster0* "${pwd()}/rcore_image_upload_/" 
                                      """
                                      //Files.copy("${pwd()}/chipcode/j6e_sdk/out/release-gcc_11.4-64/target/product/img_packages/MCU_Cluster0*","${pwd()}/rcore_image_upload/")
                                      archives["rcore_image"] = "${pwd()}/rcore_image_upload_"

                                   }
                  
                                   //bash script: """
                                  //"$buildCommand"              
                                 //"""
                            }
                            }catch(e) {
                               //print e
                               latest_folder=sh(
                                script: """
                                    # Set the target directory
                                    #target_dir=${pwd()}/chipcode/j6e_sdk/out/${BUILD_TYPE}-gcc_11.4-64/log
                                    target_dir=${pwd()}/chipcode/j6e_sdk/out/release-gcc_11.4-64/log
                                    # Find the latest folder
                                    latest_folder=\$(ls -1d \$target_dir/202*-*-* | sort -r | head -n 1)
                                    
                                    # Output the latest folder
                                    echo \$latest_folder
                                """,
                                returnStdout: true
                            ).trim()

                               archives["error_log"] = latest_folder
                               MULTI_ARCHIVE = true
                            }
                        }
                        
                    }
                }
            }
          }
        }
        //build_archive_file  
        //stage('build archive file') {
            //steps {
                //when_(MULTI_ARCHIVE) {
                    //script {
                        //build_archive_file()
                    //}
                //}
            //}
        //}
        
        
        
        
        stage('Archive') {
            steps {
                when_(MULTI_ARCHIVE||SYNC_SOC_SDK||rcore_image_upload) {
                    defaultSteps {
                       dir("repo_ws") { // run in repo_ws for dockerRun to work
                        script {
                            def uploadDir = "${pwd()}/upload"

                            bash script: """
                                rm -rf ${uploadDir}/*
                                mkdir -p ${uploadDir}
                            """

                            
                                // create a list of compression commands
                                def compressCommands = archives.
                                    collect { k,v ->
                                        // SCC should have not the build type in its name (identical file for all builds)
                                        //def filename = "${BUILD_ID_MANGLED}${v != SCC_DIR ? "_${BUILD_TYPE}" : ""}${k ? "_" : ""}${k}.tgz"
                                        def filename = "${BUILD_ID_MANGLED}${v != SCC_DIR ? "_release" : ""}${k ? "_" : ""}${k}.tgz"
                                            compressDirectory("${v}", "${uploadDir}/${filename}")
                                    }

                                if (VERBOSE) {
                                    echo "compressCommands=${compressCommands}"
                                }

                                // run the commands in parallel in a container
                                // container provides the "parallel" tool to run compression commands in parallel
                                dockerRun(script: unindent("""
                                    parallel <<EOF
                                    ${compressCommands.join("\n")}
                                    EOF
                                    """),
                                    dockerParams: "--volume ${uploadDir}:${uploadDir}:rw ${FETCH_SCC ? "--volume ${SCC_DIR}:${SCC_DIR}:ro" : ""}")
                            
                            if (KASAN_VERSION){
                                bash script: """
                                    cd ${uploadDir}/
                                    ls
                                    ls | xargs -i mv -f {} kasan-{}
                                    ls
                                """
                            }
                            // finally archive the files for uploading
                            archiveArtifacts artifacts: "upload/**"
                            }
                        }
                    }
                }
            }
        }
        stage('Get Current Build Info') {
            steps {
              when_(rcore_image_upload) {
                script {
                    def currentBuild = currentBuild.rawBuild
                    def causeAction = currentBuild.getAction(hudson.model.CauseAction.class)
                    
                    if (causeAction) {
                        causeAction.getCauses().each { cause ->
                            if (cause instanceof hudson.model.Cause.UserIdCause) {
                                echo "Job Name: ${currentBuild.getParent().getFullName()}"
                                echo "Build Number: ${currentBuild.getNumber()}"
                                echo "User ID: ${cause.getUserId()}"
                                build_userid="${cause.getUserId()}"
                                echo build_userid
                                echo "User Name: ${cause.getUserName()}"
                            }
                        }
                    } else {
                        echo "No CauseAction found for the current build."
                    }
                }
              }  
            }
        }
     stage('Upload image to artifactory') {
            steps {
              when_(rcore_image_upload) {
                script {
                   withCredentials([usernamePassword(credentialsId: 'jet1sgh_nt_account_password', usernameVariable: 'ntaccount', passwordVariable: 'Password')]) {
                    dir("repo_ws") {
                        sh """#!/usr/bin/env bash
                            ls upload/
                        """
                        dir file = new File("${pwd()}/upload")
                        dir.eachFile{
                        file->uploadArtifactory 'target_repo': "platform-adcc", 'upload_file_path': file, 'target_path': "rcore_image/${MULTI_BRANCH__BRANCH}/${YEAR_MONTH_LONG}/${DATE_LONG}/${build_userid}_${buildNumber}/", 'ret_class': 4
                        }
                        
                    }
                    }
                }
              }
            }
        }
        
    }
    post {
        failure {
            script{
                if (KASAN_VERSION) {
                    currentBuild.result = "NOT_BUILT"
                }
            }
        }
        cleanup {
            markCurrentCloneOffline()
        }
    }
}

def compressDirectory(dir, archive) {
    // don't store the path in the archive
    // see https://stackoverflow.com/questions/18681595/tar-a-directory-but-dont-store-full-absolute-paths-in-the-archive
    if ("${dir}".endsWith("all_images_8295")) {
        "bash -c \"cd ${dir}/.. && tar --use-compress-program='pigz -9 -k' -cf ${archive} all_images_8295\""
    }
    else{
        "bash -c \"cd ${dir} && tar --use-compress-program='pigz -9 -k' -cf ${archive} *\""
    }
}

def areDockerImagesPresent() {
    def result = bash script: """
        echo FQ_BUILD_IMAGE=\${FQ_BUILD_IMAGE}
        echo FQ_COVERITY_IMAGE=\${FQ_COVERITY_IMAGE}
    """, capture: true

    FQ_BUILD_IMAGE = result.output.trim().split("\n").find { it.startsWith("FQ_BUILD_IMAGE=")}.split("=").last()
    FQ_COVERITY_IMAGE = result.output.trim().split("\n").find { it.startsWith("FQ_COVERITY_IMAGE=")}.split("=").last()

    if (VERBOSE) {
        echo "FQ_BUILD_IMAGE=${FQ_BUILD_IMAGE}"
        echo "FQ_COVERITY_IMAGE=${FQ_COVERITY_IMAGE}"
    }

    return (isDockerImagePresent(FQ_BUILD_IMAGE) && (!COVERITY || isDockerImagePresent(FQ_COVERITY_IMAGE)))
}


def pullImage(image) {
    if (!isDockerImagePresent(image)) {
        withCredentials([
                usernamePassword(credentialsId: DOCKER_REGISTRY_CREDENTIALS,
                    usernameVariable: 'DOCKER_USER',
                    passwordVariable: 'DOCKER_PASSWORD')]) {
            def registry = image.split("/").first()
            
            bash script: "docker login -u ${DOCKER_USER} -p ${DOCKER_PASSWORD} ${registry}"
            def short_image_name = image.minus("${registry}/")
            bash script: "docker pull ${image}"
            bash script: "docker tag  ${image}  ${short_image_name} "
        }

    }
}

def coverityCapture(p=[:]) {
    def buildCommand = p.get("buildCommand")
    def dockerParams = p.get("dockerParams", "")
    def scriptFile = p.get("filename","_script_.sh")

    writeFile file: scriptFile, text: "set -exu\n${buildCommand}"

    try {
        coverityRunner(cmd:
            "capture " +
            "-v --config ${COVERITY_CONFIG} " +
            "--scan-path ./ "+
            "--build-command \"/bin/bash ./${scriptFile}\"", dockerParams: dockerParams)
    } finally {
        sh "rm ${scriptFile}"
    }
}

def getDockerParams(p=[:]) {
    p.get("dockerParams", "") + " " +
        " --volume ${directoryUtils.getSharedCacheDir()}:${directoryUtils.getSharedCacheDir()}:rw,z"
}

def getDockerRunParams() {
    [
        "--volume ${directoryUtils.getSharedCacheDir()}:${directoryUtils.getSharedCacheDir()}:rw,z"
    ].join(' ')
}

def coverityRunner(p=[:]) {
    def cmd = p.get("cmd")
    def returnStatus = p.get("returnStatus", false)

    coverityUtils.withCoverity(credentials: COVERITY_CREDENTIALS_ID) {
        bash script: "./run_docker_coverity_runner.sh ${cmd} -- ${getDockerParams(p)}", returnStatus: returnStatus
    }
}
def RunBuildCommand(p = [:]) {
    
    def script = p.get("script")
    def scriptFile = p.get("filename","_script_.sh")
    //def scriptFile = "_script_.sh"

    // write script to file to allow quotes inside the script
    writeFile file: scriptFile, text: "set -exu\n${script}"
    try {
        bash script: """
            export INTEGRATION_ENV="true" 
            export DOCKER_IMAGE=${DOCKER_IMAGE}
            QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE} \
            # ./build_docker.sh  ./${scriptFile}
            #echo 'echo =======ok=======' > "${scriptFile}"
            cat "${scriptFile}"
            chmod +x "${scriptFile}"
            ./${scriptFile}
        """
    } finally {
        sh "rm ${scriptFile}"
    }
}

def dockerRun(p = [:]) {
    def dockerImage = p.get("dockerImage", DOCKER_IMAGE)
    def params = p.get("dockerParams", "") + " " + getDockerRunParams()
    def script = p.get("script")
    def scriptFile = p.get("filename","_script_.sh")
    //def scriptFile = "_script_.sh"

    // write script to file to allow quotes inside the script
    writeFile file: scriptFile, text: "#!/usr/bin/bash\nset -exu\n${script}"

    echo "Running inside container:\n${script}"

    try {
        bash script: """
            export INTEGRATION_ENV="true" 
            export DOCKER_IMAGE=${DOCKER_IMAGE}
            QNXLM_LICENSE_FILE=${QNXLM_LICENSE_FILE} 
            chmod +x "${scriptFile}" 
            ./build_docker.sh  ${pwd()}/${scriptFile}
            #echo 'echo =======ok=======' > "${scriptFile}"
            cat "${scriptFile}"
            
        """
    } finally {
        sh "rm ${scriptFile}"
    }
}

def isDockerImagePresent(image) {
    return sh(script: "docker image inspect ${image}", returnStatus: true) == 0
}

def buildEnviornment(script) {
    if (CCACHE) {
        withCcache(script)
    } else {
        script
    }
}

def withCcache(script) {
    def ccacheDir = "${directoryUtils.getSharedCacheDir()}/.ccache"
    unindent("""
    mkdir -p ${ccacheDir}
    export USE_CCACHE=1
    export CCACHE_DIR='${ccacheDir}'
    export CCACHE_EXEC=/usr/bin/ccache
    ccache -M 100G
    ccache --show-stats
    ${script}
    ccache --show-stats
    """)
}

def getBuildCommand(p = [:]) {
    ([
        "./build.sh",
        "-P", p.get("customer"),
        "-v", p.get("variant"),
        "-t", p.get("type"),
        "-b", p.get("hardware"),
        "-m", p.get("module"),
        "-s", p.get("scenario")
    ] + p.get("options", [])).join(" ")
}

def fetchSccImages() {
    // wait on all autosar jobs to be finished
    lock(extra: AUTOSAR_LOCKS.collect{[resource: it]}) {
        echo "${AUTOSAR_JOBS} completed, fetching artifacts"
    }

    def versionInfo = []

    // setup the SCC_DIR
    SCC_DIR = "${pwd()}/${SCC_DIR}" // Make SCC_DIR an absolute path
    directoryUtils.deleteDirectory(dir: SCC_DIR)
    directoryUtils.createDir(dir: SCC_DIR)

    // for each autosar build matching the AUTOSAR_MODE (release or debug)
    AUTOSAR_JOBS_FILTERED.each { appVariant ->
        directoryUtils.deleteDirectory(dir: "autosar_ws")
        dir("autosar_ws") {
            // copy artifacts of autosar build
            copyArtifacts projectName: appVariant,
                selector: specific("${findSuccessfulSiblingBuild(appVariant)}"),
                target: pwd(),
                flatten: true

            // find zip file and version info
            def appVariantVersionInfo = readJSON(file: findFiles(glob: '*.json')[0].name, returnPojo: true)
            def sccZipFile = findFiles(glob: '*.zip').find { !it.name.endsWith("Debug_files.zip") }.name

            // unzip the zip file
            unzip zipFile: sccZipFile, dir: pwd()

            // copy the files, referenced in the version info, to the SCC_DIR
            for (i in appVariantVersionInfo) {
                def filename = i.containsKey("FileName") ? i.get("FileName") : i.get("File Name")
                sh "cp UpdateCM/${filename} ${SCC_DIR}/"
                versionInfo.add(i)
            }
        }
    }

    // create version.txt, listing all firmware files of all builds
    def versionText = convertJsonToTxt(versionInfo)

    // write the version files
    writeFile file: "${SCC_DIR}/version.txt", text: versionText
    writeJSON file: "${SCC_DIR}/version.json", json: versionInfo

    if (VERBOSE) {
        echo "versionInfo=${versionInfo}"
        echo versionText
        sh "ls -al ${SCC_DIR}"
    }

    // archives["scc_${AUTOSAR_MODE}"] = SCC_DIR #No need to J6E
}

def findSuccessfulSiblingBuild(name) {
    def result = httpRequest httpMode: 'GET', authentication: JENKINS_API_CREDENTIALS,
        validResponseCodes: '200',
        url: "${JOB_URL.split("/")[0..-2].join("/")}/${name}/api/json"
    def resultData = readJSON text: result.getContent()
    def buildDetails = null

    for (build in resultData.builds) {
        buildDetails = getBuild(build.url)
        if (isSiblingBuild(buildDetails)) {
            break;
        }
    }

    if (buildDetails?.result == "SUCCESS") {
        return buildDetails.number
    } else {
        error("No successful build ${name} for ${UPSTREAM_JOB}#${UPSTREAM_BUILD} found.")
    }
}

def getBuild(buildUrl) {
    def result = httpRequest httpMode: 'GET', authentication: JENKINS_API_CREDENTIALS,
        validResponseCodes: '200',
        url: "${buildUrl}/api/json"
    readJSON text: result.getContent()
}

def isSiblingBuild(buildData) {
    return buildData.actions.find { it.get("_class") == "hudson.model.CauseAction" }?.
        causes.find {
            it._class == "org.jenkinsci.plugins.workflow.support.steps.build.BuildUpstreamCause" &&
            it.upstreamProject == UPSTREAM_JOB &&
            it.upstreamBuild == UPSTREAM_BUILD.toInteger()
        } != null
}

@NonCPS
def unindent(s) {
    s.split("\n").collect { it.trim() }.join("\n")
}

@NonCPS
def convertJsonToTxt(versionInfo) {
    def columns = versionInfo[0].keySet().collectEntries {
        ["${it}": Math.max(it.length(), maxValueLength("${it}", versionInfo)) + 3 + 3 /* 3 spaces left and right */]
    }
    def title = columns.inject("|"){ r,v -> r + v.key.center(v.value) + "|"}
    def separator = "-" * title.length()
    def versionText = separator + "\n" + title + "\n" + separator

    for (v in versionInfo) {
        versionText += columns.inject("\n|"){r,w -> r + v[w.key].toString().center(w.value) + "|"}
        versionText += "\n" + separator
    }
    return versionText + "\n"
}

@NonCPS
def maxValueLength(name, values) {
    values.inject(0, { r,i -> r = Math.max(r, "${i[name]}".length())})
}

@NonCPS
def removePostfix(String s, String postfix) {
    s.endsWith(postfix) ? s.substring(0, s.length() - postfix.length()) : s
}
// TODO: How to handle big log files from build commands?
// bash script: command
    // captureFile: "logs/${JOB_BASE_NAME}-all.log",
    // captureFileErr: "logs/${JOB_BASE_NAME}-err.log",
    // compress: true,
    // archive: true





def build_archive_file() {
    stage('Archive_file') {
        defaultSteps {
            when_(MULTI_ARCHIVE) {
                dir("repo_ws") {                    
                        script {
                            def buildCommand = getBuildCommand(object: "none")
                        
                            if (COVERITY) {
                                coverityCapture(buildCommand: buildCommand)
                            } else {
                                //dockerRun(script: buildCommand)
                                bash script: """
                                 set -x
                                 echo "build_archive_file"               
                                """
                            }

                            archives[""] = "${pwd()}/${IMAGE_DIR}"

                            ARCHIVE_DIRS.each {
                                archives[it.trim()] = "${pwd()}/${it.trim()}"
                            }

                        }
                }                   
            }
        }
    }
}
def unstash_image(sourcefile,destination_file) {
    unstash_stauts=false
    try{
        unstash sourcefile
        unstash_stauts=true
        echo 'Stash \${sourcefile} marker is found'
    }
    catch(e){
        echo 'Stash \${sourcefile} marker not found'
    }
    if(unstash_stauts){
        sh "ls"
        
        sh " mv ${sourcefile} repo_ws/chipcode/j6e_sdk/hbbin/mcubin/${destination_file}"   
    }
    

    
}

