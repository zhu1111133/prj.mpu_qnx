# DWCEQOS Ethernet Driver - Performance Tuning Guide

This document describes the tunable parameters available for optimizing high-throughput performance of the Synopsys DesignWare Ethernet QoS (DWCEQOS) driver on QNX8.

## Overview

The DWCEQOS driver supports several runtime-configurable parameters via `sysctl` that can significantly improve network throughput, especially when using TCP Segmentation Offload (TSO) and handling high data rates.

---

## High Impact Optimizations

These parameters have the most significant effect on throughput and should be implemented first.

### 1. Enable OSF (Operate on Second Frame)

**What it does:** Allows the DMA engine to start processing the second packet while the first packet is still being transmitted. This reduces inter-frame gaps and improves overall throughput.

**Default:** Enabled (1)

**How to configure:**
```bash
# Enable OSF (recommended for high throughput)
sysctl hw.dwceqos.enable_osf=1

# Disable OSF (if compatibility issues arise)
sysctl hw.dwceqos.enable_osf=0
```

**When to change:** 
- Keep enabled (default) for maximum throughput
- Disable only if experiencing packet ordering issues or hardware compatibility problems

**Runtime tunable:** Yes (takes effect on next interface up/down cycle)

---

### 2. Increase TX Descriptor Count

**What it does:** Increases the transmit descriptor ring size, allowing more packets to be queued for transmission. Larger rings reduce the chance of running out of descriptors during bursts.

**Default:** 1024  
**Recommended:** 2048 or 4096 for high throughput

**How to configure:**
```bash
# Set TX descriptor count (must be set before driver loads)
sysctl hw.dwceqos.tx_desc_count=2048
```

**When to change:**
- Increase to 2048 for sustained high-throughput workloads
- Increase to 4096 for extreme burst scenarios
- Maximum supported: 8192

**Runtime tunable:** No (requires driver reload or system reboot)

**Memory impact:** ~32KB per 1024 descriptors

---

### 3. Increase RX Descriptor Count

**What it does:** Increases the receive descriptor ring size, allowing the driver to buffer more incoming packets. Prevents packet drops during receive bursts.

**Default:** 1024  
**Recommended:** 2048 for high throughput

**How to configure:**
```bash
# Set RX descriptor count (must be set before driver loads)
sysctl hw.dwceqos.rx_desc_count=2048
```

**When to change:**
- Increase to 2048 for high packet rate reception
- Increase to 4096 if experiencing RX drops under load
- Maximum supported: 8192

**Runtime tunable:** No (requires driver reload or system reboot)

**Memory impact:** ~32KB per 1024 descriptors

---

## Medium Impact Optimizations

These parameters provide additional tuning for specific workload characteristics.

### 4. TX Reap Interval

**What it does:** Controls how frequently completed TX descriptors are reclaimed. Lower values free descriptors faster but increase CPU overhead; higher values reduce CPU usage but may cause descriptor starvation.

**Default:** 8  
**Recommended range:** 4-16

**How to configure:**
```bash
# More aggressive descriptor reclaim (lower latency, higher CPU)
sysctl hw.dwceqos.tx_reap_interval=4

# Balanced (default)
sysctl hw.dwceqos.tx_reap_interval=8

# Less aggressive (lower CPU, may impact high burst scenarios)
sysctl hw.dwceqos.tx_reap_interval=16
```

**When to change:**
- Decrease to 4 if seeing TX descriptor exhaustion
- Increase to 16 if CPU usage is a concern and throughput is adequate
- Test different values to find optimal balance for your workload

**Runtime tunable:** Yes (change takes effect immediately)

---

## Configuration Examples

### High Throughput Configuration (TSO Enabled)

For maximum throughput with TSO workloads:

```bash
# Set before driver loads (add to startup script)
sysctl hw.dwceqos.tx_desc_count=2048
sysctl hw.dwceqos.rx_desc_count=2048

# Reload driver or reboot system

# Set runtime parameters after driver loads
sysctl hw.dwceqos.enable_osf=1
sysctl hw.dwceqos.tx_reap_interval=8
```

### Low-Latency Configuration

For minimizing latency at the expense of some CPU overhead:

```bash
# Set before driver loads
sysctl hw.dwceqos.tx_desc_count=1024
sysctl hw.dwceqos.rx_desc_count=1024

# Set runtime parameters
sysctl hw.dwceqos.enable_osf=1
sysctl hw.dwceqos.tx_reap_interval=4
```

---

## Viewing Current Settings

To check the current configuration:

```bash
# View all DWCEQOS parameters
sysctl hw.dwceqos

# View specific parameters
sysctl hw.dwceqos.enable_osf
sysctl hw.dwceqos.tx_desc_count
sysctl hw.dwceqos.rx_desc_count
sysctl hw.dwceqos.tx_reap_interval
```

---

## Performance Testing

After applying configuration changes, test throughput using:

```bash
# TCP throughput test (requires iperf3 on both ends)
iperf3 -c <server_ip> -t 60 -P 4

# With TSO enabled
ifconfig dwceqos0
# Look for: capabilities=<...,TSO,...>
```

Monitor for issues:
```bash
# Check for descriptor exhaustion or errors
nicinfo -i dwceqos0

# Monitor CPU usage
top

# Check for packet drops
netstat -i
```

---

## Additional Notes

### TSO Considerations

- TSO is automatically enabled if hardware supports it (check `ifconfig` output)
- TSO works best with larger descriptor rings (2048+)
- OSF complements TSO by reducing gaps between segmented packets

### Memory Constraints

Each descriptor consumes 16 bytes:
- 1024 descriptors = 16KB
- 2048 descriptors = 32KB
- 4096 descriptors = 64KB
- 8192 descriptors = 128KB

Total memory = (TX ring + RX ring) × 16 bytes

### DMA Burst Settings

The driver also uses optimized DMA burst settings:
- **PBLX8 mode:** Enabled (8× PBL multiplier)
- **TX PBL:** Auto-calculated from queue size (max 32, actual 256 beats)
- **RX PBL:** Fixed at 8 (actual 64 beats with PBLX8)

These are optimized defaults and typically don't need adjustment.

---

## Troubleshooting

### Descriptor Exhaustion

**Symptoms:** Reduced throughput, TX timeout messages  
**Solution:** Increase `tx_desc_count` or decrease `tx_reap_interval`

### Packet Drops

**Symptoms:** RX drops in `netstat -i`  
**Solution:** Increase `rx_desc_count`

### High CPU Usage

**Symptoms:** `io-pkt-*` process consuming excessive CPU  
**Solution:** Increase `tx_reap_interval`

### Out of Order Packets

**Symptoms:** Application-level reordering or retransmissions  
**Solution:** Try disabling OSF: `sysctl hw.dwceqos.enable_osf=0`

---

## References

- Synopsys DWC_ether_qos Databook
- QNX SDP 8.0 Documentation
- MPCIV-16589: Descriptor Ring Count Configuration
