library("built-in_quality")
setBuildDescription()

APP_VARIANT = env.APP_VARIANT ?: error("APP_VARIANT must be set")
APP_FILE_NAME_PREFIX = env.APP_FILE_NAME_PREFIX ?: error("APP_FILE_NAME_PREFIX is not set")
USR_DIAG_SCC_VARIANT = env.USR_DIAG_SCC_VARIANT ?: error("USR_DIAG_SCC_VARIANT is not set")
ARTIFACT_DEBUG_PATH = "artifacts_debug"
ARTIFACT_PATH = "artifacts"
ARTIFACT_PATH_UT = "artifacts_ut"
ARTIFACT_PREFIX = env.ARTIFACT_PREFIX ?: error("ARTIFACT_PREFIX must be set")
AUTOSAR_APP = (env.AUTOSAR_APP ?: "false").toBoolean()
// autosar artifacts are needed by qnx build, therefore set to true by default
// TODO: archive only change verificaiton if qnx build is running (check manifest groups)
AUTOSAR_ARCHIVE = (env.AUTOSAR_ARCHIVE ?: "true").toBoolean()
AUTOSAR_BLU = (env.AUTOSAR_BLU ?: "false").toBoolean()
AUTOSAR_BL = (env.AUTOSAR_BL ?: "false").toBoolean()
AUTOSAR_BM = (env.AUTOSAR_BM ?: "false").toBoolean()
AUTOSAR_GEN_DNL = (env.AUTOSAR_GEN_DNL ?: "false").toBoolean()
AUTOSAR_HEX2CM = (env.AUTOSAR_HEX2CM ?: "false").toBoolean()
AUTOSAR_HSM = (env.AUTOSAR_HSM ?: "false").toBoolean()
AUTOSAR_HSMU = (env.AUTOSAR_HSMU ?: "false").toBoolean()
// if (env.BUILD_ID =~ /.*_\d{4}\.\d{2}\.1$/)  {
//     env.AUTOSAR_UTF = "true"
// }
AUTOSAR_UTF = (env.AUTOSAR_UTF ?: "false").toBoolean()
RELEASE_MODE = env.RELEASE_MODE ?: "debug"
//BUILD_OUTPUT_DIR = env.BUILD_OUTPUT_DIR ?: "Config\\Autosar\\Build\\Output_KSS_Aurix_AR42_Vector_${ARTIFACT_PREFIX}"
BUILD_OUTPUT_DIR = env.BUILD_OUTPUT_DIR ?: "Config\\Autosar\\build"
UCB_PATH = env.UCB_PATH ?:  "Config\\Autosar\\laut-tc3xx\\UCB\\BMHD"
KDS_PATH = env.KDS_PATH ?:  "Config\\Autosar\\tools\\tool.KDS_Generator"
DLT_XML_PATH = env.DLT_XML_PATH ?:  "Config\\Autosar\\DLT\\trace"
MCAL_FILE_PATH = env.MCAL_FILE_PATH ?:  "Config\\Autosar\\tools\\Tool.FeeDataGen\\Infineon_Initial_Data_Generator"
CLEAN = (env.CLEAN ?: "false").toBoolean()
COLLECT_DNL_FILE = (env.COLLECT_DNL_FILE ?: "false").toBoolean()
CONDA="%ProgramFiles%\\Anaconda3\\condabin\\conda.bat"
CONDA_ENV_FILE="condaenv_autosar.yml"
CREATE_AUTOSAR_SDK = (env.CREATE_AUTOSAR_SDK ?: "false").toBoolean()
KMS_LABEL = env.KMS_LABEL ?: "KMS_UBUNTU"
KMS_SIGN = (env.KMS_SIGN ?: "false").toBoolean()
KMS_SIGN_TOOLS_DIR = "tools-bosch-proprietary\\kms-sign-tools"
KMS_SIGN_MAX_ATTEMPTS = (env.KMS_SIGN_MAX_ATTEMPTS ?: "1").toInteger()
LABEL = nodeLabel()
PIPELINE_DEVELOPMENT = false
PROJECT_CODES = env.PROJECT_CODES ? env.PROJECT_CODES.split(",") : []
RETRY_SLEEP_INTERVAL = (env.RETRY_SLEEP_INTERVAL ?: "10").toInteger() // in seconds
SHORT_BRANCH_NAME = env.SHORT_BRANCH_NAME ?: error("SHORT_BRANCH_NAME must be set")
SUBST_DRIVE = env.SUBST_DRIVE ?: "W:"
VERBOSE = (env.VERBOSE ?: "false").toBoolean()
VERIFY_SDK = (env.VERIFY_SDK ?: "false").toBoolean()
HQAC_REPORT = (env.HQAC_REPORT ?: "false").toBoolean()
HQAC_ANALYSIS = (env.HQAC_ANALYSIS ?: "false").toBoolean()
ARTIFACTORY_PATH = env.ARTIFACTORY_PATH
ARTIFACT_PATH_DLT = ARTIFACT_PATH+"\\DLT"
ARTIFACT_PATH_FEE_Initial = ARTIFACT_PATH+"\\FEE_Initial"
ARTIFACT_PATH_HSM = ARTIFACT_PATH+"\\HSM"
ARTIFACT_PATH_KDS = ARTIFACT_PATH+"\\KDS"
ARTIFACT_PATH_UCB = ARTIFACT_PATH+"\\UCB"
ARTIFACT_PATH_UpdateCM = ARTIFACT_PATH+"\\UpdateCM"
ARTIFACT_PATH_RELEASE = ARTIFACT_PATH+"\\ImageForFlash_RELEASE"

