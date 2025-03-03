env.DRY_RUN = env.DRY_RUN ?: "false"
env.SYNC_SDK = env.SYNC_SDK ?: "false"
env.SYNC_SOC_SDK = env.SYNC_SOC_SDK ?: env.SYNC_SDK
env.SYNC_SCC_SDK = env.SYNC_SCC_SDK ?: env.SYNC_SDK
SYNC_SOC_SDK = env.SYNC_SOC_SDK.toBoolean()
SYNC_SCC_SDK = env.SYNC_SCC_SDK.toBoolean()
env.BUILD_ID = env.BUILD_ID ?: error("No BUILD_ID given")

if (!SYNC_SOC_SDK && !SYNC_SCC_SDK) {
    echo "Syncing is not enabled, set SYNC_SOC_SDK or SYNC_SCC_SDK to true to enable it"
    currentBuild.result = "NOT_BUILT"
    return
}

pipeline {
    agent none

    stages {
        stage('Trigger sync sdk') {
            steps {
                build job: "/${env.SYNC_SDK_JOB}",
                        parameters: [booleanParam(name: 'DRY_RUN', value: env.DRY_RUN),
                                     booleanParam(name: 'UPDATE_HAL_SDK', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'UPDATE_KERNEL_SDK', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'UPDATE_QNX_SDK', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'UPDATE_QCOM_QNX_SDK', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'UPDATE_AUTOSAR_SDK', value: env.SYNC_SCC_SDK),
                                     booleanParam(name: 'TRIGGER_DAILY', value: false),
                                     booleanParam(name: 'SYNC_HAL_SDK_TO_ZEEKR', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'SYNC_KERNEL_SDK_TO_ZEEKR', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'SYNC_QNX_SDK_TO_ZEEKR', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'SYNC_QCOM_QNX_SDK_TO_ZEEKR', value: env.SYNC_SOC_SDK),
                                     booleanParam(name: 'SYNC_AUTOSAR_SDK_TO_ZEEKR', value: env.SYNC_SCC_SDK),
                                     string(name: 'SDK_FROM', value: 'artifactory'),
                                     string(name: 'SOURCE_BUILD_URL', value: ''),
                                     string(name: 'SOURCE_BUILD_ID', value: env.BUILD_ID)]
            }
        }
    }
}