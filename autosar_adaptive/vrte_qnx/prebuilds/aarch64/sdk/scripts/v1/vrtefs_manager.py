import logging
import subprocess
import shutil
from data_model import AuthBlock, BIT
from pathlib import Path
from typing import Dict, Any, List

logger = logging.getLogger(__name__)


class VrtefsManager:

    def __init__(self, swp_info: Dict[str, Any], artefacts_info: List[Dict[str, Any]]):
        self.swp_info: Dict[str, Any] = swp_info
        self.artefacts_info: List[Dict[str, Any]] = artefacts_info

    def generate_json_manifest(self):
        """
        Generate the JSON manifest from the ARXML files
        """
        logger.debug(f"### function: {self.generate_json_manifest.__name__} ###")

        run_args = [
            f"{self.swp_info['vrte_fs_cli']}",
            f"-b {self.swp_info['arxml_dir']}",
            "-fp \"**.arxml\"",
            "flatc",
            "-json",
            f"-o {self.swp_info['output'].parent}",
        ]

        for dsl in self.swp_info['dsls']:
            run_args.append("--dslfile " + str(dsl))

        logger.debug("Using VRTE_FS to generate JSON Manifest")
        logger.debug("VRTE_FS command: \n" + " ".join(run_args))
        proc = subprocess.Popen(" ".join(run_args), shell=True, text=True)
        stdout, stderr = proc.communicate()
        if proc.returncode != 0:
            # Optionally, you can also logger.debug the output and error streams
            if stdout is not None:
                logger.error("Output:", stdout.decode())
            if stderr is not None:
                logger.error("Errors:", stderr.decode())
            raise RuntimeError("Could not generate JSON Manifest return code: " + str(proc.returncode))

    def generate_vrtefs_update_file(self, manifest_as_dict: Dict[str, Any], auth_block: AuthBlock, bit: BIT):
        """
        Generate the update.properties file by which the updated fltatcfg bin file can be generated
        """
        logger.debug(f"### function: {self.generate_vrtefs_update_file.__name__} ###")
        out_dir = self.swp_info['output'].parent
        with open(Path(out_dir).joinpath("update.properties"), "+w") as update_file:
            update_file.writelines([f"scope:{str(self.swp_info['dsl_scope']).upper()}\n"])
            update_file.writelines([
                f"{self.swp_info['dsl_scope']}_package_{self.swp_info['swpkg_name']}_compressed_software_package_size:"
                f"{auth_block.fixed_fields.TOTAL_SWP_SZ}\n"])

            # update uncompressed size and estimated duration only if manifest action is not remove
            if manifest_as_dict['SWPackage'][0]['actionType'] != "Remove":
                tot_uncompressed_sz: int = 0
                for idx, artefact in enumerate(manifest_as_dict['Artefact']):
                    update_file.writelines([
                        f"{self.swp_info['dsl_scope']}_artefact_{str(artefact['name']).replace('.', '_')}"
                        f"_compressed_size:{bit.entries[idx + 1].fixed_fields.GROUP_DATA_TOT_SZ}\n"])
                    # if uncompressed size is not available in manifest then compute it,
                    # if it is available the artefact is compressed and the value shall not be modified
                    uncompressed_size: int = artefact.get('uncompressedSize', None)
                    if uncompressed_size is None:
                        update_file.writelines([
                            f"{self.swp_info['dsl_scope']}_artefact_{str(artefact['name']).replace('.', '_')}"
                            f"_uncompressed_size:{self.artefacts_info[idx]['name'].stat().st_size}\n"])
                        tot_uncompressed_sz += self.artefacts_info[idx]['name'].stat().st_size
                    else:
                        tot_uncompressed_sz += uncompressed_size

                estimated_duration = round(tot_uncompressed_sz / self.swp_info['estimated_speed'])
                update_file.writelines([
                    f"{self.swp_info['dsl_scope']}_package_{self.swp_info['swpkg_name']}"
                    f"_estimated_duration_of_operation:{estimated_duration}\n"
                ])
                update_file.writelines([
                    f"{self.swp_info['dsl_scope']}_package_{self.swp_info['swpkg_name']}"
                    f"_uncompressed_software_cluster_size:{tot_uncompressed_sz}\n"
                ])
            else:
                update_file.writelines([
                    f"{self.swp_info['dsl_scope']}_package_{self.swp_info['swpkg_name']}"
                    f"_estimated_duration_of_operation:0\n"
                ])
                update_file.writelines([
                    f"{self.swp_info['dsl_scope']}_package_{self.swp_info['swpkg_name']}"
                    f"_uncompressed_software_cluster_size:0\n"
                ])

    def generate_updated_bin_and_json_manifests(self):
        """
        Generate the updated bin and JSON Manifests using the update.properties file
        """
        logger.debug(f"### function: {self.generate_updated_bin_and_json_manifests.__name__} ###")

        # First backup the original JSON Manifest to not override it
        shutil.copy(
            self.swp_info['manifest_json'],
            Path(
                Path(self.swp_info['manifest_json']).parent,
                f"original_{Path(self.swp_info['manifest_json']).name}"
            )
        )

        run_args = [
            f"{self.swp_info['vrte_fs_cli']}",
            f"-b {self.swp_info['arxml_dir']}",
            f"-fp \"**.arxml\"",
            f"-i {self.swp_info['output'].parent.joinpath('update.properties')}",
            "flatc",
            "-bin",
            "-json",
            f"-o {self.swp_info['output'].parent}",
        ]

        for dsl in self.swp_info['dsls']:
            run_args.append("--dslfile " + str(dsl))

        logger.debug("Using VRTE_FS to generate the updated JSON and bin Manifest")
        logger.debug("VRTE_FS command: \n" + " ".join(run_args))
        proc = subprocess.Popen(" ".join(run_args), shell=True, text=True)
        stdout, stderr = proc.communicate()
        if proc.returncode != 0:
            # Optionally, you can also print the output and error streams
            if stdout is not None:
                logger.warning("Output:", stdout.decode())
            if stderr is not None:
                logger.warning("Errors:", stderr.decode())

            raise RuntimeError("Could not generate updated JSON and bin Manifest return code: " + str(proc.returncode))

