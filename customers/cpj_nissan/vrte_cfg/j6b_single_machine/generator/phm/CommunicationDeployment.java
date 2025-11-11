package generator.phm;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Collection;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Stream;

import org.artop.aal.common.resource.AutosarURIFactory;
import org.eclipse.core.commands.ExecutionException;
import org.eclipse.core.runtime.OperationCanceledException;
import org.eclipse.emf.common.util.URI;
import org.eclipse.emf.ecore.EObject;
import org.eclipse.emf.ecore.resource.Resource;
import org.eclipse.emf.transaction.TransactionalEditingDomain;
import org.eclipse.sphinx.emf.model.IModelDescriptor;
import org.eclipse.sphinx.emf.util.WorkspaceTransactionUtil;

import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MAction;
import com.bosch.vrte.diag.m2m.interfacing.interfaces.IJavaM2MContext;
import com.bosch.vrte.diag.m2m.utils.ARModelUtil;
import com.bosch.vrte.diag.m2m.utils.ContextLogger;
import com.bosch.vrte.diag.m2m.utils.FileUtil;
import com.bosch.vrte.diag.m2m.utils.UuidRemover;

import autosar40.adaptiveplatform.applicationdesign.applicationstructure.AdaptiveApplicationSwComponentType;
import autosar40.adaptiveplatform.applicationdesign.portinterface.PhmSupervisionRecoveryNotificationInterface;
import autosar40.adaptiveplatform.applicationdesign.portinterface.ServiceInterface;
import autosar40.adaptiveplatform.executionmanifest.Process;
import autosar40.adaptiveplatform.general.somethinginexecutableinstanceref.PPortPrototypeInExecutableInstanceRef;
import autosar40.adaptiveplatform.machinemanifest.Machine;
import autosar40.adaptiveplatform.machinemanifest.ProcessToMachineMapping;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.Grant;
import autosar40.adaptiveplatform.platformmoduledeployment.identityaccessmanagement.IamModuleInstantiation;
import autosar40.adaptiveplatform.platformmoduledeployment.platformhealthmanagement.RecoveryNotificationToPPortPrototypeMapping;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.AdaptivePlatformServiceInstance;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.ProvidedUserDefinedServiceInstance;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancedeployment.RequiredUserDefinedServiceInstance;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancemapping.ServiceInstanceToPortPrototypeMapping;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinstancemapping.UserDefinedServiceInstanceToMachineMapping;
import autosar40.adaptiveplatform.serviceinstancemanifest.serviceinterfacedeployment.UserDefinedServiceInterfaceDeployment;
import autosar40.adaptiveplatform.softwaredistribution.SoftwareCluster;
import autosar40.autosartoplevelstructure.AUTOSAR;
import autosar40.genericstructure.generaltemplateclasses.admindata.AdminData;
import autosar40.genericstructure.generaltemplateclasses.arpackage.ARPackage;
import autosar40.genericstructure.generaltemplateclasses.arpackage.PackageableElement;
import autosar40.genericstructure.generaltemplateclasses.identifiable.Identifiable;
import autosar40.genericstructure.generaltemplateclasses.specialdata.Sd;
import autosar40.genericstructure.generaltemplateclasses.specialdata.Sdg;
import autosar40.genericstructure.generaltemplateclasses.specialdata.SdgContents;
import autosar40.swcomponent.components.PPortPrototype;
import autosar40.swcomponent.components.PortPrototype;
import autosar40.swcomponent.components.RPortPrototype;
import autosar40.swcomponent.components.SwComponentType;
import autosar40.system.fibex.cddsupport.UserDefinedCommunicationConnector;
import autosar40.util.Autosar40Factory;
import autosar40.util.Autosar40ReleaseDescriptor;
import autosar40.util.Autosar40ResourceFactoryImpl;
import autosar40.util.Autosar40ResourceImpl;

/**
 * Abstract base class for the PHM M2M transformation. The Design and Deployment
 * model transformation is implemented with separate subclasses.
 */
abstract class M2M {
	protected static Autosar40Factory factory = Autosar40Factory.eINSTANCE;

	/**
	 * Copy elements for saving in a different ARXML files (i.e. using the
	 * Splittable property of ARXML elements)
	 */
	protected SplittableElementCopier copier;

	protected ContextLogger logger;
	protected IModelDescriptor model;
	protected TransactionalEditingDomain domain;
	protected ARModelUtil util;

	/**
	 * @param context The context from IJavaM2MAction
	 * @param copier  The copier to create a arxml element splitted to a different
	 *                file
	 */
	protected M2M(IJavaM2MContext context, SplittableElementCopier copier) {
		this.model = context.getModelDescriptor();
		this.domain = context.getTransactionalEditingDomain();
		this.util = context.getARModelUtil();
		this.logger = context.getLogger();
		this.copier = copier;
	}

	/**
	 * Checks some basic prerequisites for the transformation. If those
	 * prerequisites are not fulfilled, don't bother doing any transformation.
	 * 
	 * @return True if all prerequisites are fulfilled, else false
	 */
	public abstract boolean hasPrerequisites();

	/**
	 * Do the transformation
	 * 
	 * @param outputPath The output path for storing new ARXML files
	 * @throws Exception Any critical errors are raised as exception.
	 */
	public abstract void transform(String outputPath) throws Exception;
}

/**
 * Applies the M2M transformation for the "Design" of the model.
 * 
 * <p>
 * Prerequisites for the transformation:
 * <ul>
 * <li>RecoveryAction service interface is included in the project
 * <li>PHM executable and application definition is included in the project
 * </ul>
 * 
 * <p>
 * This class executes the following transformation steps:
 * <ul>
 * <li>For each PPortPrototype pointing to
 * PhmSupervisionRecoveryNotificationInterface, add another PPortPrototype to
 * the same component pointing to the RecoveryAction ServiceInterface
 * <li>For each RecoveryNotificationToPPortPrototypeMapping with unique Process and InstanceSpecifier
 * add a RPortPrototype to the PHM component pointing to the RecoveryAction ServiceInterface.
 * </ul>
 * 
 * <p>
 * Transformation output:
 * <ul>
 * <li>New ARXML file "Cfgara-phm-design.arxml" containing the added ports
 * </ul>
 */
class DesignModel extends M2M {

	/**
	 * The original swComp and their PPortPrototypes pointing to
	 * PhmSupervisionRecoveryNotificationInterface
	 */
	Map<SwComponentType, List<PPortPrototype>> recoveryPPortsPerSwComp;

	/**
	 * Map of key: Recovery PPort, value Recovery COM PPort.
	 * There is a 1:1 mapping between Recovery PPort and Recovery COM PPort
	 */
	Map<PPortPrototype, PPortPrototype> recoveryComPPortForRecoveryPPort;
	
	/**
	 * List of all configured recovery mappings
	 */
	List<RecoveryNotificationToPPortPrototypeMapping> recoveryMappings;

	/**
	 * The generated RPort for phm, pointing to COM service RecoveryAction. 1:n
	 * mapping between COM pport and COM rport.
	 * The reason is that the swcomponenttype with recovery pport may be instantiated several times
	 * within a composition type, or within several executables or an executable is used for multiple processes on the same machine.
	 * For such cases, a single recovery PPort (and as such the COM PPort) is used for different service instances.
	 */
	Map<PPortPrototype, List<RPortPrototype>> recoveryComRPortsMap;

	/**
	 * The reference to RecoveryAction service interface
	 */
	ServiceInterface recoveryActionService;

	/**
	 * The reference to PHM adaptive application
	 */
	AdaptiveApplicationSwComponentType phmApplication;