ARTIFACTORY_SITE = env.ARTIFACTORY_SITE ?: "fe"
ARTIFACTORY_CREDENTIALS = env.ARTIFACTORY_CREDENTIALS ?: MULTI_BRANCH__GERRIT_USER_CREDENTIALS
maxRetry = 10
// never enable upload on coverity only jobs
UPLOAD = (env.UPLOAD ?: "false").toBoolean() && (removePostfix(env.JOB_BASE_NAME, '-hqac') == env.JOB_BASE_NAME)
// derived variables
BUILD_ID_MANGLED = BUILD_ID.replaceAll("/", "__")
SHORT_BUILD_ID = BUILD_ID_MANGLED.replaceAll("${MULTI_BRANCH__BRANCH_MANGLED}", "${SHORT_BRANCH_NAME}")
PERFORM_BUILD = (env.PERFORM_BUILD ?: "true").toBoolean() && !PIPELINE_DEVELOPMENT
PERFORM_CHECKOUT = (env.PERFORM_CHECKOUT ?: "true").toBoolean() && !PIPELINE_DEVELOPMENT
SCC_ARTIFACT_NAME = "${BUILD_ID_MANGLED}_${RELEASE_MODE}_SCC_${APP_VARIANT}"
SDK_PATH = env.SDK_PATH ?:  "Config\\Autosar\\Build\\Output_Zeekr_IHU_${APP_VARIANT}_APP_release\\SoftwarePackets\\platform_lib"
SYNC_SCC_SDK = (env.SYNC_SCC_SDK ?: "false").toBoolean()
AUTOSAR_UT = (env.AUTOSAR_UT ?: "false").toBoolean()
echo "Parameters: " + params.collect {param -> "${param.key}=${param.value}" }.join(", ")
echo "Variables: " +
    "APP_VARIANT=${APP_VARIANT}, " +
    "APP_FILE_NAME_PREFIX=${APP_FILE_NAME_PREFIX}, " +
    "ARTIFACT_DEBUG_PATH=${ARTIFACT_DEBUG_PATH}, " +
    "ARTIFACT_PATH=${ARTIFACT_PATH}, " +
    "ARTIFACT_PATH_UT=${ARTIFACT_PATH_UT}, " +
    "ARTIFACT_PREFIX=${ARTIFACT_PREFIX}, " +
    "AUTOSAR_APP=${AUTOSAR_APP}, " +
    "AUTOSAR_ARCHIVE=${AUTOSAR_ARCHIVE}, " +
    "AUTOSAR_BLU=${AUTOSAR_BLU}, " +
    "AUTOSAR_BL=${AUTOSAR_BL}, " +
    "AUTOSAR_BM=${AUTOSAR_BM}, " +
    "AUTOSAR_GEN_DNL=${AUTOSAR_GEN_DNL}, " +
    "AUTOSAR_HEX2CM=${AUTOSAR_HEX2CM}, " +
    "AUTOSAR_HSM=${AUTOSAR_HSM}, " +
    "AUTOSAR_HSMU=${AUTOSAR_HSMU}, " +
    "AUTOSAR_UTF=${AUTOSAR_UTF}, " +
    "BUILD_ID=${BUILD_ID}, " +
    "BUILD_ID_MANGLED=${BUILD_ID_MANGLED}, " +
    "BUILD_OUTPUT_DIR =${BUILD_OUTPUT_DIR}, " +
    "UCB_PATH =${UCB_PATH}, " +
    "KDS_PATH =${KDS_PATH}, " +
    "DLT_XML_PATH =${DLT_XML_PATH}, " +
    "MCAL_FILE_PATH =${MCAL_FILE_PATH}, " +
    "CLEAN=${CLEAN}, " +
    "COLLECT_DNL_FILE=${COLLECT_DNL_FILE}, " +
    "CONDA=${CONDA}, " +
    "CONDA_ENV_FILE=${CONDA_ENV_FILE}, " +
    "CREATE_AUTOSAR_SDK=${CREATE_AUTOSAR_SDK}, " +
    "KMS_LABEL=${KMS_LABEL}, " +
    "KMS_SIGN=${KMS_SIGN}, " +
    "KMS_SIGN_MAX_ATTEMPTS=${KMS_SIGN_MAX_ATTEMPTS}, " +
    "KMS_SIGN_TOOLS_DIR=${KMS_SIGN_TOOLS_DIR}, " +
    "LABEL=${LABEL}, " +
    "PROJECT_CODES=${PROJECT_CODES}, " +
    "RELEASE_MODE=${RELEASE_MODE}, " +
    "RETRY_SLEEP_INTERVAL=${RETRY_SLEEP_INTERVAL}, " +
    "SCC_ARTIFACT_NAME=${SCC_ARTIFACT_NAME}, " +
    "SHORT_BRANCH_NAME=${SHORT_BRANCH_NAME}, " +
    "SHORT_BUILD_ID=${SHORT_BUILD_ID}, " +
    "SUBST_DRIVE=${SUBST_DRIVE}, " +
    "PERFORM_BUILD=${PERFORM_BUILD}, " +
    "PERFORM_CHECKOUT=${PERFORM_CHECKOUT}, " +
    "PIPELINE_DEVELOPMENT=${PIPELINE_DEVELOPMENT}, " +
    "HQAC_ANALYSIS=${HQAC_ANALYSIS}, " +
    "HQAC_REPORT=${HQAC_REPORT}, " +
    "UPLOAD=${UPLOAD}, " +
    "VERBOSE=${VERBOSE}, " +
    "VERIFY_SDK=${VERIFY_SDK}"

