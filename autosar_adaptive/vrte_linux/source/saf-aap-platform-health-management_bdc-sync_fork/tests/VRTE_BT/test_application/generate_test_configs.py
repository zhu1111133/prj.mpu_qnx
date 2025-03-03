import argparse
import json
import hashlib
import os
from pathlib import Path

# There are several simplifying assumptions:
# * There will be one Global Supervision for each Local Supervision
# * There will be one Recovery Action per Global Supervision
# * If Alive is enabled, there will be one Alive Supervision per configured Checkpoint
# * If Deadline is enabled, there will be a transition configured between adjacent checkpoints
# * If Logical is enabled, there will be one Logical per Supervised Entity
# * If Logical is enabled, there will be a transition configured between adjacent checkpoints
#   - The first checkpoint is an initial checkpoint
#   - The last checkpoint is a final checkpoint

class SupervisionConfig(object):
  def __init__(self, generateAlive : bool, generateDeadline: bool, generateLogical : bool):
    self.generateAlive = generateAlive
    self.generateDeadline = generateDeadline
    self.generateLogical = generateLogical

class AliveConfig(object):
  def __init__(self, aliveReferenceCycle :int, minAliveIndications : int, maxAliveIndications : int, aliveFailedCycleTolerance : int):
    self.aliveReferenceCycle = aliveReferenceCycle
    self.minAliveIndications = minAliveIndications
    self.maxAliveIndications = maxAliveIndications
    self.aliveFailedCycleTolerance = aliveFailedCycleTolerance

class DeadlineConfig(object):
  def __init__(self, minDeadline :int, maxDeadline : int):
    self.minDeadline = minDeadline
    self.maxDeadline = maxDeadline

processShortName = "phmtestproc"
appName ="phmtestapp"
rootSwc="RootSwc"

functionGroupMetaModelIdentifier = "/ModeDeclarationGroups/testframework_functionGroupSet/MachineFG"
functionGroupStates='''
    {
      "ruleContextKey" : "0",
      "autosarPath" : "/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_0"
    }, {
      "ruleContextKey" : "1",
      "autosarPath" : "/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_1"
    }, {
      "ruleContextKey" : "2",
      "autosarPath" : "/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_2"
    }
'''
functionGroupStatesWithTolerance='''
    {
      "ruleContextKey" : "0",
      "autosarPath" : "/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_0",
      "expiredSupervisionTolerance" : 100.0
    }, {
      "ruleContextKey" : "1",
      "autosarPath" : "/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_1",
      "expiredSupervisionTolerance" : 100.0
    }, {
      "ruleContextKey" : "2",
      "autosarPath" : "/phmTestSystem/MachineFG_functionGroupSet/MachineFG_state_2",
      "expiredSupervisionTolerance" : 100.0
    }
'''

skeleton = '''
{
  "functionCluster" : "PHM",
  "versionMajor" : 4,
  "versionMinor" : 6,
  "Process" : [],
  "PhmSupervisedEntityInterface" : [],
  "PhmSupervisionCheckpoint" : [],
  "irefSupervisionCheckpoint" : [],
  "PhmCheckpointTransition" : [],
  "PhmAliveSupervision" : [],
  "PhmDeadlineSupervision" : [],
  "PhmLogicalSupervision" : [],
  "PhmLocalSupervision" : [],
  "PhmGlobalSupervision" : [],
  "PhmRecoveryNotification" : [],
  "PhmRecoveryNotificationToPPortPrototypeMapping" : []
}
'''
skeletonApp = '''
{
  "functionCluster" : "PHM",
  "versionMajor" : 4,
  "versionMinor" : 6,
  "Process" : [],
  "PhmSupervisedEntityInterface" : []
}
'''

def getProcessName(processId : int):
  return processShortName + str(processId)

def createSupervisedEntity(id : int, processId:int):
    processName = getProcessName(processId)
    instanceSpecifier=processName+"/"+rootSwc+"/Prototype"+str(id)
    hash = hashlib.md5(instanceSpecifier.encode("utf-8")).hexdigest()
    hash = int(hash[-8:], 16)
    return json.loads(
        '''
        {
        "ruleContextKey" : "'''+str(id)+'''",
        "instanceSpecifier" : "'''+instanceSpecifier+'''",
        "processShortName" : "'''+processName+'''",
        "supervisedEntityId" : '''+str(hash)+''',
        "portPrototype" : "Prototype'''+str(id)+'''",
        "interfacePath" : "phm_'''+processName+'''_'''+str(hash)+'''_Prototype'''+str(id)+'''",
        "refProcessIndex" : '''+str(processId)+'''
        }
        '''
    )
