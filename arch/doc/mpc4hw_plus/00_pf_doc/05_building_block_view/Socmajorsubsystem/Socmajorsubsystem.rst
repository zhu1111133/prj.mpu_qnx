5.2 SoC Major subsystem
#######################

+---------------------------+----------------------------------------------------------------------------+
| Responsible Team          | SW Architecture                                                            |
+---------------------------+----------------------------------------------------------------------------+
| Responsible Name          | Sai Dutt Dundigala                                                         |
+---------------------------+----------------------------------------------------------------------------+
| Stakeholders              | SWARCH team                                                                |
+---------------------------+----------------------------------------------------------------------------+
| Contact (optional)        | NA                                                                         |
+---------------------------+----------------------------------------------------------------------------+
| Version                   | V1.0                                                                       |
+---------------------------+----------------------------------------------------------------------------+
| Date                      | 27.10.2025                                                                 |
+---------------------------+----------------------------------------------------------------------------+
| Decision Maker            | NA                                                                         |
+---------------------------+----------------------------------------------------------------------------+
| Status                    | Approved                                                                   |
+---------------------------+----------------------------------------------------------------------------+

SoC Major subsystem
-------------------
This high level diagram is an inclusion from the official artifact and given here as an overview for the more detailed building block views per major samples.

.. image:: drawio_designs/Socmajorsubsystemv1.drawio.png
    :height: 700px
    :width: 700px

Contained MCU and MPU Domains
-----------------------------
- **MCU (Microcontroller) Domain** 
  The MCU domain reaches ASIL-D safety level and is suitable for critical tasks such as SoC.
    - **MCU subsystem**::
      Two Cortex-R52+ has dual lockstep mode for each core. Has its own peripherals like 2x I2C , 2x UART, 9-channel ADC, 6x CAN and so on.
    - **HSM subsystem**::
      One Cortex-R52+ has dual lockstep mode. Has its own peripherals like Timer , SYSCNT, EFUSE, HASH and so on.
    - **DDR subsystem**::
      There is one DDR subsystem in this device, with a DDR controller, a DDR PHY and other SoC logics. The interface supports LPDDR5, up to 6400Mbps, and LPDDR4X, up to 4267Mbps.
- **MPU (MicroProcessor) Domain** 
  The MCU domain reaches ASIL-D safety level and is suitable for critical tasks such as SoC.
    - **MPU subsystem**::
      Four Cortex-A520AE cores with ARMv9.2-A architecture. Contains a private L1 cache and the L2 cache is shared by two cores. At the same time the L3 cache is provided in DSU for all four cores.
    - **BPU(Brain Processing Unit) subsystem**::
      One BPU AI Processor based on Horizon’s new generation BPU Nash Architecture. This BPU core provides 18TOPS for J6B Base.
    - **Camera subsystem**::
      Takes in image sensor data over the MIPI RX interfaces. Modules like ISP, pyramid, GDC are integrated to provide desired size and quality imaging frames.
    - **Video subsystem**::
      Contains a VPU module, providing the following capabilities like H.264/H.265 video encoding/decoding(up to 4K@60fps) and The encoder supports I/P frames, and the decoder supports I/P/B frames.
    - **VDSP subsystem**::
      Contains a v130 DSP processor that provides optimized high-performance for vision, image and video processing power.
    - **Peripherals subsystem**::
      Consists of a series of mid-speed to low-speed modules, providing the device with flexible communications to external devices.
  
