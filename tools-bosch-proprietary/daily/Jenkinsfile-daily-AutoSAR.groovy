#!/usr/bin/env groovy
// -*- coding: utf-8 -*-
import java.text.*

def board = 'gwm'
def AUTOSARDIR = "D:\\AutoSAR"
def MAIN_MANIFEST_BRANCH = params.MANIFEST_BRANCH
def WSDIR = "${AUTOSARDIR}\\${MAIN_MANIFEST_BRANCH}"
def ShortDir  = "W:"

def BRANCH_ABBR_MAP = [:]
BRANCH_ABBR_MAP["rb_my21_cs01_maindev"] = "M"
BRANCH_ABBR_MAP["rb_my21_cs01_maindev_A0_release"] = "A"
BRANCH_ABBR_MAP["rb_my21_cs01_maindev_A1_release"] = "B"
BRANCH_ABBR_MAP["rb_gwm_v35_maindev"] = "M"
BRANCH_ABBR_MAP["rb_my21_cs01_maindev_DV"] = "C"
BRANCH_ABBR_MAP["rb_gwm_v35_maindev_DV"] = "C"
BRANCH_ABBR_MAP["rb_gwm_v35_maindev_hotfix"] = "M"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev"] = "M"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_ns"] = "F"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_sop1_release"] = "N"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_ns_sop1_release"] = "G"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_fusa"] = "H"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_pv_release"] = "I"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_sop2_release"] = "N"
BRANCH_ABBR_MAP["rb_gwm_v35_pcs01_maindev_sop3_release"] = "N"

def BRANCH_ABBR = BRANCH_ABBR_MAP[MAIN_MANIFEST_BRANCH]
def TARGET_NAME_VERSION_MAP = [:]

def Calendar rightNow = Calendar.getInstance()
rightNow.setFirstDayOfWeek(Calendar.MONDAY)
rightNow.setMinimalDaysInFirstWeek(5)

def WEEK_NUMBER = rightNow.get(Calendar.WEEK_OF_YEAR).toString().padLeft(2,"0")
//def SimpleDateFormat WEEK_DF = new SimpleDateFormat("ww")
//def WEEK_NUMBER = WEEK_DF.format(rightNow.getTime())
def YEAR_4DIGITAL = rightNow.get(Calendar.YEAR).toString()
def YEAR_1DIGITAL = YEAR_4DIGITAL.substring(3)
def YEAR_2DIGITAL = YEAR_4DIGITAL.substring(2)
def MONTH = rightNow.get(Calendar.MONTH).toString()
def DAY = rightNow.get(Calendar.DAY_OF_MONTH).toString()
def SimpleDateFormat MONTH_DF = new SimpleDateFormat("yyyy-MM")
//def YEAR_MONTH = "${YEAR_4DIGITAL}-${MONTH}"
def YEAR_MONTH = MONTH_DF.format(rightNow.getTime())
//def YEAR_MONTH_DAY = "${YEAR_MONTH}-${DAY}"
def SimpleDateFormat DAY_DF = new SimpleDateFormat("yyyy-MM-dd")
def YEAR_MONTH_DAY = DAY_DF.format(rightNow.getTime())

def MAIN_VERSION_NAME = "SCC-${BRANCH_ABBR}A${YEAR_1DIGITAL}${WEEK_NUMBER}.${BUILD_NUMBER}"
def AutoSAR_Image_Name  = "${MAIN_VERSION_NAME}-${YEAR_MONTH_DAY}"


def APP_VERSION_MAJOR = "0"
def APP_VERSION_MINOR = "5"
def APP_VERSION_PATCH = "000"
def APP_VERSION_BUILD_TYPE = "a"
def APP_VERSION_VARIANT = "V71"

def BL_VERSION_MAJOR = "0"
def BL_VERSION_MINOR = "5"
def BL_VERSION_PATCH = "000"
def BL_VERSION_BUILD_TYPE = "a"
def BL_VERSION_VARIANT = "ALL"

def BM_VERSION_MAJOR = "0"
def BM_VERSION_MINOR = "5"
def BM_VERSION_PATCH = "000"
def BM_VERSION_BUILD_TYPE = "a"
def BM_VERSION_VARIANT = "BM"

def HSM_VERSION_MAJOR = "0"
def HSM_VERSION_MINOR = "5"
def HSM_VERSION_PATCH = "000"
def HSM_VERSION_BUILD_TYPE = "a"
def HSM_VERSION_VARIANT = "HSM"

def BUILDINFOFILE = ""
def APP_VARIANTS_LIST = []
def SED_TOOL = '"c:\\Program Files\\Git\\usr\\bin\\sed.exe"'
def SCC_VERSION_FILE = ""

def OUT_ARTIFACT_PATH = "out_artifacts"
def SRC_ARTIFACT_PATH_PREFIX = "autosar\\VIP_Build\\Build_GWM_IHU"
def SRC_ARTIFACT_PATH_SUFFIX = ""
def SRC_ARTIFACT_PATH = ""
def OUT_ARTIFACT_NAME_PREFIX = "GWM_IHU"
def OUT_ARTIFACT_NAME = ""
def TARGET_NAME = ""