	public DesignModel(IJavaM2MContext context, SplittableElementCopier copier) {
		super(context, copier);

		this.recoveryPPortsPerSwComp = new HashMap<>();
		this.recoveryComRPortsMap = new HashMap<>();
		this.recoveryMappings = new ArrayList<>();
		this.recoveryComPPortForRecoveryPPort = new HashMap<>();
		
		assignRecoveryNotificationPPorts();
		assignRecoveryNotificationMappings();
		assignPhmSwComponent();
	}

	/**
	 * Check whether the basic prerequisites for generation of design elements are
	 * fulfilled. If not, we don't need to start any M2M transformation.
	 */
	@Override
	public boolean hasPrerequisites() {
		if (hasRecoveryNotificationUsage() && (phmApplication == null)) {
			logger.logWarning(
					"Platform Health Management application is not defined, although PhmSupervisionRecoveryNotificationInterface is used");
		}

		recoveryActionService = util.getElementByFQN("/RB/VRTE/PHM/RecoveryAction", ServiceInterface.class);
		if (recoveryActionService == null) {
			logger.logError(
					"Missing RecoveryAction ServiceInterface definition, please include phm-recoverylib-RecoveryAction-service-interface.arxml into your project.");
			return false;
		}

		return true;
	}

	/**
	 * Check whether RecoveryNotification is configured at all. If not, there is
	 * nothing to transform.
	 */
	public boolean hasRecoveryNotificationUsage() {
		return !recoveryMappings.isEmpty();
	}

	/**
	 * Do the M2M transformation for the design elements
	 * 
	 * @param outputPath Root output folder
	 * @throws Exception In case there is an error saving the newly generated file
	 */
	@Override
	public void transform(String outputPath) throws Exception {
		String path = outputPath + "Cfgara-phm-design.arxml";
		Resource resource = Utils.getOrCreateResource(path, model, domain, logger);
		AUTOSAR root = factory.createAUTOSAR();
		
		addRecoveryActionCOMPPorts(root);
		if(phmApplication != null) {
			addRecoveryActionCOMRPorts(root);
		}
		else {
    		logger.logWarning("Platform Health Management application is not defined, skipping generation of RPorts for explicit IPC deployment");
		}
		Utils.overwriteResource(resource, root, domain, logger);
	}

	/**
	 * @return Reference to the RecoveryAction ServiceInterface
	 */
	public ServiceInterface getRecoveryActionServiceInterface() {
		return recoveryActionService;
	}

	/**
	 * @return Return the COM PPort that had been created for the given Recovery
	 *         PPort
	 */
	public PPortPrototype getComPPortForRecoveryPPort(PPortPrototype recoveryPPort) {
		return recoveryComPPortForRecoveryPPort.get(recoveryPPort);
	}
	
	/**
	 * @return All configured recovery mappings
	 */
	public List<RecoveryNotificationToPPortPrototypeMapping> getRecoveryMappings() {
		return recoveryMappings;
	}

	/**
	 * @return Return the COM RPort that had been created for the given Recovery Mapping
	 */
	public RPortPrototype getRecoveryComRPortForMapping(RecoveryNotificationToPPortPrototypeMapping mapping) throws Exception {
		var recoveryport = mapping.getRecoveryAction().getTargetPPortPrototype();
		var rports = recoveryComRPortsMap.get(recoveryport);
		if(rports == null) {
			throw new Exception("Cannot find any RPortPrototype for PPortPrototype " + AutosarURIFactory.getAbsoluteQualifiedName(recoveryport));
		}
		
		String targetRportName = getComRPortNameFromMapping(mapping);
		for(var rport : rports) {
			if(rport.getShortName().equals(targetRportName)) {
				return rport;
			}
		}
		
		throw new Exception("Cannot find any RPortPrototype for PPortPrototype " + AutosarURIFactory.getAbsoluteQualifiedName(recoveryport));
	}

	/**
	 * For each configured PhmSupervisionRecoveryNotificationInterface
	 * PPortPrototype, adds another PPortPrototype pointing to the RecoveryAction
	 * service interface.
	 * 
	 * @param root New Ports are added to this root element
	 */
	private void addRecoveryActionCOMPPorts(AUTOSAR root) {

		List<SwComponentType> swcs = new ArrayList<>(recoveryPPortsPerSwComp.keySet());
		Utils.sortByShortName(swcs);
		for (var swComp : swcs) {
			AdaptiveApplicationSwComponentType swCompCopy = (AdaptiveApplicationSwComponentType) copier.copy(swComp,
					root);
			for (var recoveryPort : recoveryPPortsPerSwComp.get(swComp)) {
				PPortPrototype comPPort = factory.createPPortPrototype();
				comPPort.setShortName(getComPPortNameFromRecoveryPort(recoveryPort));
				comPPort.setProvidedInterface(recoveryActionService);
				swCompCopy.getPorts().add(comPPort);

				recoveryComPPortForRecoveryPPort.put(recoveryPort, comPPort);
			}
		}
	}
	
	/**
	 * Applies the naming convention for the ShortName of the generated COM PPort.
	 * Naming convention needs to be in sync with RecoveryAction implementation.
	 * @param recoveryPort
	 * @return Name of the generated COM PPort
	 */
	private static String getComPPortNameFromRecoveryPort(PPortPrototype recoveryPort) {
		return recoveryPort.getShortName() + "_COM";
	}
	
	/**
	 * Applies the naming convention for the ShortName of the generated COM RPort.
	 * Naming convention needs to be in sync with the instancespecifier generation in PHM.ecucfgdsl
	 * @param mapping
	 * @return
	 */
	private static String getComRPortNameFromMapping(RecoveryNotificationToPPortPrototypeMapping mapping) {
		var recoveryPPort = mapping.getRecoveryAction().getTargetPPortPrototype();
		return getComPPortNameFromRecoveryPort(recoveryPPort) + "_" + String.valueOf(Utils.getInstanceId(mapping));
	}

	/**
	 * For each RecoveryNotificationToPPortPrototypeMapping with unique Process and InstanceSpecifier
     * add a RPortPrototype to the PHM component pointing to the RecoveryAction ServiceInterface.
	 *
	 * @param root New Ports are added to this root element
	 */
	private void addRecoveryActionCOMRPorts(AUTOSAR root) {
		AdaptiveApplicationSwComponentType swCompCopy = (AdaptiveApplicationSwComponentType) copier.copy(phmApplication,
				root);

		for(var mapping : recoveryMappings) {
			var recoveryPPort = mapping.getRecoveryAction().getTargetPPortPrototype();
			
			if(!recoveryComRPortsMap.containsKey(recoveryPPort)) {
				recoveryComRPortsMap.put(recoveryPPort, new ArrayList<RPortPrototype>());
			}
			
			RPortPrototype comRPort = factory.createRPortPrototype();
			comRPort.setShortName(getComRPortNameFromMapping(mapping));
			comRPort.setRequiredInterface(recoveryActionService);
			swCompCopy.getPorts().add(comRPort);
			logger.logInfo("Generating RPortPrototype for Phm application " + AutosarURIFactory.getAbsoluteQualifiedName(comRPort));
			recoveryComRPortsMap.get(recoveryPPort).add(comRPort);
		}
	}

	/**
	 * Find and store reference to PHM application. The PHM application must be part
	 * of the project.
	 */
	private void assignPhmSwComponent() {
		Collection<AdaptiveApplicationSwComponentType> allAdaptiveComponents = util
				.getElements(AdaptiveApplicationSwComponentType.class);

		for (AdaptiveApplicationSwComponentType comp : allAdaptiveComponents) {
			if (comp.getShortName().equals("phmd_app")) {
				phmApplication = comp;
				logger.logInfo("Found Phm application definition " + AutosarURIFactory.getAbsoluteQualifiedName(phmApplication));
				break;
			}
		}
	}