def createCheckpoint(id : int, supervisedEntityNum : int, supervisedEntityHash : int, processId:int, checkpointIRef :int):
    checkpointName="Checkpoint"+str(id)
    processName = getProcessName(processId)
    return json.loads(
    '''
    {
    "ruleContextKey" : "/PlatformHealthManagementContributions/BinaryTests_Supervision_Alive/'''+checkpointName+'''",
    "shortName" : "'''+checkpointName+"_P"+str(processId) + "_SE" + str(supervisedEntityNum)+'''",
    "checkpointId" : '''+str(id)+''',
    "refInterfaceIndex" : '''+str(supervisedEntityNum)+''',
    "infoProcess" : "'''+processName+'''",
    "infoExecutable" : "'''+processName+'''",
    "infoRootCPT" : "'''+rootSwc+'''",
    "infoInterfaceName" : "se6",
    "infoSupervisedEntityId" : '''+str(supervisedEntityHash)+''',
    "infoPortPrototype" : "Prototype'''+str(supervisedEntityNum)+'''",
    "iref" : "$.irefSupervisionCheckpoint['''+str(checkpointIRef)+''']",
    "process" : "$.Process['''+str(processId)+''']"
    }
    '''
    )
def createIRefCheckpoint(id : int, supervisedEntityNum : int, supervisedEntityHash : int, processId:int):
    checkpointName="SE6_CP_Alive"+str(id)
    processName = getProcessName(processId)
    return json.loads(
        '''
        {
        "ruleContextKey" : "$'''+processName+'''$'''+processName+'''$'''+rootSwc+'''$Prototype'''+str(supervisedEntityNum)+'''$'''+checkpointName+'''$",
        "portPrototype" : "Prototype'''+str(supervisedEntityNum)+'''",
        "processShortName" : "'''+processName+'''",
        "checkpointName" : "'''+checkpointName+'''",
        "checkpointId" : '''+str(id)+''',
        "supervisedEntityId" : '''+str(supervisedEntityHash)+'''
        }
        '''
    )
def createCheckpointTransitions(id : int, startCheckpointId : int, endCheckpointId : int):
  # Need multiple Checkpoints for transitions
  if(startCheckpointId == endCheckpointId):
    return None

  transitions=[]
  for i in range(startCheckpointId, endCheckpointId):
    transitions.append(json.loads(
        '''
          {
          "ruleContextKey" : "transition'''+str(id)+'''",
          "refSourceCPIndex" : '''+str(i)+''',
          "refTargetCPIndex" : '''+str(i+1)+''',
          "infoSource" : "$.PhmSupervisionCheckpoint['''+str(i)+''']",
          "infoTarget" : "$.PhmSupervisionCheckpoint['''+str(i+1)+''']"
          }
        '''))
    id += 1
  return transitions

def createPhmAliveSupervision(checkpointId : int, aliveConfig : AliveConfig, processId:int, checkpointIRef : int):
  minCheckDisabled = "false"
  if aliveConfig.minAliveIndications == 0:
    minCheckDisabled = "true"
  maxCheckDisabled = "false"
  if aliveConfig.maxAliveIndications == 4294967295:
    maxCheckDisabled = "true"

  return json.loads(
      '''
      {
      "ruleContextKey" : "AliveSupervision_'''+getProcessName(processId)+ "_" +str(checkpointIRef)+'''",
      "refCheckPointIndex" : '''+str(checkpointIRef)+''',
      "aliveReferenceCycle" : '''+str(aliveConfig.aliveReferenceCycle)+'''.0,
      "minAliveIndications" : '''+str(aliveConfig.minAliveIndications)+''',
      "maxAliveIndications" : '''+str(aliveConfig.maxAliveIndications)+''',
      "isMinCheckDisabled" : '''+minCheckDisabled+''',
      "isMaxCheckDisabled" : '''+maxCheckDisabled+''',
      "failedSupervisionCyclesTolerance" : '''+str(aliveConfig.aliveFailedCycleTolerance)+''',
      "refProcessIndex" : '''+str(processId)+''',
      "infoCheckpoint" : "$.PhmSupervisionCheckpoint['''+str(checkpointIRef)+''']",
      "refFunctionGroupStates" : [ '''+functionGroupStates+''' ]
      }
  '''
  )

