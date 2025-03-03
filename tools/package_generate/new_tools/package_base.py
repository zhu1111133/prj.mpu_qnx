from abc import ABC, abstractmethod
from typing import List

class FileObj(ABC):
    def __init__(self):
        pass
    @abstractmethod
    def fullPath(self) -> str:
        return ""
    def fileName(self) -> str:
        return ""
 
 
# 抽象基类 MetaDataObject
class MetaDataObject(ABC):
    @abstractmethod
    def generateManifest(self) -> None:
        pass
 
# 抽象基类 PackageObject
class PackageObject(ABC):
    @abstractmethod
    def package(self) -> None:
        pass
 
    @abstractmethod
    def unpackage(self) -> None:
        pass

    def __sub__(self, other: 'PackageObject') -> 'PackageObject':
        return self.diff(other)
        pass
 
    @abstractmethod
    def diff(self, other: 'PackageObject') -> 'PackageObject':
        pass
 
# MetaDataObject 的子类
 
class Software_Cluster_Manifest(MetaDataObject):
    def generateManifest(self) -> None:
        print("Generating Software Cluster Manifest")
 
class SoftwarePackage_Manifest(MetaDataObject):
    def generateManifest(self) -> None:
        print("Generating SoftwarePackage Manifest")
 
class VehicleUpdatePackage_Manifest(MetaDataObject):
    def generateManifest(self) -> None:
        print("Generating VehicleUpdatePackage Manifest")
 
 
# PackageObject 的子类
class Software_Cluster_Package(PackageObject):
    def __init__(self, manifest: Software_Cluster_Manifest, artifacts: List['Software_Cluster_Artifact']):
        self.manifest = manifest
        self.artifacts = artifacts
 
    def package(self) -> None:
        print("Packaging Software Cluster Package")
        self.manifest.generateManifest()
        for artifact in self.artifacts:
            artifact.package()
 
    def unpackage(self) -> None:
        print("Unpackaging Software Cluster Package")
        for artifact in self.artifacts:
            artifact.unpackage()
 
    def diff(self, other: 'Software_Cluster_Package') -> 'Software_Cluster_Package':
        print("Diffing Software Cluster Package")
        # 简单实现: 返回一个新的对象代表差异
        diff_artifacts = [artifact.diff(other_artifact) for artifact, other_artifact in zip(self.artifacts, other.artifacts)]
        return Software_Cluster_Package(self.manifest, diff_artifacts)
 
class Software_Cluster_Artifact(PackageObject):
    def __init__(self, name: str):
        self.name = name
 
    def package(self) -> None:
        print(f"Packaging Software Cluster Artifact {self.name}")
 
    def unpackage(self) -> None:
        print(f"Unpackaging Software Cluster Artifact {self.name}")
 
    def diff(self, other: 'Software_Cluster_Artifact') -> 'Software_Cluster_Artifact':
        print(f"Diffing Software Cluster Artifact {self.name} with {other.name}")
        return Software_Cluster_Artifact(f"{self.name}_diff")
 
# Software_Package_Artifact 由一个 Software_Cluster_Manifest 和多个 Software_Cluster_Package 组成
class Software_Package_Artifact(PackageObject):
    def __init__(self, name: str, manifest: Software_Cluster_Manifest, packages: List[Software_Cluster_Package]) -> None:
        self.name = name
        self.manifest = manifest
        self.packages = packages
 
    def package(self) -> None:
        print(f"Packaging {self.name}")
        self.manifest.generateManifest()
        for pkg in self.packages:
            pkg.package()
 
    def unpackage(self) -> None:
        print(f"Unpackaging {self.name}")
        for pkg in self.packages:
            pkg.unpackage()
 
    def diff(self, other: 'Software_Package_Artifact') -> 'Software_Package_Artifact':
        print(f"Diffing {self.name} with {other.name}")
        diff_packages = [pkg.diff(other_pkg) for pkg, other_pkg in zip(self.packages, other.packages)]
        return Software_Package_Artifact(f"{self.name}_diff", self.manifest, diff_packages)
 