	/**
	 * Find and store RecoveryNotificationToPPortPrototypeMappings
	 */
	private void assignRecoveryNotificationMappings() {
		var allRecoveryMappings = util.getElements(RecoveryNotificationToPPortPrototypeMapping.class);
		allRecoveryMappings = Utils.filterDuplicateMappings(allRecoveryMappings, logger);

		for(var mapping : allRecoveryMappings) {
			var exeRef = mapping.getRecoveryAction();
			if (mapping.getProcess() == null || exeRef == null || exeRef.getTargetPPortPrototype() == null
					|| exeRef.getContextRootSwComponentPrototype() == null) {
				logger.logWarning("Ignoring " + AutosarURIFactory.getAbsoluteQualifiedName(mapping)
						+ " because not all properties are set.");
				continue;
			}
			logger.logInfo("Found RecoveryNotificationToPPortPrototypeMapping " + AutosarURIFactory.getAbsoluteQualifiedName(mapping));
			recoveryMappings.add(mapping);
		}

		Utils.sortByShortName(recoveryMappings);
	}

	/**
	 * Collect all PPortPrototype pointing to PhmSupervisionRecoveryNotificationInterface and store
	 * in a map. Map is indexed by the AdaptiveApplicationSwComponentType.
	 */
	private void assignRecoveryNotificationPPorts() {
		Collection<AdaptiveApplicationSwComponentType> allAdaptiveComponents = util
				.getElements(AdaptiveApplicationSwComponentType.class);
		for (AdaptiveApplicationSwComponentType comp : allAdaptiveComponents) {
			var ports = comp.getPorts();
			for (var p : ports) {
				if (p instanceof PPortPrototype) {
					PPortPrototype pport = ((PPortPrototype) p);
					if (pport.getProvidedInterface() instanceof PhmSupervisionRecoveryNotificationInterface) {
						logger.logInfo("Found PhmSupervisionRecoveryNotificationInterface PPortPrototype "+ AutosarURIFactory.getAbsoluteQualifiedName(pport));
						if (recoveryPPortsPerSwComp.containsKey(comp)) {
							recoveryPPortsPerSwComp.get(comp).add(pport);
							Utils.sortByShortName(recoveryPPortsPerSwComp.get(comp));
						} else {
							List<PPortPrototype> recoveryPorts = new ArrayList<>();
							recoveryPorts.add(pport);
							recoveryPPortsPerSwComp.put(comp, recoveryPorts);
						}
					}
				}
			}
		}
	}

}

/**
 * Applies the M2M transformation for the "Deployment" of the model, referencing
 * the output from the "Design" transformation.
 * 
 * <p>
 * Prerequisites for the transformation:
 * <ul>
 * <li>Design transformation was successfully completed beforehand.
 * <li>RecoveryAction service interface deployment is included in the project
 * <li>PHM process must be configured for each Machine where a RecoveryAction is
 * used
 * </ul>
 * 
 * <p>
 * Optional prerequisites (tolerated if not met, but output will not be
 * complete):
 * <ul>
 * <li>Machine must have a reference to a MachineDesign with a single
 * UserDefinedComConnector
 * <li>Machine must have a single IamModuleInstantiation
 * </ul>
 * 
 * <p>
 * This class will perform the following transformation steps:
 * <ul>
 * <li>For each RecoveryNotificationToPPortPrototypeMapping with unique Process and InstanceSpecifier, 
 * create a ProvidedUserDefinedServiceInstance and ServiceInstanceToPortPrototypeMapping as well as
 * RequiredUserDefinedServiceInstance and ServiceInstanceToRPortPrototypeMapping
 * <li>Link generated service instance to the machine, by creating
 * UserDefinedServiceInstanceToMachineMapping.
 * <li>For each generated ProvidedUserDefinedServiceInstance, create
 * ComOfferGrant.
 * <li>For each generated RequiredUserDefinedServiceInstance, create
 * ComFindServiceGrant and ComMethodGrant.
 * <li>Add all generated Grants to the IamModuleInstantiation of the Machine,
 * where processes offering/requiring the service instance are deployed.
 * </ul>
 * 
 * <p>
 * Transformation output:
 * <ul>
 * <li>New ARXML file for each SWCL is generated with naming convention
 * {@literal "Cfgara-phm-deployment-<SWCL ShortName>-<Machine ShortName>.arxml"}
 * </ul>
 */
class DeploymentModel extends M2M {
	/**
	 * The phm process for each configured Machine
	 */
	Map<Machine, Process> phmProcessPerMachine;

	/**
	 * The ComConnector for IPC communication per machine
	 */
	Map<Machine, UserDefinedCommunicationConnector> comConnectorPerMachine;

	/**
	 * The IamModuleInstantiation per Machine
	 */
	Map<Machine, IamModuleInstantiation> iamPerMachine;

	/**
	 * The RecoveryNotificationToPPortPrototypeMappings per Machine
	 */
	Map<Machine, List<RecoveryNotificationToPPortPrototypeMapping>> recoveryMappingsPerMachine;

	/**
	 * The created interface deployed, to be referenced by service instances
	 */
	UserDefinedServiceInterfaceDeployment recoveryActionInterfaceDeployment;

	/**
	 * The design part for lookup of ports, components, etc.
	 */
	DesignModel design;

	/**
	 * Builds up a data structure where RecoveryNotificationToPPortPrototypeMapping
	 * are stored per Machine.
	 */
	protected DeploymentModel(DesignModel design, IJavaM2MContext context, SplittableElementCopier copier) {
		super(context, copier);
		this.design = design;

		this.phmProcessPerMachine = new HashMap<>();
		this.comConnectorPerMachine = new HashMap<>();
		this.iamPerMachine = new HashMap<>();
		this.recoveryMappingsPerMachine = new HashMap<>();
		buildRecoveryActionMachineMapping();
	}

	/**
	 * Find and store all RecoveryNotificationToPPortPrototypeMapping instances for
	 * the given machine
	 * 
	 * @param machine
	 * @param processesForMachine
	 * @return RecoveryNotificationToPPortPrototypeMappings
	 */
	private List<RecoveryNotificationToPPortPrototypeMapping> getRecoveryPortMappingsForMachine(Machine machine,
			List<Process> processesForMachine) {
		List<RecoveryNotificationToPPortPrototypeMapping> mappingsForMachine = new ArrayList<>();
		var recoveryMappings = design.getRecoveryMappings();

		for (var mapping : recoveryMappings) {
			var process = mapping.getProcess();
			if (processesForMachine.contains(process)) {
				mappingsForMachine.add(mapping);
			}
		}

		Utils.sortByShortName(mappingsForMachine);
		return mappingsForMachine;
	}

	/**
	 * Build a mapping btw. Machine and RecoveryNotificationToPPortPrototypeMapping
	 * instances for later lookup. Additionally, stores the phm process per Machine.
	 */
	private void buildRecoveryActionMachineMapping() {
		var machines = util.getElements(Machine.class);

		for (var machine : machines) {
			var processesForMachine = getProcessesForMachine(machine);
			var recoveryPortMappingsForMachine = getRecoveryPortMappingsForMachine(machine, processesForMachine);
			if (!recoveryPortMappingsForMachine.isEmpty()) {
				recoveryMappingsPerMachine.put(machine, recoveryPortMappingsForMachine);
			}
			for (var process : processesForMachine) {
				var exe = process.getExecutable();
				if (exe == null) {
					continue;
				}
				var rootswc = exe.getRootSwComponentPrototype();
				if (rootswc == null) {
					continue;
				}
				var swcomp = rootswc.getApplicationType();
				if (swcomp == null) {
					continue;
				}
				if (swcomp.getShortName().equals("phmd_app")) {
					phmProcessPerMachine.put(machine, process);
					break;
				}
			}
		}
	}

