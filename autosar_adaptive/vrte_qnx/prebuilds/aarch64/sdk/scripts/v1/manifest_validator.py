import json
import logging
import tarfile
from typing import Dict, Any, Tuple, List
from pathlib import Path

from constants import UpdateTypeMapping, ArtifactType

logger = logging.getLogger(__name__)


class ManifestValidator:
    """
    Class to validate/sanitize the manifest
    """

    def __init__(self, swp_info: Dict[str, Any], artefacts_info: List[Dict[str, Any]]):
        self.swp_info: Dict[str, Any] = swp_info
        self.artefacts_info: List[Dict[str, Any]] = artefacts_info
        with open(swp_info['manifest_json'], 'r') as fd:
            self.manifest: Dict[str, Any] = json.load(fd)

        self.sanitize_actions = [
            self._sanitize_artefacts_info,
        ]

        # Add here all the checks to be performed on the manifest
        self.checks_to_be_performed = [
            self._check_tar_packed_artefacts,
            self._check_artefacts_have_same_root_path,
            self._check_artefacts_have_same_uid_gid,
            self._check_max_number_of_artefacts,
            self._check_artefacts_in_configuration,
            self._check_checksum_artifact_type,
            self._check_update_type
        ]

    def validate(self) -> Tuple[Dict[str, Any], List[Dict[str, Any]]]:
        """
        Perform the manifest validation
        :return: a tuple with the manifest and the artefacts_info eventually updated
        """
        logger.debug(f"### function: {self.validate.__name__} ###")
        # First sanitize the data then perform checks
        for func in self.sanitize_actions:
            if not func():
                raise ValueError("Error while sanitizing data")
        for func in self.checks_to_be_performed:
            if not func():
                raise ValueError("Data validation failed")
        return self.manifest, self.artefacts_info

    def _sanitize_artefacts_info(self) -> bool:
        """ 
        Clean the artefacts_info list if action is Remove
        """
        logger.debug(f"### function: {self._sanitize_artefacts_info.__name__} ###")
        if self.manifest['SWPackage'][0]['actionType'] == "Remove":
            self.artefacts_info = []
        return True

    def _check_tar_packed_artefacts(self) -> bool:
        """
        Check if all artefacts are files or directories SWS_UCM_EXT_00102
        Check artefacts have not absolute paths SWS_UCM_EXT_00102
        """
        logger.debug(f"### function: {self._check_tar_packed_artefacts.__name__} ###")
        for info in self.artefacts_info:
            if tarfile.is_tarfile(info['name']):
                with tarfile.open(info['name'], 'r') as tar:
                    for member in tar.getmembers():
                        if not member.isdir() and not member.isfile():
                            logger.error(f"Artefact {info['name']} contains a "
                                         f"member that is not a file or directory")
                            return False
                        file_path = member.name
                        if Path(file_path).is_absolute():
                            logger.error(f"Artefact {info['name']} contains a member with an absolute path")
                            return False
        return True

    # handled by VRTE_FS
    # def __check_update_type(self) -> bool:
    #     """
    #     Check if update type is supported SWS_UCM_EXT_00102
    #     """
    #     if self.manifest['SWCluster'][0]['updateType'] not in UpdateTypeMapping.keys():
    #         logger.error(f"Manifest update type: "
    #                      f"{self.manifest['SWCluster'][0]['updateType']} "
    #                      f"is not supported!")
    #         return False
    #     return True

    def _check_artefacts_have_same_root_path(self) -> bool:
        """
        Check if all artefacts have the same root path in case of Application update type
        SWS_UCM_EXT_00102
        """
        logger.debug(f"### function: {self._check_artefacts_have_same_root_path.__name__} ###")
        is_not_remove = self.manifest['SWPackage'][0]['actionType'] != "Remove"
        is_application = self.manifest['SWCluster'][0]['updateType'] == 'Application'
        if is_not_remove and is_application:
            for idx, artefact in enumerate(self.manifest['Artefact']):
                if artefact['rootPath'] != self.manifest['Artefact'][0]['rootPath']:
                    logger.error(f"Artefact {artefact['name']} has a different root path")
                    return False
        return True

    def _check_artefacts_have_same_uid_gid(self) -> bool:
        """
        Check if all artefacts have the same uid and gid SWS_UCM_EXT_00102
        """

        logger.debug(f"### function: {self._check_artefacts_have_same_uid_gid.__name__} ###")
        is_not_remove = self.manifest['SWPackage'][0]['actionType'] != "Remove"
        if is_not_remove:
            uid_set = set()
            gid_set = set()
            uid_counter = 0
            gid_counter = 0
            for idx, artefact in enumerate(self.manifest['Artefact']):
                uid = artefact.get('rootPathUID', None)
                gid = artefact.get('rootPathGID', None)
                if uid is not None:
                    uid_counter += 1
                    uid_set.add(uid)
                if gid is not None:
                    gid_counter += 1
                    gid_set.add(gid)

            if uid_counter != gid_counter:
                logger.error("Some artefacts are missing uid or gid, if one is provided both must be provided")
                return False

            if len(uid_set) > 1:
                logger.error("Some artefacts have different uid")
                return False

            if len(gid_set) > 1:
                logger.error("Some artefacts have different gid")
                return False

        return True

    def _check_max_number_of_artefacts(self) -> bool:
        """ 
        Check if the number of artefacts do not exceed 
        the maximum allowed SWS_UCM_EXT_00102 
        """
        logger.debug(f"### function: {self._check_max_number_of_artefacts.__name__} ###")
        if self.manifest['SWPackage'][0]['actionType'] != "Remove":
            if len(self.manifest['Artefact']) > self.swp_info['max_artefacts']:
                logger.error(
                    f"Manifest has {len(self.manifest['Artefact'])} "
                    f"artefacts max allowed is {self.swp_info['max_artefacts']}")
                return False
        return True

    def _check_artefacts_in_configuration(self) -> bool:
        """ 
        Check if manifest has more artefacts than the ones provided in configuration SWS_UCM_EXT_00102
        Check if all artefacts in the manifest are in the configuration SWS_UCM_EXT_00102 
        """
        logger.debug(f"### function: {self._check_artefacts_in_configuration.__name__} ###")
        if self.manifest['SWPackage'][0]['actionType'] != "Remove":
            if len(self.manifest['Artefact']) != len(self.artefacts_info):
                logger.error(
                    f"Number of artefact not matching. "
                    f"Provided as argument: {len(self.artefacts_info)}, "
                    f"configured in update manifest: {len(self.manifest['Artefact'])}")
                return False
            for idx, artefact in enumerate(self.manifest['Artefact']):
                if artefact['name'] != self.artefacts_info[idx]['name'].name:
                    logger.error(f"{self.artefacts_info[idx]['name'].absolute()} "
                                 f"is not configured as artefact in update manifest "
                                 f"or has a different order")
                    return False
        return True

    def _check_checksum_artifact_type(self) -> bool:
        """
        Check artifact type field has the correct value for checksum files SWS_UCM_EXT_00102
        """
        logger.debug(f"### function: {self._check_checksum_artifact_type.__name__} ###")
        is_not_remove = self.manifest['SWPackage'][0]['actionType'] != "Remove"
        if is_not_remove:
            for artefact in self.manifest['Artefact']:
                is_checksum_file = artefact['name'].endswith('_checksum')
                # temporary workaround select proper type once available
                if is_checksum_file and ArtifactType.IMAGE_EDELTA.value != artefact['type']:
                    logger.error(
                        f"Artefact {artefact['name']} has a different type than {ArtifactType.IMAGE_EDELTA.value}, "
                        f"this is not allowed for checksum files")
                    return False
        return True

    def _check_update_type(self) -> bool:
        """
        Check if update type is supported SWS_UCM_EXT_00102
        """
        logger.debug(f"### function: {self._check_update_type.__name__} ###")
        if self.manifest['SWCluster'][0]['updateType'] not in UpdateTypeMapping.keys():
            logger.error(f"Manifest update type: "
                         f"{self.manifest['SWCluster'][0]['updateType']} "
                         f"is not supported yet!")
            return False
        return True