def createDeadlineSupervision(deadlineId : int, transitionIdStart : int, transitionIdEnd : int, processId:int, supervisedEntityId:int, deadlineConfig : DeadlineConfig):
  deadlines = []

  for transitionId in range(transitionIdStart, transitionIdEnd+1):
    deadlines.append(json.loads(
      '''
      {
      "ruleContextKey" : "Deadline_SE'''+str(supervisedEntityId) + "_T" + str(transitionId)+'''",
      "maxDeadline" : '''+str(deadlineConfig.maxDeadline)+'''.0,
      "minDeadline" : '''+str(deadlineConfig.minDeadline)+'''.0,
      "checkpointTransition" : "$.PhmCheckpointTransition['''+str(transitionId)+''']",
      "refProcesses" : [ {
        "ruleContextKey" : "0",
        "index" : '''+str(processId)+'''
      } ],
      "refFunctionGroupStates" : [ '''+functionGroupStates+''' ]
      }
      '''
    ))
    deadlineId += 1
  return deadlines

def createLocalSupervision(id : int, supEntityInterfacePath : str, aliveIndices : list, deadlineIndices:list, logicalIndices:list, supervisionConfig : SupervisionConfig):
  aliveSupervisions = []
  deadlineSupervisions = []
  logicalSupervisions = []
  localSupervisionJson = json.loads(
      '''
      {
      "ruleContextKey" : "LocalSupervision'''+str(id)+'''",
      "infoRefInterfacePath" : "'''+str(supEntityInterfacePath)+'''",
      "PhmRefAliveSupervision" : [],
      "PhmRefDeadlineSupervision" : [],
      "PhmRefLogicalSupervision" : []
      }
    '''
    )

  # Note: autosarPath for the supervision refs is not used
  for aliveIndex in aliveIndices:
    aliveSupervisions.append(
    json.loads(
      '''
        {
        "ruleContextKey" : "'''+str(aliveIndex)+'''",
        "autosarPath" : "",
        "refAliveSupervisionIdx" : '''+str(aliveIndex)+''',
        "refPhmAliveSupervision" : "$.PhmAliveSupervision['''+str(aliveIndex)+''']"
        }
    '''
    )
  )

  for deadlineIndex in deadlineIndices:
    deadlineSupervisions.append(
    json.loads(
      '''
      {
      "ruleContextKey" : "'''+str(deadlineIndex)+'''",
      "autosarPath" : "",
      "refDeadlineSupervisionIdx" : '''+str(deadlineIndex)+''',
      "refPhmDeadlineSupervision" : "$.PhmDeadlineSupervision['''+str(deadlineIndex)+''']"
      }
    '''
    )
  )

  for logicalIndex in logicalIndices:
    logicalSupervisions.append(
      json.loads(
        '''
        {
        "ruleContextKey" : "'''+str(logicalIndex)+'''",
        "autosarPath" : "",
        "refLogicalSupervisionIdx" : '''+str(logicalIndex)+''',
        "refPhmLogicalSupervision" : "$.PhmLogicalSupervision['''+str(logicalIndex)+''']"
        }
        '''
      )
    )

  if supervisionConfig.generateAlive:
    localSupervisionJson["PhmRefAliveSupervision"].extend(aliveSupervisions)
  if supervisionConfig.generateDeadline:
    localSupervisionJson["PhmRefDeadlineSupervision"].extend(deadlineSupervisions)
  if supervisionConfig.generateLogical:
    localSupervisionJson["PhmRefLogicalSupervision"].extend(logicalSupervisions)

  return localSupervisionJson