class Vehicle_Update_Package_Artifact(PackageObject):
    def __init__(self, name: str) -> None:
        self.name = name
 
    def package(self) -> None:
        print(f"Packaging {self.name}")
 
    def unpackage(self) -> None:
        print(f"Unpackaging {self.name}")
 
    def diff(self, other: 'Vehicle_Update_Package_Artifact') -> 'Vehicle_Update_Package_Artifact':
        print(f"Diffing {self.name} with {other.name}")
        return Vehicle_Update_Package_Artifact(f"{self.name}_diff")
 
# Vehicle_Update_Package 由多个 Vehicle_Update_Package_Artifact 和一个 VehicleUpdatePackage_Manifest 组成
class Vehicle_Update_Package(PackageObject):
    def __init__(self, artifacts: List[Vehicle_Update_Package_Artifact], manifest: VehicleUpdatePackage_Manifest, name: str) -> None:
        self.artifacts = artifacts
        self.manifest = manifest
        self.name = name
 
    def package(self) -> None:
        print(f"Packaging {self.name}")
        for artifact in self.artifacts:
            artifact.package()
        self.manifest.generateManifest()
 
    def unpackage(self) -> None:
        print(f"Unpackaging {self.name}")
        for artifact in self.artifacts:
            artifact.unpackage()
 
    def diff(self, other: 'Vehicle_Update_Package') -> 'Vehicle_Update_Package':
        print(f"Diffing {self.name} with {other.name}")
        diff_artifacts = [artifact.diff(other_artifact) for artifact, other_artifact in zip(self.artifacts, other.artifacts)]
        return Vehicle_Update_Package(diff_artifacts, self.manifest, f"{self.name}_diff")
 
# Software_Package 继承于 PackageObject，并且由多个 Software_Package_Artifact 和一个 SoftwarePackage_Manifest 组合而成
class Software_Package(PackageObject):
    def __init__(self, artifacts: List[Software_Package_Artifact], manifest: SoftwarePackage_Manifest) -> None:
        super().__init__("Software Package")
        self.artifacts = artifacts
        self.manifest = manifest
 
    def package(self) -> None:
        print("Packaging Software Package")
        for artifact in self.artifacts:
            artifact.package()
        self.manifest.generateManifest()
 
    def unpackage(self) -> None:
        print("Unpackaging Software Package")
        for artifact in self.artifacts:
            artifact.unpackage()
 
    def diff(self, other: 'Software_Package') -> 'Software_Package':
        print("Diffing Software Package")
        diff_artifacts = [artifact.diff(other_artifact) for artifact, other_artifact in zip(self.artifacts, other.artifacts)]
        return Software_Package(diff_artifacts, self.manifest)
 
# 抽象基类 DiffTool
class DiffTool(ABC):
    @abstractmethod
    def perform_diff(self, obj1: PackageObject, obj2: PackageObject) -> PackageObject:
        pass
 
# 具体的差分工具
class SoftwarePackageDiffTool(DiffTool):
    def perform_diff(self, obj1: PackageObject, obj2: PackageObject) -> PackageObject:
        print("Performing diff on Software Package")
        return obj1.diff(obj2)
 
class VehicleUpdatePackageDiffTool(DiffTool):
    def perform_diff(self, obj1: PackageObject, obj2: PackageObject) -> PackageObject:
        print("Performing diff on Vehicle Update Package")
        return obj1.diff(obj2)
 
# 工厂基类
class AbstractFactory(ABC):
    @abstractmethod
    def create_manifest(self) -> MetaDataObject:
        pass
 
    @abstractmethod
    def create_artifacts(self) -> List[PackageObject]:
        pass
 
    @abstractmethod
    def create_package(self) -> PackageObject:
        pass
 
    @abstractmethod
    def create_diff_tool(self) -> DiffTool:
        pass
 