// acquire lock as soon as possible,
// prevent the multi build to acquire it before (possible race)
// therefore we have to use scripted pipeline
// with declarative pipeline we can specify the lock as a pipeline option,
// but this will become effective after the agent is ready (i.e. the clone is available)
lock(resource: "${UPSTREAM_JOB}#${UPSTREAM_BUILD}-${JOB_BASE_NAME}") {
    node(LABEL) {
        // jobs which base names only differ in the ending '-coverity' use the same workspace
        CUSTOM_WORKSPACE_DIR = "${directoryUtils.getJenkinsRoot()}\\${nodeWorkspace(job: removePostfix(env.JOB_BASE_NAME, '-hqac'))}".replaceAll("/", "\\\\")
        CONDA_ENV_DIR = "${CUSTOM_WORKSPACE_DIR}\\.${withoutExtension(CONDA_ENV_FILE)}".replaceAll("/", "\\\\")

        echo "Variables: " +
            "CONDA_ENV_DIR=${CONDA_ENV_DIR}, " +
            "CUSTOM_WORKSPACE_DIR=${CUSTOM_WORKSPACE_DIR}"

        ws (CUSTOM_WORKSPACE_DIR) {
            timestamps {
                timeout(time: 12, unit: 'HOURS') {
                    try {
                        stages()
                    } finally {
                        if (!PIPELINE_DEVELOPMENT) {
                            markCurrentCloneOffline()
                        }
                    }
                }
            }
        }
    }
}

