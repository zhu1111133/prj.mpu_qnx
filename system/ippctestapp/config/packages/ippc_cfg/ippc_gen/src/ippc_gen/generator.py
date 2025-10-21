"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  @copyright (c) 2024 by Robert Bosch GmbH.
#
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =============================================================================

"""IPPC Generator module."""

import json
import logging
from datetime import datetime
from pathlib import Path

import jinja2

from .config import IppcConfig

# Set up logging
logger = logging.getLogger(__name__)


class _IppcGeneratorBase:
    templates = Path(__file__).parent / "templates"

    def __init__(self, config: IppcConfig) -> None:
        self.j2_env = jinja2.Environment(
            loader=jinja2.FileSystemLoader(self.templates),
            keep_trailing_newline=True,
            trim_blocks=True,
        )
        self.config = config

    def render(self, tmpl_name: str, output: Path, *args, **kwargs) -> None:
        template = self.j2_env.get_template(tmpl_name)

        content = template.render(*args, **kwargs, config=self.config, current_year=datetime.now().year)

        with output.open("w") as f:
            f.write(content)

        logger.debug(f"Generated {output} from {tmpl_name}")


class IppcCfgGenerator(_IppcGeneratorBase):
    templates = Path(__file__).parent / "templates" / "interface"

    def __init__(self, config: IppcConfig, base_folder: Path) -> None:
        super().__init__(config)

        self.base_folder = base_folder / f"ippc_cfg_{self.config.registry.name}"

    def _gen_code(self) -> None:
        output_dir = self.base_folder / "inc"
        output_dir.mkdir(parents=True, exist_ok=True)

        output = output_dir / f"ippc_cfg_{self.config.registry.name}.h"
        self.render("registry_cfg.h.j2", output)

        output = output_dir / f"ippc_cfg_{self.config.registry.name}_prv.h"
        self.render("registry_cfg_prv.h.j2", output)

        output_dir = self.base_folder / "inc_registry"
        output_dir.mkdir(parents=True, exist_ok=True)

        output = output_dir / f"ippc_cfg_{self.config.registry.name}_registry_init.h"
        self.render("registry_cfg_init.h.j2", output)

        output_dir = self.base_folder / "src"
        output_dir.mkdir(parents=True, exist_ok=True)

        output = output_dir / f"ippc_cfg_{self.config.registry.name}.c"
        self.render("registry_cfg.c.j2", output)

    def _gen_cmake(self) -> None:
        output = self.base_folder / "CMakeLists.txt"
        self.render("CMakeLists.txt.j2", output)

        output_dir = self.base_folder / "cmake"
        output_dir.mkdir(parents=True, exist_ok=True)
        output = output_dir / f"ippc_cfg_{self.config.registry.name}_registry-config.cmake"
        self.render("registry.cmake.j2", output)

    def _gen_conanfile(self) -> None:
        output = self.base_folder / "conanfile.py"
        self.render("conanfile.py.j2", output)

    def run(self) -> None:
        """Generate IPPC registry Configuration."""
        self.base_folder.mkdir(parents=True, exist_ok=True)

        self._gen_code()
        self._gen_cmake()
        self._gen_conanfile()


class IppcTestPackageGenerator(_IppcGeneratorBase):
    templates = Path(__file__).parent / "templates" / "test_package"

    def __init__(self, config: IppcConfig, base_folder: Path) -> None:
        super().__init__(config)

        self.base_folder = base_folder / f"ippc_cfg_{self.config.registry.name}"

    def _gen_test_package(self) -> None:
        output_dir = self.base_folder / "test_package"
        output_dir.mkdir(parents=True, exist_ok=True)

        output = output_dir / "CMakeLists.txt"
        self.render("CMakeLists.txt.j2", output)

        output = output_dir / "conanfile.py"
        self.render("conanfile.py.j2", output)

        output = output_dir / "main.c"
        self.render("main.c.j2", output)

    def run(self) -> None:
        """Generate IPPC test Package."""
        self.base_folder.mkdir(parents=True, exist_ok=True)

        self._gen_test_package()


class IppcDocsGenerator(_IppcGeneratorBase):
    templates = Path(__file__).parent / "templates" / "docs"

    def __init__(self, config: IppcConfig, base_folder: Path) -> None:
        super().__init__(config)

        self.base_folder = base_folder / f"ippc_cfg_{self.config.registry.name}" / "doc"

    def _mem_view(self) -> str:
        ret = {}

        for asil in ["QM", "ASILB", "ASILD"]:
            for port in self.config.ports:
                if port.asil == asil:
                    if asil not in ret:
                        ret[asil] = {}
                    ret[asil][port.name] = ["Sender Metadata", "Buffer Metadata", "Data Buffer"]

                for receiver in port.receivers:
                    if receiver.metadata_asil == asil:
                        if asil not in ret:
                            ret[asil] = {}
                        if port.name not in ret[asil]:
                            ret[asil][port.name] = []
                        ret[asil][port.name].append(f"Receiver metadata for '{receiver.name}'")

        return json.dumps(ret, indent=4)

    def run(self) -> None:
        """Generate IPPC Documentation."""

        self.base_folder.mkdir(parents=True, exist_ok=True)
        output = self.base_folder / f"ippc_cfg_{self.config.registry.name}.rst"
        self.render("index.rst.j2", output)

        output = self.base_folder / "conf.py"
        self.render("conf.py.j2", output)

        output = self.base_folder / "Makefile"
        self.render("Makefile.j2", output)

        output = self.base_folder / "Doxyfile"
        self.render("Doxyfile.j2", output)

        puml_dir = self.base_folder / "puml"
        puml_dir.mkdir(parents=True, exist_ok=True)

        output = puml_dir / f"ippc_cfg_{self.config.registry.name}_interfaces.puml"
        self.render("interfaces.puml.j2", output)

        output = puml_dir / f"ippc_cfg_{self.config.registry.name}_memory.puml"
        self.render("memory.puml.j2", output, mem_view=self._mem_view())


class IppcGenerators:
    """A class that generates code and files for the IPPC configuration.

    Args:
    ----
        config (IppcConfig): The configuration object for IPPC.
        base_folder (Path): base output folder

    Attributes:
    ----------
        config (IppcConfig): The configuration object for IPPC.

    """

    def __init__(self, config: IppcConfig, base_folder: Path) -> None:
        self.config = config
        self.base_folder: Path = base_folder

    def interface(self) -> None:
        """Generate IPPC interface code."""
        IppcCfgGenerator(self.config, self.base_folder).run()
        IppcTestPackageGenerator(self.config, self.base_folder).run()

    def docs(self) -> None:
        """Generate IPPC test Package."""
        IppcDocsGenerator(self.config, self.base_folder).run()
