# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

"""
Module with classes to support qcow2 image configuration.
"""


class Qcow2Config:
    """Configuration for generating a qcow2 image."""

    def __init__(self, qcow2_json: dict = None):
        if qcow2_json:
            # The path where the image will be created
            self.image_output_dir: str = qcow2_json["imageOutputDir"]
            # The QNX host path (if it is required)
            self.qnx_host_dir: str = qcow2_json.get("qnxHostDir", None)

    @staticmethod
    def from_values(image_output_dir: str, qnx_host_dir: str = None):
        conf = Qcow2Config()
        conf.image_output_dir = image_output_dir
        conf.qnx_host_dir = qnx_host_dir
        return conf