// init app list for each stage
// when restart from individual stage
def InitAppListForStages(def applist ) {
    // reset the APP list array
    println "before app list "
    applist.clear()
    if (params.BUILD_APP_V71) {
        APP_VERSION_VARIANT = "V71"
        println "APP_VERSION_VARIANT ${APP_VERSION_VARIANT}"
        applist << APP_VERSION_VARIANT
    }
    if (params.BUILD_APP_V51EV) {
        APP_VERSION_VARIANT = "V51EV"
        println "APP_VERSION_VARIANT ${APP_VERSION_VARIANT}"
        applist << APP_VERSION_VARIANT
    }
    if (params.BUILD_APP_B01) {
        APP_VERSION_VARIANT = "B01"
        println "APP_VERSION_VARIANT ${APP_VERSION_VARIANT}"
        applist << APP_VERSION_VARIANT
    }
    println "APP list : ${applist}"
}
// add blu into app list
// when restart from individual stage
def AddBLUIntoListForStages(def applist ) {
    println "before app list "
    println "APP list : ${applist}"
    if (params.BUILD_BLU) {
        APP_VERSION_VARIANT = "FBL"
        println "BLU_VERSION_VARIANT ${APP_VERSION_VARIANT}"
        applist << APP_VERSION_VARIANT
    }
    println "APP list : ${applist}"
}
// add HSM into app list
// when restart from individual stage
def AddHSMIntoListForStages(def applist ) {
    println "before app list "
    println "APP list : ${applist}"
    if (params.BUILD_HSM) {
        APP_VERSION_VARIANT = "HSM"
        println "HSM_VERSION_VARIANT ${APP_VERSION_VARIANT}"
        applist << APP_VERSION_VARIANT
    }
    println "APP list : ${applist}"
}
pipeline {
//    agent none
//    triggers {
//        pollSCM ignorePostCommitHooks: true, scmpoll_spec: 'H 03 * * *'
//    }
    agent {
       label "AutoSAR12"
    }
    options {
        timestamps()
        timeout(time: 12, unit: 'HOURS')
        //buildDiscarder(logRotator(numToKeepStr: '100'))
        //skipStagesAfterUnstable()
        //parallelsAlwaysFailFast()
        //disableConcurrentBuilds()
    }
    stages('Build autosar') {
        stage('clean env') {
            steps {
                    bat "if not exist ${WSDIR} mkdir ${WSDIR}"
                    bat 'SUBST W: /D||echo'
                    bat "if not exist W: SUBST W: ${WSDIR}"
                    bat 'cd W: '
                    bat 'if exist W:\\out_artifacts rmdir W:\\out_artifacts /q /s'
                    bat 'mkdir W:\\out_artifacts '
            }
        }//'clean env'
        stage('FortestScripts') {
            steps {
                ws("${WSDIR}") {
                    println rightNow.toString()
                    println "${WEEK_NUMBER}"
                    println "${YEAR_4DIGITAL}"
                    println "${YEAR_1DIGITAL}"
                    println "${YEAR_2DIGITAL}"
                    println "${YEAR_MONTH}"
                    println "${YEAR_MONTH_DAY}"
                    bat " echo %date% "
                }
            }
        }//'FortestScripts'
        stage('Build ID') {
           steps {
                script {
                    BUILDINFOFILE = "./autosar/build_id/BuildVersionInfo.h"
                    if ( params.RELEASE_MODE ) {
                        if ( "${MAIN_MANIFEST_BRANCH}".contains('_sop1_release') ) {
                            APP_VERSION_BUILD_TYPE = "rc"
                            BL_VERSION_BUILD_TYPE = "rc"
                            BM_VERSION_BUILD_TYPE = "rc"
                            HSM_VERSION_BUILD_TYPE = "rc"
                        } else {
                            APP_VERSION_BUILD_TYPE = "release"
                            BL_VERSION_BUILD_TYPE = "release"
                            BM_VERSION_BUILD_TYPE = "release"
                            HSM_VERSION_BUILD_TYPE = "release"
                        }
                        AutoSAR_Image_Name = "${AutoSAR_Image_Name}_release"
                        SCC_VERSION_FILE = "qnx\\bosch-qnx\\3rdparty\\firmware\\scc_release\\version.txt"
                    } else {
                        SCC_VERSION_FILE = "qnx\\bosch-qnx\\3rdparty\\firmware\\scc\\version.txt"
                        if ( "${MAIN_MANIFEST_BRANCH}".contains('_sop1_release') ) {
                            APP_VERSION_BUILD_TYPE = "rc_debug"
                            BL_VERSION_BUILD_TYPE = "rc_debug"
                            BM_VERSION_BUILD_TYPE = "rc_debug"
                            HSM_VERSION_BUILD_TYPE = "rc_debug"
                        }
                    }
                }
                script {
                    bat " echo BUILD_TAG: ${BUILD_TAG}"
                    //bat 'cd W: '
                    bat "echo board=${board} "
                    bat " echo Version Name: ${AutoSAR_Image_Name} "
                    env.BUILD_ID = "${MAIN_VERSION_NAME}"
                    env.APP_BUILD_ID = "${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}.${BRANCH_ABBR}.${APP_VERSION_VARIANT}.${YEAR_2DIGITAL}${WEEK_NUMBER}.${BUILD_NUMBER}.${APP_VERSION_BUILD_TYPE}"
                    env.BL_BUILD_ID = "${BL_VERSION_MAJOR}.${BL_VERSION_MINOR}.${BL_VERSION_PATCH}.${BRANCH_ABBR}.${BL_VERSION_VARIANT}.${YEAR_2DIGITAL}${WEEK_NUMBER}.${BUILD_NUMBER}.${BL_VERSION_BUILD_TYPE}"
                    env.BM_BUILD_ID = "${BM_VERSION_MAJOR}.${BM_VERSION_MINOR}.${BM_VERSION_PATCH}.${BRANCH_ABBR}.${BM_VERSION_VARIANT}.${YEAR_2DIGITAL}${WEEK_NUMBER}.${BUILD_NUMBER}.${BM_VERSION_BUILD_TYPE}"
                    env.HSM_BUILD_ID = "${HSM_VERSION_MAJOR}.${HSM_VERSION_MINOR}.${HSM_VERSION_PATCH}.${BRANCH_ABBR}.${HSM_VERSION_VARIANT}.${YEAR_2DIGITAL}${WEEK_NUMBER}.${BUILD_NUMBER}.${HSM_VERSION_BUILD_TYPE}"
                    bat "echo BUILD_ID=${BUILD_ID} "
                    bat "echo APP_BUILD_ID=${APP_BUILD_ID} "
                    bat "echo BL_BUILD_ID=${BL_BUILD_ID} "
                    bat "echo BM_BUILD_ID=${BM_BUILD_ID} "
                    bat "echo HSM_BUILD_ID=${HSM_BUILD_ID} "
                    buildName "${MAIN_VERSION_NAME}"
                }
            }
        }//'Build ID'
        stage('repo sync') {
            steps {
                ws("${WSDIR}") {
                    script {
                        // if using static manifest, need tag name
                        if ( params.STATIC_MANIFEST && params.git_hi) {
                             bat "echo static manfiest true git_hi true"
                            bat "repo init --no-repo-verify -u cm_gerrit:projects/gwm/manifests -m static_manifest/static_manifest_autosar.xml -b refs/tags/${params.STATIC_MANIFEST_REVISION} -g autosar,boschtools"
                        }else if ( params.git_hi) {
                            bat "echo static manfiest false git_hi true"
                            bat "repo init --no-repo-verify -u cm_gerrit:projects/gwm/manifests -m gwm_v3.5.xml -b ${MAIN_MANIFEST_BRANCH} -g autosar,boschtools"
                        }else if (params.STATIC_MANIFEST) {
                             bat "echo static manfiest true git_hi false"
                            bat "repo init --no-repo-verify -u cm_gerrit_local:projects/GWM/manifests -m static_manifest/static_manifest_autosar.xml -b refs/tags/${params.STATIC_MANIFEST_REVISION} -g autosar,boschtools"
                        }else {
                            bat "echo static manfiest false git_hi false"
                            bat "repo init --no-repo-verify -u cm_gerrit_local:projects/GWM/manifests -m gwm_v3.5.xml -b ${MAIN_MANIFEST_BRANCH} -g autosar,boschtools"
                        }
                        
                        bat 'repo forall --ignore-missing -j 16 -c cmd.exe /c "git reset --hard --quiet || echo" '
                        bat 'repo forall -c git reset --hard'
                        bat 'repo forall -c git clean -fdx'
                        bat 'repo status'
                        bat 'repo sync -c -d -q --force-sync -j 16'
                        bat "repo manifest -ro ${AutoSAR_Image_Name}_static_manifest.xml"
                        // debug build will trigger release build
                        // using the static manifest generated by debug build
                        // so only debug build will commit the static manifest
                        if ( !params.STATIC_MANIFEST ) {
                            bat "copy /Y ${AutoSAR_Image_Name}_static_manifest.xml W:\\.repo\\manifests\\static_manifest\\static_manifest_autosar.xml"
                            bat """
                                cd /D W:\\.repo\\manifests\\
                                git status
                                git add ./
                                git commit -m "Static manifest for daily ${AutoSAR_Image_Name}"
                                git push origin HEAD:${MAIN_MANIFEST_BRANCH}
                                git tag ${AutoSAR_Image_Name}
                                git push origin ${AutoSAR_Image_Name}
                            """
                        }
                    }// script
                }
            }
        }//'repo sync'
        stage('Trigger parallel build') {
            // only trigger release build when debug build
            when { expression { return !params.RELEASE_MODE } }
            steps{
                script {
                    build(job: "AutoSAR_${MAIN_MANIFEST_BRANCH}-daily",
                    parameters: [
                        string(name: 'RECIPIENTS_SYSTEST', value: params.RECIPIENTS_SYSTEST),
                        booleanParam(name: 'STATIC_MANIFEST', value: 'true'),
                        string(name: 'STATIC_MANIFEST_REVISION', value: "${AutoSAR_Image_Name}"),
                        string(name: 'MANIFEST_BRANCH', value: params.MANIFEST_BRANCH),
                        booleanParam(name: 'BUILD_APP_V71', value: params.BUILD_APP_V71.toBoolean()),
                        booleanParam(name: 'BUILD_APP_V51EV', value: params.BUILD_APP_V51EV.toBoolean()),
                        booleanParam(name: 'BUILD_APP_B01', value: params.BUILD_APP_B01.toBoolean()),
                        booleanParam(name: 'BUILD_BLU', value: params.BUILD_BLU.toBoolean()),
                        booleanParam(name: 'BUILD_HSM', value: params.BUILD_HSM.toBoolean()),
                        string(name: 'APP_VARIANTS', value: params.APP_VARIANTS),
                        booleanParam(name: 'RELEASE_MODE', value: 'true'),
                        booleanParam(name: 'SECURITY_ENABLE', value: params.SECURITY_ENABLE.toBoolean())],
                    wait: false)
                } //script
            } //steps
        }//'Trigger parallel build'
        stage('Write Buildinfo') {
            steps {
                ws("${WSDIR}") {
                    bat """
                        echo *** BuildInfo ***
                        copy nul buildinfo.txt
                        LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\buildinfo\\gen_buildinfo.sh
                        echo | set /P dummy="BOARD_REV=${board}">> buildinfo.txt
                        type buildinfo.txt
                        LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\buildinfo\\replace_autosar_hardcode.sh ${BUILDINFOFILE}
                        ${SED_TOOL} -i "s/${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}.${BRANCH_ABBR}.${APP_VERSION_VARIANT}.*.${APP_VERSION_BUILD_TYPE}/${APP_BUILD_ID}/g" ${SCC_VERSION_FILE}
                        ${SED_TOOL} -i "s/${BL_VERSION_MAJOR}.${BL_VERSION_MINOR}.${BL_VERSION_PATCH}.${BRANCH_ABBR}.${BL_VERSION_VARIANT}.*.${BL_VERSION_BUILD_TYPE}/${BL_BUILD_ID}/g" ${SCC_VERSION_FILE}
                        ${SED_TOOL} -i "s/${HSM_VERSION_MAJOR}.${HSM_VERSION_MINOR}.${HSM_VERSION_PATCH}.${BRANCH_ABBR}.${HSM_VERSION_VARIANT}.*.${HSM_VERSION_BUILD_TYPE}/${HSM_BUILD_ID}/g" ${SCC_VERSION_FILE}
                        type ${SCC_VERSION_FILE}
                    """
                }
            }
        }//'Write Buildinfo'
        stage('build bm&bootloader&blu&hsm') {
            steps {
                //clean build each module seperately
                script {
                    ws("${ShortDir}/autosar/VIP_Build") {

                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                            bat 'cmd /c Build.bat -c bm'
                            bat 'cmd /c Build.bat -o bm -b MidB1'
                            bat 'cmd /c Build.bat -o bl -c MidB1'
                            bat 'cmd /c Build.bat -o bl -b MidB1'
                        } else {
                            bat 'cmd /c Build.bat -c bm'
                            bat 'cmd /c Build.bat -o bm '
                            bat 'cmd /c Build.bat -c bl'
                            bat 'cmd /c Build.bat -o bl'
                            TARGET_NAME_VERSION_MAP["bl"]=env.BL_BUILD_ID
                        }

                        if (params.BUILD_BLU) {
                            if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                                bat 'cmd /c Build.bat -c blu'
                                bat 'cmd /c Build.bat -o blu -b MidB1'
                            } else {
                                bat 'cmd /c Build.bat -c blu'
                                bat 'cmd /c Build.bat -o blu'
                            }
                        }
                        //if ( !"${MAIN_MANIFEST_BRANCH}".contains('release') ) {
                            if (params.BUILD_HSM) {
                                // HSM Updater
                                bat 'cmd /c Build.bat -c hsmu'
                                bat 'cmd /c Build.bat -o hsmu'
                                // HSM
                                bat 'cmd /c Build.bat -c hsm'
                                bat 'cmd /c Build.bat -o hsm'
                            }
                        //}
                        // rebuild BL
                        //bat 'cmd /c Build.bat -o bl -c MidB1'
                        //bat 'cmd /c Build.bat -o bl -b MidB1'
                    } // build bm&bl&blu
                } //script
            }//steps
        }//'build bm&bootloader&blu&hsm'
        stage('build apps') {
            steps {
                //clean build each module seperately
                script {
                    //def APP_VARIANT = ""
                    InitAppListForStages(APP_VARIANTS_LIST)
                    //SCC_VERSION_FILE = "qnx\\bosch-qnx\\3rdparty\\firmware\\scc\\version.txt"
                    for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                        ws("${WSDIR}") {
                            //APP_VARIANT = "V51EV"
                            bat "echo ${APP_VARIANT}"
                            // define version and re-write build info for each variant app
                            env.APP_BUILD_ID = "${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}.${BRANCH_ABBR}.${APP_VARIANT}.${YEAR_2DIGITAL}${WEEK_NUMBER}.${BUILD_NUMBER}.${APP_VERSION_BUILD_TYPE}"
                            bat """
                                echo *** BuildInfo ***
                                copy nul buildinfo.txt
                                LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\buildinfo\\gen_buildinfo.sh
                                echo | set /P dummy="BOARD_REV=${board}">> buildinfo.txt
                                type buildinfo.txt
                                LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\buildinfo\\replace_autosar_hardcode.sh ${BUILDINFOFILE}
                                ${SED_TOOL} -i "s/${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}.${BRANCH_ABBR}.${APP_VARIANT}.*.${APP_VERSION_BUILD_TYPE}/${APP_BUILD_ID}/g" ${SCC_VERSION_FILE}
                                type ${SCC_VERSION_FILE}
                            """
                        }
                        ws("${ShortDir}/autosar/VIP_Build") {
                            def BUILD_APP_PARAMS = ""
                            if ( params.RELEASE_MODE ) {
                                BUILD_APP_PARAMS = "-t RELEASE"
                            }
                            if ( "${MAIN_MANIFEST_BRANCH}".contains('A0') ) {
                                bat 'cmd /c Build.bat -o app -c MidB1'
                                bat 'cmd /c Build.bat -o app -b MidB1'
                            } else if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                                bat "cmd /c Build.bat -o app -c MidB1_${APP_VARIANT}"
                                bat "cmd /c Build.bat -o app -b MidB1_${APP_VARIANT}"
                            } else {
                                bat "cmd /c Build.bat -c ${APP_VARIANT}"
                                bat "cmd /c Build.bat -o app -b ${APP_VARIANT} ${BUILD_APP_PARAMS}"
                                TARGET_NAME_VERSION_MAP[APP_VARIANT]=env.APP_BUILD_ID
                            }
                        }
                    } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                } //script
            }//steps
        }//'build apps'
        stage('Hex2cm') {
            steps {
                ws("${ShortDir}/autosar/VIP_Build/Tool.GwmHeader_cfg") {
                    script {
                        InitAppListForStages(APP_VARIANTS_LIST)
                        for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                            bat "cmd /c buildGWMHeader.bat --app ${APP_VARIANT}"
                        } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                        if (params.BUILD_BLU) {
                            bat 'cmd /c buildGWMHeader.bat --blu'
                        }//if params.BUILD_BLU
                        if (params.BUILD_HSM) {
                            bat 'cmd /c buildGWMHeader.bat --hsm'
                        }//if params.BUILD_BLU
                    }//script
                }//ws
            }//steps
        }//'Hex2cm'
        stage('GenDL') {
            steps {
                ws("${ShortDir}/autosar/VIP_Build/Tool.GEN_DNL") {
                    script {
                        InitAppListForStages(APP_VARIANTS_LIST)
                        for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                            bat "cmd /c gen_dnl.bat ${APP_VARIANT}"
                        } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                    }//script
                }//ws
            }//steps
        }//'GenDL'
        stage('copy files') {
            steps {
                ws("${WSDIR}") {
                   script { // copy files
                        InitAppListForStages(APP_VARIANTS_LIST)
                        // copy apps
                            for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                                if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                                    TARGET_NAME = "MidB1_${APP_VARIANT}"
                                } else {
                                    TARGET_NAME = "${APP_VARIANT}"
                                }
                                SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_GwmIhu_${TARGET_NAME}_app"
                                OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                                bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.dnl ${OUT_ARTIFACT_PATH}\\"
                                bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.hex ${OUT_ARTIFACT_PATH}\\"
                                bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm ${OUT_ARTIFACT_PATH}\\"
                                if (params.SECURITY_ENABLE) {
                                    // stash app cm files for later KMS sign
                                    stash (
                                        includes: "${OUT_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm",
                                        name: "${OUT_ARTIFACT_NAME}.cm"
                                    )
                                }
                                if ( !"${MAIN_MANIFEST_BRANCH}".contains('DV')) {
                                    bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}_FULL.hex ${OUT_ARTIFACT_PATH}\\"
                                    bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}_FULL.bin ${OUT_ARTIFACT_PATH}\\"
                                }
                            } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                        // copy blu
                        if (params.BUILD_BLU) {
                            TARGET_NAME = "blu"
                            SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_${TARGET_NAME}"
                            TARGET_NAME = "FBL"
                            OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                            bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm ${OUT_ARTIFACT_PATH}\\"
                            if (params.SECURITY_ENABLE) {
                                // stash FBL cm files for later KMS sign
                                stash (
                                    includes: "${OUT_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm",
                                    name: "${OUT_ARTIFACT_NAME}.cm"
                                )
                            }
                        }
                        // copy bl
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                            TARGET_NAME = "MidB1_bl"
                            SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_GwmIhu_${TARGET_NAME}"
                        } else {
                            TARGET_NAME = "bl"
                            SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_${TARGET_NAME}"
                        }
                        OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                        bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.hex ${OUT_ARTIFACT_PATH}\\"
                        // copy bm
                        TARGET_NAME = "bm"
                        SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_${TARGET_NAME}"
                        OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                        bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.hex ${OUT_ARTIFACT_PATH}\\"
                        // copy hsm
                        //if ( !"${MAIN_MANIFEST_BRANCH}".contains('release') && params.BUILD_HSM ) {
                        if ( params.BUILD_HSM ) {
                            TARGET_NAME = "HSM"
                            SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_${TARGET_NAME}"
                            OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                            bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.hex ${OUT_ARTIFACT_PATH}\\"
                            bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm ${OUT_ARTIFACT_PATH}\\"
                            if (params.SECURITY_ENABLE) {
                                // stash HSM cm file for later KMS sign
                                stash (
                                    includes: "${OUT_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm",
                                    name: "${OUT_ARTIFACT_NAME}.cm"
                                )
                            }
                            TARGET_NAME = "HSMU"
                            SRC_ARTIFACT_PATH = "${SRC_ARTIFACT_PATH_PREFIX}_${TARGET_NAME}"
                            OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                            bat "copy /Y ${SRC_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.hex ${OUT_ARTIFACT_PATH}\\"
                        }
                        //if (params.SECURITY_ENABLE) {
                        //    // Stash KMS sign scripts
                        //    stash (
                        //        includes: "tools-bosch-proprietary\\kms-sign-tools\\*.sh",
                        //        name: "KMS_Sign_Scripts"
                        //    )
                        //} //if (params.SECURITY_ENABLE)
                    }//script
                }//ws
            }//steps
        }//'copy files'
        stage('KMS Sign') {
            // only do KMS online sign when security enable mode
            when { expression { return params.SECURITY_ENABLE } }
            agent {
                label "KMS_UBUNTU"
            }
            steps {
                script {
                    InitAppListForStages(APP_VARIANTS_LIST)
                    // Add KMS sign for blu
                    AddBLUIntoListForStages(APP_VARIANTS_LIST)
                    // Add KMS sign for HSM
                    AddHSMIntoListForStages(APP_VARIANTS_LIST)
                    // current dir should be jenkins remote tools-bosch-proprietary dir
                    sh 'pwd'
                    sh 'tree .'
                    //unstash "KMS_Sign_Scripts"
                    // Sign each app cm file and stash signed file
                    for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                            TARGET_NAME = "MidB1_${APP_VARIANT}"
                        } else {
                            TARGET_NAME = "${APP_VARIANT}"
                        }
                        OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                        unstash "${OUT_ARTIFACT_NAME}.cm"
                        sh "pwd"
                        sh "tree kms-sign-tools"
                        sh "tree ${OUT_ARTIFACT_PATH}"
                        // retry times to avoid KMS failed temporary
                        retry (3) {
                            if("${TARGET_NAME}".matches("HSM")){
                                sh "cd kms-sign-tools && ./gen_hsm_signature.sh ../${OUT_ARTIFACT_PATH}/${OUT_ARTIFACT_NAME}.cm && cd .."
                            } else {
                                sh "cd kms-sign-tools && ./gen_signature.sh ../${OUT_ARTIFACT_PATH}/${OUT_ARTIFACT_NAME}.cm && cd .."
                            }
                            sleep 10
                        }
                        stash (
                            includes: "${OUT_ARTIFACT_PATH}/${OUT_ARTIFACT_NAME}.cm",
                            name: "${OUT_ARTIFACT_NAME}_signed.cm"
                        )
                    } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                } //script
            } //steps
        }//'KMS Sign'
        stage('Replace signed files') {
            // only do KMS online sign when security enable mode
            when { expression { return params.SECURITY_ENABLE } }
            steps {
                //ws("${WSDIR}") {
                    bat "dir"
                    script {
                        InitAppListForStages(APP_VARIANTS_LIST)
                        // Add KMS sign for blu
                        AddBLUIntoListForStages(APP_VARIANTS_LIST)
                        // Add KMS sign for HSM
                        AddHSMIntoListForStages(APP_VARIANTS_LIST)
                        for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                            if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                                TARGET_NAME = "MidB1_${APP_VARIANT}"
                            } else {
                                TARGET_NAME = "${APP_VARIANT}"
                            }
                            OUT_ARTIFACT_NAME = "${OUT_ARTIFACT_NAME_PREFIX}_${TARGET_NAME}"
                            unstash "${OUT_ARTIFACT_NAME}_signed.cm"
                            // unstash file and current dir should be jenkins remote tools-bosch-proprietary dir
                            // backup unsigned cm files
                            bat "copy /Y ${WSDIR}\\${OUT_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm ${WSDIR}\\${OUT_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}_unsigned.cm"
                            // replace cm files with the signed
                            bat "copy /Y ${OUT_ARTIFACT_PATH}\\${OUT_ARTIFACT_NAME}.cm ${WSDIR}\\${OUT_ARTIFACT_PATH}\\"
                        } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                    } //script
                //} // ws("${WSDIR}")
            } //steps
        }//'Replace signed files'
        stage('Deploy') {
            steps {
                ws("${WSDIR}") {
                    script {
                        bat " echo ${YEAR_MONTH_DAY} "
                        bat " 7z a ${AutoSAR_Image_Name}.zip ${OUT_ARTIFACT_PATH} "
                        def SCC_FIRMWARE_DIR = "scc"
                        if ( params.RELEASE_MODE ) {
                            SCC_FIRMWARE_DIR = "scc_release"
                        }
                        if ( !"${MAIN_MANIFEST_BRANCH}".contains('DV') ) {
                            ws("${WSDIR}\\qnx\\bosch-qnx\\3rdparty\\firmware") {
                                bat """
                                    copy /Y ${WSDIR}\\out_artifacts\\* ${SCC_FIRMWARE_DIR}\\
                                    copy /Y ${WSDIR}\\buildinfo.txt ${SCC_FIRMWARE_DIR}\\
                                    git status
                                    git add ${SCC_FIRMWARE_DIR}
                                    git commit -m "${AutoSAR_Image_Name}.zip update on ${YEAR_MONTH_DAY}" ${SCC_FIRMWARE_DIR}
                                    git pull qnx ${MAIN_MANIFEST_BRANCH}
                                    git push qnx HEAD:${MAIN_MANIFEST_BRANCH}
                                """
                            }
                        }
                    }//script
                    script { // upload
                        def ARTIFACTS_REL_PATH = "${MAIN_MANIFEST_BRANCH}/${YEAR_MONTH}/${YEAR_MONTH_DAY}"
                        // retry 3 times for upload to artifactory/ftp in case temp failure
                        retry(3) {
                            bat " echo ${ARTIFACTS_REL_PATH} "
                            // Need Strawberryperl in window
                            bat "perl tools-bosch-proprietary\\artifactory\\deploy_file.pl -i ${AutoSAR_Image_Name}.zip -r gwm-ihu-v35 -c daily/${ARTIFACTS_REL_PATH}/"
                            bat "if not exist ${AutoSAR_Image_Name}_static_manifest.xml repo manifest -ro ${AutoSAR_Image_Name}_static_manifest.xml"
                            bat "perl tools-bosch-proprietary\\artifactory\\deploy_file.pl -i ${AutoSAR_Image_Name}_static_manifest.xml -r gwm-ihu-v35 -c daily/${ARTIFACTS_REL_PATH}/"
                            // Upload to ftp/sftp, using WinSCP.com
                            // Upload to local ftp 12106
                            bat "tools-bosch-proprietary\\daily\\deploy_autosar.cmd  ftp://ftppublic:ftppublic@szhpc12106.sgh.apac.bosch.com ${WSDIR}  /GWM/dailyrelease/${ARTIFACTS_REL_PATH}/ ${AutoSAR_Image_Name}.zip "
                            // Upload to SFTP owned by Autolink
                            bat "tools-bosch-proprietary\\daily\\deploy_autosar_socks5_proxy.cmd sftp://gwmBosch:wse%%40dx@180.169.233.183  ${WSDIR}  AutoLink-Bosch/Bosch_release/Daily/${ARTIFACTS_REL_PATH}/ ${AutoSAR_Image_Name}.zip "
                            // Upload to SFTP for Autolink
                            //bat "tools-bosch-proprietary\\daily\\deploy_autosar.cmd  sftp://gwmal:gwmirg@sftp-intern.fe.internet.bosch.com ${WSDIR}  Daily/${ARTIFACTS_REL_PATH}}/ ${AutoSAR_Image_Name}.zip "
                            // Upload to SFTP for ThunderSoft
                            bat "tools-bosch-proprietary\\daily\\deploy_autosar.cmd  sftp://gwmts:gVmXxTs_JJPq76@sftp-intern.fe.internet.bosch.com ${WSDIR}  Daily/${ARTIFACTS_REL_PATH}/ ${AutoSAR_Image_Name}.zip "
                            // temp mount szhvm067 to Z:\\
                            //bat "copy Autosar_${YEAR_MONTH_DAY}_${BUILD_TAG}.tgz Z:\\GWM\\GWM_IHU_V3.5\\8155_image\\boschmaindev\\autosar"

                        }
                    }//script
                }//ws
            }//steps
        }//'Deploy'
        stage('Commit shared lib') {
            // only commit SDK lib when release build
            when { expression { return params.RELEASE_MODE } }
            steps {
                script {
                // only do release buid and generate lib sdk in maindev branch
                    if ( !"${MAIN_MANIFEST_BRANCH}".contains('A0') ) {
                        def LIB_BRANCH_NAME = "rb_gwm_my21_cs01_autolink_maindev"
                        if ( "${MAIN_MANIFEST_BRANCH}".contains('A1_release') ) {
                            LIB_BRANCH_NAME = "${LIB_BRANCH_NAME}_A1_release"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}".contains('rb_my21_cs01_maindev_DV') ) {
                            LIB_BRANCH_NAME = "rb_my21_cs01_maindev_DV"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_autolink_maindev"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_maindev_DV" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_autolink_maindev_DV"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_ns" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_ns"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_sop1_release" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_sop1_release"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_ns_sop1_release" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_ns_sop1_release"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_fusa" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_fusa"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_pv_release" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_pv_release"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_sop2_release" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_sop2_release"
                        }
                        if ( "${MAIN_MANIFEST_BRANCH}" == "rb_gwm_v35_pcs01_maindev_sop3_release" ) {
                            LIB_BRANCH_NAME = "rb_gwm_v35_pcs01_autolink_maindev_sop3_release"
                        }
                        //def APP_VARIANT = ""
                        InitAppListForStages(APP_VARIANTS_LIST)
                        LIB_PATH="${WSDIR}\\autosar\\VIP_Target_Bosch\\lib\\platform_lib"
                        for ( APP_VARIANT in APP_VARIANTS_LIST ) {
                            ws("${ShortDir}/autosar/VIP_Build") {
                                if ( params.RELEASE_MODE && params.RELEASE_USE) {
                                    bat "cmd /c Build.bat -o app -b ${APP_VARIANT} -l use"
                                    bat "if exist ${LIB_PATH}\\${APP_VARIANT}\\temp rmdir ${LIB_PATH}\\${APP_VARIANT}\\temp /q /s"
                                }
                            }
                        } // for ( APP_VARIANT in APP_VARIANTS_LIST )
                        ws("${LIB_PATH}") {
                         if ( params.RELEASE_MODE && params.RELEASE_USE) {
                            bat """
                                git status
                                git add ./
                                git commit -m "Update shared lib on build ${MAIN_VERSION_NAME}"
                                git pull autosar ${LIB_BRANCH_NAME}
                                git push autosar HEAD:${LIB_BRANCH_NAME}
                            """
                           }
                        }
                    }//if ( !"${MAIN_MANIFEST_BRANCH}".contains('A0') )
                } //script
            } //steps
        }//'Commit shared lib'
        stage('Unit test') {
            // currently only do unit test for fusa branch
            when { expression { "${MAIN_MANIFEST_BRANCH}".matches('^rb_gwm_v35_.*fusa.*') ||
                                "${MAIN_MANIFEST_BRANCH}".matches('rb_gwm_v35_pcs01_maindev')
                }
            }
            steps {
                ws("${ShortDir}\\autosar\\VIP_Build") {
                    script {
                        // clean before build
                        bat 'if exist Build_GWM_IHU_unittests rmdir Build_GWM_IHU_unittests /q /s'
                        bat 'Build.bat -u True'
                        zip (
                            dir: 'Build_GWM_IHU_unittests\\CodeCoverageOutput',
                            glob: '',
                            zipFile: "Build_GWM_IHU_unittests\\CodeCoverage_unittest_${AutoSAR_Image_Name}.zip"
                        )
                        def ARTIFACTS_REL_PATH = "${MAIN_MANIFEST_BRANCH}/${YEAR_MONTH}/${YEAR_MONTH_DAY}"
                        retry (3) {
                            bat "perl ${WSDIR}\\tools-bosch-proprietary\\artifactory\\deploy_file.pl -i Build_GWM_IHU_unittests\\CodeCoverage_unittest_${AutoSAR_Image_Name}.zip -r gwm-ihu-v35 -c daily/${ARTIFACTS_REL_PATH}/"
                            bat "${WSDIR}\\tools-bosch-proprietary\\daily\\deploy_autosar.cmd  ftp://ftppublic:ftppublic@szhpc12106.sgh.apac.bosch.com ${ShortDir}\\autosar\\VIP_Build  /GWM/dailyrelease/${ARTIFACTS_REL_PATH}/ Build_GWM_IHU_unittests\\CodeCoverage_unittest_${AutoSAR_Image_Name}.zip "
                        }
                    } //script
                } // ws("${ShortDir}/autosar/VIP_Build")
            } //steps
        }//'Unit test'
    }
    post {
        /*success {
            node('master') {
                unstash "RELEASENOTE"
                emailext(
                    from: 'GIT_AUTO.CM_ADMIN@cn.bosch.com', to: env.RECIPIENTS_SYSTEST, replyTo: '',
                    subject: "[Daily Build] ${RC_BUILD_ID}",
                    body: currentBuild.currentResult+'\n'+BUILD_URL+'\n'+'${FILE,path="output/RELEASENOTE.txt"}'
                )
            }
            script {
                try {
                    timeout(time: 5, unit: 'MINUTES') {
                        node('HI && testlab && windows') {
                            script {
                                unstash "MULTI_DOMAIN_BUILD_ID"
                                varMap.each { entry ->
                                    if ( entry.value[2] > '0' ) {
                                        bat "echo ${entry.value[3]}${entry.value[4]} >> output\\DOMAIN_BUILD_ID.txt"
                                    }
                                }
                            }
                            bat "type output\\DOMAIN_BUILD_ID.txt"
                        }
                    }
                } catch (e) {
                    echo 'Time out on TestLab slave notification. Node down?'
                }
            }
        }
        always {
            node('master') {
                script {
                    println ("${varMapStructure}")
                    varMap.each { entry ->
                        println ("ID ${entry.key}:\t${entry.value}")
                    }
                }
                echo 'Completed.'
            }
        }*/
        always {
            node('master') {
                script {
                    emailext(
                        from: 'GIT_AUTO.CM_ADMIN@cn.bosch.com', to: env.RECIPIENTS_SYSTEST, replyTo: '',
                        subject: "[JENKINS][${currentBuild.currentResult}] [AutoSAR Daily Build] ${BUILD_TAG}",
                        body: currentBuild.currentResult+'\n'+BUILD_URL+'\n'
                    )
                }
                echo 'Completed.'
            }
        }
    }
}
