.. _swcdd-introduction-to-the-subsystem:

Introduction to the Subsystem / Component
=========================================

.. Tip::

    A short description of the subsystem is provided in this chapter.
    Also a context diagram will be helpful to show how the subsystem is
    embedded to the remaining system. As the static architecture will be
    documented in chapter
    :ref:`swcdd-static-software-architecture-and-deployment-to-SW-domains`,
    in this introduction only a rough overview shall be given to help
    the reader understanding the context.

Context
-------

OTA Client
~~~~~~~~~~~~~~~~~~~~~

**OTA Client** is an Adaptive Application that establishes a communication channel between the **Backend** and the **UCM Master**. 

**OTA Client** 是一个自适应应用程序，用于在 **Backend** 和 **UCM Master** 之间建立通信通道。

The **OTA Client** uses the **UCM Master** as a service provider via **ara::com**. It should handle any communication protocols between the **OTA Client** and the **Backend** and convert them to the **ara::com transport protocol**.

**OTA Client** 通过 **ara::com** 使用 **UCM Master** 作为服务提供者。它应处理 **OTA Client** 和 **Backend** 之间的通信协议，并将其转换为 **ara::com 传输协议**。

The **OTA Client** is responsible for transferring **Software Packages** from the **Backend** to the **UCM Master**. It must comply with the package transfer requirements and track the current state of the campaign.

**OTA Client** 负责将 **Software Packages** 从 **Backend** 传输到 **UCM Master**。它必须遵循包传输要求并跟踪当前的更新状态。

Key functionalities include:
- Complying with the package transfer requirements.
- Subscribing to **UCM Master**’s `RequestedPackage`, `TransferState`, and `SafetyState` fields.
- Supporting multiple data transfers in parallel.

主要功能包括：
- 遵循包传输要求。
- 订阅 **UCM Master** 的 `RequestedPackage`、`TransferState` 和 `SafetyState` 字段。
- 支持并行多个数据传输。


UCM Master
~~~~~~~~~~~~~~~~~~~~~

**UCM Master** is a central entity responsible for managing the update process within a vehicle's domain. It coordinates the communication and transfer of **Software Packages** between the **OTA Client** and **Flashing Adapter**. **UCM Master** controls the software update campaign and ensures that the correct packages are transferred and installed to the vehicle.

**UCM Master** 是一个中心实体，负责管理车辆领域内的更新过程。它协调 **OTA Client** 和 **Flashing Adapter** 之间的通信和 **Software Packages** 的传输。**UCM Master** 控制软件更新任务，确保正确的软件包被传输并安装到车辆中。

The **UCM Master** subscribes to and manages multiple software update campaigns, ensuring that only one campaign is active at a time within the same network domain. It handles the distribution of **Software Packages** and supervises the transfer and installation process.

**UCM Master** 订阅并管理多个软件更新任务，确保在同一网络域内一次只启动一个更新任务。它处理 **Software Packages** 的分发，并监督传输和安装过程。

Key functionalities include:
- Distributing **Software Packages** to vehicles.
- Coordinating and managing update campaigns.
- Ensuring no interference between ongoing campaigns.

主要功能包括：
- 向车辆分发 **Software Packages**。
- 协调和管理更新任务。
- 确保正在进行的任务之间没有干扰。

It can aggregate and return information about the installed **Software Clusters** to the **Backend** for further decision-making on updates.

它可以汇总并返回关于已安装 **Software Clusters** 的信息给 **Backend**，以便进一步的更新决策。

UCM
~~~~~~~~~~~~~~~~~~~~~

**UCM (Update and Configuration Management)** is a framework designed to manage software updates and configurations in automotive systems. It coordinates the distribution, transfer, and installation of software packages across different components within a vehicle. UCM ensures that software updates are applied efficiently and safely, maintaining the integrity of the vehicle's systems.

**UCM（更新与配置管理）** 是一个旨在管理汽车系统中软件更新和配置的框架。它协调不同组件之间的软件包分发、传输和安装。UCM 确保软件更新能够高效且安全地应用，从而保持车辆系统的完整性。

The UCM framework consists of various components like the **OTA Client**, **UCM Master**, and **Flashing Adapter**, each responsible for specific parts of the update process. These components work together to ensure a seamless update experience for the vehicle.