def createGlobalSupervision(id : int, processId : int):
  globalSupervisionJson = json.loads(
    '''
    {
    "ruleContextKey" : "gsv_'''+str(id)+'''",
    "supervisionCycle" : 10.0,
    "expiredSupervisionCyclesTolerance" : 10,
    "refProcesses" : [ {
      "ruleContextKey" : "0",
      "index" : '''+str(processId)+'''
    } ],
    "refFunctionGroupStates" : [ '''+functionGroupStatesWithTolerance+''' ],
    "localSupervision" : [ {
      "ruleContextKey" : "0",
      "refLocalSupervisionIndex" : '''+str(id)+'''
      } ]
    }
  '''
  )
  return globalSupervisionJson

def createRecoveryNotification(id : int, globalId : int):
  notification=json.loads(
    '''
    {
    "ruleContextKey" : "recovery_notification_'''+str(id)+'''",
    "shortName" : "recovery_notification_'''+str(id)+'''",
    "recoveryNotificationTimeout" : 20000.0,
    "functionGroupMetaModelIdentifier" : "'''+functionGroupMetaModelIdentifier+'''",
    "refGlobalSupervisionIndex" :'''+str(globalId)+''',
    "instaceSpecifier" : "stm_fake_executable/stm_fake_rootSwCompProto/pp_RecoveryHandler'''+str(id)+'''",
    "shouldFireWatchdog" : false,
    "recoveryNotificationRetry" : 0,
    "contextkeyIref" : "LEGACY ATTRIBUTE NOT REQUIRED FOR NEW ROOT PhmRecoveryNotification CONTAINER"
  }
  '''
  )

  mapping=json.loads(
    '''
    {
    "ruleContextKey" : "recovery_notification_'''+str(id)+'''",
    "recoveryNotification" : [ {
      "ruleContextKey" : "recovery_notification_'''+str(id)+'''",
      "shortName" :"recovery_notification_'''+str(id)+'''",
      "recoveryNotificationRetry" : 0,
      "recoveryNotificationTimeout" : 20000.0,
      "functionGroupMetaModelIdentifier" : "'''+functionGroupMetaModelIdentifier+'''",
      "refGlobalSupervisionIndex" : '''+str(globalId)+''',
      "contextkeyIref" : "$stm_fake_executable$stm_fake_rootSwCompProto$pp_RecoveryHandler'''+str(id)+'''$",
      "instaceSpecifier" : "stm_fake_executable/stm_fake_rootSwCompProto/pp_RecoveryHandler'''+str(id)+'''",
      "shouldFireWatchdog" : false
    } ]
    }
    '''
  )

  return notification, mapping

def createProcess(id : int):
  processName = getProcessName(id)
  return json.loads(
    '''
    {
    "ruleContextKey" : "/'''+appName+'''/'''+processName+'''",
    "index" : '''+str(id)+''',
    "shortName" : "'''+processName+'''",
    "executableName" : "'''+processName+'''",
    "autosarPath" : "/'''+appName+'''/'''+processName+'''",
    "refFunctionGroupStates" : [ '''+functionGroupStates+''' ]
    }
    '''
  )

def createLogicalSupervision(id : int, checkpointIRefCounter : int, numCheckpoints : int, processId : int):
  logical = json.loads(
    '''
    {
    "ruleContextKey" : "lsv_'''+str(id)+'''",
    "checkpoints" : [],
    "transitions" : [],
    "refProcesses" : [ {
      "ruleContextKey" : "0",
      "index" : '''+str(processId)+'''
    } ],
    "refFunctionGroupStates" : [ '''+functionGroupStates+''' ]
  }
    '''
  )
  checkpoints=[]
  transitions=[]

  localCPid = 0
  for iRefId in range(checkpointIRefCounter, checkpointIRefCounter+numCheckpoints):
    checkpoints.append(json.loads(
      '''
      {
      "ruleContextKey" : "'''+str(localCPid)+'''",
      "refCheckPointIndex" : '''+str(iRefId)+''',
      "isInitial" : false,
      "isFinal" : false
      }
      '''
    ))
  checkpoints[0]["isInitial"] = True
  checkpoints[-1]["isFinal"] = True

  for sourceId in range(0, numCheckpoints-1):
    transitions.append(json.loads(
      '''
      {
      "ruleContextKey" : "'''+str(sourceId)+'''",
      "checkpointSourceIdx" : '''+str(sourceId)+''',
      "checkpointTargetIdx" : '''+str(sourceId+1)+'''
      } 
      '''
    ))

  logical["checkpoints"].extend(checkpoints)
  logical["transitions"].extend(transitions)
  return logical

