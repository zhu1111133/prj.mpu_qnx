import org.jenkinsci.plugins.workflow.libs.Library

// This pipeline uploads build_ids based on available tags of current branch to RTC and RQM projects
//
// Copyright Robert Bosch GmbH 2022. All rights reserved.
//
// Optional variables: LABEL, RTC_PROJECTS, RQM_PROJECTS

@Library(['built-in_quality', 'built-in_quality__multi-branch']) _

ATTEMPT_SLEEP_SECONDS = (env.ATTEMPT_SLEEP_SECONDS ?: "${60*60}").toInteger() // default: sleep 1 hour between attempts
LABEL = env.LABEL ?: MULTI_BRANCH__NODE
MAX_ATTEMPTS = (env.MAX_ATTEMPTS ?: "23").toInteger() // default: try 23 times
RQM_PROJECTS = (env.RQM_PROJECTS?.split(',') ?: []) as List // split returns an array
RTC_PROJECTS = (env.RTC_PROJECTS?.split(',') ?: []) as List // split returns an array

defaultNotifier {
    defaultPipeline(label: null, timeoutTime: 24, timeoutUnit: 'HOURS') {
        stage('build_id_to_alm_service') {
            def attempt = 0
            retry(MAX_ATTEMPTS) {
                attempt += 1
                if (attempt > 1) {
                    sleep time: ATTEMPT_SLEEP_SECONDS, unit: 'SECONDS'
                }
                node(LABEL) {
                    defaultSteps {
                        withBuiltInQuality {
                            processProjects(RTC_PROJECTS, 'rtc')
                            processProjects(RQM_PROJECTS, 'rqm')
                        }
                    }
                }
            }
        }
    }
}

def processProjects(projects, service) {
    // clone projects object in order to remove elements from it while iterating on it
    projects.clone().each { project ->
        bash script: "build_id_to_alm_service upload-tags --service ${service} --project \"${project}\" --repo ${MULTI_BRANCH__REPOSITORY_NAME} --branch ${MULTI_BRANCH__BRANCH}"
        // remove the project from the list in order to skip it on the next retry
        // (if processing another project fails)
        projects.remove(project)
    }
}