def stages() {
    stage('Prepare node') {
        defaultSteps {
            prepareNode()
        }
    }
    stage('Checkout') {
        when_(PERFORM_CHECKOUT) {
            defaultSteps {
                script {
                    // remove android and qnx from manifest groups.
                    // we don't want to checkout these groups, but want to get
                    // triggered on changes. We need to run autosar build on qnx
                    // changes due to image transfer.
                    def groups = MULTI_BRANCH__GIT_REPO__MANIFEST_GROUPS.split(",").findAll {
                        !["android", "qnx"].contains(it)
                    }

                    withEnv(["MULTI_BRANCH__GIT_REPO__MANIFEST_GROUPS=${groups.join(",")}"]) {
                        repoCheckoutUpstreamManifest targetDir: "repo_ws", clean: CLEAN
                    }
                }
            }
        }
    }

    stage('Conda') {
        defaultSteps {
            writeYaml file: CONDA_ENV_FILE, data: [
                name: "condaenv_autosar",
                channels: ["defaults"],
                dependencies: ["python=3.8", "lxml", "openpyxl"]
            ], overwrite: true

            //bat """call "${CONDA}" env update --prefix "${CONDA_ENV_DIR}" --file "${CONDA_ENV_FILE}" --prune"""

            // check administrative rights are off
            def condaInfo = bat(script: """
                call "${CONDA}"  info
                pip list -v
                """, returnStdout: true)

            if (VERBOSE) {
                echo condaInfo
                bat "call \"${CONDA}\" list"
            }

            if (!condaInfo.contains("administrator : False")) {
                error("Administrator is not disbled!")
            }
        }
    }

    stage('Build') {
        when_(PERFORM_BUILD) {
            defaultSteps {
                dir("repo_ws") {
                    def buildIdEnv = ["APP", "BL", "BM", "HSM"].collect {
                            "${it}_BUILD_ID=${SHORT_BUILD_ID}"
                    }
                    withEnv(buildIdEnv +
                        "AUTOSAR_APP=${AUTOSAR_APP}" +
                        "AUTOSAR_BLU=${AUTOSAR_BLU}" +
                        "AUTOSAR_BL=${AUTOSAR_BL}" +
                        "AUTOSAR_BM=${AUTOSAR_BM}" +
                        "AUTOSAR_GEN_DNL=${AUTOSAR_GEN_DNL}" +
                        "AUTOSAR_HEX2CM=${AUTOSAR_HEX2CM}" +
                        "AUTOSAR_HSM=${AUTOSAR_HSM}" +
                        "AUTOSAR_HSMU=${AUTOSAR_HSMU}" +
                        "AUTOSAR_UTF=${AUTOSAR_UTF}" +
                        "CLEAN_BUILD=${CLEAN}" +
                        "COLLECT_DNL_FILE=${COLLECT_DNL_FILE}") {
                        if (VERBOSE) {
                            captureEnvironment()
                        }

                        def buildInfoFile = "buildinfo.txt"
                        def buildVersionFile = "Config\\Autosar\\build_id\\BuildVersionInfo.h"

                        // create empty buildInfoFile
                        writeFile file: buildInfoFile, text: ""
                        // Write IDs into header file for compliation
                        //bat "copy nul buildinfo.txt"
                        bat "sh tools-bosch-shared\\buildinfo\\gen_buildinfo.sh"
                        bat "sh tools-bosch-shared\\buildinfo\\replace_autosar_hardcode.sh ${buildVersionFile}"

                        if (VERBOSE) {
                            echo "${buildInfoFile}:\n ${readFile(file: buildInfoFile)}"
                            echo "${buildVersionFile}:\n ${readFile(file: buildVersionFile)}"
                        }
                        archiveArtifacts artifacts: "${buildInfoFile}, ${buildVersionFile}"

                        // we map the repo workspace to the root of SUBST_DRIVE
                        // we can't build from a subdirectory, as commands will exceed the Windows command limit of 32767 characters
                        // we must not make use of the dir step with the root of SUBST_DRIVE as this will cause hanging
                        // build jobs due to the durable-task plugin (durable-task plugin step needs a sibling directory)
                        //call tools-bosch-proprietary\\daily\\build_autosar.cmd ${APP_VARIANT} ${RELEASE_MODE == "release"}
                        substDrive(SUBST_DRIVE, pwd()) {
                            bat """
                                ${SUBST_DRIVE}
                                cd ${SUBST_DRIVE}\\
                                call "${CONDA}" activate "${CONDA_ENV_DIR}"
                                call tools-bosch-proprietary\\daily\\build_autosar.cmd ${APP_VARIANT}
                            """
                        }
                    }
                }
            }
        }
    }
    stage('Collect artifacts') {
        defaultSteps {
            dir("repo_ws") {
                // create output directories
                def dirs = [ARTIFACT_DEBUG_PATH, ARTIFACT_PATH, ARTIFACT_PATH+"\\DLT", ARTIFACT_PATH+"\\FEE_Initial", ARTIFACT_PATH+"\\HSM", ARTIFACT_PATH+"\\ImageForFlash_RELEASE", ARTIFACT_PATH+"\\KDS", ARTIFACT_PATH+"\\UCB", ARTIFACT_PATH+"\\UpdateCM",ARTIFACT_PATH_UT,ARTIFACT_PATH_KDS+"\\KDS_SafetyConf"]
                dirs.each { createEmptyDirectory(it) }

                bat "copy /Y buildinfo.txt ${ARTIFACT_PATH}\\"
                //bat "copy /Y ${UCB_PATH}\\*.srec ${ARTIFACT_PATH_UCB}\\"
                //bat "copy /Y ${KDS_PATH}\\*.hex ${ARTIFACT_PATH_KDS}\\"
                //bat "copy /Y ${KDS_PATH}\\KDS_SafetyConf\\*.hex ${ARTIFACT_PATH_KDS}\\KDS_SafetyConf\\"
                //bat "copy /Y ${DLT_XML_PATH}\\*.xml ${ARTIFACT_PATH_DLT}\\"
                //bat "copy /Y ${MCAL_FILE_PATH}\\*.hex ${ARTIFACT_PATH_FEE_Initial}\\"
                //bat "copy /Y ${UCB_PATH}\\..\\UCB_BM_SWAP.srec ${ARTIFACT_PATH_UCB}\\"
                //bat "xcopy  ${BUILD_OUTPUT_DIR}\\OutputImage\\ ${ARTIFACT_PATH}\\ /s /e /Y"
                //bat "copy /Y ${UCB_PATH}\\..\\DFLASH\\UCB_DFLASH_COPY_ColdInit.srec  ${ARTIFACT_PATH_UCB}\\"
                //bat "copy /Y ${UCB_PATH}\\..\\DFLASH\\UCB_DFLASH_ORIG_ColdInit.srec  ${ARTIFACT_PATH_UCB}\\"
                
                if (AUTOSAR_APP) {

                    def files = ["_FILLED.srec","_FILLED_WithPP.srec","_FILLED_Crc.srec","_FILLED_WithPPAndCrc.srec"]
                    if (AUTOSAR_GEN_DNL) {
                        if(COLLECT_DNL_FILE) {
                            files += ".dnl"
                        }
                        //files += "_FULL.hex"
                        //files += "_FULL.bin"
                    }
                    
                    //collectArtifacts(sourceDir: "${APP_FILE_NAME_PREFIX}_${APP_VARIANT}_app",
                    collectArtifacts(sourceDir: "APP",
                        artifactName: APP_VARIANT,
                        files: files)
                    if (AUTOSAR_HEX2CM) {
                        files = [".cm"]
                    }
                    collectArtifacts(sourceDir: "APP",
                        artifactName: APP_VARIANT,
                        files: files, targetDir: ARTIFACT_PATH_UpdateCM)
                }
/*
                if (AUTOSAR_BLU) {
                    def files = ["BLU.hex"]
                    
                    collectArtifacts(sourceDir: "blu",
                        artifactName: "",
                        files: files)
                    if (AUTOSAR_HEX2CM) {
                        files = ["FBL.cm"]
                    }
                    collectArtifacts(sourceDir: "blu",
                        artifactName: "",
                        files: files, targetDir: ARTIFACT_PATH_UpdateCM)
                }

                if (AUTOSAR_BL) {
                   def files = ["_BL.srec","_BL_WithPP.srec"]
                    
                   collectArtifacts(sourceDir: "BL", files: files)
                   if (AUTOSAR_HEX2CM) {
                        files = ["_BL.cm"]
                    }
                    collectArtifacts(sourceDir: "BL", files: files, targetDir: ARTIFACT_PATH_UpdateCM)
                }

                if (AUTOSAR_BM) {
                    def files = ["_BM.srec"]
                    collectArtifacts(sourceDir: "BM", files: files) 
                }
*/
                if (AUTOSAR_HSM) {
                    def files = ["_HSM.hex"]
                    collectArtifacts(sourceDir: "hsm", files: files,targetDir: ARTIFACT_PATH_HSM)
                    if (AUTOSAR_HEX2CM) {
                        files = ["_HSM.cm"]
                    }
                    collectArtifacts(sourceDir: "hsm", files: files, targetDir: ARTIFACT_PATH_UpdateCM)
                }

                if (AUTOSAR_HSMU) {
                    def files = ["_HSMU.hex"]
                    collectArtifacts(sourceDir: "hsmu", files: files,targetDir: ARTIFACT_PATH_HSM)
                }

                if (VERBOSE) {
                    dirs.each { bat "dir ${it}" }
                }

                collectArtifacts_debug()

            }
        }
    }
    stage('Signing') {
        when_(KMS_SIGN) {
            stash name: "kms-sign-tools", includes: "repo_ws\\${KMS_SIGN_TOOLS_DIR}\\*.sh"
            dir("repo_ws\\${ARTIFACT_PATH_UpdateCM}") {
                findFiles(glob: "*.cm", excludes: "*_unsigned.cm").each { file ->
                    // keep backup file of unsigned file
                    retry(10) {
                    bat "copy /Y ${file.name} ${withoutExtension(file.name)}_unsigned.cm"
                    signFile(file.name)
                    }
                }
            }
        }
    }

    stage('Add signature to srec files'){
        when_(KMS_SIGN) {
            dir("repo_ws") {
                def HEXRECTOOL = "Config\\Autosar\\tools\\Tool.Container_Generator\\tools\\hexrec.exe"
                def HEXVIEW = "Bootloader\\Autosar\\FBL\\Misc\\HexView\\hexview.exe"
                def APP_NAME = "${ARTIFACT_PREFIX}_${APP_VARIANT}_FILLED_WithPPAndCrc.srec"
                def FBL_NAME = "${ARTIFACT_PREFIX}_${APP_VARIANT}_BL_WithPP.srec"
                def BM_NAME = "${ARTIFACT_PREFIX}_${APP_VARIANT}_BM.srec"
                def HSM_NAME = "${ARTIFACT_PREFIX}_HSM.hex"
                def HSMU_NAME = "${ARTIFACT_PREFIX}_HSMU.hex"
                def FULL_NAME = "${ARTIFACT_PATH_RELEASE}\\${ARTIFACT_PREFIX}_${APP_VARIANT}_RELEASE_FULL"
                def APP_PP = "Config\\Autosar\\tools\\Tool.Container_Generator\\tools\\PP_APP.srec"
                def BL_PP = "Config\\Autosar\\tools\\Tool.Container_Generator\\tools\\PP_BL.srec"
                def APP_Addr = "0x80114000"
                def BL_Addr = "0xA0094000"
				
                //copy the signed cm file to bin files
                bat "copy /Y ${ARTIFACT_PATH_UpdateCM}\\${ARTIFACT_PREFIX}_${APP_VARIANT}.cm  ${ARTIFACT_PATH}\\${ARTIFACT_PREFIX}_${APP_VARIANT}.bin"
                bat "copy /Y ${ARTIFACT_PATH_UpdateCM}\\${ARTIFACT_PREFIX}_${APP_VARIANT}_BL.cm  ${ARTIFACT_PATH}\\${ARTIFACT_PREFIX}_${APP_VARIANT}_BL.bin"

                //for APP: convert the singed bin file to srec file and add Present Pattern to the srec file
                bat "${HEXRECTOOL} shift -n ${APP_Addr} ${ARTIFACT_PATH}\\${ARTIFACT_PREFIX}_${APP_VARIANT}.bin  ${ARTIFACT_PATH}\\${APP_NAME}"
                bat "${HEXRECTOOL} merge ${ARTIFACT_PATH}\\${APP_NAME} ${APP_PP}  ${ARTIFACT_PATH_RELEASE}\\${APP_NAME}"

                //for FBL: convert the singed bin file to srec file and add Present Pattern to the srec file
                bat "${HEXRECTOOL} shift -n ${BL_Addr} ${ARTIFACT_PATH}\\${ARTIFACT_PREFIX}_${APP_VARIANT}_BL.bin ${ARTIFACT_PATH}\\${FBL_NAME}"
                bat "${HEXRECTOOL} merge ${ARTIFACT_PATH}\\${FBL_NAME}  ${BL_PP}  ${ARTIFACT_PATH_RELEASE}\\${FBL_NAME}"
				
                //generate full srec
                bat "${HEXVIEW} /S /MT:${ARTIFACT_PATH_RELEASE}\\${HSMU_NAME}+${ARTIFACT_PATH_RELEASE}\\${HSM_NAME}+${ARTIFACT_PATH_RELEASE}\\${BM_NAME}+${ARTIFACT_PATH_RELEASE}\\${FBL_NAME}+${ARTIFACT_PATH_RELEASE}\\${APP_NAME} /XS -o ${FULL_NAME}.srec"
                //fill full file
                bat "${HEXVIEW} /S ${FULL_NAME}.srec /FR:0x80114000-0x803FFFBF:0xA0080000-0xA008FFFF:0xA0094000-0xA0113FBF /FP:0x00 /XS -o  ${FULL_NAME}_FILLED_A.srec"
                //generate bank B full file
                bat "${HEXVIEW} /S /MT:${FULL_NAME}_FILLED_A.srec;0x600000 /XS -o ${FULL_NAME}_FILLED_B.srec"
                //get full file for both Bank A and B
                bat "${HEXVIEW} /S /MT:${FULL_NAME}_FILLED_A.srec+${FULL_NAME}_FILLED_B.srec /XS -o ${FULL_NAME}_FILLED_AB.srec"

                bat "del ${ARTIFACT_PATH}\\*.bin"
                bat "del ${ARTIFACT_PATH}\\*.srec"
            }
        }
    }
	
	
    stage('Verify SDK') {
        when_(VERIFY_SDK) {
            defaultSteps {
                dir("repo_ws") {
                    substDrive(SUBST_DRIVE, pwd()) {
                        bat """
                            ${SUBST_DRIVE}
                            cd ${SUBST_DRIVE}\\
                            call "${CONDA}" activate "${CONDA_ENV_DIR}"
                            cd autosar\\VIP_Build
                            Build.bat -o app -b ${APP_VARIANT} -l use
                        """
                    }
                }
            }
        }
    }
    stage('Create SDK') {
        when_(CREATE_AUTOSAR_SDK) {
            defaultSteps {
                dir("repo_ws") {
                    substDrive(SUBST_DRIVE, pwd()) {
                    bat """
                            ${SUBST_DRIVE}
                            cd ${SUBST_DRIVE}\\
                            call "${CONDA}" activate "${CONDA_ENV_DIR}"
                            copy /Y ${KDS_PATH}\\*.hex ${SDK_PATH}\\
                            copy /Y ${UCB_PATH}\\..\\UCB_BM_SWAP.srec ${SDK_PATH}\\
                            copy /Y ${ARTIFACT_PATH_RELEASE}\\${ARTIFACT_PREFIX}_${APP_VARIANT}_BL_WithPP.srec   ${SDK_PATH}\\
                            copy /Y Config\\Autosar\\Build\\Output_Zeekr_IHU_${APP_VARIANT}_BM_release\\SoftwarePackets\\Hex_Files\\Zeekr_IHU_CX1E_BM.srec ${SDK_PATH}\\
                            copy /Y Config\\Autosar\\Build\\Output_Zeekr_IHU_HSM_release\\SoftwarePackets\\Hex_Files\\Zeekr_IHU_HSM.hex ${SDK_PATH}\\
                            copy /Y Config\\Autosar\\Build\\Output_Zeekr_IHU_HSMU_release\\SoftwarePackets\\Hex_Files\\Zeekr_IHU_HSMU.hex ${SDK_PATH}\\
                            copy /Y Config\\Autosar\\DLT\\trace\\*.xml ${SDK_PATH}\\
                            copy /Y Config\\Autosar\\tools\\Tool.FeeDataGen\\Infineon_Initial_Data_Generator\\TC3xx_SW_MCAL_FEE_Initial_Data.hex  ${SDK_PATH}\\
                        """
                    }
                }    
                zip zipFile: "upload/${BUILD_ID_MANGLED}_${RELEASE_MODE}_SCC_${APP_VARIANT}_sdk.zip",
                    archive: true,
                    dir: "repo_ws\\Config\\Autosar\\Build\\Output_Zeekr_IHU_${APP_VARIANT}_APP_release\\SoftwarePackets\\platform_lib",
                    overwrite: true
            }
        }
    }
    stage('HQAC Generate') {
        when_(HQAC_ANALYSIS) {
            defaultSteps {
                dir("repo_ws") {
                    substDrive(SUBST_DRIVE, pwd()) {
                        bat """
                            ${SUBST_DRIVE}
                            cd ${SUBST_DRIVE}\\
                            call "${CONDA}" activate "${CONDA_ENV_DIR}"
                            pushd Config\\Autosar\\Build\\HelixQAC\\Tool.PRQA
                            echo %cd%
                            call GenerateQAC.bat --${APP_VARIANT}_REL
                            popd
                            pushd Config\\Autosar\\Build\\PRQA_${APP_VARIANT}
                            echo %cd%
                            call FullAnalyze.bat
                        """
                    }
                }
            }
        }
    }
    stage('Collect HQAC report') {
        when_(HQAC_REPORT) {
            defaultSteps {
                retry(maxRetry) {
                    zip zipFile: "upload/${BUILD_ID_MANGLED}_${RELEASE_MODE}_SCC_${APP_VARIANT}_HQAC.zip",
                        archive: true,
                        dir: "repo_ws\\Config\\Autosar\\Build\\PRQA_${APP_VARIANT}",
                        overwrite: true
                    withCredentials([
                        usernamePassword(credentialsId: ARTIFACTORY_CREDENTIALS,
                            usernameVariable: 'COVERITY_USER',
                            passwordVariable: 'COVERITY_PASSWORD')]) {
                        script {
                            try {
                                bat "perl repo_ws\\artifactory_scripts\\artifactory\\deploy_file.pl -i upload/${BUILD_ID_MANGLED}_${RELEASE_MODE}_SCC_${APP_VARIANT}_HQAC.zip -r zeekr-dhu -c ${ARTIFACTORY_PATH}/${BUILD_ID_MANGLED}"
                            }catch(Exception e) {
                                bat "perl repo_ws\\artifactory_scripts\\artifactory\\create_artifactory_cfg.pl --location ${ARTIFACTORY_SITE} --user ${COVERITY_USER} --passwd ${COVERITY_PASSWORD}"
                                sleep 10
                                // Throw out exception for next retry
                                throw new Exception("Artifactory credential issue")
                            }  
                        }
                    }
                }
            }
        }
    }
    stage('Autosar UT') {
        when_(AUTOSAR_UT) {
            defaultSteps {
                try {
                    timeout(30) {
                        dir("repo_ws") {
                            substDrive(SUBST_DRIVE, pwd()) {
                                bat """
                                    ${SUBST_DRIVE}
                                    cd ${SUBST_DRIVE}\\
                                    call "${CONDA}" activate "${CONDA_ENV_DIR}"
                                    pushd  Config\\Autosar\\Build
                                        build.bat "${APP_VARIANT}" --unittest --skip-opening
                                        if errorlevel 1 EXIT 1
                                    popd
                                """
                                bat "dir Config\\Autosar\\Build\\CodeCoverage_Aurix_${APP_VARIANT}"
                                if (AUTOSAR_ARCHIVE) {
                                    directoryUtils.deleteDirectory(dir: ARTIFACT_PATH_UT)
                                    directoryUtils.createDir(dir: ARTIFACT_PATH_UT)
                                    bat """
                                    dir ${ARTIFACT_PATH_UT}
                                    echo ${ARTIFACT_PATH_UT}
                                    robocopy  /E /R:3 /W:10 Config\\Autosar\\Build\\CodeCoverage_Aurix_${APP_VARIANT}\\ ${ARTIFACT_PATH_UT}\\
                                    dir ${ARTIFACT_PATH_UT}
                                    echo ${ARTIFACT_PATH_UT}
                                    """
                                    junit allowEmptyResults: true, skipMarkingBuildUnstable: true, testResults: 'Config/Autosar/Build/CodeCoverage_Aurix_${APP_VARIANT}/*/*/utest/*.xml'  //unit test result
                                    publishHTML([allowMissing: true, alwaysLinkToLastBuild: true, keepAll: true, reportDir: 'Config/Autosar/Build/CodeCoverage_Aurix_${APP_VARIANT}/', reportFiles: 'KSS_UnitTest_Result.html', reportName: 'autosar_ut_report', reportTitles: "${MULTI_BRANCH__BRANCH_MANGLED}_UT"])
                                    
                                }
                                
                            }
                        }
                    }
                } catch (Exception ex) {
                    print ex
                    if (env.MULTI_BRANCH__IS_CHANGE_VERIFICATION == "true") {
                        error "Failed to autosar UT!"
                    } else {
                        catchError(buildResult: 'SUCCESS', stageResult: 'FAILURE') {
                            error "Failed to autosar UT!"
                        }
                    }
                }
            }
        }
    }
    
    stage('Archive') {
        when_(AUTOSAR_ARCHIVE||SYNC_SCC_SDK) {
            defaultSteps {
                dir("repo_ws") {
                    createEmptyDirectory("upload")

                    // create zip files
                    def archivesMap = [
                        (ARTIFACT_PATH): "upload/${SCC_ARTIFACT_NAME}.zip",
                        (ARTIFACT_DEBUG_PATH): "upload/${SCC_ARTIFACT_NAME}_Debug_files.zip"
                    ]
                    if (AUTOSAR_UT) {
                        archivesMap.put((ARTIFACT_PATH_UT),"upload/${SCC_ARTIFACT_NAME}_UT.zip")
                    }

                    archivesMap.each { dir, zipFile ->
                        zip dir: dir, overwrite: true, zipFile: zipFile
                    }

                    // create version json file
                    def versions =
                        PROJECT_CODES.size() > 0 ? generateVersionsWithProjectCodes() : generateVersions()

                    if (VERBOSE) {
                        echo "versions=${versions}"
                    }
                    writeJSON json:versions, file: "upload\\${SCC_ARTIFACT_NAME}.json"

                    // archive artifacts
                    archiveArtifacts artifacts: "upload/**"

                    if (VERBOSE) {
                        bat "dir upload"
                    }
                }
            }
        }
    }
}

