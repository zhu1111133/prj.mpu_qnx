// @copyright 2024-2025 ETAS GmbH. All rights reserved.

// Generates the communication deployments for the internal communication between librb-diag and the rb-dm based
// on the diagnostic mappings configured in the project.
//
// Run with
// $VRTEB_FS_PROCESSOR_CLI_HOME/vrte_fs -b _bt_configs/arxml -fp '**.arxml' --sortElementsDuringSave modelupdate -j ar-21-11/src/generator/dia/CommunicationDeployment.java

package generator.dia;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.NoSuchElementException;
import java.util.Optional;

import org.eclipse.core.commands.ExecutionException;
import org.eclipse.core.runtime.OperationCanceledException;
import org.eclipse.emf.common.util.ECollections;
import org.eclipse.emf.common.util.EList;
import org.eclipse.emf.common.util.URI;
import org.eclipse.emf.ecore.EObject;
import org.eclipse.emf.ecore.resource.Resource;
import org.eclipse.emf.transaction.TransactionalEditingDomain;
import org.eclipse.sphinx.emf.model.IModelDescriptor;
import org.eclipse.sphinx.emf.resource.ExtendedResource;
import org.eclipse.sphinx.emf.util.EcoreResourceUtil;
import org.eclipse.sphinx.emf.util.WorkspaceTransactionUtil;

import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MAction;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MContext;
import com.bosch.vrte.diag.m2m.utils.ARModelUtil;
import com.bosch.vrte.diag.m2m.utils.ContextLogger;
import com.bosch.vrte.diag.m2m.utils.UuidRemover;

import autosar40.adaptiveplatform.applicationdesign.applicationstructure.AdaptiveApplicationSwComponentType;
import autosar40.adaptiveplatform.applicationdesign.applicationstructure.Executable;
import autosar40.adaptiveplatform.applicationdesign.applicationstructure.RootSwComponentPrototype;
import autosar40.adaptiveplatform.applicationdesign.portinterface.ServiceInterface;
import autosar40.adaptiveplatform.applicationdesign.processdesign.ProcessDesign;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticAuthenticationPortMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticDataPortMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticExternalAuthenticationPortMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticMemoryDestinationPortMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticMonitorPortMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticSecurityLevelPortMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticServiceGenericMapping;
import autosar40.adaptiveplatform.diagnosticdesign.diagnosticmapping.DiagnosticServiceValidationMapping;
import autosar40.adaptiveplatform.executionmanifest.Process;
import autosar40.adaptiveplatform.executionmanifest.instancerefs.PortPrototypeInExecutableInstanceRef;
import autosar40.adaptiveplatform.general.somethinginexecutableinstanceref.PPortPrototypeInExecutableInstanceRef;
import autosar40.adaptiveplatform.general.somethinginexecutableinstanceref.RPortPrototypeInExecutableInstanceRef;
import autosar40.adaptiveplatform.machinemanifest.Machine;
import autosar40.adaptiveplatform.machinemanifest.ProcessToMachineMapping;
import autosar40.adaptiveplatform.platformmoduledeployment.adaptivemoduleimplementation.AdaptiveModuleInstantiation;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.ComEventGrant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.ComFieldGrant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.ComFindServiceGrant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.ComMethodGrant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.ComOfferServiceGrant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.Grant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.IamModuleInstantiation;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.ProvidedUserDefinedServiceInstance;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.RequiredUserDefinedServiceInstance;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancemapping.ServiceInstanceToPortPrototypeMapping;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.ServiceEventDeployment;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.ServiceFieldDeployment;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.ServiceInterfaceDeployment;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.ServiceMethodDeployment;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.UserDefinedServiceInterfaceDeployment;
import autosar40.autosartoplevelstructure.AUTOSAR;
import autosar40.diagnosticextract.dcm.diagnosticservice.commonservice.DiagnosticServiceInstance;
import autosar40.diagnosticextract.dcm.diagnosticservice.ecureset.DiagnosticEcuReset;
import autosar40.diagnosticextract.dem.diagnosticcondition.DiagnosticEnableCondition;
import autosar40.diagnosticextract.dem.diagnosticconditiongroup.DiagnosticEnableConditionGroup;
import autosar40.diagnosticextract.dem.diagnosticevent.DiagnosticEvent;
import autosar40.diagnosticextract.dem.diagnosticoperationcycle.DiagnosticOperationCycle;
import autosar40.diagnosticextract.diagnosticcontribution.DiagnosticContributionSet;
import autosar40.diagnosticextract.diagnosticmapping.DiagnosticEnableConditionPortMapping;
import autosar40.diagnosticextract.diagnosticmapping.DiagnosticEventPortMapping;
import autosar40.diagnosticextract.diagnosticmapping.DiagnosticEventToEnableConditionGroupMapping;
import autosar40.diagnosticextract.diagnosticmapping.DiagnosticEventToOperationCycleMapping;
import autosar40.diagnosticextract.diagnosticmapping.DiagnosticOperationCyclePortMapping;
import autosar40.diagnosticextract.diagnosticmapping.servicemapping.DiagnosticSwMapping;
import autosar40.genericstructure.generaltemplateclasses.admindata.AdminData;
import autosar40.genericstructure.generaltemplateclasses.arpackage.ARPackage;
import autosar40.genericstructure.generaltemplateclasses.arpackage.PackageableElement;
import autosar40.genericstructure.generaltemplateclasses.identifiable.Identifiable;
import autosar40.genericstructure.generaltemplateclasses.identifiable.Referrable;
import autosar40.genericstructure.generaltemplateclasses.specialdata.Sd;
import autosar40.genericstructure.generaltemplateclasses.specialdata.Sdg;
import autosar40.genericstructure.generaltemplateclasses.specialdata.SdgContents;
import autosar40.swcomponent.components.PPortPrototype;
import autosar40.swcomponent.components.RPortPrototype;
import autosar40.swcomponent.components.SwComponentType;
import autosar40.swcomponent.composition.CompositionSwComponentType;
import autosar40.swcomponent.composition.SwComponentPrototype;
import autosar40.util.Autosar40Factory;
import autosar40.util.Autosar40ReleaseDescriptor;
import autosar40.util.Autosar40ResourceFactoryImpl;
import autosar40.util.Autosar40ResourceImpl;

public class CommunicationDeployment implements IJavaM2MAction {
	private static final String COMMUNICATION_DEPLOYMENT_PATH = "xAAP/diag/CommunicationDeployment";
	private static final String COMMUNICATION_DEPLOYMENT_ARXML = "Cfgara-diag-communication-deployment.arxml";
	private static final String SHARE_ARXML_DIR = "<PATH_TO_VRTE_SDK>/share/arxml";

	private static final String CRbDiagConditionFQN = "/RB/VRTE/Diagnostics/CRbDiagCondition/CRbDiagCondition";
	private static final String CRbDiagEventFQN = "/RB/VRTE/Diagnostics/CRbDiagEvent/CRbDiagEvent";
	private static final String CRbDiagMonitorFQN = "/RB/VRTE/Diagnostics/CRbDiagMonitor/CRbDiagMonitor";
	private static final String CRbDiagDTCInformationFQN = "/RB/VRTE/Diagnostics/CRbDiagDTCInformation/CRbDiagDTCInformation";
	private static final String CRbDiagOperationCycleFQN = "/RB/VRTE/Diagnostics/CRbDiagOperationCycle/CRbDiagOperationCycle";
	private static final String AuthenticationFQN = "/RB/VRTE/Diagnostics/Authentication/Authentication";
	private static final String ServiceHandlerFQN = "/RB/VRTE/Diagnostics/ServiceHandler/ServiceHandler";
	private static final String EcuResetHandlerFQN = "/RB/VRTE/Diagnostics/ServiceHandler/EcuResetHandler";
	private static final String DiagnosticConversationFQN = "/RB/VRTE/Diagnostics/DiagnosticConversation";
	private static final String DiagnosticServicesComponentFQN = "/RB/VRTE/Diagnostics/rb_dm/dia_vrteplugin_rbdiag_udsservices";
	private static final String DiagnosticEventManagementComponentFQN = "/RB/VRTE/Diagnostics/rb_dm/dia_vrteplugin_rbdiag_eventmanagement";
	private static final String DiagnosticDCMComponentFQN = "/RB/VRTE/Diagnostics/rb_dm/dia_vrteplugin_dcm";
	private static final String RbDmProcessDesignFQN = "/RB/VRTE/Diagnostics/rb_dm/rb_dm_ProcessDesign";

	private long pConversations = 0;
	private long rConversations = 0;
	private ARPackage deploymentPackage;
	ARModelUtil arModelUtil;
	ContextLogger logger;
	IModelDescriptor modelDescriptor;
	TransactionalEditingDomain editingDomain;

	ServiceInterface cRbDiagCondition;
	ServiceInterface cRbDiagEvent;
	ServiceInterface cRbDiagMonitor;
	ServiceInterface cRbDiagDTCInformation;
	ServiceInterface cRbDiagOperationCycle;
	ServiceInterface authentication;
	ServiceInterface serviceHandler;
	ServiceInterface ecuResetHandler;
	ServiceInterface diagnosticConversation;

	ProcessDesign rbDmProcessDesign;
	Process rbDmProcess;
	Executable rbDmExecutable;

	UserDefinedServiceInterfaceDeployment serviceHandlerInterface;
	UserDefinedServiceInterfaceDeployment ecuResetHandlerInterface;
	UserDefinedServiceInterfaceDeployment conversationInterface;
	UserDefinedServiceInterfaceDeployment authenticationInterface;
	UserDefinedServiceInterfaceDeployment cRbDiagDTCInformationInterface;
	UserDefinedServiceInterfaceDeployment cRbDiagEventInterface;
	UserDefinedServiceInterfaceDeployment cRbDiagMonitorInterface;
	UserDefinedServiceInterfaceDeployment cRbDiagOperationCycleInterface;
	UserDefinedServiceInterfaceDeployment cRbDiagConditionInterface;

	/**
	 * Handles the busy work like creating the file, handling the write transaction,
	 * save, etc. The actual business logic is kept in the methods that are called
	 * by this code.
	 */
	@Override
	public boolean runUpdate(final IJavaM2MContext context) {
		arModelUtil = context.getARModelUtil();
		logger = context.getLogger();
		editingDomain = context.getTransactionalEditingDomain();
		modelDescriptor = context.getModelDescriptor();

		try {
			cRbDiagCondition = findServiceInterface(CRbDiagConditionFQN);
			cRbDiagEvent = findServiceInterface(CRbDiagEventFQN);
			cRbDiagMonitor = findServiceInterface(CRbDiagMonitorFQN);
			cRbDiagDTCInformation = findServiceInterface(CRbDiagDTCInformationFQN);
			cRbDiagOperationCycle = findServiceInterface(CRbDiagOperationCycleFQN);
			authentication = findServiceInterface(AuthenticationFQN);
			serviceHandler = findServiceInterface(ServiceHandlerFQN);
			ecuResetHandler = findServiceInterface(EcuResetHandlerFQN);
			diagnosticConversation = findServiceInterface(DiagnosticConversationFQN);
			rbDmProcessDesign = findProcessDesign(RbDmProcessDesignFQN);
			rbDmProcess = findRbDmProcess(rbDmProcessDesign);
			rbDmExecutable = getExecutable(rbDmProcessDesign);
			serviceHandlerInterface = findUserDefinedServiceInterface("ServiceHandler");
			ecuResetHandlerInterface = findUserDefinedServiceInterface("EcuResetHandler");
			conversationInterface = findUserDefinedServiceInterface("Conversation");
			authenticationInterface = findUserDefinedServiceInterface("Authentication");
			cRbDiagDTCInformationInterface = findUserDefinedServiceInterface("DTCInformation");
			cRbDiagEventInterface = findUserDefinedServiceInterface("Event");
			cRbDiagMonitorInterface = findUserDefinedServiceInterface("Monitor");
			cRbDiagOperationCycleInterface = findUserDefinedServiceInterface("OperationCycle");
			cRbDiagConditionInterface = findUserDefinedServiceInterface("Condition");
		} catch (Exception e) {
			logger.logError(e.toString());
			return false;
		}

		String outputPath = context.getOutputPath();
		if (outputPath == null) {
			outputPath = context.getProjectPath();
		}
		outputPath += File.separator;

		// TODO: We should create one file per SoftwareCluster
		Resource arxmlResource = createArxmlFile(outputPath + COMMUNICATION_DEPLOYMENT_ARXML);

		try {
			WorkspaceTransactionUtil.executeInWriteTransaction(editingDomain, new Runnable() {

				@Override
				public void run() {
					logger.logInfo(String.format("Start %s", COMMUNICATION_DEPLOYMENT_PATH));
					try {
						addDeploymentForRbDiagMonitors(arxmlResource);
						addDeploymentForRbDiagOperationCycle(arxmlResource);
						addDeploymentForRbDiagEvent(arxmlResource);
						addDeploymentForRbDiagDTCInformation(arxmlResource);
						addDeploymentForRbDiagCondition(arxmlResource);
						addDeploymentForRbDiagDiagnosticServices(arxmlResource);
						addDeploymentForRbDiagAuthentication(arxmlResource);
						addDeploymentForRbDmDiagnosticServices(arxmlResource);
						addDeploymentForRbDmAuthentication(arxmlResource);
						addDeploymentForRbDmEventManagementOperationCycle(arxmlResource);
						addDeploymentForRbDmEventManagementDTCInformation(arxmlResource);
						addDeploymentForRbDmEventManagementMonitor(arxmlResource);
					} catch (Exception e) {
						logger.logError(e.toString());
						throw e;
					}
					UuidRemover.removeUuids(arxmlResource.getContents().get(0));
					logger.logInfo(String.format("Finished %s", COMMUNICATION_DEPLOYMENT_PATH));
				}
			}, String.format("Generating %s", COMMUNICATION_DEPLOYMENT_PATH));
		} catch (Exception e) {
			logger.logError(e.toString());
			return false;
		}

		URI projectUri = URI.createFileURI(context.getProjectPath());
		try {
			logger.logInfo(
					String.format("Output saved to %s", arxmlResource.getURI().deresolve(projectUri).toFileString()));
			arxmlResource.save(new HashMap<>());
		} catch (IOException e) {
			logger.logError(e.toString());
			return false;
		}

		EList<Resource> resources = editingDomain.getResourceSet().getResources();
		for (Resource resource : resources) {
			if (resource != arxmlResource) {
				logger.logInfo(
						String.format("The following file was changed in the transformation but will not be saved: %s",
								resource.getURI().deresolve(projectUri).toFileString()));
			}
		}

		return true;
	}