	/**
	 * Find and store the UserDefinedCommunicationConnector per Machine. Raise a
	 * warning if none or more than one connector are configured per Machine.
	 */
	private void checkComConnectors() {
		for (var machine : recoveryMappingsPerMachine.keySet()) {
			var machineDesign = machine.getMachineDesign();
			if (machineDesign == null) {
				logger.logWarning("Machine " + AutosarURIFactory.getAbsoluteQualifiedName(machine)
						+ " is missing a MachineDesign. Generated ServiceInstances will not be linked to any UserDefinedCommunicationConnector.");
				comConnectorPerMachine.put(machine, null);
				continue;
			}

			boolean foundComConnector = false;
			for (var comConnector : machineDesign.getCommunicationConnectors()) {
				if (!foundComConnector && (comConnector instanceof UserDefinedCommunicationConnector)) {
					comConnectorPerMachine.put(machine, (UserDefinedCommunicationConnector) comConnector);
					foundComConnector = true;
				} else if (foundComConnector && (comConnector instanceof UserDefinedCommunicationConnector)) {
					logger.logWarning("MachineDesign " + AutosarURIFactory.getAbsoluteQualifiedName(machineDesign)
							+ " has multiple UserDefinedCommunicationConnector defined. "
							+ "Only a single UserDefinedCommunicationConnector instance per MachineDesign is expected.");
					break;
				}
			}
			if (!foundComConnector) {
				logger.logWarning("MachineDesign " + AutosarURIFactory.getAbsoluteQualifiedName(machineDesign)
						+ " is missing a UserDefinedCommunicationConnector. Generated ServiceInstances will not be linked to any UserDefinedCommunicationConnector.");
				comConnectorPerMachine.put(machine, null);
				continue;
			}
		}
	}

	/**
	 * Find and store the IamModuleInstantiation per Machine. Raise a warning if
	 * none or more than one IamModuleInstantiation are configured per Machine.
	 */
	private void checkIamInstantiations() {
		for (var machine : recoveryMappingsPerMachine.keySet()) {
			boolean foundIamInstantiation = false;
			for (var moduleInstantiation : machine.getModuleInstantiations()) {
				if (!foundIamInstantiation && (moduleInstantiation instanceof IamModuleInstantiation)) {
					iamPerMachine.put(machine, (IamModuleInstantiation) moduleInstantiation);
					foundIamInstantiation = true;
				} else if (foundIamInstantiation && (moduleInstantiation instanceof IamModuleInstantiation)) {
					logger.logWarning("Machine " + AutosarURIFactory.getAbsoluteQualifiedName(machine)
							+ " has multiple IamModuleInstantiation defined. Only a single IamModuleInstantiation instance per Machine is expected.");
					break;
				}
			}
			if (!foundIamInstantiation) {
				logger.logWarning("Machine " + AutosarURIFactory.getAbsoluteQualifiedName(machine)
						+ " is missing an IamModuleInstantiation. Generated Grants will not be linked to any IamModuleInstantiation.");
				iamPerMachine.put(machine, null);
				break;
			}
		}
	}

	/**
	 * Check whether each Machine which has a RecoveryNotification sw component
	 * deployed also has a phm process deployed
	 * 
	 * @return True if all check is successful, else false.
	 */
	private boolean checkProcessDeployment() {
		Set<Machine> diffSet = new HashSet<>(recoveryMappingsPerMachine.keySet());
		diffSet.removeAll(phmProcessPerMachine.keySet());
		if (!diffSet.isEmpty()) {
			List<String> machineNames = new ArrayList<>();
			for (var machine : diffSet) {
				machineNames.add(AutosarURIFactory.getAbsoluteQualifiedName(machine));
			}
			logger.logWarning("The Machines " + machineNames
					+ " have a process deployed that makes use of PhmSupervisionRecoveryNotificationInterface, although no phm process is deployed to this machine.");
		}
		return true;
	}

	/**
	 * @return All Processes that are mapped to the given machine with a
	 *         ProcessToMachineMapping
	 */
	private List<Process> getProcessesForMachine(Machine machine) {
		var processMappings = util.getElements(ProcessToMachineMapping.class);
		List<Process> processes = new ArrayList<>();
		for (var mapping : processMappings) {
			if (mapping.getMachine().equals(machine)) {
				processes.add(mapping.getProcess());
			}
		}
		Utils.sortByShortName(processes);
		return processes;
	}

	/**
	 * <p>
	 * Checks prerequisites: 
	 * <ul>
	 * <li> RecoveryAction ServiceInterfaceDeployment available
	 * <li> Machines with RecoveryAction usage have a PHM process deployed
	 * </ul>
	 * <p>
	 * Warning raised if:
	 * <ul> 
	 * <li> Machine has none/multiple UserDefinedComConnectors
	 * <li> Machine has none/multiple IamModuleInstantiations
	 * </ul>
	 * 
	 * @return True if mandatory prerequisites are available (excluding those only
	 *         raising warnings), else false.
	 */
	@Override
	public boolean hasPrerequisites() {
		recoveryActionInterfaceDeployment = util.getElementByFQN(
				"/RB/VRTE/PHM/RecoveryAction_InterfaceDeployment",
				UserDefinedServiceInterfaceDeployment.class);
		if (recoveryActionInterfaceDeployment == null) {
			logger.logError(
					"Missing UserDefinedServiceInterfaceDeployment deployment for RecoveryAction service interface," +
					" please include phm-recoverylib-recoveryaction-service-interface-deployment.arxml into your project.");
			return false;
		}

		checkComConnectors();
		checkIamInstantiations();
		boolean hasValidProcessDeployment = checkProcessDeployment();
		return hasValidProcessDeployment;
	}

	/**
	 * <p>
	 * For each SWCL: 
	 * <ul>
	 * <li> Generate Provided service instances + port mapping 
	 * <li> Generate Required service instance + port mapping (Only for Swcl that has phm daemon deployed) 
	 * <li> Generate service instance to machine mapping
	 * <li> Generate Grants for provided service instances
	 * <li> Generate Grants for required service instances (Only for Swcl that has phm daemon deployed)
	 * <li> Add Grants to IamModuleInstantiation of the associated Machine
	 * </ul>
	 * 
	 * Separate output ARXML file is created for each SWCL.
	 */
	@Override
	public void transform(String outputPath) throws Exception {
		List<Machine> machines = new ArrayList<>(recoveryMappingsPerMachine.keySet());
		Utils.sortByShortName(machines);
		
		if(machines.isEmpty()) {
			logger.logWarning("No Machine found were a Process with RecoveryAction is deployed - skipping deployment transformation");
		}
		
		for (Machine machine : machines) {
			logger.logInfo("Looking for SoftwareClusters with RecoveryAction on machine "+ AutosarURIFactory.getAbsoluteQualifiedName(machine));
			
			Map<SoftwareCluster, List<RecoveryNotificationToPPortPrototypeMapping>> mappingsPerSwcl = getRecoveryMappingBySoftwareCluster(
					recoveryMappingsPerMachine.get(machine));
			SoftwareCluster coreSwcl = getPhmSwcl(mappingsPerSwcl.keySet(), phmProcessPerMachine.get(machine));

			if (coreSwcl == null) {
				logger.logWarning("Did not find a SoftwareCluster for Machine "
						+ AutosarURIFactory.getAbsoluteQualifiedName(machine) + " with PHM process "
						+ AutosarURIFactory.getAbsoluteQualifiedName(phmProcessPerMachine.get(machine))
						+ " deployed. RequiredServiceInstances will not be generated.");
			}

			// Generate deployment for all swcls
			for (var swcl : mappingsPerSwcl.keySet()) {
				logger.logInfo("Processing SoftwareCluster "+ AutosarURIFactory.getAbsoluteQualifiedName(swcl));
				
				var recoveryMappings = mappingsPerSwcl.get(swcl);

				AUTOSAR root = factory.createAUTOSAR();
				ARPackage rbPackage = factory.createARPackage();
				rbPackage.setShortName("RB");
				ARPackage vrtePackage = factory.createARPackage();
				vrtePackage.setShortName("VRTE");
				ARPackage phmPackage = factory.createARPackage();
				phmPackage.setShortName("PHM");
				ARPackage deploymentPackage = factory.createARPackage();
				deploymentPackage.setShortName("Deployment");
				root.getArPackages().add(rbPackage);
				rbPackage.getArPackages().add(vrtePackage);
				vrtePackage.getArPackages().add(phmPackage);
				phmPackage.getArPackages().add(deploymentPackage);

				List<AdaptivePlatformServiceInstance> providedInstances = addProvidedRecoveryActionServiceInstances(
						recoveryMappings, deploymentPackage);

				List<AdaptivePlatformServiceInstance> requiredInstances = new ArrayList<>();
				if (swcl.equals(coreSwcl)) {
					requiredInstances = addRequiredRecoveryActionServiceInstances(
							recoveryMappingsPerMachine.get(machine), phmProcessPerMachine.get(machine),
							deploymentPackage);
				}
				List<AdaptivePlatformServiceInstance> instances = Stream
						.concat(providedInstances.stream(), requiredInstances.stream()).toList();
				addServiceInstanceToMachineMapping(machine, swcl, instances, deploymentPackage);

				var grants = addGrantsRecoveryActionServiceInstances(new Pair<>(providedInstances, requiredInstances),
						deploymentPackage);
				addGrantsToIamInstantiation(machine, grants, root);

				if (!deploymentPackage.getElements().isEmpty()) {
					String path = outputPath + "Cfgara-phm-deployment-" + swcl.getShortName().replace(" ", "_") + ".arxml";
					Resource resource = Utils.getOrCreateResource(path, model, domain, logger);
					Utils.overwriteResource(resource, root, domain, logger);
				}
			}
		}
	}

