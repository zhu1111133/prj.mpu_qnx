#!/usr/bin/env groovy
// -*- coding: utf-8 -*-

//####################################################################################################
//
//                    Jenkinsfile-daily.groovy
//
//  Created by Christian Harms (christian.harms@de.bosch.com)
//  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
//
//  required parameters to be defined in job:
//    AUTOSAR_TARGET_OPTIONS - other options passed to Autosar build
//    AUTOSAR_BM - Include build of Bootmanager/Bootloader
//    CLEAN_WS_PATHS - multi line list of paths to delete before build
//    CLEANWS - clean workspace
//    RECIPIENTS - comma separated list of email addresses
//    MULTI_CONFIGURATIONS - multi line definition of "<id>,<branch>,<subdir>,<manifest_file>,<device>,<android_variant>,<qnx_variant>,<secure_boot>,<soc_list>,<stoponerror>,<coverity>"
//    AUTOSAR_CONFIGURATIONS - multi line definition of "<id>,<branch>,<subdir>,<manifest_file>,<board>,<stoponerror>,<coverity>"
//    HVT - (BOOL) enable/disable Hardware Verification Test stage
//    HVT_CONFIGURATIONS - multi line definition of "<multi_id>,<autosar_id>,<target>,<stoponerror>"
//
//####################################################################################################

(main_id,main_manifest_branch,main_subdir,main_manifest_file,main_device,main_android_variant,main_qnx_variant,main_secure_boot,main_soc_list,main_stoponerror,main_coverity) = env.MULTI_CONFIGURATIONS.tokenize('\n').first().tokenize(',')

def varBuild = [:]
def varHVT = [:]
varMap = [:]
String varMapStructure = "ID \t:\t[Exec, Stop, Deploy, 'DOMAIN_BUILD_ID=', DOMAIN_BUILD_ID]"

def AutosarBuildStage(def id, def branch, def subdir, def manifest_file, def board, def stoponerror) {
    stage("${id} Autosar build stage") {
        //node ("WINDOWS_BUILD && swarm && "+"${malsin_manifest_branch}") {
        node ("WINDOWS_BUILD ") {
            def SUBJECT = "AUTOSAR"
            def TARGET_DOMAIN = "${SUBJECT}-${board}"
            def DOMAIN_BUILD_ID = VersionNumber([
                versionNumberString: "${TARGET_DOMAIN}-${BUILD_ID}" ]);
            def libname = 'platform_lib'
            def WSDIR = "D:/AutoSAR/daily_${main_manifest_branch}/${board}"
            def ShortDir  = "W:"
            withEnv(["DOMAIN_BUILD_ID=${DOMAIN_BUILD_ID}"]) {
                try {
                    varMap[(id)][2] = '-1'
                    varMap[(id)][3] = "DOMAIN_BUILD_ID="
                    varMap[(id)][4] = "${DOMAIN_BUILD_ID}"
                    ws("${WSDIR}") {
                        normalize_workspace("${manifest_file}", 'autosar,boschtools')
                        bat 'SUBST W: /D||echo'
                        bat "SUBST W: ${WSDIR}"
                        bat "repo manifest -ro %DOMAIN_BUILD_ID%_static_manifest.xml"
                        bat """
                            echo *** BuildInfo ***
                            copy nul buildinfo.txt
                            LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\buildinfo\\gen_buildinfo.sh
                            echo | set /P dummy="BOARD_REV=${board}">> buildinfo.txt
                            type buildinfo.txt
                            set BUILDINFOFILE=autosar/VIP_Target_Bosch/src/platform_src/CustomerDiagnostics/SWC.VendorDiagnostics/src/BuildInfo.h
                            LINUX\\android\\vendor\\bosch\\tools-bosch-shared\\buildinfo\\replace_autosar_hardcode.sh %BUILDINFOFILE%
                        """
                    }
                    ws("${ShortDir}/autosar/VIP_Build") {
                        bat "cmd /c build.bat --unittest"
                        if (params.AUTOSAR_BM) {
                            bat "cmd /c build.bat -o bm -t RELEASE"
                            bat "cmd /c build.bat -o bl -t RELEASE"
                        }
                        bat "cmd /c build.bat -o hsm -t RELEASE"
                        bat "cmd /c build.bat --board ${board} -t RELEASE ${AUTOSAR_TARGET_OPTIONS}"
                        bat "cmd /c build.bat --ramrom ${board}"
                        junit allowEmptyResults: true, testResults: 'Build_unittests/test/*.xml'  //VIP unit test
                        publishHTML([allowMissing: true, alwaysLinkToLastBuild: true, keepAll: true, reportDir: 'Build_unittests/CodeCoverageOutput', reportFiles: 'index.html', reportName: "VIP Unit Test Coverage Report ${board}", reportTitles: "${main_manifest_branch} ${board}"])
                    }
                    ws("${WSDIR}") {
                        bat "tools-bosch-proprietary\\ci\\autosar\\gen_dnl_ppln.bat"
                        stash name: "EXPORT-${board}" , includes: "buildinfo.txt,${DOMAIN_BUILD_ID}_static_manifest.xml,output\\export\\${board}\\**\\*"
                        varMap[(id)][2] = '1'
                    }
                }
                catch (exc) {
                    handle_exception(exc, id, "FAILED=")
                }
            }
        }
        if ( varMap[(id)][2] == '1' ) {
            node ("UBUNTU_MISC && !swarm") {
                try {
                    lock("${BUILD_ID}") {
                        normalize_workspace(main_manifest_file, 'boschtools')
                        unstash  "EXPORT-${board}"
                        sh """#!/usr/bin/env bash
                            set -eux
                            tools-bosch-proprietary/ci/autosar/deploy_to_artifactory_ppln.sh
                            rm -R buildinfo.txt ${varMap[(id)][4]}_static_manifest.xml output/export/${board}
                        """
                    }
                }
                catch (exc) {
                    handle_exception(exc, id, "FAILED=")
                }
            }
        }
    } // stage Autosar deploy stage
}

