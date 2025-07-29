import org.eclipse.emf.ecore.util.EcoreUtil
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.ProvidedSomeipServiceInstance
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.RequiredSomeipServiceInstance
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancemapping.SomeipServiceInstanceToMachineMapping
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.SomeipEventDeployment
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.SomeipEventGroup
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.SomeipFieldDeployment
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.SomeipMethodDeployment
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.SomeipServiceInterfaceDeployment
import autosar40.system.fibex.fibex4ethernet.serviceinstances.SomeipServiceVersion
import gautosar.ggenericstructure.ginfrastructure.GAUTOSAR

def deploymentsPath = '/aubist/com_app/ServiceInterfaceDeployments/'
def outputDeployments = './deployments.arxml'
def outputProvided = './provided.arxml'
def outputRequired = './required.arxml'
def providedInstancePath = '/aubist/com_app/radar/instance/ServiceInstances/'
def requiredInstancePath = '/aubist/com_app/fusion/instance/ServiceInstances/'

def requiredServiceToMachinePath = '/aubist/com_app/fusion/instance/ServiceInstanceToMachineMappings/'
def providedServiceToMachinePath = '/aubist/com_app/radar/instance/ServiceInstanceToMachineMappings/'

SomeipServiceInterfaceDeployment someipDeployment = getByPath(deploymentsPath + 'someip_svcif_deployment')
assertThat({someipDeployment != null}, "SomeipDeployment is null")

def replaceDeployment = {String input, String target ->
    input.replace('/someip_svcif_deployment/', '/' + target + '/')
}

ProvidedSomeipServiceInstance providedInstance = getByPath(providedInstancePath + 'radar_ProvidedIpcServiceInstance')
RequiredSomeipServiceInstance requiredInstance = getByPath(requiredInstancePath + 'radar_RequiredIpcServiceInstance')

SomeipServiceInstanceToMachineMapping requiredServiceToMachine = EcoreUtil.copy(getByPath(requiredServiceToMachinePath + 'MachineDesign_MA2_SSITMM'))
requiredServiceToMachine.shortName = "MachineDesign_MA2_SSITMM_2"
requiredServiceToMachine.serviceInstances.clear()
SomeipServiceInstanceToMachineMapping providedServiceToMachine = EcoreUtil.copy(getByPath(providedServiceToMachinePath + 'MachineDesign_MA1_SSITMM'))
providedServiceToMachine.shortName = "MachineDesign_MA1_SSITMM_2"
providedServiceToMachine.serviceInstances.clear()

long servInterfaceID = someipDeployment.serviceInterfaceId + 2
List<Object> providedInstances = []
List<Object> addedDeployments = []
List<Object> requiredInstances = []

for(i in (3..80)) {
	// Make a deep copy of the current deployment to be able to create new deployments
	// based on existing configuration
	tempDeployment = EcoreUtil.copy(someipDeployment)
	tempDeployment.shortName = (tempDeployment.shortName + i)
	tempDeployment.serviceInterfaceId = servInterfaceID
	servInterfaceID += 1
	// Provided Instance
	tempProvidedInstance = EcoreUtil.copy(providedInstance)
	tempProvidedInstance.shortName = (providedInstance.shortName + i)
	tempProvidedInstance.serviceInterfaceDeployment = tempDeployment
	// Required Instance
	tempRequiredInstance = EcoreUtil.copy(requiredInstance)
	tempRequiredInstance.shortName = (requiredInstance.shortName + i)
	tempRequiredInstance.serviceInterfaceDeployment = tempDeployment
	
	// Provided
	tempProvidedInstance.eventProps.each {
		path = arPath(it.event)
		path = replaceDeployment(path, tempDeployment.shortName)
		it.event = getByPath(path)
	}
	
	tempProvidedInstance.methodResponseProps.each { 
		path = arPath(it.method)
		path = replaceDeployment(path, tempDeployment.shortName)
		it.method = getByPath(path)
	}
	
	tempProvidedInstance.providedEventGroups.each { 
		path = arPath(it.eventGroup)
		path = replaceDeployment(path, tempDeployment.shortName)
		it.eventGroup = getByPath(path)
	}
	
	// Required
	tempRequiredInstance.methodRequestProps.each { 
		path = arPath(it.method)
		path = replaceDeployment(path, tempDeployment.shortName)
		it.method = getByPath(path)
	}
	
	tempRequiredInstance.requiredEventGroups.each { 
		path = arPath(it.eventGroup)
		path = replaceDeployment(path, tempDeployment.shortName)
		it.eventGroup = getByPath(path)	
	}
	
	addedDeployments += tempDeployment
	providedInstances += tempProvidedInstance
	requiredInstances += tempRequiredInstance
	requiredServiceToMachine.serviceInstances += tempRequiredInstance
	providedServiceToMachine.serviceInstances += tempProvidedInstance
}

GAUTOSAR gar = newAr({
	AUTOSAR({
		arPackages {
			ARPackage('aubist') {
				arPackages{
					ARPackage('com_app'){
						arPackages{
							ARPackage('ServiceInterfaceDeployments'){
								elements{
									addedDeployments
								}
							}
						}
					}
				}
			}
		}
	})
})

saveTo(outputDeployments, gar)

GAUTOSAR gar2 = newAr({
	AUTOSAR({
		arPackages {
			ARPackage('aubist') {
				arPackages{
					ARPackage('com_app'){
						arPackages{
							ARPackage('radar'){
								arPackages{
									ARPackage('instance'){
										arPackages{
											ARPackage('ServiceInstanceToMachineMappings'){
												elements{
													providedServiceToMachine
												}
											}
											ARPackage('ServiceInstances'){
												elements{
													providedInstances
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	})
})
saveTo(outputProvided, gar2)

GAUTOSAR gar3 = newAr({
	AUTOSAR({
		arPackages {
			ARPackage('aubist') {
				arPackages{
					ARPackage('com_app'){
						arPackages{
							ARPackage('fusion'){
								arPackages{
									ARPackage('instance'){
										arPackages{
											ARPackage('ServiceInstanceToMachineMappings'){
												elements{
													requiredServiceToMachine
												}
											}
											ARPackage('ServiceInstances'){
												elements{
													requiredInstances
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	})
})
saveTo(outputRequired, gar3)
println 'DONE'