def buildConfig(numProcesses : int, numSupervisedEntities : int, numCheckpoints : int, aliveConfig : AliveConfig, deadlineConfig : DeadlineConfig, supervisionConfig : SupervisionConfig):
    """  
    Build the json configuration for all processes and for the PHM daemon itself
    Args:
      numProcesses: The number of processes that report checkpoints
      numSupervisedEntities: The number of supervised entities per process
      numCheckpoints: The number of checkpoints per supervised entity
    Returns:
      1. The Json for the PHM Daemon
      2. A list of json objects for the individual processes
    """
    # skeleton for PHM config
    skeletonJson = json.loads(skeleton)

    processJsons = []
     # checkpointId and supervisedEntityIds are unique also across processes
    checkpointTransitionId=0
    deadlineId=0
    supervisedEntityId=0
    checkpointIRefCounter=0
    for processId in range(0, numProcesses):
      process=createProcess(processId)
      skeletonJson["Process"].append(process)
    
      # skeleton for process specific config
      skeletonAppJson = json.loads(skeletonApp)
      skeletonAppJson["Process"].append(process)

      for j in range(0, numSupervisedEntities):
        aliveSupervisionIdsPerSup = []
        deadlineSupervisionIdsPerSup = []

        checkpointId=0
        entity=createSupervisedEntity(id=supervisedEntityId, processId=processId)
        skeletonJson["PhmSupervisedEntityInterface"].append(entity)
        skeletonAppJson["PhmSupervisedEntityInterface"].append(entity)

        if supervisionConfig.generateDeadline and numCheckpoints > 1:
            transitions = createCheckpointTransitions(checkpointTransitionId, checkpointIRefCounter, checkpointIRefCounter+numCheckpoints-1)
            skeletonJson["PhmCheckpointTransition"].extend(transitions)
            deadlines=createDeadlineSupervision(deadlineId, checkpointTransitionId, checkpointTransitionId + len(transitions) - 1, processId, supervisedEntityId, deadlineConfig)
            skeletonJson["PhmDeadlineSupervision"].extend(deadlines)
            checkpointTransitionId += len(transitions)
            deadlineSupervisionIdsPerSup.extend([id for id in range(deadlineId, deadlineId+len(deadlines))])
            deadlineId += len(deadlines)

        if supervisionConfig.generateLogical and numCheckpoints > 1:
          logicalSupervision = createLogicalSupervision(id=supervisedEntityId, checkpointIRefCounter=checkpointIRefCounter, numCheckpoints=numCheckpoints, processId=processId)
          skeletonJson["PhmLogicalSupervision"].append(logicalSupervision)

        for i in range(0, numCheckpoints):
          checkpoint=createCheckpoint(id=checkpointId, supervisedEntityNum=supervisedEntityId, supervisedEntityHash=entity["supervisedEntityId"], processId=processId, checkpointIRef=checkpointIRefCounter)
          checkpointIRef=createIRefCheckpoint(checkpointId, supervisedEntityNum=supervisedEntityId, supervisedEntityHash=entity["supervisedEntityId"], processId=processId)
          
          if supervisionConfig.generateAlive:
            alive=createPhmAliveSupervision(checkpointId=checkpointId, aliveConfig=aliveConfig, processId=processId, checkpointIRef=checkpointIRefCounter)
            # Since there is an alive supervision for each checkpoint added, we can take the checkpointer counter also as alive supervision id
            aliveSupervisionIdsPerSup.append(checkpointIRefCounter)
            skeletonJson["PhmAliveSupervision"].append(alive)
          
          checkpointId += 1
          checkpointIRefCounter += 1

          skeletonJson["PhmSupervisionCheckpoint"].append(checkpoint)
          skeletonJson["irefSupervisionCheckpoint"].append(checkpointIRef)
          
        localSupervision = createLocalSupervision(id=supervisedEntityId, supEntityInterfacePath=entity["interfacePath"], aliveIndices=aliveSupervisionIdsPerSup, deadlineIndices=deadlineSupervisionIdsPerSup, logicalIndices=[supervisedEntityId], supervisionConfig=supervisionConfig)
        skeletonJson["PhmLocalSupervision"].append(localSupervision)

        globalSupervision = createGlobalSupervision(id=supervisedEntityId, processId=processId)
        skeletonJson["PhmGlobalSupervision"].append(globalSupervision)

        recovery, recoverymapping = createRecoveryNotification(id=supervisedEntityId, globalId=supervisedEntityId)
        skeletonJson["PhmRecoveryNotification"].append(recovery)
        skeletonJson["PhmRecoveryNotificationToPPortPrototypeMapping"].append(recoverymapping)

        supervisedEntityId +=1

      processJsons.append(skeletonAppJson)
    return skeletonJson, processJsons