	/**
	 * Order all RecoveryNotificationToPPortPrototypeMapping by SoftwareCluster. A
	 * RecoveryNotificationToPPortPrototypeMapping belongs to a SoftwareCluster if
	 * the mapped process is referenced by the SoftwareCluster as
	 * "ContainedProcess".
	 * 
	 * @param recoveryMappings
	 * @return RecoveryNotificationToPPortPrototypeMapping by SoftwareCluster
	 */
	private Map<SoftwareCluster, List<RecoveryNotificationToPPortPrototypeMapping>> getRecoveryMappingBySoftwareCluster(
			List<RecoveryNotificationToPPortPrototypeMapping> recoveryMappings) {
		Map<SoftwareCluster, List<RecoveryNotificationToPPortPrototypeMapping>> result = new HashMap<>();

		Map<Process, SoftwareCluster> swclForProcess = new HashMap<>();
		var allSwcls = util.getElements(SoftwareCluster.class);
		for (var swcl : allSwcls) {
			for (var process : swcl.getContainedProcess()) {
				swclForProcess.put(process, swcl);
			}
			result.put(swcl, new ArrayList<>());
		}

		for (var mapping : recoveryMappings) {
			var process = mapping.getProcess();
			if (process == null) {
				continue;
			}

			var swcl = swclForProcess.get(process);

			if (swcl == null) {
				logger.logWarning("Process " + AutosarURIFactory.getAbsoluteQualifiedName(process)
						+ " is not part of any SoftwareCluster.");
				continue;
			}

			result.get(swcl).add(mapping);
		}

		return result;
	}

	/**
	 * Find and return the SWCL that includes the given phm process as
	 * ContainedProcess
	 * 
	 * @param allSwcls   All SoftwareClusters
	 * @param phmProcess PHM Daemon Process
	 * @return The SWCL or null if given process is not part of any swcl.
	 */
	private SoftwareCluster getPhmSwcl(Set<SoftwareCluster> allSwcls, Process phmProcess) {
		for (var swcl : allSwcls) {
			for (var process : swcl.getContainedProcess()) {
				if (process.equals(phmProcess)) {
					return swcl;
				}
			}
		}
		return null;
	}

	/**
	 * Creates ProvidedUserDefinedServiceInstance and
	 * ServiceInstanceToPPortPrototypeMapping for the provided
	 * RecoveryNotificationToPPortPrototypeMapping. Newly generated model elements
	 * are added to the given ARPackage.
	 * 
	 * @param mappings
	 * @param deploymentPackage
	 * @return List of provided service instances
	 * @throws Exception In case of a hash collision when generating service
	 *                   instance id
	 */
	private List<AdaptivePlatformServiceInstance> addProvidedRecoveryActionServiceInstances(
			List<RecoveryNotificationToPPortPrototypeMapping> mappings, ARPackage deploymentPackage) throws Exception {
		List<AdaptivePlatformServiceInstance> providedInstances = new ArrayList<>();

		Set<Long> usedInstanceIds = new HashSet<>();

		for (var mapping : mappings) {
			var portRef = mapping.getRecoveryAction();
			var port = portRef.getTargetPPortPrototype();
			long serviceInstanceId = Utils.getInstanceId(mapping);

			if (usedInstanceIds.contains(serviceInstanceId)) {
				throw new Exception("Hash Collision detected: Cannot create ServiceInstance for "
						+ AutosarURIFactory.getAbsoluteQualifiedName(mapping) + " - Service Instance Id "
						+ serviceInstanceId + " was already used.");
			}
			usedInstanceIds.add(serviceInstanceId);

			PPortPrototype comPPort = design.getComPPortForRecoveryPPort(port);
			var providedInstance = createProvidedServiceInstance(comPPort, mapping.getProcess(), serviceInstanceId);
			providedInstances.add(providedInstance);
			deploymentPackage.getElements().add(providedInstance);

			logger.logInfo("Generating ProvidedUserDefinedServiceInstance " + AutosarURIFactory.getAbsoluteQualifiedName(providedInstance) + 
					" for RecoveryAction InstanceSpecifier " + Utils.getInstanceSpecifier(mapping.getRecoveryAction()));
			
			var portmapping = createServiceInstanceToPPortPrototypeMapping(providedInstance, comPPort, mapping);
			deploymentPackage.getElements().add(portmapping);
			
			logger.logInfo("Generating ServiceInstanceToPPortPrototypeMapping " + AutosarURIFactory.getAbsoluteQualifiedName(portmapping) + 
					" for ProvidedUserDefinedServiceInstance " + AutosarURIFactory.getAbsoluteQualifiedName(providedInstance));

		}
		return providedInstances;
	}

	/**
	 * Creates RequiredUserDefinedServiceInstance and
	 * ServiceInstanceToRPortPrototypeMapping for the provided
	 * RecoveryNotificationToPPortPrototypeMapping. Newly generated model elements
	 * are added to the given ARPackage.
	 *
	 * @param mappings
	 * @param phmProcess        This PHM process is referenced in the generated
	 *                          ServiceInstanceToRPortPrototypeMapping
	 * @param deploymentPackage
	 * @return List of required service instances
	 * @throws Exception 
	 */
	private List<AdaptivePlatformServiceInstance> addRequiredRecoveryActionServiceInstances(
			List<RecoveryNotificationToPPortPrototypeMapping> mappings, Process phmProcess,
			ARPackage deploymentPackage) throws Exception {
		List<AdaptivePlatformServiceInstance> requiredInstances = new ArrayList<>();

		for (var mapping : mappings) {			
			RPortPrototype rport = design.getRecoveryComRPortForMapping(mapping);
			long serviceInstanceId = Utils.getInstanceId(mapping);
			var requiredInstance = createRequiredServiceInstance(rport, phmProcess, serviceInstanceId);
			requiredInstances.add(requiredInstance);
			deploymentPackage.getElements().add(requiredInstance);
			
			logger.logInfo("Generating RequiredUserDefinedServiceInstance " + AutosarURIFactory.getAbsoluteQualifiedName(requiredInstance) + 
					" for RecoveryAction InstanceSpecifier " + Utils.getInstanceSpecifier(mapping.getRecoveryAction()));
			
			var portmapping = createServiceInstanceToRPortPrototypeMapping(requiredInstance, rport, phmProcess);
			deploymentPackage.getElements().add(portmapping);

			logger.logInfo("Generating ServiceInstanceToPPortPrototypeMapping " + AutosarURIFactory.getAbsoluteQualifiedName(portmapping) + 
					" for RequiredUserDefinedServiceInstance " + AutosarURIFactory.getAbsoluteQualifiedName(requiredInstance));
		}
		return requiredInstances;
	}

