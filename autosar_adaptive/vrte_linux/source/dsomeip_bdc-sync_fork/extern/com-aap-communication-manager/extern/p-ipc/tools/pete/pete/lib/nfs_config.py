# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Module with classes to support NFS configuration.
"""


class NfsConfig:
    """A single entry for copying a file from host to target."""

    def __init__(self, nfs_json: dict = None):
        if nfs_json:
            # The share path on the host
            self.local_share_dir: str = nfs_json["localShareDir"]
            # The share path on the target
            self.remote_share_dir: str = nfs_json["remoteShareDir"]

    @staticmethod
    def from_values(local_share_dir: str, remote_share_dir: str):
        conf = NfsConfig()
        conf.local_share_dir = local_share_dir
        conf.remote_share_dir = remote_share_dir
        return conf