UCM 框架由多个组件组成，如 **OTA Client**、**UCM Master** 和 **Flashing Adapter**，每个组件负责更新过程中的特定部分。这些组件协同工作，确保车辆的软件更新过程无缝进行。

Key functionalities of UCM include:
- Managing software update campaigns.
- Coordinating communication between backend services and in-vehicle systems.
- Ensuring safe and successful installation of software updates.

UCM 的主要功能包括：
- 管理软件更新任务。
- 协调后端服务与车载系统之间的通信。
- 确保软件更新的安全和成功安装。

UCM also includes mechanisms for verifying the software version, detecting and handling errors during the update process, and managing configurations that are needed to support the vehicle's systems after the update.

UCM 还包括验证软件版本、在更新过程中检测和处理错误的机制，以及管理更新后支持车辆系统所需的配置。

Flashing Adapter
~~~~~~~~~~~~~~~~~~~~~~~


**Flashing Adapter** is an application used when the UCM Master is updating an AUTOSAR Classic Platform or any platform that can be flashed via diagnostic communication. It facilitates the transfer of software packages from the Backend to the UCM Master and communicates with the ECU over the vehicle’s diagnostic bus.

**Flashing Adapter** 是一个应用程序，用于在 UCM Master 更新 AUTOSAR Classic 平台或任何可以通过诊断通信进行闪存更新的平台时。它帮助将软件包从后端传输到 UCM Master，并通过车辆的诊断总线与 ECU 进行通信。

Flashing Adapter works by sending diagnostic sequences specific to the OEM, utilizing the **ara::com** protocol to communicate with UCM Master and the AUTOSAR Adaptive Platform.

Flashing Adapter 通过发送特定于 OEM 的诊断序列工作，利用 **ara::com** 协议与 UCM Master 和 AUTOSAR 自适应平台进行通信。

The key functionalities of the Flashing Adapter include:
- Transferring software packages to ECUs via diagnostic communication.
- Detecting and handling communication interruptions during the transfer process.
- Retrying transfers if an interruption occurs and determining whether to notify the client of the interruption.

Flashing Adapter 的主要功能包括：
- 通过诊断通信将软件包传输到 ECU。
- 在传输过程中检测和处理通信中断。
- 如果发生中断，重新传输并决定是否通知客户端中断信息。

Flashing Adapter is designed to be flexible, supporting various proprietary communication protocols between the Backend and the UCM Master, while ensuring compatibility with the diagnostic protocols of different ECUs.

Flashing Adapter 被设计为灵活的，支持后端和 UCM Master 之间的各种专有通信协议，同时确保与不同 ECU 的诊断协议兼容。



Problem Space
-------------

*A summary and explanation of the fundamental problem.*

Solution Ideas and Strategy
---------------------------

*A summary and explanation of the fundamental solution ideas and
strategy.*

*Motivation:*

*Most architectures are based upon some specific solution ideas or
strategies. These ideas should be familiar to everyone involved into the
architecture.*

Constraints
-----------

This section lists the technical and organizational constraints of the
subsystem. Further constraints for the overall project are listed in the
SWAD.

*The subsystem design requires knowledge of all contexts that constrain software architects in their design decisions.
It must ensure the functionality, performance, and readiness of the data regardless of, for example, the system load condition.
To ensure an appropriate response to triggers and events and to consider unexpected changes or delays in the data or context,
it is mandatory that architects identify time-critical events and their functional requirements in this section.*

Technical Constraints
~~~~~~~~~~~~~~~~~~~~~

All technical constraints are listed in this section. This category
covers hard- and software infrastructure, applied technologies
(operating systems, middleware, databases, programming languages …).

================= =====================================================================================
**Hardware Constraints**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

================= =====================================================================================
**Software Constraints**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

================= =====================================================================================
**Operating System Constraints**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

================= =====================================================================================
**Programming Constraints**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================


Organizational Constraints
~~~~~~~~~~~~~~~~~~~~~~~~~~

All organizational, structural, and resource-related constraints are
listed in this section. This category also covers standards and legal
constraints that you must comply with.

================= =====================================================================================
**Organization and Structure**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

================= =====================================================================================
**Resources (Budget, Time, Personnel)**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

================= =====================================================================================
**Organizational Standards**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

================= =====================================================================================
**Legal Factors**
-------------------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= =====================================================================================