def signFile(fileName) {

    def stashName = "signFile"
    stash name: stashName, includes: fileName

    node(KMS_LABEL) {
        defaultSteps {
            // make kms-sign-tools available
            def toolsDir = "repo_ws/${KMS_SIGN_TOOLS_DIR.replaceAll("\\\\", "/")}"
            sh "rm -rf ${toolsDir}"
            unstash "kms-sign-tools"
            dir(toolsDir) {
                // we need to convert from Windows to Unix as we copy the files from a
                // Windows machine.
                ["gen_signature.sh", "kms.sh"].each {
                    convertCRLF(it)
                    sh "chmod +x ${it}"
                }

                if (VERBOSE) {
                    sh "ls -al"
                }
            }

            // now run the signing
            dir(toolsDir) {
                def attempts = 0
                def buildModule = withoutExtension(fileName).substring((ARTIFACT_PREFIX + "_").length())

                unstash stashName

                retry (KMS_SIGN_MAX_ATTEMPTS) {
                    if (attempts > 0) {
                        sleep RETRY_SLEEP_INTERVAL
                    }
                    attempts = attempts + 1

                    // import target type to adapt different KMS sign script for HSM and others
                    bash script: "./gen_signature.sh ${fileName} ${buildModule}"
                }

                stash name: stashName, includes: fileName
            }
        }
    }

    unstash stashName
}