	private ARPackage getDeploymentPackage() {
		if (this.deploymentPackage == null) {

			ARPackage xAAPPackage = Autosar40Factory.eINSTANCE.createARPackage();
			AUTOSAR autosar = Autosar40Factory.eINSTANCE.createAUTOSAR();
			xAAPPackage.setShortName("xAAP");
			autosar.getArPackages().add(xAAPPackage);
			ARPackage diagPackage = Autosar40Factory.eINSTANCE.createARPackage();
			diagPackage.setShortName("diag");
			xAAPPackage.getArPackages().add(diagPackage);
			ARPackage comDeploymentPackage = Autosar40Factory.eINSTANCE.createARPackage();
			comDeploymentPackage.setShortName("CommunicationDeployment");
			diagPackage.getArPackages().add(comDeploymentPackage);
			this.deploymentPackage = comDeploymentPackage;

		}
		return this.deploymentPackage;
	}

	/**
	 * create AdminData and add SDGs
	 *
	 * @param key sdg key
	 * @param key sdg value
	 */
	private AdminData createVrteAdminData(String key, String value) {
		AdminData adminData = Autosar40Factory.eINSTANCE.createAdminData();
		Sdg vrte = Autosar40Factory.eINSTANCE.createSdg();
		vrte.setGid("VRTE");
		Sd serviceId = Autosar40Factory.eINSTANCE.createSd();
		serviceId.setGid(key);
		serviceId.setValue(value);

		SdgContents sdgContents = Autosar40Factory.eINSTANCE.createSdgContents();
		sdgContents.getSds().add(serviceId);
		vrte.setSdgContentsType(sdgContents);

		adminData.getSdgs().add(vrte);
		return adminData;
	}