def MultiStage(def id, def branch, def subdir, def manifest_file, def device, def android_variant, def qnx_variant, def secure_boot, def soc_list, def stoponerror) {
    stage("${id} android + qnx build stage") {
        //node ("UBUNTU_BUILD && swarm && "+"${main_manifest_branch}") {
        node ("UBUNTU_BUILD ") {
            def SUBJECT = "MULTI"
            def TARGET_DOMAIN = "${SUBJECT}-${device}-ANDROID_${android_variant}-QNX_${qnx_variant}-SECBOOT_${secure_boot}-${soc_list}".toUpperCase()
            def DOMAIN_BUILD_ID = VersionNumber([
                versionNumberString: "${TARGET_DOMAIN}-${BUILD_ID}" ]);
            def WSDIR = "/home/cmg1szh/workspace/daily_${main_manifest_branch}"
            withEnv(["DOMAIN_BUILD_ID=${DOMAIN_BUILD_ID}"]) {
                try {
                    varMap[(id)][2] = '-1'
                    varMap[(id)][3] = "DOMAIN_BUILD_ID="
                    varMap[(id)][4] = "${DOMAIN_BUILD_ID}"
                    ws("${WSDIR}/${subdir}") {
                        normalize_workspace("${manifest_file}", 'android,qnx,boschtools')
                        sh """#!/usr/bin/env bash
                            set -eux
                            unset WORKSPACE
                            unset BUILD_NUMBER
                            export GM_P_TARGET_PRODUCT=${device}
                            export GM_P_TARGET_BUILD_VARIANT=${android_variant}
                            export GM_P_QNX_TARGET_BUILD_VARIANT=${qnx_variant}
                            export SECURE_BOOT=${secure_boot}
                            export SOC_LIST=${soc_list}
                            repo manifest -ro ${DOMAIN_BUILD_ID}_static_manifest.xml
                            source ./tools-bosch-proprietary/ci/multi/enable_ccache.sh
                            ./build_all_plusqnx.sh -m new -o all -v userdebug -p 8155
                            echo "GENERATE_NOTICE-FILES: Generating notice files"
                            ./ci notice-files
                            echo "GENERATE_WARNING-REPORT: Generating warning report"
                            ./ci -ki warning-report workspacedir:=${WSDIR}/${subdir} manifest_file:=${manifest_file} domain_build_id:=${DOMAIN_BUILD_ID} build_log:=logs/build_*.log
                        """
                        stash name: "BUILDINFO-${device}", includes: "buildinfo.txt"
                    }
                    node ("UBUNTU_MISC && !swarm") {
                        lock("${WSDIR}/${subdir}") {
                            ws("${WSDIR}/${subdir}") {
                                normalize_workspace("${manifest_file}", 'all')
                                unstash "BUILDINFO-${device}"
                                sh """#!/usr/bin/env bash
                                    set -eux
                                    unset WORKSPACE
                                    unset BUILD_NUMBER
                                    set -x
                                    echo "GENERATE_SWBOM: Generating and collecting SW BOM"
                                    ./ci sw-bom
                                    echo "GENERATE_RELEASEINFO: Generating release info"
                                    cd ./releaseinfo
                                    ./scripts/collectinfo.sh ../buildinfo.txt
                                    make all domain_build_id:=${DOMAIN_BUILD_ID}
                                """
                                stash name: "SWBOM-${device}", includes: "tools-bosch-proprietary/generate-sw-bom/out/sw-bom.csv"
                                stash name: "RELEASENOTES-${device}", includes: "releaseinfo/out/pdf/${DOMAIN_BUILD_ID}-releasenotes.pdf"
                            }
                        }
                    }
                    ws("${WSDIR}/${subdir}") {
                        lock("${BUILD_ID}") {
                            unstash  "SWBOM-${device}"
                            unstash  "RELEASENOTES-${device}"
                            sh """#!/usr/bin/env bash
                                set -eux
                                export BUILD_UFS="true"
                                ./tools-bosch-proprietary/ci/multi/deploy_to_artifactory_ppln.sh
                            """
                            varMap[(id)][2] = '1'
                            if ( "${id}" == "${main_id}") {
                                stash name: "RELEASENOTE", includes: "output/RELEASENOTE.txt"
                                stash name: "MULTI_DOMAIN_BUILD_ID", includes: "output/DOMAIN_BUILD_ID.txt"
                            }
                        }
                    }
                }
                catch (exc) {
                    handle_exception(exc, id, "FAILED=")
                }
            }
        }
    }
}