def withoutExtension(fileName) {
    fileName.take(fileName.lastIndexOf('.'))
}

def collectArtifacts(p=[:]) {
    //def artifactName = "${ARTIFACT_PREFIX}_${p.get("artifactName", p.get("sourceDir").toUpperCase())}"
    
    def files = p.get("files", [".hex"])
    def sourceDir = "${BUILD_OUTPUT_DIR}_${p.get("sourceDir")}"
    def targetDir = p.get("targetDir",ARTIFACT_PATH)
    def artifactName = "${ARTIFACT_PREFIX}_${APP_VARIANT}"

   if ("${p.get("sourceDir")}" != "hsm" && "${p.get("sourceDir")}" != "hsmu") {
      artifactName = "${ARTIFACT_PREFIX}_${APP_VARIANT}"
      sourceDir = "${BUILD_OUTPUT_DIR}\\Output_${ARTIFACT_PREFIX}_${APP_VARIANT}_${p.get("sourceDir").toUpperCase()}_${RELEASE_MODE}\\SoftwarePackets\\Hex_Files"
   } else {
      artifactName = "${ARTIFACT_PREFIX}"
      sourceDir = "${BUILD_OUTPUT_DIR}\\Output_${ARTIFACT_PREFIX}_${p.get("sourceDir").toUpperCase()}_${RELEASE_MODE}\\SoftwarePackets\\Hex_Files"
   }

    bat "dir ${sourceDir}"
    files.each { bat "copy /Y ${sourceDir}\\${artifactName}${it} ${targetDir}\\"}
    if ("${p.get("sourceDir")}" != "hsm" && "${p.get("sourceDir")}" != "hsmu") {
        bat "copy /Y ${sourceDir}\\${artifactName}*.out ${ARTIFACT_DEBUG_PATH}\\"
    } else {
        bat "copy /Y ${sourceDir}\\${artifactName}*.elf ${ARTIFACT_DEBUG_PATH}\\"
    }
    bat "copy /Y ${sourceDir}\\${artifactName}*.map ${ARTIFACT_DEBUG_PATH}\\"
   // bat "copy /Y ${sourceDir}\\${artifactName}*.srec ${ARTIFACT_PATH}\\"
}