	/**
	 * Add deployment configuration for each configured DiagnosticMonitorPortMapping
	 * (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagMonitors(final Resource arxmlResource) {
		// We collect the DiagnosticEventToEnableConditionGroupMappings here so that we
		// don't need to recreate this for every loop iteration
		Collection<DiagnosticEventToEnableConditionGroupMapping> eventToEnableConditionGroupMappings = arModelUtil
				.getElements(DiagnosticEventToEnableConditionGroupMapping.class);

		for (DiagnosticMonitorPortMapping monitorMapping : arModelUtil
				.getElements(DiagnosticMonitorPortMapping.class)) {
			String monitorPortName = monitorMapping.getRPortPrototypeInExecutable().getTargetRPortPrototype()
					.getShortName();
			AdaptiveApplicationSwComponentType applicationComponent = getApplicationSwComponent(
					monitorMapping.getRPortPrototypeInExecutable());

			DiagnosticEvent diagnosticEvent = monitorMapping.getDiagnosticEvent();
			if (diagnosticEvent == null) {
				throw new NoSuchElementException(
						String.format("DiagnosticMonitorPortMapping %s is not referring to a DiagnosticEvent!",
								monitorMapping.getShortName()));
			}

			/* Monitor */
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);
			PPortPrototype pCRbDiagMonitor = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pCRbDiagMonitor.setShortName(createValidShortName(monitorPortName + "__pCRbDiagMonitor"));
			pCRbDiagMonitor = addIfNotContained(applicationComponent.getPorts(), pCRbDiagMonitor);
			pCRbDiagMonitor.setProvidedInterface(cRbDiagMonitor);

			ProvidedUserDefinedServiceInstance providedUserInstanceMonitor = addProvidedUserDefinedInstanceByDiagnosticMonitorPortMapping(
					cRbDiagMonitorInterface, pCRbDiagMonitor, monitorMapping, arxmlResource);
			addServiceToPPortPrototypeMapping(providedUserInstanceMonitor, pCRbDiagMonitor, monitorMapping.getProcess(),
					getPPortPrototypeInExecutableInstanceRefFromRport(monitorMapping.getRPortPrototypeInExecutable()),
					arxmlResource);

			/* Event */
			PPortPrototype pCRbDiagEvent = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pCRbDiagEvent.setShortName(createValidShortName(monitorPortName + "__pCRbDiagEvent"));
			pCRbDiagEvent = addIfNotContained(applicationComponent.getPorts(), pCRbDiagEvent);
			pCRbDiagEvent.setProvidedInterface(cRbDiagEvent);

			ProvidedUserDefinedServiceInstance providedUserInstance = addProvidedUserDefinedInstanceByDiagnosticMonitorPortMapping(
					cRbDiagEventInterface, pCRbDiagEvent, monitorMapping, arxmlResource);
			addServiceToPPortPrototypeMapping(providedUserInstance, pCRbDiagEvent, monitorMapping.getProcess(),
					getPPortPrototypeInExecutableInstanceRefFromRport(monitorMapping.getRPortPrototypeInExecutable()),
					arxmlResource);

			/* Operation Cycle */
			RPortPrototype rCRbDiagOperationCycle = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rCRbDiagOperationCycle.setShortName(createValidShortName(monitorPortName + "__rCRbDiagOperationCycle"));
			rCRbDiagOperationCycle = addIfNotContained(applicationComponent.getPorts(), rCRbDiagOperationCycle);
			rCRbDiagOperationCycle.setRequiredInterface(cRbDiagOperationCycle);

			DiagnosticOperationCycle opCycle = getDiagnosticOperationCycleForEvent(diagnosticEvent);
			RequiredUserDefinedServiceInstance requiredUserInstanceOperationCycle = addRequiredUserDefinedInstanceByDiagnosticOperationCycle(
					cRbDiagOperationCycleInterface, rCRbDiagOperationCycle, opCycle,
					getAssociatedProcess(monitorMapping.getProcess()), arxmlResource);
			addServiceToRPortPrototypeMapping(requiredUserInstanceOperationCycle, rCRbDiagOperationCycle,
					monitorMapping.getProcess(), monitorMapping.getRPortPrototypeInExecutable(), arxmlResource);

			// Find enable conditions related to the Event
			Optional<DiagnosticEnableConditionGroup> maybeEnableConditionGroup = eventToEnableConditionGroupMappings
					.stream().filter(mapping -> mapping.getDiagnosticEvent() == diagnosticEvent)
					// There can be only one Mapping per Event
					.findAny().map(mapping -> mapping.getEnableConditionGroup());
			if (maybeEnableConditionGroup.isPresent()) {
				for (var enableConditionRef : maybeEnableConditionGroup.get().getEnableConditions()) {
					var enableCondition = enableConditionRef.getDiagnosticEnableCondition();

					DiagnosticEnableConditionPortMapping enableConditionMapping = getEnableConditionPortMappingForCondition(
							enableCondition);

					RPortPrototype rCRbDiagCondition = Autosar40Factory.eINSTANCE.createRPortPrototype();
					rCRbDiagCondition.setShortName(createValidShortName(
							monitorPortName + "__rCRbDiagCondition_" + enableCondition.getShortName()));
					rCRbDiagCondition = addIfNotContained(applicationComponent.getPorts(), rCRbDiagCondition);
					rCRbDiagCondition.setRequiredInterface(cRbDiagCondition);

					RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceByEnableConditionPortMapping(
							cRbDiagConditionInterface, rCRbDiagCondition, enableConditionMapping,
							getAssociatedProcess(monitorMapping.getProcess()), arxmlResource);
					addServiceToRPortPrototypeMapping(requiredUserInstance, rCRbDiagCondition,
							monitorMapping.getProcess(), monitorMapping.getRPortPrototypeInExecutable(), arxmlResource);
				}
			}
		}
	}

	/**
	 * get the DiagnosticEnableConditionPortMapping of the condition
	 *
	 * @param event : DiagnosticEnableCondition
	 *
	 */
	private DiagnosticEnableConditionPortMapping getEnableConditionPortMappingForCondition(
			DiagnosticEnableCondition enableCondition) {
		for (DiagnosticEnableConditionPortMapping enableConditionMapping : arModelUtil
				.getElements(DiagnosticEnableConditionPortMapping.class)) {
			if (enableCondition == enableConditionMapping.getEnableCondition()) {
				return enableConditionMapping;
			}
		}

		throw new NoSuchElementException(String.format("Can't find DiagnosticEnableConditionPortMapping for event %s. ",
				enableCondition.getShortName()));
	}

	/**
	 * Add deployment configuration for each configured
	 * DiagnosticOperationCyclePortMapping (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagOperationCycle(final Resource arxmlResource) {
		for (DiagnosticOperationCyclePortMapping operationCyclePortMapping : arModelUtil
				.getElements(DiagnosticOperationCyclePortMapping.class)) {

			String OperationCyclePortName = operationCyclePortMapping.getRPortPrototypeInExecutable()
					.getTargetRPortPrototype().getShortName();
			AdaptiveApplicationSwComponentType applicationComponent = getApplicationSwComponent(
					operationCyclePortMapping.getRPortPrototypeInExecutable());
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);

			RPortPrototype rCRbDiagOperationCycle = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rCRbDiagOperationCycle
					.setShortName(createValidShortName(OperationCyclePortName + "__rCRbDiagOperationCycle"));
			rCRbDiagOperationCycle = addIfNotContained(applicationComponent.getPorts(), rCRbDiagOperationCycle);
			rCRbDiagOperationCycle.setRequiredInterface(cRbDiagOperationCycle);

			RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceByDiagnosticOperationCycle(
					cRbDiagOperationCycleInterface, rCRbDiagOperationCycle, operationCyclePortMapping.getOperationCycle(),
					getAssociatedProcess(operationCyclePortMapping.getProcess()), arxmlResource);
			addServiceToRPortPrototypeMapping(requiredUserInstance, rCRbDiagOperationCycle,
					operationCyclePortMapping.getProcess(), operationCyclePortMapping.getRPortPrototypeInExecutable(),
					arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for each configured DiagnosticEventPortMapping
	 * (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagEvent(final Resource arxmlResource) {
		for (DiagnosticEventPortMapping eventPortMapping : arModelUtil.getElements(DiagnosticEventPortMapping.class)) {
			String eventPortName = eventPortMapping.getRPortPrototypeInExecutable().getTargetRPortPrototype()
					.getShortName();
			AdaptiveApplicationSwComponentType applicationComponent = getApplicationSwComponent(
					eventPortMapping.getRPortPrototypeInExecutable());
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);

			RPortPrototype rCRbDiagEvent = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rCRbDiagEvent.setShortName(createValidShortName(eventPortName + "__rCRbDiagEvent"));
			rCRbDiagEvent = addIfNotContained(applicationComponent.getPorts(), rCRbDiagEvent);
			rCRbDiagEvent.setRequiredInterface(cRbDiagEvent);

			RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceByDiagnosticEventPortMapping(
					cRbDiagEventInterface, rCRbDiagEvent, eventPortMapping, arxmlResource);
			addServiceToRPortPrototypeMapping(requiredUserInstance, rCRbDiagEvent, eventPortMapping.getProcess(),
					eventPortMapping.getRPortPrototypeInExecutable(), arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for each configured
	 * DiagnosticEnableConditionPortMapping (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagCondition(final Resource arxmlResource) {
		for (DiagnosticEnableConditionPortMapping enableConditionPortMapping : arModelUtil
				.getElements(DiagnosticEnableConditionPortMapping.class)) {
			String enableCondtionPortName = enableConditionPortMapping.getRPortPrototypeInExecutable()
					.getTargetRPortPrototype().getShortName();
			AdaptiveApplicationSwComponentType applicationComponent = getApplicationSwComponent(
					enableConditionPortMapping.getRPortPrototypeInExecutable());
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);

			PPortPrototype pCRbDiagCondition = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pCRbDiagCondition.setShortName(createValidShortName(enableCondtionPortName + "__pCRbDiagCondition"));
			pCRbDiagCondition = addIfNotContained(applicationComponent.getPorts(), pCRbDiagCondition);
			pCRbDiagCondition.setProvidedInterface(cRbDiagCondition);

			ProvidedUserDefinedServiceInstance providedUserInstance = addProvidedUserDefinedInstanceByEnableConditionPortMapping(
					cRbDiagConditionInterface, pCRbDiagCondition, enableConditionPortMapping, arxmlResource);
			addServiceToPPortPrototypeMapping(providedUserInstance, pCRbDiagCondition,
					enableConditionPortMapping.getProcess(), getPPortPrototypeInExecutableInstanceRefFromRport(
							enableConditionPortMapping.getRPortPrototypeInExecutable()),
					arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for DTCInformation (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagDTCInformation(final Resource arxmlResource) {
		for (DiagnosticMemoryDestinationPortMapping memoryDestinationPortMapping : arModelUtil
				.getElements(DiagnosticMemoryDestinationPortMapping.class)) {
			String dtcInformationPortName = memoryDestinationPortMapping.getRPortPrototypeInExecutable()
					.getTargetRPortPrototype().getShortName();
			AdaptiveApplicationSwComponentType applicationComponent = getApplicationSwComponent(
					memoryDestinationPortMapping.getRPortPrototypeInExecutable());
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);

			RPortPrototype rCRbDiagDTCInformation = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rCRbDiagDTCInformation
					.setShortName(createValidShortName(dtcInformationPortName + "__rCRbDiagDTCInformation"));
			rCRbDiagDTCInformation = addIfNotContained(applicationComponent.getPorts(), rCRbDiagDTCInformation);
			rCRbDiagDTCInformation.setRequiredInterface(cRbDiagDTCInformation);

			RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceByMemoryDestinationPortMapping(
					cRbDiagDTCInformationInterface, rCRbDiagDTCInformation, memoryDestinationPortMapping,
					arxmlResource);
			addServiceToRPortPrototypeMapping(requiredUserInstance, rCRbDiagDTCInformation,
					memoryDestinationPortMapping.getProcess(),
					memoryDestinationPortMapping.getRPortPrototypeInExecutable(), arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for each configured
	 * DiagnosticExternalAuthenticationPortMapping (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagAuthentication(final Resource arxmlResource) {

		for (DiagnosticExternalAuthenticationPortMapping externalAuthenticationMapping : arModelUtil
				.getElements(DiagnosticExternalAuthenticationPortMapping.class)) {
			String authenticationPortName = externalAuthenticationMapping.getRPortPrototypeInExecutable()
					.getTargetRPortPrototype().getShortName();
			AdaptiveApplicationSwComponentType applicationComponent = getApplicationSwComponent(
					externalAuthenticationMapping.getRPortPrototypeInExecutable());

			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);
			RPortPrototype rAuthentication = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rAuthentication.setShortName(createValidShortName(authenticationPortName + "__rAuthentication"));
			rAuthentication = addIfNotContained(applicationComponent.getPorts(), rAuthentication);
			rAuthentication.setRequiredInterface(authentication);

			RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceByExternalAuthenticationPortMapping(
					authenticationInterface, rAuthentication, externalAuthenticationMapping, arxmlResource);
			addServiceToRPortPrototypeMapping(requiredUserInstance, rAuthentication,
					externalAuthenticationMapping.getProcess(),
					externalAuthenticationMapping.getRPortPrototypeInExecutable(), arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for each configured
	 * DiagnosticExternalAuthenticationPortMapping (rb-dm side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDmAuthentication(final Resource arxmlResource) {
		for (DiagnosticExternalAuthenticationPortMapping externalAuthenticationMapping : arModelUtil
				.getElements(DiagnosticExternalAuthenticationPortMapping.class)) {
			final Collection<Process> processes = arModelUtil.getElements(Process.class);
			for (Process process : processes) {
				if (process.getDesign() != null && process.getDesign().getShortName() == externalAuthenticationMapping
						.getProcess().getShortName()) {
					AdaptiveApplicationSwComponentType applicationSwComponent = findSwComponent(
							DiagnosticServicesComponentFQN);
					applicationSwComponent = addElementSplitToResource(applicationSwComponent, arxmlResource);

					PPortPrototype pAuthentication = Autosar40Factory.eINSTANCE.createPPortPrototype();
					pAuthentication.setShortName(
							createValidShortName("pAuthentication__" + externalAuthenticationMapping.getShortName()));
					pAuthentication = addIfNotContained(applicationSwComponent.getPorts(), pAuthentication);
					pAuthentication.setProvidedInterface(authentication);

					ProvidedUserDefinedServiceInstance providedUserInstance = addProvidedUserDefinedInstanceByExternalAuthenticationPortMapping(
							authenticationInterface, pAuthentication, externalAuthenticationMapping, rbDmProcess,
							arxmlResource);
					addServiceToPPortPrototypeMapping(providedUserInstance, pAuthentication, rbDmProcessDesign,
							getPPortPrototypeInExecutableInstanceRefForRbDmUdsServiceComponent(), arxmlResource);
				}
			}
		}
	}

	/**
	 * Add deployment configuration for each Process that has at least one
	 * DiagnosticService mapping (rb-diag side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDiagDiagnosticServices(final Resource arxmlResource) {
		var serviceInstances = collectDiagnosticServiceInstances();

		for (var entry : serviceInstances.entrySet()) {
			Collections.sort(entry.getValue());
			ProvidedDiagnosticServiceInstance instanceForProcess = entry.getValue().get(0);
			Process process = getAssociatedProcess(instanceForProcess);
			if (null == process) {
				throw new NoSuchElementException(
						String.format("Can't find Process %s. ", instanceForProcess.instanceSpecifier));
			}
			AdaptiveApplicationSwComponentType applicationSwComponent = getApplicationSwComponent(
					instanceForProcess.iref);
			applicationSwComponent = addElementSplitToResource(applicationSwComponent, arxmlResource);

			/* Service Handler */
			PPortPrototype pServiceHandler = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pServiceHandler.setShortName("pServiceHandler");
			pServiceHandler = addIfNotContained(applicationSwComponent.getPorts(), pServiceHandler);
			pServiceHandler.setProvidedInterface(serviceHandler);

			AdminData adminDataServiceIdServiceHandler = createVrteAdminData("Service-Instance-Id",
					String.valueOf(getFnv1aHash(process.getShortName() + "$" + instanceForProcess.instanceSpecifier)));
			String shortNameServiceHandler = createValidShortName(
					instanceForProcess.processDesign.getShortName() + "__" + pServiceHandler.getShortName() + "__"
							+ serviceHandlerInterface.getServiceInterface().getShortName());
			ProvidedUserDefinedServiceInstance providedUserInstanceServiceHandler = addProvidedUserDefinedInstanceGeneric(
					serviceHandlerInterface, pServiceHandler, arxmlResource, adminDataServiceIdServiceHandler, process,
					shortNameServiceHandler);
			addServiceToPPortPrototypeMapping(providedUserInstanceServiceHandler, pServiceHandler,
					instanceForProcess.processDesign, instanceForProcess.iref, arxmlResource);

			/* Conversations */
			RPortPrototype rDiagnosticConversation = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rDiagnosticConversation.setShortName("rDiagnosticConversation");
			rDiagnosticConversation = addIfNotContained(applicationSwComponent.getPorts(), rDiagnosticConversation);
			rDiagnosticConversation.setRequiredInterface(diagnosticConversation);

			for (int i = 0; i < getMaxConversations(); i++) {
				++rConversations;

				AdminData adminDataServiceIdConversion = createVrteAdminData("Service-Instance-Id",
						String.valueOf(rConversations));
				String shortNameConversion = createValidShortName(createValidShortName(
						process.getShortName() + "__" + rDiagnosticConversation.getShortName() + "__"
								+ conversationInterface.getServiceInterface().getShortName() + "__" + rConversations));
				RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceGeneric(
						conversationInterface, rDiagnosticConversation, arxmlResource, process,
						adminDataServiceIdConversion, shortNameConversion);

				addServiceToRPortPrototypeMapping(requiredUserInstance, rDiagnosticConversation,
						instanceForProcess.processDesign,
						getRPortPrototypeInExecutableInstanceRefFromPport(instanceForProcess.iref), arxmlResource);
			}
			rConversations = 0;
		}

		/* ECU reset handler */
		/* Generate one ara::com service instance per ECU reset port. */
		for (DiagnosticServiceGenericMapping serviceGenericMapping : arModelUtil
				.getElements(DiagnosticServiceGenericMapping.class)) {

			DiagnosticServiceInstance serviceInstance = serviceGenericMapping.getDiagnosticServiceInstance();
			if (serviceInstance instanceof DiagnosticEcuReset) {
				ProvidedDiagnosticServiceInstance instanceForProcess = new ProvidedDiagnosticServiceInstance(
						serviceGenericMapping.getPPortPrototypeInExecutable(), serviceGenericMapping.getProcess());

				Process process = getAssociatedProcess(instanceForProcess);
				if (null == process) {
					throw new NoSuchElementException(
							String.format("Can't find Process %s. ", instanceForProcess.instanceSpecifier));
				}

				AdaptiveApplicationSwComponentType applicationSwComponent = getApplicationSwComponent(
						instanceForProcess.iref);
				applicationSwComponent = addElementSplitToResource(applicationSwComponent, arxmlResource);

				PPortPrototype pEcuResetHandler = Autosar40Factory.eINSTANCE.createPPortPrototype();

				String ecuResetPortName = serviceGenericMapping.getPPortPrototypeInExecutable()
						.getTargetPPortPrototype().getShortName();

				pEcuResetHandler.setShortName(ecuResetPortName + "__pEcuResetHandler");
				pEcuResetHandler = addIfNotContained(applicationSwComponent.getPorts(), pEcuResetHandler);
				pEcuResetHandler.setProvidedInterface(ecuResetHandler);

				AdminData adminDataServiceIdEcuResetHandler = createVrteAdminData("Service-Instance-Id", String
						.valueOf(getFnv1aHash(process.getShortName() + "$" + instanceForProcess.instanceSpecifier)));

				String shortNameEcuResetHandler = createValidShortName(
						instanceForProcess.processDesign.getShortName() + "__" + pEcuResetHandler.getShortName() + "__"
								+ ecuResetHandlerInterface.getServiceInterface().getShortName());
				ProvidedUserDefinedServiceInstance providedUserInstanceEcuResetHandler = addProvidedUserDefinedInstanceGeneric(
						ecuResetHandlerInterface, pEcuResetHandler, arxmlResource, adminDataServiceIdEcuResetHandler,
						process, shortNameEcuResetHandler);
				addServiceToPPortPrototypeMapping(providedUserInstanceEcuResetHandler, pEcuResetHandler,
						instanceForProcess.processDesign, instanceForProcess.iref, arxmlResource);
			}
		}
	}

	/**
	 * Add deployment configuration for each configured
	 * DiagnosticOperationCyclePortMapping (rb-dm side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDmEventManagementOperationCycle(final Resource arxmlResource) {
		for (DiagnosticOperationCycle opCycle : arModelUtil
				.getElements(DiagnosticOperationCycle.class)) {
			String operationCycleShortName = opCycle.getShortName();

			AdaptiveApplicationSwComponentType applicationComponent = findSwComponent(
					DiagnosticEventManagementComponentFQN);
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);

			PPortPrototype pCRbDiagOperationCycle = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pCRbDiagOperationCycle
					.setShortName(createValidShortName(operationCycleShortName + "__pCRbDiagOperationCycle"));
			pCRbDiagOperationCycle = addIfNotContained(applicationComponent.getPorts(), pCRbDiagOperationCycle);
			pCRbDiagOperationCycle.setProvidedInterface(cRbDiagOperationCycle);

			ProvidedUserDefinedServiceInstance providedUserInstance = addProvidedUserDefinedInstanceByDiagnosticOperationCycle(
					cRbDiagOperationCycleInterface, pCRbDiagOperationCycle, opCycle, rbDmProcess,
					arxmlResource);
			addServiceToPPortPrototypeMapping(providedUserInstance, pCRbDiagOperationCycle, rbDmProcessDesign,
					getPPortPrototypeInExecutableInstanceRefForRbDmEventManagementComponent(), arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for each configured DiagnosticMonitorPortMapping
	 * (rb-dm side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDmEventManagementMonitor(final Resource arxmlResource) {
		for (DiagnosticMonitorPortMapping monitorPortMapping : arModelUtil
				.getElements(DiagnosticMonitorPortMapping.class)) {

			AdaptiveApplicationSwComponentType applicationComponent = findSwComponent(
					DiagnosticEventManagementComponentFQN);
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);
			RPortPrototype rCRbDiagnosticMonitor = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rCRbDiagnosticMonitor.setShortName(
					createValidShortName(monitorPortMapping.getDiagnosticEvent().getShortName() + "__rCRbDiagMonitor"));
			rCRbDiagnosticMonitor = addIfNotContained(applicationComponent.getPorts(), rCRbDiagnosticMonitor);
			rCRbDiagnosticMonitor.setRequiredInterface(cRbDiagMonitor);

			RequiredUserDefinedServiceInstance requiredUserInstance = addRequiredUserDefinedInstanceByDiagnosticMonitorPortMapping(
					cRbDiagMonitorInterface, rCRbDiagnosticMonitor, monitorPortMapping, rbDmProcess, arxmlResource);
			addServiceToRPortPrototypeMapping(requiredUserInstance, rCRbDiagnosticMonitor, rbDmProcessDesign,
					getRPortPrototypeInExecutableInstanceRefForRbDmEventManagementComponent(), arxmlResource);
		}
	}

	/**
	 * Add deployment configuration for each Process that has at least one
	 * EventManagement mapping (rb-dm side)
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDmEventManagementDTCInformation(final Resource arxmlResource) {
		for (DiagnosticMemoryDestinationPortMapping memoryDestinationPortMapping : arModelUtil
				.getElements(DiagnosticMemoryDestinationPortMapping.class)) {
			String memoryDestinationShortName = memoryDestinationPortMapping.getMemoryDestination().getShortName();

			AdaptiveApplicationSwComponentType applicationComponent = findSwComponent(
					DiagnosticEventManagementComponentFQN);
			applicationComponent = addElementSplitToResource(applicationComponent, arxmlResource);

			PPortPrototype pCRbDiagDTCInformation = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pCRbDiagDTCInformation
					.setShortName(createValidShortName(memoryDestinationShortName + "__pCRbDiagDTCInformation"));
			pCRbDiagDTCInformation = addIfNotContained(applicationComponent.getPorts(), pCRbDiagDTCInformation);
			pCRbDiagDTCInformation.setProvidedInterface(cRbDiagDTCInformation);

			ProvidedUserDefinedServiceInstance providedUserInstance = addProvidedUserDefinedInstanceByMemoryDestinationPortMapping(
					cRbDiagDTCInformationInterface, pCRbDiagDTCInformation, memoryDestinationPortMapping, rbDmProcess,
					arxmlResource);
			addServiceToPPortPrototypeMapping(providedUserInstance, pCRbDiagDTCInformation, rbDmProcessDesign,
					getPPortPrototypeInExecutableInstanceRefForRbDmEventManagementComponent(), arxmlResource);
		}
	}

	private long getMaxConversations() {
		Long maxConversations = (long) 1;
		for (DiagnosticContributionSet diagContributionSet : arModelUtil.getElements(DiagnosticContributionSet.class)) {
			for (Sdg sdg : diagContributionSet.getAdminData().getSdgs()) {
				for (Sdg subSdgLvl1 : sdg.getSdgContentsType().getSdgs()) {
					for (Sd sd : subSdgLvl1.getSdgContentsType().getSds()) {
						if (sd.getGid().equals("maxConversations")) {
							maxConversations = Long.parseLong(sd.getValue());
							return maxConversations;
						}
					}
				}
			}
		}
		return maxConversations;
	}

	/**
	 * generate fnv1a hash
	 *
	 * @param f_input string for which hash will be generated
	 */
	private static long getFnv1aHash(String f_input) {
		long s_FNV_offset_basis = 2166136261L;
		long s_FNV_prime = 16777619;

		long hash = s_FNV_offset_basis;

		for (char byteChar : f_input.toCharArray()) {
			hash ^= byteChar;
			hash = (hash * s_FNV_prime) & 0xFFFFFFFFL;
		}

		return hash;
	}

	/**
	 * Find the rb-dm process
	 */
	private Process findRbDmProcess(ProcessDesign rbDmProcessDesign) {
		final Collection<Process> processes = arModelUtil.getElements(Process.class);
		for (Process process : processes) {
			if (process.getDesign() != null && process.getDesign() == rbDmProcessDesign) {
				return process;
			}
		}
		throw new NoSuchElementException(String.format(
				"Can't find process rb_dm. Please make sure that the Process for rb_dm exists and that its \"design\" attribute refers to \"%s\"",
				RbDmProcessDesignFQN));
	}

	/**
	 * Add deployment configuration for offerservicegrants.
	 *
	 * @param providedUserInstance reference of this container will be added as
	 *                             serviceInstance ref
	 * @param arxmlResource        The file to save to
	 */
	private void addComOfferServiceGrant(ProvidedUserDefinedServiceInstance providedUserInstance,
			Process processInstance, Resource arxmlResource) {
		ComOfferServiceGrant offerServiceGrant = Autosar40Factory.eINSTANCE.createComOfferServiceGrant();
		offerServiceGrant
				.setShortName(createValidShortName(providedUserInstance.getShortName() + "_OfferServiceGrant"));
		getDeploymentPackage().getElements().add(offerServiceGrant);
		offerServiceGrant = addElementSplitToResource(offerServiceGrant, arxmlResource);
		offerServiceGrant.setServiceInstance(providedUserInstance);

		IamModuleInstantiation iamInstance = getIamModuleInstantiation(processInstance, arxmlResource);
		addIfNotContained(iamInstance.getGrants(), offerServiceGrant);

		ServiceInterfaceDeployment userDefinedServiceDeployment = providedUserInstance.getServiceInterfaceDeployment();
		Collection<ServiceFieldDeployment> serviceFieldDeployments = userDefinedServiceDeployment.getFieldDeployments();
		for (ServiceFieldDeployment serviceFieldDeployment : serviceFieldDeployments) {
			logger.logInfo(String.format("serviceFieldDeployment %s", serviceFieldDeployment.getShortName()));
			ComFieldGrant fieldGrant = Autosar40Factory.eINSTANCE.createComFieldGrant();
			fieldGrant.setShortName(createValidShortName(
					providedUserInstance.getShortName() + "_" + serviceFieldDeployment.getShortName() + "_FieldGrant"));
			fieldGrant = addIfNotContained(getDeploymentPackage().getElements(), fieldGrant);
			fieldGrant = addElementSplitToResource(fieldGrant, arxmlResource);
			fieldGrant.setServiceDeployment(serviceFieldDeployment);
			fieldGrant.setServiceInstance(providedUserInstance);
			addIfNotContained(iamInstance.getGrants(), fieldGrant);
		}
		Collection<ServiceMethodDeployment> serviceMethodDeployments = userDefinedServiceDeployment
				.getMethodDeployments();
		for (ServiceMethodDeployment serviceMethodDeployment : serviceMethodDeployments) {
			logger.logInfo(String.format("serviceFieldDeployment %s", serviceMethodDeployment.getShortName()));
			ComMethodGrant methodGrant = Autosar40Factory.eINSTANCE.createComMethodGrant();
			methodGrant.setShortName(createValidShortName(providedUserInstance.getShortName() + "_"
					+ serviceMethodDeployment.getShortName() + "_MethodGrant"));
			methodGrant = addIfNotContained(getDeploymentPackage().getElements(), methodGrant);
			methodGrant = addElementSplitToResource(methodGrant, arxmlResource);
			methodGrant.setServiceDeployment(serviceMethodDeployment);
			methodGrant.setServiceInstance(providedUserInstance);
			addIfNotContained(iamInstance.getGrants(), methodGrant);
		}
		Collection<ServiceEventDeployment> serviceEventDeployments = userDefinedServiceDeployment.getEventDeployments();
		for (ServiceEventDeployment serviceEventDeployment : serviceEventDeployments) {
			ComEventGrant eventGrant = Autosar40Factory.eINSTANCE.createComEventGrant();
			eventGrant.setShortName(createValidShortName(
					providedUserInstance.getShortName() + "_" + serviceEventDeployment.getShortName() + "_FieldGrant"));
			eventGrant = addIfNotContained(getDeploymentPackage().getElements(), eventGrant);
			eventGrant = addElementSplitToResource(eventGrant, arxmlResource);
			eventGrant.setServiceDeployment(serviceEventDeployment);
			eventGrant.setServiceInstance(providedUserInstance);
			addIfNotContained(iamInstance.getGrants(), eventGrant);
		}
	}

	/**
	 * Helper function to get process for ProvidedDiagnosticServiceInstance.
	 *
	 * @param instanceForProcess instance of ProvidedDiagnosticServiceInstance for
	 *                           which process needs to be found.
	 */
	private Process getAssociatedProcess(ProvidedDiagnosticServiceInstance instanceForProcess) {
		final Collection<Process> processes = arModelUtil.getElements(Process.class);
		for (var process : processes) {
			if (process.getDesign() != null && process.getDesign() == instanceForProcess.processDesign) {
				return process;
			}
		}
		return null;
	}

	/**
	 * Helper function to get process for ProcessDesign.
	 *
	 * @param instanceForProcess instance of ProvidedDiagnosticServiceInstance for
	 *                           which process needs to be found.
	 */
	private Process getAssociatedProcess(ProcessDesign processDesign) {
		final Collection<Process> processes = arModelUtil.getElements(Process.class);
		for (var process : processes) {
			if (process.getDesign() != null && process.getDesign().getShortName() == processDesign.getShortName()) {
				return process;
			}
		}
		return null;
	}

	/**
	 * Helper function to get Machine instance from give process container.
	 *
	 * @param processInstance : Instance of Process container which is referred in
	 *                        ProcessToMachineMapping to get Machine instance
	 */
	private Machine getAssociatedMachine(Process processInstance) {
		Collection<ProcessToMachineMapping> processToMachineMappings = arModelUtil
				.getElements(ProcessToMachineMapping.class);
		for (ProcessToMachineMapping processToMachineMapping : processToMachineMappings) {
			if (processToMachineMapping.getProcess() == processInstance) {
				return processToMachineMapping.getMachine();
			}
		}
		return null;
	}

	/**
	 * Helper function to get Identity and access management instance from give
	 * process
	 *
	 * @param processInstance : Instance of Process container which is referred in
	 *                        ProcessToMachineMapping to get Machine instance
	 * @param arxmlResource   : the file to save to
	 */
	private IamModuleInstantiation getIamModuleInstantiation(Process processInstance, Resource arxmlResource) {

		Machine machine = getAssociatedMachine(processInstance);
		if (null == machine) {
			throw new NoSuchElementException(String.format(
					"getIamModuleInstantiation: Can't find Process to machine mapping for processInstance %s. ",
					processInstance.getShortName()));
		}

		Collection<AdaptiveModuleInstantiation> moduleInstantiations = machine.getModuleInstantiations();
		for (AdaptiveModuleInstantiation moduleInstantiation : moduleInstantiations) {
			if (moduleInstantiation instanceof IamModuleInstantiation) {
				var iamInstantiation = (IamModuleInstantiation) moduleInstantiation;
				machine = addElementSplitToResource(machine, arxmlResource);
				addIfNotContained(machine.getModuleInstantiations(), iamInstantiation);
				return iamInstantiation;
			}
		}

		logger.logInfo(String.format(
				"IamInstantiation not found. Creating new for machine %s. IamInstantiation ShortName : %s ",
				machine.getShortName(), machine.getShortName() + "_IAM"));
		var iamModuleInstantiation = Autosar40Factory.eINSTANCE.createIamModuleInstantiation();
		iamModuleInstantiation.setShortName(createValidShortName(machine.getShortName() + "_IAM"));
		getDeploymentPackage().getElements().add(machine);
		machine.getModuleInstantiations().add(iamModuleInstantiation);
		machine = addElementSplitToResource(machine, arxmlResource);
		return iamModuleInstantiation;
	}

	/**
	 * Add deployment configuration for findservicegrants.
	 *
	 * @param requiredUserInstance reference of this container will be added as
	 *                             serviceInstance ref
	 * @param arxmlResource        The file to save to
	 */
	private void addComFindServiceGrant(RequiredUserDefinedServiceInstance requiredUserInstance,
			Process processInstance, Resource arxmlResource) {
		ComFindServiceGrant findServiceGrant = Autosar40Factory.eINSTANCE.createComFindServiceGrant();
		findServiceGrant.setShortName(createValidShortName(requiredUserInstance.getShortName() + "_FindServiceGrant"));
		getDeploymentPackage().getElements().add(findServiceGrant);
		findServiceGrant = addElementSplitToResource(findServiceGrant, arxmlResource);
		findServiceGrant.setServiceInstance(requiredUserInstance);

		IamModuleInstantiation iamInstance = getIamModuleInstantiation(processInstance, arxmlResource);
		addIfNotContained(iamInstance.getGrants(), findServiceGrant);

		ServiceInterfaceDeployment userDefinedServiceDeployment = requiredUserInstance.getServiceInterfaceDeployment();
		Collection<ServiceFieldDeployment> serviceFieldDeployments = userDefinedServiceDeployment.getFieldDeployments();
		for (ServiceFieldDeployment serviceFieldDeployment : serviceFieldDeployments) {
			ComFieldGrant fieldGrant = Autosar40Factory.eINSTANCE.createComFieldGrant();
			fieldGrant.setShortName(createValidShortName(
					requiredUserInstance.getShortName() + "_" + serviceFieldDeployment.getShortName() + "_FieldGrant"));
			fieldGrant = addIfNotContained(getDeploymentPackage().getElements(), fieldGrant);
			fieldGrant = addElementSplitToResource(fieldGrant, arxmlResource);
			fieldGrant.setServiceDeployment(serviceFieldDeployment);
			fieldGrant.setServiceInstance(requiredUserInstance);
			addIfNotContained(iamInstance.getGrants(), fieldGrant);
		}
		Collection<ServiceMethodDeployment> serviceMethodDeployments = userDefinedServiceDeployment
				.getMethodDeployments();
		for (ServiceMethodDeployment serviceMethodDeployment : serviceMethodDeployments) {
			ComMethodGrant methodGrant = Autosar40Factory.eINSTANCE.createComMethodGrant();
			methodGrant.setShortName(createValidShortName(requiredUserInstance.getShortName() + "_"
					+ serviceMethodDeployment.getShortName() + "_MethodGrant"));
			methodGrant = addIfNotContained(getDeploymentPackage().getElements(), methodGrant);
			methodGrant = addElementSplitToResource(methodGrant, arxmlResource);
			methodGrant.setServiceDeployment(serviceMethodDeployment);
			methodGrant.setServiceInstance(requiredUserInstance);
			EList<Grant> grantlist = iamInstance.getGrants();
			methodGrant = addIfNotContained(grantlist, methodGrant);
		}
		Collection<ServiceEventDeployment> serviceEventDeployments = userDefinedServiceDeployment.getEventDeployments();
		for (ServiceEventDeployment serviceEventDeployment : serviceEventDeployments) {
			ComEventGrant eventGrant = Autosar40Factory.eINSTANCE.createComEventGrant();
			eventGrant.setShortName(createValidShortName(
					requiredUserInstance.getShortName() + "_" + serviceEventDeployment.getShortName() + "_FieldGrant"));
			eventGrant = addIfNotContained(getDeploymentPackage().getElements(), eventGrant);
			eventGrant = addElementSplitToResource(eventGrant, arxmlResource);
			eventGrant.setServiceDeployment(serviceEventDeployment);
			eventGrant.setServiceInstance(requiredUserInstance);
			addIfNotContained(iamInstance.getGrants(), eventGrant);
		}
	}

	/**
	 * helper to create a valid shortName
	 *
	 * @param shortName : shortName
	 */
	private static String createValidShortName(String shortName) {
		final int MAX_SHORT_NAME_LENGTH = 127;
		if (shortName.length() <= MAX_SHORT_NAME_LENGTH) {
			return shortName;
		}
		// create a hash of the to long short name and add it to the end of the
		// truncated short name assuring that the resulting short name length is 127
		return String.format("%.117s__%08x", shortName, getFnv1aHash(shortName));
	}

	/**
	 * add RequiredUserDefinedServiceInstance based on external authentication port
	 * mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param rPort            : RPortPrototype
	 * @param mapping          : T type of mapping
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceByExternalAuthenticationPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort, T mapping,
			Resource arxmlResource) {
		if (!(mapping instanceof DiagnosticExternalAuthenticationPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of External Authentication Type.", mapping.getShortName()));
		}

		var externalAuthMapping = (DiagnosticExternalAuthenticationPortMapping) mapping;
		Process process = getAssociatedProcess(externalAuthMapping.getProcess());
		if (null == process) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", externalAuthMapping.getProcess().getShortName()));
		}

		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(process.getShortName() + "$"
						+ getInstanceSpecifier(externalAuthMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				rPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addRequiredUserDefinedInstanceGeneric(serviceInterface, rPort, arxmlResource, process,
				adminDataServiceId, shortName);
	}

	/**
	 * add RequiredUserDefinedServiceInstance based on memory destination port
	 * mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param rPort            : RPortPrototype
	 * @param mapping          : T type of mapping
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceByMemoryDestinationPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort, T mapping,
			Resource arxmlResource) {
		if (!(mapping instanceof DiagnosticMemoryDestinationPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of Memory desination Type.", mapping.getShortName()));
		}

		var memoryDestinationMapping = (DiagnosticMemoryDestinationPortMapping) mapping;
		Process process = getAssociatedProcess(memoryDestinationMapping.getProcess());
		if (null == process) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", memoryDestinationMapping.getProcess().getShortName()));
		}
		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(process.getShortName() + "$"
						+ getInstanceSpecifier(memoryDestinationMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				rPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addRequiredUserDefinedInstanceGeneric(serviceInterface, rPort, arxmlResource, process,
				adminDataServiceId, shortName);
	}

	/**
	 * add RequiredUserDefinedServiceInstance based on Operation cycle port mapping
	 *
	 * @param serviceInterface         : UserDefinedServiceInterfaceDeployment
	 * @param rPort                    : RPortPrototype
	 * @param DiagnosticOperationCycle : Diagnostic Operation Cycle
	 * @param process                  : Process
	 * @param arxmlResource            : the file to save to
	 */
	private <T extends DiagnosticSwMapping> RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceByDiagnosticOperationCycle(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort,
			DiagnosticOperationCycle opCycle, Process process, Resource arxmlResource) {

		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(opCycle.getShortName())));
		String shortName = createValidShortName(
				rPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addRequiredUserDefinedInstanceGeneric(serviceInterface, rPort, arxmlResource, process,
				adminDataServiceId, shortName);
	}

	/**
	 * add RequiredUserDefinedServiceInstance based on diagnostic monitor port
	 * mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param rPort            : RPortPrototype
	 * @param mapping          : T type of mapping
	 * @param process          : Process
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceByDiagnosticMonitorPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort, T mapping, Process process,
			Resource arxmlResource) {
		if (!(mapping instanceof DiagnosticMonitorPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of diagnostic monitor Type.", mapping.getShortName()));
		}

		var diagnosticMonitorMapping = (DiagnosticMonitorPortMapping) mapping;
		Process monitorProcess = getAssociatedProcess(diagnosticMonitorMapping.getProcess());
		if (null == monitorProcess) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", diagnosticMonitorMapping.getProcess().getShortName()));
		}
		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(monitorProcess.getShortName() + "$"
						+ getInstanceSpecifier(diagnosticMonitorMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				rPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addRequiredUserDefinedInstanceGeneric(serviceInterface, rPort, arxmlResource, process,
				adminDataServiceId, shortName);
	}

	/**
	 * add RequiredUserDefinedServiceInstance based on diagnostic event port mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param rPort            : RPortPrototype
	 * @param mapping          : T type of mapping
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceByDiagnosticEventPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort, T mapping,
			Resource arxmlResource) {
		if (!(mapping instanceof DiagnosticEventPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of diagnostic event Type.", mapping.getShortName()));
		}

		var diagnosticEventMapping = (DiagnosticEventPortMapping) mapping;
		Process process = getAssociatedProcess(diagnosticEventMapping.getProcess());
		if (null == process) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", diagnosticEventMapping.getProcess().getShortName()));
		}

		// here to make sure that both provide and required port have the same
		// instance-id
		// get the monitor port mapping of the diagnostic event
		var monitorMapping = getMonitorPortMappingForEvent(diagnosticEventMapping.getDiagnosticEvent());
		Process monitorProcess = getAssociatedProcess(monitorMapping.getProcess());
		if (null == monitorProcess) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", monitorMapping.getProcess().getShortName()));
		}
		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(monitorProcess.getShortName() + "$"
						+ getInstanceSpecifier(monitorMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				rPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addRequiredUserDefinedInstanceGeneric(serviceInterface, rPort, arxmlResource, process,
				adminDataServiceId, shortName);
	}

	/**
	 * get the DiagnosticMonitorPortMapping of the event
	 *
	 * @param event : DiagnosticEvent
	 *
	 */
	private DiagnosticMonitorPortMapping getMonitorPortMappingForEvent(DiagnosticEvent event) {

		for (DiagnosticMonitorPortMapping monitorMapping : arModelUtil
				.getElements(DiagnosticMonitorPortMapping.class)) {

			if (event == monitorMapping.getDiagnosticEvent()) {
				return monitorMapping;
			}
		}

		throw new NoSuchElementException(
				String.format("Can't find DiagnosticMonitorPortMapping for event %s. ", event.getShortName()));
	}

	/**
	 * get the DiagnosticOperationCycle of the event
	 *
	 * @param diagnosticEvent : DiagnosticEvent
	 *
	 */
	private DiagnosticOperationCycle getDiagnosticOperationCycleForEvent(DiagnosticEvent diagnosticEvent) {

		for (DiagnosticEventToOperationCycleMapping eventToOperationCycleMapping : arModelUtil
				.getElements(DiagnosticEventToOperationCycleMapping.class)) {
			if (eventToOperationCycleMapping.getDiagnosticEvent() == diagnosticEvent) {

				return eventToOperationCycleMapping.getOperationCycle();
			}
		}
		throw new NoSuchElementException(String.format("Can't find DiagnosticOperationCyclePortMapping for event %s. ",
				diagnosticEvent.getShortName()));
	}

	/**
	 * add RequiredUserDefinedServiceInstance.
	 *
	 * @param serviceInterface   : UserDefinedServiceInterfaceDeployment
	 * @param rPort              : RPortPrototype
	 * @param arxmlResource      : the file to save to
	 * @param adminDataServiceId : AdminData
	 * @param process            : Process
	 * @param shortName          : short name for required user service instance
	 */
	private RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceGeneric(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort, Resource arxmlResource,
			Process process, AdminData adminDataServiceId, String shortName) {

		RequiredUserDefinedServiceInstance requiredUserInstance = Autosar40Factory.eINSTANCE
				.createRequiredUserDefinedServiceInstance();
		requiredUserInstance.setShortName(shortName);
		getDeploymentPackage().getElements().add(requiredUserInstance);
		requiredUserInstance = addElementSplitToResource(requiredUserInstance, arxmlResource);
		requiredUserInstance.setServiceInterfaceDeployment(serviceInterface);
		requiredUserInstance.setAdminData(adminDataServiceId);
		addComFindServiceGrant(requiredUserInstance, process, arxmlResource);
		return requiredUserInstance;
	}

	/**
	 * add ProvidedUserDefinedServiceInstance based on external authentication port
	 * mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param pPort            : PPortPrototype
	 * @param mapping          : T type of mapping
	 * @param process          : Process
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> ProvidedUserDefinedServiceInstance addProvidedUserDefinedInstanceByExternalAuthenticationPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, PPortPrototype pPort, T mapping, Process process,
			Resource arxmlResource) {
		if (!(mapping instanceof DiagnosticExternalAuthenticationPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of External Authentication Type.", mapping.getShortName()));
		}

		var externalAuthMapping = (DiagnosticExternalAuthenticationPortMapping) mapping;
		Process externalAuthenticationProcess = getAssociatedProcess(externalAuthMapping.getProcess());
		if (null == externalAuthenticationProcess) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", externalAuthMapping.getProcess().getShortName()));
		}

		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(externalAuthenticationProcess.getShortName() + "$"
						+ getInstanceSpecifier(externalAuthMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				pPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addProvidedUserDefinedInstanceGeneric(serviceInterface, pPort, arxmlResource, adminDataServiceId,
				process, shortName);
	}

	/**
	 * add ProvidedUserDefinedServiceInstance based on memory destination port
	 * mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param pPort            : PPortPrototype
	 * @param mapping          : T type of mapping
	 * @param process          : Process
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> ProvidedUserDefinedServiceInstance addProvidedUserDefinedInstanceByMemoryDestinationPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, PPortPrototype pPort, T mapping, Process process,
			Resource arxmlResource) {
		if (!(mapping instanceof DiagnosticMemoryDestinationPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of Memory desination Type.", mapping.getShortName()));
		}

		var memoryDestinationMapping = (DiagnosticMemoryDestinationPortMapping) mapping;
		Process memoryDestinationProcess = getAssociatedProcess(memoryDestinationMapping.getProcess());
		if (null == memoryDestinationProcess) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", memoryDestinationMapping.getProcess().getShortName()));
		}
		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(memoryDestinationProcess.getShortName() + "$"
						+ getInstanceSpecifier(memoryDestinationMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				pPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addProvidedUserDefinedInstanceGeneric(serviceInterface, pPort, arxmlResource, adminDataServiceId,
				process, shortName);
	}

	/**
	 * add ProvidedUserDefinedServiceInstance based on Operation cycle port mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param pPort            : PPortPrototype
	 * @param mapping          : T type of mapping
	 * @param process          : Process
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> ProvidedUserDefinedServiceInstance addProvidedUserDefinedInstanceByDiagnosticOperationCycle(
			UserDefinedServiceInterfaceDeployment serviceInterface, PPortPrototype pPort, DiagnosticOperationCycle opCycle, Process process,
			Resource arxmlResource) {
		String adminDataServiceIdValue = String.valueOf(getFnv1aHash(opCycle.getShortName() ));
		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id", adminDataServiceIdValue);

		String shortName = createValidShortName(
				pPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addProvidedUserDefinedInstanceGeneric(serviceInterface, pPort, arxmlResource, adminDataServiceId,
				process, shortName);
	}

	/**
	 * add ProvidedUserDefinedServiceInstance based on enable condition port mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param pPort            : PPortPrototype
	 * @param mapping          : T type of mapping
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> ProvidedUserDefinedServiceInstance addProvidedUserDefinedInstanceByEnableConditionPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, PPortPrototype pPort, T mapping,
			Resource arxmlResource) {
		logger.logInfo(String.format("serviceInterface: %s", serviceInterface.getShortName()));
		if (!(mapping instanceof DiagnosticEnableConditionPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of Enable condition Type.", mapping.getShortName()));
		}

		var enableConditionMapping = (DiagnosticEnableConditionPortMapping) mapping;
		Process process = getAssociatedProcess(enableConditionMapping.getProcess());
		if (null == process) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", enableConditionMapping.getProcess().getShortName()));
		}

		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(process.getShortName() + "$"
						+ getInstanceSpecifier(enableConditionMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				pPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addProvidedUserDefinedInstanceGeneric(serviceInterface, pPort, arxmlResource, adminDataServiceId,
				process, shortName);
	}

	/**
	 * add RequiredUserDefinedServiceInstance based on enable condition port mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param rPort            : RPortPrototype
	 * @param mapping          : T type of mapping
	 * @param process          : Process
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> RequiredUserDefinedServiceInstance addRequiredUserDefinedInstanceByEnableConditionPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, RPortPrototype rPort, T mapping, Process process,
			Resource arxmlResource) {
		logger.logInfo(String.format("serviceInterface: %s", serviceInterface.getShortName()));

		if (!(mapping instanceof DiagnosticEnableConditionPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of Enable condition Type.", mapping.getShortName()));
		}

		var enableConditionMapping = (DiagnosticEnableConditionPortMapping) mapping;
		Process enableConditionProcess = getAssociatedProcess(enableConditionMapping.getProcess());

		if (null == enableConditionProcess) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", enableConditionMapping.getProcess().getShortName()));
		}

		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(enableConditionProcess.getShortName() + "$"
						+ getInstanceSpecifier(enableConditionMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				rPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());

		return addRequiredUserDefinedInstanceGeneric(serviceInterface, rPort, arxmlResource, process,
				adminDataServiceId, shortName);
	}

	/**
	 * add ProvidedUserDefinedServiceInstance based on diagnostic monitor port
	 * mapping
	 *
	 * @param serviceInterface : UserDefinedServiceInterfaceDeployment
	 * @param pPort            : PPortPrototype
	 * @param mapping          : T type of mapping
	 * @param arxmlResource    : the file to save to
	 */
	private <T extends DiagnosticSwMapping> ProvidedUserDefinedServiceInstance addProvidedUserDefinedInstanceByDiagnosticMonitorPortMapping(
			UserDefinedServiceInterfaceDeployment serviceInterface, PPortPrototype pPort, T mapping,
			Resource arxmlResource) {
		logger.logInfo(String.format("serviceInterface: %s", serviceInterface.getShortName()));
		if (!(mapping instanceof DiagnosticMonitorPortMapping)) {
			throw new NoSuchElementException(
					String.format("Mapping %s is not of Enable condition Type.", mapping.getShortName()));
		}

		var diagnosticMonitorMapping = (DiagnosticMonitorPortMapping) mapping;
		Process process = getAssociatedProcess(diagnosticMonitorMapping.getProcess());
		if (null == process) {
			throw new NoSuchElementException(
					String.format("Can't find Process %s. ", diagnosticMonitorMapping.getProcess().getShortName()));
		}
		AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id",
				String.valueOf(getFnv1aHash(process.getShortName() + "$"
						+ getInstanceSpecifier(diagnosticMonitorMapping.getRPortPrototypeInExecutable()))));
		String shortName = createValidShortName(
				pPort.getShortName() + "__" + serviceInterface.getServiceInterface().getShortName());
		return addProvidedUserDefinedInstanceGeneric(serviceInterface, pPort, arxmlResource, adminDataServiceId,
				process, shortName);
	}

	/**
	 * add ProvidedUserDefinedServiceInstance.
	 *
	 * @param serviceInterface   : UserDefinedServiceInterfaceDeployment
	 * @param pPort              : PPortPrototype
	 * @param arxmlResource      : the file to save to
	 * @param adminDataServiceId : AdminData
	 * @param process            : Process
	 * @param shortName          : short name for provided user service instance
	 */
	private ProvidedUserDefinedServiceInstance addProvidedUserDefinedInstanceGeneric(
			UserDefinedServiceInterfaceDeployment serviceInterface, PPortPrototype pPort, Resource arxmlResource,
			AdminData adminDataServiceId, Process process, String shortName) {
		ProvidedUserDefinedServiceInstance providedUserInstance = Autosar40Factory.eINSTANCE
				.createProvidedUserDefinedServiceInstance();
		providedUserInstance.setShortName(shortName);
		getDeploymentPackage().getElements().add(providedUserInstance);
		providedUserInstance = addElementSplitToResource(providedUserInstance, arxmlResource);
		providedUserInstance.setServiceInterfaceDeployment(serviceInterface);
		providedUserInstance.setAdminData(adminDataServiceId);
		addComOfferServiceGrant(providedUserInstance, process, arxmlResource);
		return providedUserInstance;
	}

	/**
	 * add ServiceInstanceToPortPrototypeMapping for
	 * RequiredUserDefinedServiceInstance
	 *
	 * @param requiredServiceInstance : RequiredUserDefinedServiceInstance
	 * @param pPort                   : PPortPrototype
	 * @param processDesign           : ProcessDesign
	 * @param iref                    : RPortPrototypeInExecutableInstanceRef
	 * @param arxmlResource           : the file to save to
	 */
	private void addServiceToRPortPrototypeMapping(RequiredUserDefinedServiceInstance requiredServiceInstance,
			RPortPrototype port, ProcessDesign processDesign, RPortPrototypeInExecutableInstanceRef iref,
			Resource arxmlResource) {

		Process process = getAssociatedProcess(processDesign);
		if (null == process) {
			throw new NoSuchElementException(String.format("Can't find Process %s. ", processDesign.getShortName()));
		}

		ServiceInstanceToPortPrototypeMapping serviceToPortMapping = Autosar40Factory.eINSTANCE
				.createServiceInstanceToPortPrototypeMapping();
		serviceToPortMapping
				.setShortName(createValidShortName(requiredServiceInstance.getShortName() + "__PortMapping"));
		getDeploymentPackage().getElements().add(serviceToPortMapping);
		serviceToPortMapping = addElementSplitToResource(serviceToPortMapping, arxmlResource);
		serviceToPortMapping.setServiceInstance(requiredServiceInstance);
		serviceToPortMapping.setProcess(process);
		serviceToPortMapping.setProcessDesign(processDesign);
		PortPrototypeInExecutableInstanceRef exeRef = Autosar40Factory.eINSTANCE
				.createPortPrototypeInExecutableInstanceRef();
		exeRef.setTargetPortPrototype(port);
		exeRef.setContextRootSwComponentPrototype(iref.getContextRootSwComponentPrototype());
		for (SwComponentPrototype context : iref.getContextComponentPrototypes()) {
			exeRef.getContextComponentPrototypes().add(context);
		}
		serviceToPortMapping.setPortPrototype(exeRef);
	}

	/**
	 * add ServiceInstanceToPortPrototypeMapping for
	 * ProvidedUserDefinedServiceInstance
	 *
	 * @param providedServiceInstance : ProvidedUserDefinedServiceInstance
	 * @param rPort                   : RPortPrototype
	 * @param processDesign           : ProcessDesign
	 * @param iref                    : PPortPrototypeInExecutableInstanceRef
	 * @param arxmlResource           : the file to save to
	 */
	private void addServiceToPPortPrototypeMapping(ProvidedUserDefinedServiceInstance providedServiceInstance,
			PPortPrototype port, ProcessDesign processDesign, PPortPrototypeInExecutableInstanceRef iref,
			Resource arxmlResource) {

		Process process = getAssociatedProcess(processDesign);
		if (null == process) {
			throw new NoSuchElementException(String.format("Can't find Process %s. ", processDesign.getShortName()));
		}

		ServiceInstanceToPortPrototypeMapping serviceToPortMapping = Autosar40Factory.eINSTANCE
				.createServiceInstanceToPortPrototypeMapping();
		serviceToPortMapping
				.setShortName(createValidShortName(providedServiceInstance.getShortName() + "__PortMapping"));
		getDeploymentPackage().getElements().add(serviceToPortMapping);
		serviceToPortMapping = addElementSplitToResource(serviceToPortMapping, arxmlResource);

		serviceToPortMapping.setServiceInstance(providedServiceInstance);
		serviceToPortMapping.setProcess(process);
		serviceToPortMapping.setProcessDesign(processDesign);
		PortPrototypeInExecutableInstanceRef exeRef = Autosar40Factory.eINSTANCE
				.createPortPrototypeInExecutableInstanceRef();
		exeRef.setTargetPortPrototype(port);
		exeRef.setContextRootSwComponentPrototype(iref.getContextRootSwComponentPrototype());
		for (SwComponentPrototype context : iref.getContextComponentPrototypes()) {
			exeRef.getContextComponentPrototypes().add(context);
		}
		serviceToPortMapping.setPortPrototype(exeRef);
	}

	@SuppressWarnings("unused")
	/**
	 * This method is used to get the PPortPrototypeInExecutableInstanceRef(without
	 * any port set) from the mapping that has RPortPrototypeInExecutableInstanceRef
	 *
	 * @param iref : RPortPrototypeInExecutableInstanceRef (from mapping)
	 */
	private static PPortPrototypeInExecutableInstanceRef getPPortPrototypeInExecutableInstanceRefFromRport(
			RPortPrototypeInExecutableInstanceRef iref) {

		PPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createPPortPrototypeInExecutableInstanceRef();
		ref.setContextRootSwComponentPrototype(iref.getContextRootSwComponentPrototype());
		for (SwComponentPrototype context : iref.getContextComponentPrototypes()) {
			ref.getContextComponentPrototypes().add(context);
		}
		return ref;
	}

	/**
	 * This method is used to get the RPortPrototypeInExecutableInstanceRef(without
	 * any port set) from the mapping that has PPortPrototypeInExecutableInstanceRef
	 *
	 * @param iref : PPortPrototypeInExecutableInstanceRef (from mapping)
	 */
	private static RPortPrototypeInExecutableInstanceRef getRPortPrototypeInExecutableInstanceRefFromPport(
			PPortPrototypeInExecutableInstanceRef iref) {
		RPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createRPortPrototypeInExecutableInstanceRef();
		ref.setContextRootSwComponentPrototype(iref.getContextRootSwComponentPrototype());
		for (SwComponentPrototype context : iref.getContextComponentPrototypes()) {
			ref.getContextComponentPrototypes().add(context);
		}
		return ref;
	}

	/**
	 * Add deployment configuration for rb-dm with each Process that has at least
	 * one DiagnosticService mapping
	 *
	 * @param arxmlResource The file to save to
	 */
	private void addDeploymentForRbDmDiagnosticServices(final Resource arxmlResource) {
		var serviceInstances = collectDiagnosticServiceInstances();

		for (var entry : serviceInstances.entrySet()) {
			Collections.sort(entry.getValue());
			ProvidedDiagnosticServiceInstance instanceForProcess = entry.getValue().get(0);

			Process process = getAssociatedProcess(instanceForProcess);
			if (null == process) {
				throw new NoSuchElementException(
						String.format("Can't find Process %s. ", instanceForProcess.instanceSpecifier));
			}

			AdaptiveApplicationSwComponentType applicationSwComponent = findSwComponent(DiagnosticServicesComponentFQN);
			applicationSwComponent = addElementSplitToResource(applicationSwComponent, arxmlResource);

			/* Service Handler */
			RPortPrototype rServiceHandler = Autosar40Factory.eINSTANCE.createRPortPrototype();
			rServiceHandler.setShortName(createValidShortName("rServiceHandler__" + process.getShortName()));
			rServiceHandler = addIfNotContained(applicationSwComponent.getPorts(), rServiceHandler);
			rServiceHandler.setRequiredInterface(serviceHandler);

			AdminData adminDataServiceIdServiceHandler = createVrteAdminData("Service-Instance-Id",
					String.valueOf(getFnv1aHash(process.getShortName() + "$" + instanceForProcess.instanceSpecifier)));
			String shortNameServiceHandler = createValidShortName(
					instanceForProcess.processDesign.getShortName() + "__" + rServiceHandler.getShortName() + "__"
							+ serviceHandlerInterface.getServiceInterface().getShortName());
			RequiredUserDefinedServiceInstance requiredUserInstanceServiceHandler = addRequiredUserDefinedInstanceGeneric(
					serviceHandlerInterface, rServiceHandler, arxmlResource, rbDmProcess,
					adminDataServiceIdServiceHandler, shortNameServiceHandler);
			addServiceToRPortPrototypeMapping(requiredUserInstanceServiceHandler, rServiceHandler, rbDmProcessDesign,
					getRPortPrototypeInExecutableInstanceRefForRbDmUdsServiceComponent(), arxmlResource);
		}

		AdaptiveApplicationSwComponentType appSwComp = findSwComponent(DiagnosticDCMComponentFQN);
		appSwComp = addElementSplitToResource(appSwComp, arxmlResource);

		for (int i = 0; i < getMaxConversations(); i++) {
			++pConversations;
			PPortPrototype pDiagnosticConversation = Autosar40Factory.eINSTANCE.createPPortPrototype();
			pDiagnosticConversation
					.setShortName(createValidShortName("pDiagnosticConversation__" + String.valueOf(pConversations)));
			pDiagnosticConversation = addIfNotContained(appSwComp.getPorts(), pDiagnosticConversation);
			pDiagnosticConversation.setProvidedInterface(diagnosticConversation);

			AdminData adminDataServiceId = createVrteAdminData("Service-Instance-Id", String.valueOf(pConversations));
			String shortName = createValidShortName(pDiagnosticConversation.getShortName() + "__"
					+ conversationInterface.getServiceInterface().getShortName() + "__" + pConversations);

			ProvidedUserDefinedServiceInstance providedUserInstance = addProvidedUserDefinedInstanceGeneric(
					conversationInterface, pDiagnosticConversation, arxmlResource, adminDataServiceId, rbDmProcess,
					shortName);
			addServiceToPPortPrototypeMapping(providedUserInstance, pDiagnosticConversation, rbDmProcessDesign,
					getPPortPrototypeInExecutableInstanceRefForRbDmDcmComponent(), arxmlResource);
		}
		pConversations = 0;

		/* ECU reset handler */
		/* Generate one ara::com service instance per ECU reset port mapping. */
		for (DiagnosticServiceGenericMapping serviceGenericMapping : arModelUtil
				.getElements(DiagnosticServiceGenericMapping.class)) {

			DiagnosticServiceInstance serviceInstance = serviceGenericMapping.getDiagnosticServiceInstance();
			if (serviceInstance instanceof DiagnosticEcuReset) {
				ProvidedDiagnosticServiceInstance instanceForProcess = new ProvidedDiagnosticServiceInstance(
						serviceGenericMapping.getPPortPrototypeInExecutable(), serviceGenericMapping.getProcess());

				Process process = getAssociatedProcess(instanceForProcess);
				if (null == process) {
					throw new NoSuchElementException(
							String.format("Can't find Process %s. ", instanceForProcess.instanceSpecifier));
				}

				AdaptiveApplicationSwComponentType applicationSwComponent = findSwComponent(
						DiagnosticServicesComponentFQN);
				applicationSwComponent = addElementSplitToResource(applicationSwComponent, arxmlResource);

				RPortPrototype rEcuResetHandler = Autosar40Factory.eINSTANCE.createRPortPrototype();
				rEcuResetHandler.setShortName(
						createValidShortName("rEcuResetHandler__" + serviceInstance.getShortName()));
				rEcuResetHandler = addIfNotContained(applicationSwComponent.getPorts(), rEcuResetHandler);
				rEcuResetHandler.setRequiredInterface(ecuResetHandler);

				AdminData adminDataServiceIdEcuResetHandler = createVrteAdminData("Service-Instance-Id", String
						.valueOf(getFnv1aHash(process.getShortName() + "$" + instanceForProcess.instanceSpecifier)));

				String shortNameEcuResetHandler = createValidShortName(
						instanceForProcess.processDesign.getShortName() + "__" + rEcuResetHandler.getShortName() + "__"
								+ ecuResetHandlerInterface.getServiceInterface().getShortName());
				RequiredUserDefinedServiceInstance requiredUserInstanceEcuResetHandler = addRequiredUserDefinedInstanceGeneric(
						ecuResetHandlerInterface, rEcuResetHandler, arxmlResource, rbDmProcess,
						adminDataServiceIdEcuResetHandler, shortNameEcuResetHandler);

				addServiceToRPortPrototypeMapping(requiredUserInstanceEcuResetHandler, rEcuResetHandler,
						rbDmProcessDesign, getRPortPrototypeInExecutableInstanceRefForRbDmUdsServiceComponent(),
						arxmlResource);
			}
		}
	}

	/**
	 * This method used to obtain RPortPrototypeInExecutableInstanceRef for rb-dm
	 * dia_vrteplugin_rbdiag_udsservices component
	 */
	private RPortPrototypeInExecutableInstanceRef getRPortPrototypeInExecutableInstanceRefForRbDmUdsServiceComponent() {
		RPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createRPortPrototypeInExecutableInstanceRef();
		RootSwComponentPrototype rootSwComponentPrototype = rbDmExecutable.getRootSwComponentPrototype();
		if (rootSwComponentPrototype != null) {
			ref.setContextRootSwComponentPrototype(rootSwComponentPrototype);
			SwComponentType applicationType = rootSwComponentPrototype.getApplicationType();
			if (applicationType instanceof CompositionSwComponentType) {
				for (SwComponentPrototype componentProtoype : ((CompositionSwComponentType) applicationType)
						.getComponents()) {
					if (findSwComponent(DiagnosticServicesComponentFQN) == componentProtoype.getType()) {
						ref.getContextComponentPrototypes().add(componentProtoype);
						break;
					}
				}
			}
		}
		return ref;
	}

	/**
	 * This method used to obtain PPortPrototypeInExecutableInstanceRef for rb-dm
	 * dia_vrteplugin_rbdiag_udsservices component
	 */
	private PPortPrototypeInExecutableInstanceRef getPPortPrototypeInExecutableInstanceRefForRbDmUdsServiceComponent() {
		PPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createPPortPrototypeInExecutableInstanceRef();
		RootSwComponentPrototype rootSwComponentPrototype = rbDmExecutable.getRootSwComponentPrototype();
		if (rootSwComponentPrototype != null) {
			ref.setContextRootSwComponentPrototype(rootSwComponentPrototype);
			SwComponentType applicationType = rootSwComponentPrototype.getApplicationType();
			if (applicationType instanceof CompositionSwComponentType) {
				for (SwComponentPrototype componentProtoype : ((CompositionSwComponentType) applicationType)
						.getComponents()) {
					if (findSwComponent(DiagnosticServicesComponentFQN) == componentProtoype.getType()) {
						ref.getContextComponentPrototypes().add(componentProtoype);
						break;
					}
				}
			}
		}
		return ref;
	}

	/**
	 * This method used to obtain RPortPrototypeInExecutableInstanceRef for rb-dm
	 * dia_vrteplugin_dcm component
	 */
	@SuppressWarnings("unused")
	private RPortPrototypeInExecutableInstanceRef getRPortPrototypeInExecutableInstanceRefForRbDmDcmComponent() {
		RPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createRPortPrototypeInExecutableInstanceRef();
		RootSwComponentPrototype rootSwComponentPrototype = rbDmExecutable.getRootSwComponentPrototype();
		if (rootSwComponentPrototype != null) {
			ref.setContextRootSwComponentPrototype(rootSwComponentPrototype);
			SwComponentType applicationType = rootSwComponentPrototype.getApplicationType();
			if (applicationType instanceof CompositionSwComponentType) {
				for (SwComponentPrototype componentProtoype : ((CompositionSwComponentType) applicationType)
						.getComponents()) {
					if (findSwComponent(DiagnosticDCMComponentFQN) == componentProtoype.getType()) {
						ref.getContextComponentPrototypes().add(componentProtoype);
						break;
					}
				}
			}
		}
		return ref;
	}

	/**
	 * This method used to obtain RPortPrototypeInExecutableInstanceRef for rb-dm
	 * dia_vrteplugin_rbdiag_eventmanagement component
	 */
	@SuppressWarnings("unused")
	private RPortPrototypeInExecutableInstanceRef getRPortPrototypeInExecutableInstanceRefForRbDmEventManagementComponent() {
		RPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createRPortPrototypeInExecutableInstanceRef();
		RootSwComponentPrototype rootSwComponentPrototype = rbDmExecutable.getRootSwComponentPrototype();
		if (rootSwComponentPrototype != null) {
			ref.setContextRootSwComponentPrototype(rootSwComponentPrototype);
			SwComponentType applicationType = rootSwComponentPrototype.getApplicationType();
			if (applicationType instanceof CompositionSwComponentType) {
				for (SwComponentPrototype componentProtoype : ((CompositionSwComponentType) applicationType)
						.getComponents()) {
					if (findSwComponent(DiagnosticEventManagementComponentFQN) == componentProtoype.getType()) {
						ref.getContextComponentPrototypes().add(componentProtoype);
						break;
					}
				}
			}
		}
		return ref;
	}

	/**
	 * This method used to obtain PPortPrototypeInExecutableInstanceRef for rb-dm
	 * dia_vrteplugin_dcm component
	 */
	private PPortPrototypeInExecutableInstanceRef getPPortPrototypeInExecutableInstanceRefForRbDmDcmComponent() {
		PPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createPPortPrototypeInExecutableInstanceRef();
		RootSwComponentPrototype rootSwComponentPrototype = rbDmExecutable.getRootSwComponentPrototype();
		if (rootSwComponentPrototype != null) {
			ref.setContextRootSwComponentPrototype(rootSwComponentPrototype);
			SwComponentType applicationType = rootSwComponentPrototype.getApplicationType();
			if (applicationType instanceof CompositionSwComponentType) {
				for (SwComponentPrototype componentProtoype : ((CompositionSwComponentType) applicationType)
						.getComponents()) {
					if (findSwComponent(DiagnosticDCMComponentFQN) == componentProtoype.getType()) {
						ref.getContextComponentPrototypes().add(componentProtoype);
						break;
					}
				}
			}
		}
		return ref;
	}

	/**
	 * This method used to obtain PPortPrototypeInExecutableInstanceRef for rb-dm
	 * dia_vrteplugin_rbdiag_eventmanagement component
	 */
	private PPortPrototypeInExecutableInstanceRef getPPortPrototypeInExecutableInstanceRefForRbDmEventManagementComponent() {
		PPortPrototypeInExecutableInstanceRef ref = Autosar40Factory.eINSTANCE
				.createPPortPrototypeInExecutableInstanceRef();
		RootSwComponentPrototype rootSwComponentPrototype = rbDmExecutable.getRootSwComponentPrototype();
		if (rootSwComponentPrototype != null) {
			ref.setContextRootSwComponentPrototype(rootSwComponentPrototype);
			SwComponentType applicationType = rootSwComponentPrototype.getApplicationType();
			if (applicationType instanceof CompositionSwComponentType) {
				for (SwComponentPrototype componentProtoype : ((CompositionSwComponentType) applicationType)
						.getComponents()) {
					if (findSwComponent(DiagnosticEventManagementComponentFQN) == componentProtoype.getType()) {
						ref.getContextComponentPrototypes().add(componentProtoype);
						break;
					}
				}
			}
		}
		return ref;
	}

	/**
	 * Find rb-diag service interface.
	 */
	private ServiceInterface findServiceInterface(final String fqn) {
		ServiceInterface serviceInterface = arModelUtil.getElementByFQN(fqn, ServiceInterface.class);
		if (serviceInterface == null) {
			throw new NoSuchElementException(String
					.format("Can't find ServiceInterface %s. Please add %s to your project.", fqn, SHARE_ARXML_DIR));
		}
		return serviceInterface;
	}

	/**
	 * Find ProcessDesign.
	 */
	private ProcessDesign findProcessDesign(final String fqn) {
		ProcessDesign processDesign = arModelUtil.getElementByFQN(fqn, ProcessDesign.class);
		if (processDesign == null) {
			throw new NoSuchElementException(
					String.format("Can't find ProcessDesign %s. Please add %s to your project.", fqn, SHARE_ARXML_DIR));
		}
		return processDesign;
	}

	/**
	 * Get Executable from ProcessDesign which has the component information.
	 */
	private Executable getExecutable(ProcessDesign processDesign) {
		return processDesign.getExecutable();
	}

	/**
	 * Find user-defined service interface.
	 *
	 * @param string
	 */
	private UserDefinedServiceInterfaceDeployment findUserDefinedServiceInterface(final String shortName) {
		UserDefinedServiceInterfaceDeployment userDefinedServiceInterface = arModelUtil
				.getElementsByShortName(shortName, UserDefinedServiceInterfaceDeployment.class).get(0);
		if (userDefinedServiceInterface == null) {
			throw new NoSuchElementException(
					String.format("Can't find UserDefinedServiceInterfaceDeployment %s.", shortName));
		}
		return userDefinedServiceInterface;
	}

	private AdaptiveApplicationSwComponentType findSwComponent(final String fqn) {
		AdaptiveApplicationSwComponentType adaptiveApplicationSoftwareComponent = arModelUtil.getElementByFQN(fqn,
				AdaptiveApplicationSwComponentType.class);
		if (adaptiveApplicationSoftwareComponent == null) {
			throw new NoSuchElementException(String.format(
					"Can't find CompositionSwComponentType %s. Please add %s to your project.", fqn, SHARE_ARXML_DIR));
		}
		return adaptiveApplicationSoftwareComponent;
	}

	/**
	 * Get the AdaptiveApplicationSwComponentType pointed to by instanceRef
	 */
	private static AdaptiveApplicationSwComponentType getApplicationSwComponent(
			final RPortPrototypeInExecutableInstanceRef instanceRef) {
		EList<SwComponentPrototype> contextComponents = instanceRef.getContextComponentPrototypes();
		if (!contextComponents.isEmpty()) {
			return (AdaptiveApplicationSwComponentType) contextComponents.get(contextComponents.size() - 1).getType();
		}
		return (AdaptiveApplicationSwComponentType) instanceRef.getContextRootSwComponentPrototype()
				.getApplicationType();
	}

	/**
	 * Get the AdaptiveApplicationSwComponentType pointed to by instanceRef
	 */
	@SuppressWarnings("unused")
	private static AdaptiveApplicationSwComponentType getApplicationSwComponent(
			final PPortPrototypeInExecutableInstanceRef instanceRef) {
		EList<SwComponentPrototype> contextComponents = instanceRef.getContextComponentPrototypes();
		if (!contextComponents.isEmpty()) {
			return (AdaptiveApplicationSwComponentType) contextComponents.get(contextComponents.size() - 1).getType();
		}
		return (AdaptiveApplicationSwComponentType) instanceRef.getContextRootSwComponentPrototype()
				.getApplicationType();
	}

	/**
	 * Get the InstanceSpecifier for iref
	 */
	private static String getInstanceSpecifier(final PPortPrototypeInExecutableInstanceRef iref) {
		String instanceSpecifier = iref.getContextRootSwComponentPrototype().getExecutable().getShortName();
		instanceSpecifier += "/" + iref.getContextRootSwComponentPrototype().getShortName();
		for (var component : iref.getContextComponentPrototypes()) {
			instanceSpecifier += "/" + component.getShortName();
		}
		instanceSpecifier += "/" + iref.getTargetPPortPrototype().getShortName();
		return instanceSpecifier;
	}

	private static String getInstanceSpecifier(final RPortPrototypeInExecutableInstanceRef iref) {
		String instanceSpecifier = iref.getContextRootSwComponentPrototype().getExecutable().getShortName();
		instanceSpecifier += "/" + iref.getContextRootSwComponentPrototype().getShortName();
		for (var component : iref.getContextComponentPrototypes()) {
			instanceSpecifier += "/" + component.getShortName();
		}
		instanceSpecifier += "/" + iref.getTargetRPortPrototype().getShortName();
		return instanceSpecifier;
	}

	/**
	 * Create a new ARXML file.
	 */
	private Resource createArxmlFile(final String fileLocation) {
		this.editingDomain.getResourceSet().getResourceFactoryRegistry().getExtensionToFactoryMap().put("arxml",
				new Autosar40ResourceFactoryImpl());
		// Creating an EMF understandable file URI for the arxml file to be loaded
		Autosar40ReleaseDescriptor releaseDescriptor = (Autosar40ReleaseDescriptor) this.modelDescriptor
				.getMetaModelDescriptor();
		URI createFileURI = URI.createURI(URI.createFileURI(fileLocation).toString());
		final Map<String, Object> options = new HashMap<>();
		options.put("ENCODING", "UTF-8");
		options.put(ExtendedResource.OPTION_RESOURCE_VERSION_DESCRIPTOR, releaseDescriptor);
		Autosar40ResourceImpl resource = (Autosar40ResourceImpl) this.editingDomain.getResourceSet()
				.createResource(createFileURI, releaseDescriptor.getContentTypeIds().get(0));

		try {
			WorkspaceTransactionUtil.executeInWriteTransaction(this.editingDomain, () -> {
				AUTOSAR autosar = Autosar40Factory.eINSTANCE.createAUTOSAR();
				resource.getContents().add(autosar);
				UuidRemover.removeUuids(autosar);
			}, "Creating ARXML file");
		} catch (OperationCanceledException | ExecutionException e) {
			this.logger.logError(e.getMessage());
		}

		EcoreResourceUtil.saveModelResource(resource, options);

		return resource;
	}

	/**
	 * Get shortnames of the ARPackage hierarchy leading to arPackage (including
	 * arPackage).
	 */
	private static List<String> getArPackagePath(final ARPackage arPackage) {
		List<String> path = new ArrayList<>();
		for (EObject parent = arPackage; parent instanceof ARPackage; parent = parent.eContainer()) {
			path.add(((ARPackage) parent).getShortName());
		}
		Collections.reverse(path);
		return path;
	}

	/**
	 * Return collection as List sorted by ShortName
	 */
	@SuppressWarnings("unused")
	private static <T extends Identifiable> Comparator<Identifiable> compareShortname() {
		return Comparator.comparing(Identifiable::getShortName);
	}

	/**
	 * Add element to container if an element of the same type with the same
	 * shortName is not already contained.
	 *
	 * @return element in container (either the one passed or the already existing
	 *         one).
	 */
	private static <T extends Referrable & Identifiable, U extends T> U addIfNotContained(final EList<T> container,
			final U element) {
		for (T existingElement : container) {
			if (existingElement.eClass() == element.eClass()
					&& existingElement.getShortName().equals(element.getShortName())) {
				@SuppressWarnings("unchecked")
				U targetElement = (U) existingElement;
				return targetElement;
			}
		}

		container.add(element);
		ECollections.sort(container, compareShortname());
		return element;
	}

	/**
	 * Add split of element to resource.
	 *
	 * @param element Needs to be already contained in an ARPackage. Only the
	 *                shortName will be used.
	 * @return element in resource (either the one passed or the already existing
	 *         one).
	 */
	private static <T extends PackageableElement> T addElementSplitToResource(final T element,
			final Resource resource) {
		if (element.eResource() != null && element.eResource().equals(resource)) {
			return element;
		}

		EObject eObject = resource.getContents().get(0);
		if (!(eObject instanceof AUTOSAR)) {
			throw new IllegalArgumentException(
					String.format("Resource %s is not an AUTOSAR file", resource.getURI().toString()));
		}

		ARPackage targetPackage = null;
		AUTOSAR autosar = (AUTOSAR) eObject;
		EList<ARPackage> existingPackages = autosar.getArPackages();

		for (String packageName : getArPackagePath(element.getARPackage())) {
			targetPackage = Autosar40Factory.eINSTANCE.createARPackage();
			targetPackage.setShortName(packageName);

			targetPackage = addIfNotContained(existingPackages, targetPackage);

			existingPackages = targetPackage.getArPackages();
		}

		UuidRemover.removeUuids(autosar);

		@SuppressWarnings("unchecked")
		T targetElement = (T) Autosar40Factory.eINSTANCE.create(element.eClass());
		targetElement.setShortName(element.getShortName());

		targetElement = addIfNotContained(targetPackage.getElements(), targetElement);
		return targetElement;
	}

	private static class ProvidedDiagnosticServiceInstance implements Comparable<ProvidedDiagnosticServiceInstance> {
		public final String instanceSpecifier;
		public final PPortPrototypeInExecutableInstanceRef iref;
		public final ProcessDesign processDesign;

		public ProvidedDiagnosticServiceInstance(PPortPrototypeInExecutableInstanceRef iref,
				ProcessDesign processDesign) {
			this.iref = iref;
			this.instanceSpecifier = getInstanceSpecifier(iref);
			this.processDesign = processDesign;
		}

		@Override
		public int compareTo(ProvidedDiagnosticServiceInstance other) {
			return this.instanceSpecifier.compareTo(other.instanceSpecifier);
		}
	}

	private Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> collectDiagnosticServiceInstances() {
		Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> serviceInstances = new HashMap<>();

		addDataIdentifierPortMappings(serviceInstances, arModelUtil.getElements(DiagnosticDataPortMapping.class));
		addServiceGenericMappings(serviceInstances, arModelUtil.getElements(DiagnosticServiceGenericMapping.class));
		addServiceValidationMappings(serviceInstances,
				arModelUtil.getElements(DiagnosticServiceValidationMapping.class));
		addAuthenticationPortMappings(serviceInstances,
				arModelUtil.getElements(DiagnosticAuthenticationPortMapping.class));
		addSecurityLevelPortMappings(serviceInstances,
				arModelUtil.getElements(DiagnosticSecurityLevelPortMapping.class));

		return serviceInstances;
	}

	private static void addSecurityLevelPortMappings(
			Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> serviceInstances,
			final Collection<DiagnosticSecurityLevelPortMapping> mappings) {
		for (var mapping : mappings) {
			serviceInstances.compute(mapping.getProcess(), (process, instancelist) -> {
				if (instancelist == null) {
					instancelist = new ArrayList<>();
				}
				instancelist.add(new ProvidedDiagnosticServiceInstance(mapping.getPPortPrototypeInExecutable(),
						mapping.getProcess()));
				return instancelist;
			});
		}
	}

	private static void addAuthenticationPortMappings(
			Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> serviceInstances,
			final Collection<DiagnosticAuthenticationPortMapping> mappings) {
		for (var mapping : mappings) {
			serviceInstances.compute(mapping.getProcess(), (process, instancelist) -> {
				if (instancelist == null) {
					instancelist = new ArrayList<>();
				}
				instancelist.add(new ProvidedDiagnosticServiceInstance(mapping.getPPortPrototypeInExecutable(),
						mapping.getProcess()));
				return instancelist;
			});
		}
	}

	private static void addServiceValidationMappings(
			Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> serviceInstances,
			final Collection<DiagnosticServiceValidationMapping> mappings) {
		for (var mapping : mappings) {
			serviceInstances.compute(mapping.getProcess(), (process, instancelist) -> {
				if (instancelist == null) {
					instancelist = new ArrayList<>();
				}
				instancelist.add(new ProvidedDiagnosticServiceInstance(mapping.getPPortPrototypeInExecutable(),
						mapping.getProcess()));
				return instancelist;
			});
		}
	}

	private static void addServiceGenericMappings(
			Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> serviceInstances,
			final Collection<DiagnosticServiceGenericMapping> mappings) {
		for (var mapping : mappings) {
			serviceInstances.compute(mapping.getProcess(), (process, instancelist) -> {
				if (instancelist == null) {
					instancelist = new ArrayList<>();
				}
				instancelist.add(new ProvidedDiagnosticServiceInstance(mapping.getPPortPrototypeInExecutable(),
						mapping.getProcess()));
				return instancelist;
			});
		}
	}

	private static void addDataIdentifierPortMappings(
			Map<ProcessDesign, List<ProvidedDiagnosticServiceInstance>> serviceInstances,
			final Collection<DiagnosticDataPortMapping> mappings) {
		for (var mapping : mappings) {
			serviceInstances.compute(mapping.getProcess(), (process, instancelist) -> {
				if (instancelist == null) {
					instancelist = new ArrayList<>();
				}
				instancelist.add(new ProvidedDiagnosticServiceInstance(mapping.getPPortPrototypeInExecutable(),
						mapping.getProcess()));
				return instancelist;
			});
		}
	}
}