	/**
	 * Create ServiceInstanceToPortPrototypeMapping for the given instance and
	 * PPortPrototype
	 * 
	 * @param instance
	 * @param port
	 * @param recoveryMapping
	 * @return ServiceInstanceToPortPrototypeMapping
	 */
	private ServiceInstanceToPortPrototypeMapping createServiceInstanceToPPortPrototypeMapping(
			AdaptivePlatformServiceInstance instance, PortPrototype port,
			RecoveryNotificationToPPortPrototypeMapping recoveryMapping) {
		ServiceInstanceToPortPrototypeMapping instanceMapping = factory.createServiceInstanceToPortPrototypeMapping();
		instanceMapping.setShortName("Map_" + instance.getShortName());
		instanceMapping.setServiceInstance(instance);
		instanceMapping.setProcess(recoveryMapping.getProcess());

		var recoveryExeRef = recoveryMapping.getRecoveryAction();
		var exeRef = factory.createPortPrototypeInExecutableInstanceRef();
		exeRef.setTargetPortPrototype(port);
		exeRef.setContextRootSwComponentPrototype(recoveryExeRef.getContextRootSwComponentPrototype());
		if (recoveryExeRef.getContextComponentPrototypes() != null) {
			exeRef.getContextComponentPrototypes().addAll(recoveryExeRef.getContextComponentPrototypes());
		}
		instanceMapping.setPortPrototype(exeRef);

		return instanceMapping;
	}

	/**
	 * Create ServiceInstanceToRortPrototypeMapping for the given instance and
	 * PPortPrototype
	 * 
	 * @param instance
	 * @param port
	 * @param phmProcess
	 * @return ServiceInstanceToPortPrototypeMapping
	 */
	private ServiceInstanceToPortPrototypeMapping createServiceInstanceToRPortPrototypeMapping(
			AdaptivePlatformServiceInstance instance, PortPrototype port, Process phmProcess) {
		ServiceInstanceToPortPrototypeMapping instanceMapping = factory.createServiceInstanceToPortPrototypeMapping();
		instanceMapping.setShortName("Map_" + instance.getShortName());
		instanceMapping.setServiceInstance(instance);
		instanceMapping.setProcess(phmProcess);

		var exeRef = factory.createPortPrototypeInExecutableInstanceRef();
		exeRef.setTargetPortPrototype(port);
		exeRef.setContextRootSwComponentPrototype(phmProcess.getExecutable().getRootSwComponentPrototype());
		instanceMapping.setPortPrototype(exeRef);

		return instanceMapping;
	}

	/**
	 * Create ProvidedUserDefinedServiceInstance for the given COM PPortprototype
	 * with the given instance id
	 * 
	 * @param port
	 * @param instanceId
	 * @return ProvidedUserDefinedServiceInstance
	 */
	private ProvidedUserDefinedServiceInstance createProvidedServiceInstance(PPortPrototype port, Process process,
			long instanceId) {
		ProvidedUserDefinedServiceInstance providedInstance = factory.createProvidedUserDefinedServiceInstance();
		providedInstance.setShortName("PSI_" + port.getShortName() + "_" + process.getShortName());
		providedInstance.setServiceInterfaceDeployment(recoveryActionInterfaceDeployment);

		AdminData adminData = Utils.createVrteAdminData("Service-Instance-Id", String.valueOf(instanceId));
		providedInstance.setAdminData(adminData);
		return providedInstance;
	}

	/**
	 * Create RequiredUserDefinedServiceInstance for the given COM RPortprototype
	 * with the given instance id
	 * 
	 * @param port
	 * @param instanceId
	 * @return RequiredUserDefinedServiceInstance
	 */
	private RequiredUserDefinedServiceInstance createRequiredServiceInstance(RPortPrototype port, Process process,
			long instanceId) {
		RequiredUserDefinedServiceInstance requiredInstance = factory.createRequiredUserDefinedServiceInstance();
		requiredInstance.setShortName("RSI_" + port.getShortName() + "_" + process.getShortName());
		requiredInstance.setServiceInterfaceDeployment(recoveryActionInterfaceDeployment);

		AdminData adminData = Utils.createVrteAdminData("Service-Instance-Id", String.valueOf(instanceId));
		requiredInstance.setAdminData(adminData);
		return requiredInstance;
	}

	/**
	 * Create UserDefinedServiceInstanceToMachineMapping and map the given instances
	 * to the UserDefinedCommunicationConnector of the provided Machine. The created
	 * UserDefinedServiceInstanceToMachineMapping is added to the provided
	 * ARPackage.
	 * 
	 * If the given Machine has none or more than 1
	 * UserDefinedCommunicationConnector, no
	 * UserDefinedServiceInstanceToMachineMapping is created.
	 * 
	 * @param machine
	 * @param instances
	 * @param deploymentPackage
	 */
	private void addServiceInstanceToMachineMapping(Machine machine, SoftwareCluster swcl,
			List<? extends AdaptivePlatformServiceInstance> instances, ARPackage deploymentPackage) {
		if (instances.isEmpty() || (comConnectorPerMachine.get(machine) == null)) {
			return;
		}

		UserDefinedServiceInstanceToMachineMapping machineMapping = factory
				.createUserDefinedServiceInstanceToMachineMapping();
		machineMapping.setShortName("MachineMap_" + machine.getShortName() + "_" + swcl.getShortName());
		machineMapping.setCommunicationConnector(comConnectorPerMachine.get(machine));
		machineMapping.getServiceInstances().addAll(instances);
		deploymentPackage.getElements().add(machineMapping);
	}

	/**
	 * Create ComOfferServiceGrant for the ProvidedServiceInstances and
	 * ComMethodGrant and ComFindServiceGrant for the RequiredServiceInstances.
	 * Created Grants are added to the provided ARPackage.
	 * 
	 * @param instances
	 * @param deploymentPackage
	 * @return List of created Grants
	 */
	private List<Grant> addGrantsRecoveryActionServiceInstances(
			Pair<List<AdaptivePlatformServiceInstance>, List<AdaptivePlatformServiceInstance>> instances,
			ARPackage deploymentPackage) {
		List<Grant> grants = new ArrayList<>();
		var providedInstances = instances.x;
		var requiredInstances = instances.y;

		for (var providedInstance : providedInstances) {
			logger.logInfo("Generating Grants for provided service instance " + AutosarURIFactory.getAbsoluteQualifiedName(providedInstance));
			
			var offerGrant = factory.createComOfferServiceGrant();
			offerGrant.setShortName(providedInstance.getShortName() + "_Offer_Grant");
			offerGrant.setServiceInstance(providedInstance);
			deploymentPackage.getElements().add(offerGrant);
			grants.add(offerGrant);
		}

		for (var requiredInstance : requiredInstances) {
			logger.logInfo("Generating Grants for required service instance " + AutosarURIFactory.getAbsoluteQualifiedName(requiredInstance));

			var findServiceGrant = factory.createComFindServiceGrant();
			findServiceGrant.setShortName(requiredInstance.getShortName() + "_FindService_Grant");
			findServiceGrant.setServiceInstance(requiredInstance);
			deploymentPackage.getElements().add(findServiceGrant);
			grants.add(findServiceGrant);

			var methodGrant = factory.createComMethodGrant();
			methodGrant.setShortName(requiredInstance.getShortName() + "_Method_Grant");
			methodGrant.setServiceDeployment(recoveryActionInterfaceDeployment.getMethodDeployments().get(0));
			methodGrant.setServiceInstance(requiredInstance);
			deploymentPackage.getElements().add(methodGrant);
			grants.add(methodGrant);
		}

		return grants;
	}