def collectArtifacts_debug() {
    def outputSubdir_utf = "Output_${ARTIFACT_PREFIX}_${APP_VARIANT}_APP_debug_UTF"
    def outputSubdir_bl = "Output_${ARTIFACT_PREFIX}_${APP_VARIANT}_BL_${RELEASE_MODE}"
    def outputSubdir_bm = "Output_${ARTIFACT_PREFIX}_${APP_VARIANT}_BM_${RELEASE_MODE}"
    def outputSubdir_app = "Output_${ARTIFACT_PREFIX}_${APP_VARIANT}_APP_${RELEASE_MODE}"
    if (AUTOSAR_UTF) {
        bat """
            md ${ARTIFACT_DEBUG_PATH}\\UTF
            robocopy /E ${BUILD_OUTPUT_DIR}\\${outputSubdir_utf}\\SoftwarePackets\\UTF ${ARTIFACT_DEBUG_PATH}\\UTF\\
            if ErrorLevel 8 exit /B 1
            exit /B 0
        """
    }
    if (AUTOSAR_APP) {
        bat """
            md ${ARTIFACT_DEBUG_PATH}\\app_RamRom
            robocopy /E ${BUILD_OUTPUT_DIR}\\${outputSubdir_app}\\RamRom ${ARTIFACT_DEBUG_PATH}\\app_RamRom\\
            if ErrorLevel 8 exit /B 1
            exit /B 0
        """
    }
    if (AUTOSAR_BL) {
        bat """
            md ${ARTIFACT_DEBUG_PATH}\\bl_RamRom
            robocopy /E ${BUILD_OUTPUT_DIR}\\${outputSubdir_bl}\\RamRom ${ARTIFACT_DEBUG_PATH}\\bl_RamRom\\
            if ErrorLevel 8 exit /B 1
            exit /B 0
        """
    }
    if (AUTOSAR_BM) {
        bat """
            md ${ARTIFACT_DEBUG_PATH}\\bm_RamRom
            robocopy /E ${BUILD_OUTPUT_DIR}\\${outputSubdir_bm}\\RamRom ${ARTIFACT_DEBUG_PATH}\\bm_RamRom\\
            if ErrorLevel 8 exit /B 1
            exit /B 0
        """
    }
}