def preprocessAppConfig(appConfig):
  """
  RuleContextKey supposedly starts at 0 for each specific process config.
  Preprocess each config to adjust the ruleContextKey this way.
  """
  contextKey = 0
  for entity in appConfig["PhmSupervisedEntityInterface"]:
    entity["ruleContextKey"] = str(contextKey)
    contextKey += 1
  return appConfig

if __name__ == '__main__':
    my_parser = argparse.ArgumentParser()
    my_parser.add_argument('-s', "--numSupervisedEntites", action='store', type=int, required=True, help="Number of supervised entities")
    my_parser.add_argument('-c', "--numCheckpoints", action='store', type=int, required=True, help="Number of different checkpoints")
    my_parser.add_argument('-p', "--numProcesses", action='store', type=int, required=True, help="Number of different processes")
    my_parser.add_argument('-o', "--output", action='store',type=Path, required=True, help="Output dir")
    
    # Can deactivate the generation of individual supervisions, by default all superivions are enabled
    my_parser.add_argument('--alive', action='store_true', default=False, required=False, help="Generate alive supervisions")
    my_parser.add_argument('--deadline', action='store_true', default=False, required=False, help="Generate deadline supervisions")
    my_parser.add_argument('--logical', action='store_true', default=False, required=False, help="Generate logical supervisions")

    my_parser.add_argument("--minDeadline", action='store',type=int, required=False, default=0, help="minDeadline parameter used for deadline supervisions")
    my_parser.add_argument("--maxDeadline", action='store',type=int, required=False, default=100, help="maxDeadline parameter used for deadline supervisions")
    my_parser.add_argument("--aliveReferenceCycle", action='store',type=int, required=False, default=100, help="Alive reference cycle")
    my_parser.add_argument("--minAliveIndications", action='store',type=int, required=False, default=5, help="Minimum number of expected alive indications")
    my_parser.add_argument("--maxAliveIndications", action='store',type=int, required=False, default=15, help="Maximum number of expected alive indications")
    my_parser.add_argument("--aliveFailedCycleTolerance", action='store',type=int, required=False, default=5, help="Number of cycles alive supervision can be failed")

    args=my_parser.parse_args()

    supervisionConfig = SupervisionConfig(generateAlive=args.alive, generateDeadline=args.deadline, generateLogical=args.logical)
    if args.numCheckpoints < 2:
      supervisionConfig.generateDeadline = False
      supervisionConfig.generateLogical = False

    aliveConfig = AliveConfig(args.aliveReferenceCycle,args.minAliveIndications, args.maxAliveIndications, args.aliveFailedCycleTolerance)
    deadlineConfig = DeadlineConfig(args.minDeadline, args.maxDeadline)

    phmconfig, appConfigs = buildConfig(numProcesses=args.numProcesses, numSupervisedEntities=args.numSupervisedEntites, numCheckpoints=args.numCheckpoints, aliveConfig=aliveConfig, deadlineConfig=deadlineConfig, supervisionConfig=supervisionConfig)
    args.output.mkdir(parents=True, exist_ok=True)
    phmConfigPath = os.path.join(args.output, "phm__Config_flatcfg.json")

    # Store json PHM Daemon config
    with open(phmConfigPath, 'w') as f:
        json.dump(phmconfig, f, indent=4)
    
    # Store json config for each process
    for appConfig in appConfigs:
      phmAppConfigPath = os.path.join(args.output, "phm__"+appConfig["Process"][0]["shortName"]+"_flatcfg.json")
      appConfig = preprocessAppConfig(appConfig)
      with open(phmAppConfigPath, 'w') as f:
          json.dump(appConfig, f, indent=4)