	/**
	 * Link all grants to the IamModuleInstantiation of the given Machine. If the
	 * Machine has none or more than 1 IamModuleInstantiation, no grants are linked.
	 * The links are added to the given root element (Splitted Machine element).
	 * 
	 * @param machine
	 * @param grants
	 * @param root
	 */
	private void addGrantsToIamInstantiation(Machine machine, List<Grant> grants, AUTOSAR root) {
		if (grants.isEmpty()) {
			return;
		}
		var iamInstantiation = iamPerMachine.get(machine);
		if (iamInstantiation == null) {
			return;
		}

		Machine machineCopy = (Machine) copier.copy(machine, root);
		IamModuleInstantiation iamCopy = factory.createIamModuleInstantiation();
		iamCopy.setShortName(iamInstantiation.getShortName());
		iamCopy.getGrants().addAll(grants);
		machineCopy.getModuleInstantiations().add(iamCopy);
	}

};

class Utils {

	/**
	 * Gets the resource for the provided file path if it already exists, else
	 * creates a new resource.
	 */
	public static Resource getOrCreateResource(String arxmlFilePath, IModelDescriptor model,
			TransactionalEditingDomain domain, ContextLogger logger) {
		URI uri = URI.createURI(URI.createFileURI(arxmlFilePath).toString());
		Resource resource = null;
		if (domain.getResourceSet().getURIConverter().exists(uri, new HashMap<>())) {
			resource = domain.getResourceSet().getResource(uri, true);
			resource.unload();
		} else {
			Autosar40ReleaseDescriptor releaseDescriptor = (Autosar40ReleaseDescriptor) model.getMetaModelDescriptor();
			resource = (Autosar40ResourceImpl) domain.getResourceSet().createResource(uri,
					releaseDescriptor.getContentTypeIds().get(0));
		}
		return resource;
	}

	/**
	 * Overwrite the content of the given resource with the given root node
	 */
	public static void overwriteResource(Resource resource, AUTOSAR root, TransactionalEditingDomain domain, ContextLogger logger)
			throws Exception {
		try {
			WorkspaceTransactionUtil.executeInWriteTransaction(domain, () -> {
				resource.getContents().clear();
				resource.getContents().add(root);
				UuidRemover.removeUuids(root);
			}, "Executing model update operation");
		} catch (OperationCanceledException | ExecutionException e) {
			throw e;
		}
		try {
			resource.save(new HashMap<>());
			logger.logInfo("Successfully saved file to " + resource.getURI().toFileString());
		} catch (IOException e) {
			throw e;
		}
	}

	/**
	 * Sort collection lexicographically be ShortName of elements.
	 * 
	 * @param <T>        Element type with getShortName() method
	 * @param collection The collection to sort
	 */
	public static <T extends Identifiable> void sortByShortName(List<T> collection) {
		Collections.sort(collection, Comparator.comparing(Identifiable::getShortName));
	}

	/**
	 * Helper method for creating AdminData with custom Key/Value This is used e.g.
	 * for setting service-id, instance-id, etc.
	 * 
	 * @param key
	 * @param value
	 * @return AdminData
	 */
	public static AdminData createVrteAdminData(String key, String value) {
		Autosar40Factory factory = Autosar40Factory.eINSTANCE;
		AdminData adminData = factory.createAdminData();
		Sdg vrte = factory.createSdg();
		vrte.setGid("VRTE");
		Sd serviceId = factory.createSd();
		serviceId.setGid(key);
		serviceId.setValue(value);

		SdgContents sdgContents = factory.createSdgContents();
		sdgContents.getSds().add(serviceId);
		vrte.setSdgContentsType(sdgContents);

		adminData.getSdgs().add(vrte);
		return adminData;
	}

	/**
	 * Calculates a unique InstanceId for the given mapping. The InstanceId is
	 * derived by hashing the following string: {@literal "<Process AUTOSAR Path>#<Recovery
	 * Instance Specifier>"}
	 */
	public static long getInstanceId(RecoveryNotificationToPPortPrototypeMapping mapping) {
		Process p = mapping.getProcess();
		PPortPrototypeInExecutableInstanceRef iref = mapping.getRecoveryAction();
		String specifier = getInstanceSpecifier(iref);

		String identifier = AutosarURIFactory.getAbsoluteQualifiedName(p) + "#" + specifier;
		return fnv1a_hash(identifier);
	}

	/**
	 * Create and return the instance specifier for the given
	 * PPortPrototypeInExecutableInstanceRef
	 */
	public static String getInstanceSpecifier(final PPortPrototypeInExecutableInstanceRef iref) {
		String instanceSpecifier = "/" + iref.getContextRootSwComponentPrototype().getExecutable().getShortName();
		instanceSpecifier += "/" + iref.getContextRootSwComponentPrototype().getShortName();
		for (var component : iref.getContextComponentPrototypes()) {
			instanceSpecifier += "/" + component.getShortName();
		}
		instanceSpecifier += "/" + iref.getTargetPPortPrototype().getShortName();
		return instanceSpecifier;
	}

	/**
	 * Creates a hash for the given String. fnv1a hash algorithm is used due to its
	 * performance and low collision rate.
	 * 
	 * @param str The String to hash
	 * @return hash
	 */
	private static long fnv1a_hash(String str) {
		long s_FNV_offset_basis = 2166136261L;
		long s_FNV_prime = 16777619;

		long hash = s_FNV_offset_basis;

		for (char byteChar : str.toCharArray()) {
			hash ^= byteChar;
			hash = (hash * s_FNV_prime) & 0xFFFFFFFFL;
		}

		return hash;
	}
	
	/**
	 * In case multiple RecoveryNotifications are mapped to the same Process and
	 * same PPort, we filter out those duplicate mappings. Even several such
	 * mappings will only result in a single COM service instance.
	 * 
	 * @param recoveryMappings
	 * @return recoveryMappings without duplicate mappings to the same Process and
	 *         PPort
	 */
	public static List<RecoveryNotificationToPPortPrototypeMapping> filterDuplicateMappings(
			Collection<RecoveryNotificationToPPortPrototypeMapping> recoveryMappings, ContextLogger logger) {
		List<RecoveryNotificationToPPortPrototypeMapping> result = new ArrayList<>();
		Set<Long> seenProcessPortMappingIdentifiers = new HashSet<>();

		for (var mapping : recoveryMappings) {
			Long identifier = Utils.getInstanceId(mapping);
			if (seenProcessPortMappingIdentifiers.contains(identifier)) {
				// We have already seen a RecoveryNotificationToPPortPrototypeMapping for the
				// same process and pport
				logger.logInfo("Ignore RecoveryNotificationToPPortPrototypeMapping " + mapping.getShortName() + 
						" as a mapping for the same specifier and process was already processed");
				continue;
			}
			seenProcessPortMappingIdentifiers.add(identifier);
			result.add(mapping);
		}
		return result;
	}
};

/**
 * Helper class to store a Pair of two types.
 *
 * @param <X>
 * @param <Y>
 */
class Pair<X, Y> {
	public final X x;
	public final Y y;

	public Pair(X x, Y y) {
		this.x = x;
		this.y = y;
	}
};

