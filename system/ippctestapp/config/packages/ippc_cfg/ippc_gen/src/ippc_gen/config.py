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

from __future__ import annotations

import hashlib
from typing import TYPE_CHECKING, Any, Literal, cast

import pydantic
from pydantic import BaseModel, PositiveInt
from ruamel.yaml import YAML
from typing_extensions import Self

if TYPE_CHECKING:
    from pathlib import Path

AsilType = Literal["QM", "ASILB", "ASILD"]
SWLocationType = Literal["RPU", "MCU20", "APU"]


class IppcRegistryConfig(BaseModel):
    name: str
    address: int
    asil: AsilType = "ASILD"
    strict: bool = True


class IppcSenderConfig(BaseModel):
    name: str
    location: SWLocationType

    @property
    def name_c(self) -> str:
        """
        Sanitize the name for C usage.
        """

        return self.name.replace("-", "")


class IppcReceiverConfig(IppcSenderConfig):
    metadata_asil: AsilType | None = None


class IppcChunkConfig(BaseModel):
    count: PositiveInt
    size: PositiveInt | None = None
    include: str | None = None
    type: str | None = None
    is_cpp: bool = False
    cmake_target: str | None = None
    cmake_package: str | None = None

    def model_post_init(self, __context: Any) -> None:
        if self.include.endswith(".hpp") or "::" in self.type:
            self.is_cpp = True

    @pydantic.model_validator(mode="after")
    def check(self) -> Self:
        if self.size is None and (self.type is None or self.include is None or self.cmake_target is None):
            msg = "size or type+include+cmake_target must be set"
            raise ValueError(msg)

        if self.size is not None and (
            self.type is not None or self.include is not None or self.cmake_target is not None
        ):
            msg = "size and type+include+cmake_target cannot both be set"
            raise ValueError(msg)

        return self


class IppcPortConfig(BaseModel):
    name: str
    asil: AsilType
    chunks: IppcChunkConfig
    description: str | None = ""
    sender: IppcSenderConfig

    # Unnamed receivers
    receiver_count: PositiveInt | None = None
    # Named receivers
    receivers: list[IppcReceiverConfig] | None = None

    _registry: str | None = None

    @property
    def id_full(self) -> int:
        data = f"{self._registry};{self.name};{self.chunks.type};{self.chunks.size}".encode()

        digest = hashlib.sha256(data).digest()
        return int.from_bytes(digest, "big")

    @property
    def id(self) -> int:
        return self.id_full & 0xFFFFFFFF

    def model_post_init(self, __context: Any) -> None:
        for receiver in self.receivers:
            if receiver.metadata_asil is None:
                receiver.metadata_asil = self.asil

    @pydantic.model_validator(mode="after")
    def check(self) -> Self:
        if self.name.lower().startswith("ippc_cfg_"):
            msg = "Port name cannot start with 'ippc_cfg_'. Use sender as a prefix instead."
            raise ValueError(msg)

        if self.receiver_count is None and self.receivers is None:
            msg = "receiver_count or receivers must be set"
            raise ValueError(msg)

        if self.receiver_count is not None and self.receivers is not None:
            msg = "receiver_count and receivers cannot both be set"
            raise ValueError(msg)

        if self.receiver_count is not None:
            self.receivers = [f"{i:02d}" for i in range(self.receiver_count)]

        for receiver in self.receivers:
            if receiver.metadata_asil is None:
                msg = f"{self.name} - Receiver {receiver.name} metadata ASIL must be set"
                raise ValueError(msg)

            if (self.asil == "QM" and receiver.metadata_asil != "QM") or (
                self.asil == "ASILB" and receiver.metadata_asil == "ASILD"
            ):
                msg = f"Receiver metadata {receiver.metadata_asil} cannot be higher than port ASIL {self.asil}"
                raise ValueError(msg)

            if receiver.location == "MCU20" and receiver.metadata_asil != "QM":
                msg = f"MCU20 receivers ({self.name}) must be QM"
                raise ValueError(msg)

            if receiver.location == "APU" and receiver.metadata_asil == "ASILD":
                msg = f"APU receivers ({self.name}) cannot be ASIL D"
                raise ValueError(msg)

        return self


class IppcConfig(BaseModel):
    registry: IppcRegistryConfig
    ports: list[IppcPortConfig]

    def model_post_init(self, __context: Any) -> None:
        for port in self.ports:
            # Pydantic doesn't support referencing parent fields, but they should not be in the config,
            # so using a private field
            port._registry = self.registry.name  # noqa: SLF001

    @pydantic.model_validator(mode="after")
    def check(self) -> Self:
        if self.registry.strict:
            for port in self.ports:
                if port.chunks.size is not None:
                    msg = "Registry in Strict mode. Hard-coded chunk size is not allowed"
                    raise ValueError(msg)

        if len(self.ports) == 0:
            msg = "Empty registry is not allowed (due to QAC level 8)"
            raise ValueError(msg)

        # Ensure unique port IDs
        port_ids = [port.id for port in self.ports]
        if len(port_ids) != len(set(port_ids)):
            msg = "Duplicate port IDs detected"
            raise ValueError(msg)

        return self

    @property
    def cmake_packages(self) -> set[str]:
        return sorted(
            {port.chunks.cmake_package for port in self.ports if port.chunks.cmake_package is not None}, key=lambda x: x
        )

    @property
    def cmake_targets(self) -> set[str]:
        return sorted(
            {port.chunks.cmake_target for port in self.ports if port.chunks.cmake_target is not None}, key=lambda x: x
        )

    @property
    def cpp_required(self) -> bool:
        """Check if any port requires C++ code generation"""
        return any(port.chunks.is_cpp for port in self.ports)

    @property
    def ports_sorted(self) -> list[IppcPortConfig]:
        return sorted(self.ports, key=lambda port: port.id)

    @staticmethod
    def load(path: Path) -> IppcConfig:
        reader = YAML()
        data = reader.load(path)
        ta = pydantic.TypeAdapter(IppcConfig)
        model = ta.validate_python(data, strict=True)
        return cast(IppcConfig, model)