def createEmptyDirectory(dirName) {
    directoryUtils.deleteDirectory(dir: dirName)
    directoryUtils.createDir(dir: dirName)
}

def substDrive(drive,path,body) {
    // first the subst drive is deleted (left over from a previous run)
    deleteSubstituedDrive(drive)
    // then we subs the current working dir to SUBST_DRIVE
    bat "subst ${drive} ${path}"

    try {
        body()
    } finally {
        deleteSubstituedDrive(drive)
    }
}

def deleteSubstituedDrive(drive) {
    if (fileExists("${drive}\\")) {
        // print all substed drives to see which path was mapped before
        bat "subst"
        // delete the drive
        bat "subst ${drive} /D"
    }
}

void convertCRLF(filename) {
    writeFile(file: filename, text: readFile(file: filename).replaceAll( '\r\n', '\n'))
}

// older version information (used in bux2)
@NonCPS
def generateVersionsWithProjectCodes() {
    def versions = []
    PROJECT_CODES.each { projectCode ->
        [
            //"HSM": "${ARTIFACT_PREFIX}_HSM.cm",
            "BL": "${ARTIFACT_PREFIX}_${APP_VARIANT}_BL.cm",
            "APP": "${ARTIFACT_PREFIX}_${APP_VARIANT}.cm"
        ].each { moduleName, fileName ->
            versions.add([
                "Module Name": moduleName,
                "Variant": APP_VARIANT,
                "Project Code": projectCode,
                "File Name": fileName,
                "SW Version": SHORT_BUILD_ID
            ])
        }
    }
    return versions
}

// more recent version information (used in gac-idc)
@NonCPS
//20231023 add zeekr_local_cfg.bin
//|      LCFG_CX1E    |      0x03      |          16          |   zeekr_local_cfg.bin   |  A00_R1_2023.41.7|
def generateVersions() {
    def versions = []
    def types = ["HSM": "0x00", BL: "0x01", APP: "0x02" ]
    [
        "HSM": "${ARTIFACT_PREFIX}_HSM.cm",
        "BL": "${ARTIFACT_PREFIX}_${APP_VARIANT}_BL.cm",
        "APP": "${ARTIFACT_PREFIX}_${APP_VARIANT}.cm"
    ].each { moduleName, fileName ->
        versions.add([
            "Name": moduleName.equals("HSM")?"${moduleName}":"${moduleName}_${APP_VARIANT}",
            "Type": types[moduleName],
            "USR_DIAG_SCC_VARIANT": "${USR_DIAG_SCC_VARIANT}",
            "FileName": fileName,
            "Version": SHORT_BUILD_ID
        ])
    }
    return versions
}
@NonCPS
def removePostfix(String s, String postfix) {
    s.endsWith(postfix) ? s.substring(0, s.length() - postfix.length()) : s
}
