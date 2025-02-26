# **********************************************************************************************************************
# *                                                                                                                    *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                  *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to    *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.     *
# * All rights reserved in the event of the grant of a patent, utility model or design.                                *
# *                                                                                                                    *
# **********************************************************************************************************************

from pete.lib.app import App, AppState
from pete.lib.app_config import AppConfig


class AraPipcDaemon(App):
    """Ara on Pipc daemon app."""

    def __init__(self, app_config: AppConfig):
        super().__init__(app_config)

    @classmethod
    def get(cls):
        app_config = AppConfig()
        app_config.name = "arapipcd"
        app_config.exe_path = "/opt/vrte/bin/arapipcd"
        arapipcd = AraPipcDaemon(app_config)
        arapipcd.append_env_var("LD_LIBRARY_PATH", "/opt/vrte/lib")
        return arapipcd