class SoftwareClusterFactory(AbstractFactory):
    def create_manifest(self) -> Software_Cluster_Manifest:
        return Software_Cluster_Manifest()
 
    def create_artifacts(self, artifact_names: List[str]) -> List[Software_Cluster_Artifact]:
        return [Software_Cluster_Artifact(name) for name in artifact_names]
 
    def create_package(self, artifact_names: List[str]) -> Software_Cluster_Package:
        manifest = self.create_manifest()
        artifacts = self.create_artifacts(artifact_names)
        return Software_Cluster_Package(manifest, artifacts)
   
    def create_diff_tool(self) -> DiffTool:
        return SoftwarePackageDiffTool()
 
# 具体工厂类用于创建软件包相关对象和差分工具
class SoftwarePackageFactory(AbstractFactory):
    def create_manifest(self) -> SoftwarePackage_Manifest:
        return SoftwarePackage_Manifest()
 
    def create_artifacts(self) -> List[Software_Package_Artifact]:
        cluster_manifest = Software_Cluster_Manifest()
        cluster_packages = [Software_Cluster_Package(cluster_manifest, []) for _ in range(3)]  # 创建三个软件集群包
        return [Software_Package_Artifact(f"artifact_{i}", cluster_manifest, cluster_packages) for i in range(2)]  # 创建两个软件包工件
 
    def create_package(self) -> Software_Package:
        artifacts = self.create_artifacts()
        manifest = self.create_manifest()
        return Software_Package(artifacts, manifest)
 
    def create_diff_tool(self) -> DiffTool:
        return SoftwarePackageDiffTool()
 
# 具体工厂类用于创建车辆更新包相关对象和差分工具
class VehicleUpdatePackageFactory(AbstractFactory):
    def create_manifest(self) -> VehicleUpdatePackage_Manifest:
        return VehicleUpdatePackage_Manifest()
 
    def create_artifacts(self) -> List[Vehicle_Update_Package_Artifact]:
        return [Vehicle_Update_Package_Artifact(f"app_{i}") for i in range(2)]  # 创建两个车辆更新包工件
 
    def create_package(self) -> Vehicle_Update_Package:
        artifacts = self.create_artifacts()
        manifest = self.create_manifest()
        return Vehicle_Update_Package(artifacts, manifest, "update.zip")
   
    def create_diff_tool(self) -> DiffTool:
        return VehicleUpdatePackageDiffTool()
 
class Software_Cluster_Builder:
    def __init__(self):
        self.artifacts = []
        self.manifest = None
 
    def build_artifacts(self, artifact_names: List[str]) -> None:
        self.artifacts = [Software_Cluster_Artifact(name) for name in artifact_names]
 
    def build_manifest(self) -> None:
        self.manifest = Software_Cluster_Manifest()
 
    def build_package(self) -> Software_Cluster_Package:
        return Software_Cluster_Package(self.manifest, self.artifacts)
   
# 软件包建造者类
class SoftwarePackageBuilder:
    def __init__(self):
        self.artifacts = []
        self.manifest = None
 
    def build_artifacts(self, artifact_names: List[Software_Cluster_Package]) -> None:
        self.artifacts = [Software_Package_Artifact(name) for name in artifact_names]
 
    def build_manifest(self) -> None:
        self.manifest = SoftwarePackage_Manifest()
 
    def build_package(self, name: str) -> Software_Package:
        return Software_Package(name, self.manifest, self.artifacts)
 
 
# 车辆更新包建造者类
class VehicleUpdatePackageBuilder:
    def __init__(self):
        self.artifacts = []
        self.manifest = None
 
    def build_artifacts(self, artifact_names: List[Software_Package]) -> None:
        self.artifacts = [Vehicle_Update_Package_Artifact(name) for name in artifact_names]
 
    def build_manifest(self) -> None:
        self.manifest = VehicleUpdatePackage_Manifest()
 
    def build_package(self, name: str) -> Vehicle_Update_Package:
        return Vehicle_Update_Package(name, self.manifest, self.artifacts)
 