/**
 * This is the main entry point for the model transformation. The runUpdate is
 * invoked when the model transformation is executed.
 * 
 * <p>
 * This class performs the model transformation with the following steps: 
 * <ul>
 * <li> Check for existence of PhmSupervisionRecoveryNotificationInterface PPortPrototype, if not we can exit 
 * <li> RecoveryAction is not used and there is nothing to transform 
 * <li> Check for mandatory prerequisites for the transformation of the design 
 * <li> Do the transformation of the design 
 * <li> Check for mandatory prerequisites for the transformation of the deployment 
 * <li> Do the transformation of the deployment
 * </ul>
 * 
 * For details refer to the classes {@link DesignModel} and
 * {@link DeploymentModel}
 */
public class CommunicationDeployment implements IJavaM2MAction {
	IModelDescriptor model;
	TransactionalEditingDomain domain;
	ContextLogger logger;
	FileUtil fileUtil;
	String genDesignPath;
	String genDeploymentPath;

	@Override
	public boolean runUpdate(final IJavaM2MContext context) {
		model = context.getModelDescriptor();
		domain = context.getTransactionalEditingDomain();
		logger = context.getLogger();
		SplittableElementCopier copier = new SplittableElementCopier();

		String outputPath = context.getOutputPath() + File.separator;

		domain.getResourceSet().getResourceFactoryRegistry().getExtensionToFactoryMap().put("arxml",
				new Autosar40ResourceFactoryImpl());

		try {
			DesignModel design = new DesignModel(context, copier);
			if (!design.hasRecoveryNotificationUsage()) {
				logger.logInfo(
						"No RecoveryNotificationToPPortPrototypeMapping found in this project - skipping M2M transformation");
				return true;
			}
			logger.logInfo(""); //  newline
			logger.logInfo("Checking prerequisites for transforming Design model ...");
			if (!design.hasPrerequisites()) {
				return false;
			}

			design.transform(outputPath);
			logger.logInfo("Successfully transformed RecoveryAction Design");

			DeploymentModel deployment = new DeploymentModel(design, context, copier);
			logger.logInfo(""); //  newline
			logger.logInfo("Checking prerequisites for transforming Deployment model ...");
			if (!deployment.hasPrerequisites()) {
				return false;
			}

			deployment.transform(outputPath);
			logger.logInfo("Successfully transformed RecoveryAction Deployment");

			return true;
		} catch (Exception e) {
			logger.logError(e.getMessage());
		}

		return false;
	}
}

/**
 * When adding a new element to the model, we make use of the 'Splittable'
 * property. Splittable means we can store the same element with the same
 * hierarchy (i.e. same SHORT-NAME) to a different file and add any properties
 * to it. When loading an ARXML project, the same elements whose definition is
 * split across multiple files will be merged. This concept is illustrated with
 * the example below:
 * 
 * Example: Original.arxml 
 * <pre>{@code 
 * <AR-PACKAGES> 
 *   <AR-PACKAGE>
 *   <SHORT-NAME>Design</SHORT-NAME>
 *     <ELEMENTS>
 *       <ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE> 
 *         <SHORT-NAME>stm_app</SHORT-NAME>
 *         <PORTS> 
 *           <P-PORT-PROTOTYPE> 
 *             <SHORT-NAME>RecoveryAction</SHORT-NAME>
 *             <PROVIDED-INTERFACE-TREF DEST= "PHM-SUPERVISION-RECOVERY-NOTIFICATION-INTERFACE">/Design/RecoveryActionInterface</PROVIDED-INTERFACE-TREF>
 *           </P-PORT-PROTOTYPE> 
 *         </PORTS> 
 *       </ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE>
 *     </ELEMENTS> 
 *   </AR-PACKAGE> 
 * </AR-PACKAGES>
 * }</pre>
 * 
 * <pre>{@code 
 * Example: New.arxml 
 * <AR-PACKAGES> 
 *   <AR-PACKAGE> 
 *     <SHORT-NAME>Design</SHORT-NAME>
 *     <ELEMENTS> 
 *       <ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE>
 *         <SHORT-NAME>stm_app</SHORT-NAME> 
 *         <PORTS> 
 *           <P-PORT-PROTOTYPE>
 *             <SHORT-NAME>RecoveryAction_COM</SHORT-NAME>
 *             <PROVIDED-INTERFACE-TREF DEST="SERVICE-INTERFACE">/PHM/Interface/RecoveryAction</PROVIDED-INTERFACE-TREF>
 *           </P-PORT-PROTOTYPE> 
 *         </PORTS> 
 *       </ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE>
 *     </ELEMENTS> 
 *   </AR-PACKAGE>
 * </AR-PACKAGES>
 * }</pre>
 *
 * When both ARXMLs are loaded we obtain a merged model with a single
 * ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE called stm_app that has two ports.
 * Note that the path of SHORT-NAME from ROOT package to stm_app needs to be
 * identical.
 * 
 * This class creates a copy of all elements from the root package to the given
 * object, so that we can add additional properties to the copied object and
 * store it to a different file.
 */
class SplittableElementCopier {

	/**
	 * Create copy of the given objToCopy and all of its container elements up to
	 * the root package. When doing the copy the same SHORT-NAME from original
	 * elements is assigned to the copied elements. The new elements are merged into
	 * the given root package.
	 * 
	 * @param objToCopy
	 * @param newRootNode
	 * @return The copy of the provided objToCopy
	 */
	public EObject copy(EObject objToCopy, AUTOSAR newRootNode) {
		List<EObject> objsInPathToRoot = getObjectsInPath(objToCopy);
		// Remove the original root node, as we don't need it
		objsInPathToRoot.remove(0);
		// Copy package hierarchy and add to new root node
		ARPackage lastPackage = null;
		var packages = newRootNode.getArPackages();

		for (int i = 0; (i < objsInPathToRoot.size()) && (objsInPathToRoot.get(i) instanceof ARPackage); i++) {
			ARPackage originalPackage = (ARPackage) objsInPathToRoot.get(i);

			ARPackage pkg = packages.stream().filter(p -> originalPackage.getShortName().equals(p.getShortName()))
					.findAny().orElse(null);

			if (pkg == null) {
				ARPackage packageCopy = (ARPackage) copyWithShortName(originalPackage);
				packages.add(packageCopy);
				lastPackage = packageCopy;
				packages = packageCopy.getArPackages();
			} else {
				packages = pkg.getArPackages();
				lastPackage = pkg;
			}
		}

		// Copy the last element which is not an ARPackage
		PackageableElement newComp = (PackageableElement) copyWithShortName((PackageableElement) objToCopy);
		lastPackage.getElements().add(newComp);
		return newComp;
	}

	/**
	 * Create a copy of the given element and assign the same ShortName. No other
	 * properties are copied, only the ShortName.
	 * 
	 * @param <T>
	 * @param original
	 * @return Copied element
	 */
	private <T extends Identifiable> T copyWithShortName(final T original) {
		@SuppressWarnings("unchecked")
		T copiedElement = (T) Autosar40Factory.eINSTANCE.create(original.eClass());
		copiedElement.setShortName(original.getShortName());
		return copiedElement;
	}

	/**
	 * Starting from the given node, assemble a list with all nodes until reaching
	 * the root node. Example: getObjectsInPath(SwComponentType swcomp) may return a
	 * list such as [AUTOSAR, ARPackage, swcomp]
	 * 
	 * @param leafNode
	 * @return list of container nodes (including the provided node)
	 */
	private List<EObject> getObjectsInPath(EObject leafNode) {
		List<EObject> parents = new ArrayList<>();
		EObject root = leafNode;
		parents.add(leafNode);
		while (root.eContainer() != null) {
			root = root.eContainer();
			parents.add(root);
		}
		Collections.reverse(parents);
		return parents;
	}
}
