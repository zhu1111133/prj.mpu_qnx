import xml.etree.ElementTree as ET

class ArxmlMandatory:
    def __init__(self, arxml_file):
        self.arxml_file = arxml_file
        self.tree = ET.parse(arxml_file)
        self.root = self.tree.getroot()
    
        # Define the namespaces used in the ARXML file
        self.namespaces = {
            "autosar": "http://autosar.org/schema/r4.0",
        }        
        ET.register_namespace('',"http://autosar.org/schema/r4.0")
        self.update = False

    def __del__(self):
        if self.update:
            # Save the modified tree back to the file
            self.tree.write(self.arxml_file, encoding="UTF-8", xml_declaration=True)

    def add_all(self):
        self.add_machine_mandatory()
        self.add_executable_mandatory()
        self.add_process_mandatory()
        self.add_swcl_mandatory()
        self.add_secoc_mandatory()
        self.add_sd_mandatory()

    def add_machine_mandatory(self):
        machines = self.findall(self.root, "MACHINE")
        for machine in machines:
            if self.find(machine, "PROCESSORS") is None:
                self.update = True
                self.add_processors_config(machine)
            if self.find(machine, "TRUSTED-PLATFORM-EXECUTABLE-LAUNCH-BEHAVIOR") is None:
                self.update = True
                ET.SubElement(machine, "TRUSTED-PLATFORM-EXECUTABLE-LAUNCH-BEHAVIOR").text = "NO-TRUSTED-PLATFORM-SUPPORT"

    def add_executable_mandatory(self):
        executables = self.findall(self.root, "EXECUTABLE")
        for executable in executables:
            available_admin_data = self.get_admin_data(executable)
            if "/VRTE/path" not in available_admin_data:
                self.add_executable_path_admin_data(executable)
                self.update = True
    
    def add_process_mandatory(self):
        processes = self.findall(self.root, "PROCESS")
        for process in processes:
            self.add_process_admin_data(process)
            self.add_state_dependent_config(process)

    def add_swcl_mandatory(self):
        software_clusters = self.findall(self.root, "SOFTWARE-CLUSTER")
        for software_cluster in software_clusters:
            if self.find(software_cluster, "CLAIMED-FUNCTION-GROUP-REFS") is None:
                self.update = True
                self.add_claimed_function_group_refs(software_cluster)
            if self.find(software_cluster, "VENDOR-ID") is None:
                self.update = True
                ET.SubElement(software_cluster, "VENDOR-ID").text = "11"
            if self.find(software_cluster, "VENDOR-SIGNATURE") is None:
                self.update = True
                ET.SubElement(software_cluster, "VENDOR-SIGNATURE").text = "11"
            if self.find(software_cluster, "VERSION") is None:
                self.update = True
                ET.SubElement(software_cluster, "VERSION").text = "1.0.0-test"
    
    def add_secoc_mandatory(self):
        crypto_key_slots = self.findall(self.root, "CRYPTO-KEY-SLOT")
        for crypto_key_slot in crypto_key_slots:
            if self.find(crypto_key_slot, "ALLOCATE-SHADOW-COPY") is None:
                self.update = True
                ET.SubElement(crypto_key_slot, "ALLOCATE-SHADOW-COPY").text = "false"
            if self.find(crypto_key_slot, "CRYPTO-OBJECT-TYPE") is None:
                self.update = True
                ET.SubElement(crypto_key_slot, "CRYPTO-OBJECT-TYPE").text = "SYMMETRIC-KEY"
            if self.find(crypto_key_slot, "SLOT-CAPACITY") is None:
                self.update = True
                ET.SubElement(crypto_key_slot, "SLOT-CAPACITY").text = "512"
            if self.find(crypto_key_slot, "KEY-SLOT-ALLOWED-MODIFICATION") is None:
                self.update = True
                key_slot_allowed_modification = ET.SubElement(crypto_key_slot, "KEY-SLOT-ALLOWED-MODIFICATION")
                ET.SubElement(key_slot_allowed_modification, "ALLOW-CONTENT-TYPE-CHANGE").text = "true"
                ET.SubElement(key_slot_allowed_modification, "EXPORTABILITY").text = "false"
                ET.SubElement(key_slot_allowed_modification, "MAX-NUMBER-OF-ALLOWED-UPDATES").text = "16"
            if self.find(crypto_key_slot, "KEY-SLOT-CONTENT-ALLOWED-USAGES") is None:
                self.update = True
                key_slot_allowed_usages = ET.SubElement(crypto_key_slot, "KEY-SLOT-CONTENT-ALLOWED-USAGES")
                ET.SubElement(key_slot_allowed_usages, "CRYPTO-KEY-SLOT-CONTENT-ALLOWED-USAGE")
    
    def add_sd_mandatory(self):
        client_sd_configs = self.findall(self.root, "SOMEIP-SD-CLIENT-SERVICE-INSTANCE-CONFIG")
        for client_config in client_sd_configs:
            if self.find(client_config, "SERVICE-FIND-TIME-TO-LIVE") is None:
                ET.SubElement(client_config, "SERVICE-FIND-TIME-TO-LIVE").text = "10"
                self.update = True
        
        initial_find_behaviours = self.findall(self.root, "INITIAL-FIND-BEHAVIOR")
        for find_behaviour in initial_find_behaviours:
            if self.find(find_behaviour, "INITIAL-DELAY-MAX-VALUE") is None:
                ET.SubElement(find_behaviour, "INITIAL-DELAY-MAX-VALUE").text = "0.1"
                self.update = True
            if self.find(find_behaviour, "INITIAL-DELAY-MIN-VALUE") is None:
                ET.SubElement(find_behaviour, "INITIAL-DELAY-MIN-VALUE").text = "0.01"
                self.update = True

        server_sd_configs = self.findall(self.root, "SOMEIP-SD-SERVER-SERVICE-INSTANCE-CONFIG")
        for server_config in server_sd_configs:
            if self.find(server_config, "SERVICE-OFFER-TIME-TO-LIVE") is None:
                ET.SubElement(server_config, "SERVICE-OFFER-TIME-TO-LIVE").text = "10"
                self.update = True

        initial_offer_behaviours = self.findall(self.root, "INITIAL-OFFER-BEHAVIOR")
        for offer_behaviour in initial_offer_behaviours:
            if self.find(offer_behaviour, "INITIAL-DELAY-MAX-VALUE") is None:
                ET.SubElement(offer_behaviour, "INITIAL-DELAY-MAX-VALUE").text = "0.1"
                self.update = True
            if self.find(offer_behaviour, "INITIAL-DELAY-MIN-VALUE") is None:
                ET.SubElement(offer_behaviour, "INITIAL-DELAY-MIN-VALUE").text = "0.01"
                self.update = True

    def find(self, node, element):
        return node.find(f".//autosar:{element}", namespaces=self.namespaces)

    def findall(self, node, element):
        return node.findall(f".//autosar:{element}", namespaces=self.namespaces)

    def get_admin_data(self, element):
        admin_data = list()
        arxml_admin_data = self.find(element, "ADMIN-DATA")
        for data in arxml_admin_data:
            sdgs = self.findall(element, "SDG")
            sdg_path = ""
            for sdg in sdgs:
                if "GID" in sdg.attrib:
                    sdg_path += "/" + sdg.attrib["GID"]
            sds = self.findall(element, "SD")
            for sd in sds:
                if "GID" in sd.attrib:
                    admin_data.append(f"{sdg_path}/{sd.attrib['GID']}")
            if sdg_path != "":
                admin_data.append(sdg_path)
        return admin_data
    
    def add_process_admin_data(self, process):
        available_admin_data = self.get_admin_data(process)
        if "/VRTE/dependencies" not in available_admin_data:
            self.add_process_dependency_admin_data(process)
            self.update = True
    
    # <PROCESSORS>
    #   <PROCESSOR>
    #     <SHORT-NAME>Processor_0</SHORT-NAME>
    #     <CORES>
    #       <PROCESSOR-CORE>
    #         <SHORT-NAME>ProcessorCore_0</SHORT-NAME>
    #         <CORE-ID>0</CORE-ID>
    #       </PROCESSOR-CORE>
    #     </CORES>
    #   </PROCESSOR>
    # </PROCESSORS>
    def add_processors_config(self, machine):
        processors = ET.SubElement(machine, "PROCESSORS")
        processor = ET.SubElement(processors, "PROCESSOR")
        ET.SubElement(processor, "SHORT-NAME").text = "Processor_0"
        cores = ET.SubElement(processor, "CORES")
        processor_core = ET.SubElement(cores, "PROCESSOR-CORE")
        ET.SubElement(processor_core, "SHORT-NAME").text = "ProcessorCore_0"
        ET.SubElement(processor_core, "CORE-ID").text = "1"

    # <ADMIN-DATA>
    #   <SDGS>
    #     <SDG GID="VRTE">
    #       <SDG GID="dependencies">
    #       </SDG>
    #     </SDG>
    #   </SDGS>
    # </ADMIN-DATA>
    def add_process_dependency_admin_data(self, process):
        admin_data = ET.SubElement(process, "ADMIN-DATA")
        sdgs = ET.SubElement(admin_data, "SDGS")
        vrte_sdg = ET.SubElement(sdgs, "SDG", GID="VRTE")
        ET.SubElement(vrte_sdg, "SDG", GID="dependencies")

    # <STATE-DEPENDENT-STARTUP-CONFIGS>
    #   <STATE-DEPENDENT-STARTUP-CONFIG>
    #     <FUNCTION-GROUP-STATE-IREFS>
    #       <FUNCTION-GROUP-STATE-IREF>
    #         <CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/com/testing/common/FGS/FC1</CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF>
    #         <TARGET-MODE-DECLARATION-REF DEST="MODE-DECLARATION">/com/testing/common/ModeDeclarationGroup_0/State1</TARGET-MODE-DECLARATION-REF>
    #       </FUNCTION-GROUP-STATE-IREF>
    #     </FUNCTION-GROUP-STATE-IREFS>
    #     <RESOURCE-GROUP-REF DEST="RESOURCE-GROUP">/com/testing/common/Machine_common/OsModuleInstalation_0/ResourceGroup_0</RESOURCE-GROUP-REF>
    #     <STARTUP-CONFIG-REF DEST="STARTUP-CONFIG">/com/testing/common/StartupConfig_0</STARTUP-CONFIG-REF>
    #   </STATE-DEPENDENT-STARTUP-CONFIG>
    # </STATE-DEPENDENT-STARTUP-CONFIGS>
    def add_state_dependent_config(self, process):
        startup_configs = self.find(process, "STATE-DEPENDENT-STARTUP-CONFIGS")
        if startup_configs is None:
            self.update = True
            startup_configs = ET.SubElement(process, "STATE-DEPENDENT-STARTUP-CONFIGS")
        startup_config = self.find(startup_configs, "STATE-DEPENDENT-STARTUP-CONFIG")
        if startup_config is None:
            self.update = True
            startup_config = ET.SubElement(startup_configs, "STATE-DEPENDENT-STARTUP-CONFIG")
        function_state_refs = self.find(startup_config, "FUNCTION-GROUP-STATE-IREFS")
        if function_state_refs is None:
            self.update = True
            function_state_refs = ET.SubElement(startup_config, "FUNCTION-GROUP-STATE-IREFS")
            function_state_ref = ET.SubElement(function_state_refs, "FUNCTION-GROUP-STATE-IREF")
            context = ET.SubElement(function_state_ref, "CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF", DEST="MODE-DECLARATION-GROUP-PROTOTYPE")
            context.text = f"/com/testing/common/FGS/FC1"
            target = ET.SubElement(function_state_ref, "TARGET-MODE-DECLARATION-REF", DEST="MODE-DECLARATION")
            target.text = f"/com/testing/common/ModeDeclarationGroup_0/State1"
        
        if self.find(startup_config, "RESOURCE-GROUP-REF") is None:
            self.update = True
            ET.SubElement(startup_config, "RESOURCE-GROUP-REF", DEST="RESOURCE-GROUP").text = f"/com/testing/common/Machine_common/OsModuleInstalation_0/ResourceGroup_0"
        if self.find(startup_config, "STARTUP-CONFIG-REF") is None:
            self.update = True
            ET.SubElement(startup_config, "STARTUP-CONFIG-REF", DEST="STARTUP-CONFIG").text = f"/com/testing/common/StartupConfig_0"

    # <CLAIMED-FUNCTION-GROUP-REFS>
    #   <CLAIMED-FUNCTION-GROUP-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/com/testing/common/FGS/FC1</CLAIMED-FUNCTION-GROUP-REF>
    # </CLAIMED-FUNCTION-GROUP-REFS>
    def add_claimed_function_group_refs(self, software_cluster):
        claimed_function_group_refs = ET.SubElement(software_cluster, "CLAIMED-FUNCTION-GROUP-REFS")
        ET.SubElement(claimed_function_group_refs, "CLAIMED-FUNCTION-GROUP-REF", DEST="MODE-DECLARATION-GROUP-PROTOTYPE").text = f"/com/testing/common/FGS/FC1"

    # <ADMIN-DATA>
    #   <SDGS>
    #     <SDG GID="VRTE">
    #       <SD GID="path">/opt/app/app1</SD>
    #     </SDG>
    #   </SDGS>
    # </ADMIN-DATA>
    def add_executable_path_admin_data(self, executable):
        admin_data = ET.SubElement(executable, "ADMIN-DATA")
        sdgs = ET.SubElement(admin_data, "SDGS")
        vrte_sdg = ET.SubElement(sdgs, "SDG", GID="VRTE")
        ET.SubElement(vrte_sdg, "SD", GID="path").text = f"/opt/app/app1"