def HVTStage(def Target, def M_id, def A_id) {
    stage("HVT ${Target} ${M_id}:${A_id}") {
        node ("WINDOWS_HVT_${Target}") {
            try {
                retry(3) {
                    bat """
                        python -u C:/BAT/bat/GM_VCU/TestRunner_Hourly.py gmvcu-shadow-repos/bosch/deployment/%BUILD_ID% ${varMap[(A_id)][4]} ${varMap[(M_id)][4]}
                    """
                }
            }
            catch (exc) {
                handle_exception(exc, "${Target}:${M_id}:${A_id}", "FAILED=HVT")
            }
        }
    } // stage HVTStage
}

pipeline {
    triggers {
        pollSCM ignorePostCommitHooks: true, scmpoll_spec: '15 17 * * *'
    }
    agent none
    environment {
        BUILD_VTS="false"
        BUILD_RTS="false"
        BUILD_UFS="false"
        WSDIR = "/home/cmg1szh/workspace/daily_${main_manifest_branch}"
    }
    options {
        timestamps()
        timeout(time: 12, unit: 'HOURS')
        buildDiscarder(logRotator(numToKeepStr: '100'))
        skipStagesAfterUnstable()
        parallelsAlwaysFailFast()
        disableConcurrentBuilds()
    }
    stages {
        stage('Determine build_id') {
            agent {
                label "UBUNTU_MISC && !swarm"
            }
            environment {
                MANIFESTS_REVISION = "${main_manifest_branch}"
            }
            steps {
                checkout changelog: true, poll: false, scm: [$class: 'GitSCM', branches: [[name: '*/' + "${main_manifest_branch}"]], doGenerateSubmoduleConfigurations: false, extensions: [[$class: 'RelativeTargetDirectory', relativeTargetDir: 'manifests']], submoduleCfg: [], userRemoteConfigs: [[url: 'cm_gerrit_local:projects/GWM/manifests']]]
                lock("${WSDIR}/boschtools") {
                    ws("${WSDIR}/boschtools") {
                        println "First line in MULTI_CONFIGURATIONS is considered as MAIN version"
                        normalize_workspace(main_manifest_file, 'boschtools')
                        sh """#!/usr/bin/env bash
                            set -eux
                            python3 built-in_quality/build_id/build_id.py check_not_tagged ${main_manifest_branch}
                            python3 built-in_quality/build_id/build_id.py env_next ${main_manifest_branch}
                        """
                        load 'build_id.groovy'
                        buildName "${BUILD_ID}"
                        script {
                            env.RC_BUILD_ID = env.BUILD_ID
                        }
                    }
                }
            }
        }
        stage('build all domains') {
            parallel {
                //stage('trigger CI_BIaaS/AutoExec') {
                //    steps {
                //       build job: 'CI_BIaas/AutoExec', quietPeriod: 10, wait: false
                //    }
                //}
                stage('All domain builds') {
                    steps {
                        script {
                            def configurations = env.AUTOSAR_CONFIGURATIONS.readLines()
                            for (config in configurations) {
                                def (id,branch,subdir,manifest_file,board,stoponerror,coverity) = config.tokenize(',')
                                varBuild[(id)] = {AutosarBuildStage(id,main_manifest_branch,subdir,manifest_file,board,stoponerror)}
                                varMap[(id)] = ['true', stoponerror]
                            }
                            configurations = env.MULTI_CONFIGURATIONS.readLines()
                            for (config in configurations) {
                                def (id,branch,subdir,manifest_file,device,android_variant,qnx_variant,secure_boot,soc_list,stoponerror,coverity) = config.tokenize(',')
                                varBuild[(id)] = {MultiStage(id,main_manifest_branch,subdir,manifest_file,device,android_variant,qnx_variant,secure_boot,soc_list,stoponerror)}
                                varMap[(id)] = ['true', stoponerror]
                            }
                            parallel varBuild
                        }
                    }
                } // stage('multi')

            }
        } // stage('build all domains')
        stage('HVT') {
            when {
                beforeAgent true
                anyOf {
                    environment name: 'HVT', value: 'true';
                }
            }
            steps {
                script {
                    def configurations = env.HVT_CONFIGURATIONS.readLines()
                    for (config in configurations) {
                        def (M_id,A_id,Target,stoponerror) = config.tokenize(',')
                        if ( varMap.get(A_id) && varMap.get(M_id) ) {
                            varMap["${Target}:${M_id}:${A_id}"] = ['true', stoponerror]
                            varMap["${Target}:${M_id}:${A_id}"][4] = "${varMap[(A_id)][4]}:${varMap[(M_id)][4]}"
                            if ( varMap[(A_id)][2].toBoolean() && varMap[(M_id)][2].toBoolean() ) {
                                varHVT["${Target}:${M_id}:${A_id}"] = {HVTStage(Target, M_id, A_id)}
                            } else {
                                varMap["${Target}:${M_id}:${A_id}"][0] = 'false'
                                println "Broken target build, HVT skipped: \n\t"+M_id+"\n or\t"+A_id
                            }
                        } else {
                            println "Test target does not exist: \n\t"+M_id+"\n or\t"+A_id
                        }
                    }
                    parallel varHVT
                }
            }
        }
        stage('Apply Tag') {
            agent {
                label "UBUNTU_MISC && !swarm"
            }
            steps {
                lock("${WSDIR}/boschtools") {
                    ws("${WSDIR}/boschtools") {
                        normalize_workspace(main_manifest_file, 'boschtools')
                        sh """#!/usr/bin/env bash
                            set -eux
                            python3 built-in_quality/build_id/build_id.py tag_manifests ${main_manifest_branch}
                            # sleep to wait for Gerrit master to clone replication (until better solution is available)
                            sleep 30
                        """
                    }
                }
            }
        }
        stage('Create & Deliver Changelog') {
            agent {
                //label "UBUNTU_BUILD && swarm && "+"${main_manifest_branch}"
                label "UBUNTU_BUILD "
            }
            steps {
                ws("${WSDIR}/boschtools") {
                    cleanWs()
                    normalize_workspace(main_manifest_file, 'boschtools')
                    sh """#!/usr/bin/env bash
                        set -eux
                        ##python3 built-in_quality/changelog/parse_changelog.py --manifestsdir .repo/manifests --to_tag ${BUILD_ID} --manifests static_manifest/static_manifest.xml --format html
                        ##perl tools-bosch-proprietary/artifactory/deploy_file.pl \
                        ##-r "gwm-ihu-v35" -c "daily/${main_manifest_branch}/${BUILD_ID}/changelogs" -i '.repo/manifests/changelogs/*.html' \
                        ##-force
                    """
                }
            }
        }
        stage('Trigger Coverity') {
            steps {
                // Trigger Coverity daily job (only when presented and activated)
                // build job: "daily-${main_manifest_branch}-coverity",
		script {
		if ( "${main_coverity}" == "true" ) {
                build job: "Android-QNX-${main_manifest_branch}-coverity",
                    parameters: [
                        string(name:'AUTOSAR_CONFIGURATIONS', value: env.AUTOSAR_CONFIGURATIONS),
                        string(name:'MULTI_CONFIGURATIONS', value: env.MULTI_CONFIGURATIONS),
                        string(name:'BUILD_ID', value: env.BUILD_ID),
                        booleanParam(name: 'AUTOSAR_BM', value: env.AUTOSAR_BM.toBoolean()),
                        booleanParam(name: 'CLEANWS', value: 'false'),
                        string(name:'CLEAN_WS_PATHS', value: 'coverity'),
                    ],
                    wait: false
		}
		}
            }
        }
        stage('Finalize') {
            agent {
                //label "UBUNTU_BUILD && swarm && "+"${main_manifest_branch}"
                label "UBUNTU_BUILD "
            }
            //environment {
                //PASSWD = credentials('cmg1szh')
            //}
            steps {
                ws("${WSDIR}/boschtools") {
                    cleanWs()
                    normalize_workspace(main_manifest_file, 'boschtools')
                    //script {
                        //sh '''#!/usr/bin/env bash
                            //##COMP=bosch/deployment
                            //##perl tools-bosch-proprietary/artifactory/move_copy_artifact.pl -move -r gmvcu-shadow -t gmvcu -c ${COMP}/${RC_BUILD_ID} -d ${COMP}/${RC_BUILD_ID}
                            //##perl tools-bosch-proprietary/artifactory/artifact_properties.pl -d -r gmvcu -c ${COMP}/${RC_BUILD_ID} -set retention.RetC=3
                        //##'''
                        //if ( varMap["QNX-PRODDIAG"][2] == '1' ) {
                            //sh '''#!/usr/bin/env bash
                                //##COMP=bosch/proddiag
                                //##perl tools-bosch-proprietary/artifactory/move_copy_artifact.pl -move -r gmvcu-shadow -t gmvcu -c ${COMP}/${RC_BUILD_ID} -d ${COMP}/${RC_BUILD_ID}
                                //##perl tools-bosch-proprietary/artifactory/artifact_properties.pl -d -r gmvcu -c ${COMP}/${RC_BUILD_ID} -set retention.RetC=3
                            //'''
                        //}
                    //}
                }
                ws("${WSDIR}/boschtools/tools-bosch-proprietary/ci/rqm_rtc") {
                   // unstash "MULTI_DOMAIN_BUILD_ID"
                   // sh '''#!/usr/bin/env bash
                   //     . ./output/DOMAIN_BUILD_ID.txt
                   //     . ./add_version_to_rtc_and_rqm.sh
                   // '''
                }
            }
        } // stage('Finalize')
        //stage('Trigger RTC Harverter') {
            //steps {
                //build job: "daily-RTC-Harvester",
                //    parameters: [
                //        string(name:'MULTI_CONFIGURATION', value: env.MULTI_CONFIGURATIONS.tokenize('\n').first()),
                //    ],
                //    wait: false
            //}
        //} // stage('Trigger RTC Harverter')
    }
    post {
        success {
            node('master') {
                //unstash "RELEASENOTE"
                emailext(
                    from: 'git_auto.cm_admin@cn.bosch.com', to: env.RECIPIENTS_SYSTEST, replyTo: '',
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
        }
        fixed {
            node('master') {
                mail to: env.RECIPIENTS,
                from: 'git_auto.cm_admin@cn.bosch.com',
                subject: env.JOB_NAME,
                body: currentBuild.currentResult+'\n'+BUILD_URL
                //office365ConnectorSend (
                //    webhookUrl: "https://outlook.office.com/webhook/ace2157a-ad48-4ea2-ac02-357e524b76fc@0ae51e19-07c8-4e4b-bb6d-648ee58410f4/JenkinsCI/a9afbbcdd9fa4276bc3520fa880e4ab4/13bd54ad-bab9-49a4-b9ca-67a0e0b4e278",
                //    status: currentBuild.currentResult,
                //    color: '00ff00',
                //    message: "${JOB_NAME} - ${BUILD_DISPLAY_NAME}<br>Pipeline duration: ${currentBuild.durationString.minus(' and counting')}"
                //)
            }
        }
        regression {
            node('master') {
                mail to: env.RECIPIENTS,
                from: 'git_auto.cm_admin@cn.bosch.com',
                subject: env.JOB_NAME,
                body: currentBuild.currentResult+'\n'+BUILD_URL
                //office365ConnectorSend (
                //    webhookUrl: "https://outlook.office.com/webhook/ace2157a-ad48-4ea2-ac02-357e524b76fc@0ae51e19-07c8-4e4b-bb6d-648ee58410f4/JenkinsCI/a9afbbcdd9fa4276bc3520fa880e4ab4/13bd54ad-bab9-49a4-b9ca-67a0e0b4e278",
                //    status: currentBuild.currentResult,
                //    color: 'ff0000',
                //    message: "${JOB_NAME} - ${BUILD_DISPLAY_NAME}<br>Pipeline duration: ${currentBuild.durationString.minus(' and counting')}"
                //)
            }
        }
    }
}

def handle_exception (def EXC, def DOMAIN, def MESSAGE) {
    echo EXC.getMessage()
    varMap[(DOMAIN)][3] = MESSAGE
    if ( ! varMap[(DOMAIN)][1].toBoolean()) {
        varMap[(DOMAIN)][2] =  '0'
    }
    else {
        varMap[(DOMAIN)][2] =  '-1'
        currentBuild.result = 'FAILURE'
        error "Failed in ${DOMAIN}"
    }
}

def normalize_workspace(def manifest_file, def group) {
    retry(10) {
        if (env.NODE_LABELS.contains('WINDOWS_BUILD')) {
            if (params.CLEANWS) {
                cleanWs()
                bat "if exist C:\\DVCFG_Cache rmdir C:\\DVCFG_Cache /q /s"
            }
            bat "repo init --no-repo-verify -u cm_gerrit_local:projects/GWM/manifests -m ${manifest_file} -b %MANIFESTS_REVISION% -g ${group} "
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
            if (env.NODE_LABELS.contains('UBUNTU_BUILD')) {
                sh 'sudo /opt/Symantec/symantec_antivirus/rtvscand -k shutdown||true'
                if (params.CLEANWS) {
                    cleanWs()
                }
                sh '''#!/usr/bin/env bash
                    set -eux
                    # Clean folders that are explicityly specified to delete before repo init / repo sync
                    # This is a way to resolve issues such as repo refusing to delete repositories that are removed from the manifest, without performing a full clean
                    if [ -n "${CLEAN_WS_PATHS:-}" ] ; then
                        echo "Cleaning workspace paths specified by CLEAN_WS_PATHS parameter"
                        for cleanpath in "${CLEAN_WS_PATHS}"; do
                            rm -rf ${cleanpath}
                        done
                    fi
                '''
            }
            sh """#!/usr/bin/env bash
                ##set -eux
                set -eu
            repo init -u cm_gerrit_local:projects/GWM/manifests -m ${manifest_file} -b ${MANIFESTS_REVISION} -g ${group}  --reference=${params.gwm_local_mirror}
                repo forall -j 16 -c git reset --hard >/dev/null 2>&1||true
                repo sync --detach -j 8 -c --force-sync --quiet >/dev/null||{
                    repo forall -j 16 -c git rebase --abort >/dev/null 2>&1||true
                    exit 1
                }
            """
        }
    }
}
