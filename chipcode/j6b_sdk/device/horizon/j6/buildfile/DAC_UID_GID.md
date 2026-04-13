# DAC (Discretionary Access Control) - UID/GID Report

**Reference:** [DAC - MPC4 Docupedia](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/641242755/DAC)  
**Files:**
- `chipcode/j6b_sdk/hardware/minsys-qnx/images/hobot_j6b.build` (IFS build file)
- `chipcode/j6b_sdk/device/horizon/j6/buildfile/system.build` (System partition build file)

---

## 1. DAC UID/GID Range Definition (per MPC4 Guidelines)

| Range       | Stakeholder              | Description                                                        |
|-------------|--------------------------|---------------------------------------------------------------------|
| 1 – 1000    | Horizon                  | Kernel and drivers, BSP — Board support packages, QNX kernel/drivers |
| 2000 – 5000 | ETAS                     | VRTE middleware-based applications (doip, someip, etc.)              |
| 6000 – 7000 | Bosch and Horizon        | QNX Platform applications (keyinjection, shutdown, login, ssh, etc.) |
| 10000 – 20000 | AOS                    | Parking, driving, and other ASW applications                         |
| 21000 – 22000 | Customer Projects      | Customer project and third-party applications                        |

### QNX Recommended Rules (from DAC page):
1. UIDs and GIDs are integers; value **-1** is reserved. Negative IDs are strongly discouraged.
2. File/directory permissions (`perms`/`dperms`) and `uid`/`gid` of each IFS item **SHALL be explicitly defined**.
3. Applications **SHOULD NOT** execute with root privileges (`uid=0`) unless required.
4. Applications **SHOULD** release root privileges as soon as no longer needed.

---

## 2. UID/GID Ranges Actually Used

### 2.1 hobot_j6b.build (IFS)

| Range           | Category                  | Count (unique UIDs) | UIDs Used                                                                     |
|-----------------|---------------------------|---------------------|-------------------------------------------------------------------------------|
| 0               | Root                      | 0 active            | (Only commented-out test entries: `mdma_test`, `spidev_test`; OTA data files: `ota_mode_signature.txt`, `ota_install_status.txt`, `ota_install_result.txt`) |
| 100             | Shared libraries (BSP) [1–1000] | 1 (62 entries) | All shared `.so` files: libc, ldqnx-64, libgcc_s, libm, libc++, libstdc++, libslog2, libsecpol, libcrypto, libssl, libpam, libqh, libsocket, libz, libcurl, etc. |
| 139 – 433       | BSP drivers/tools (Horizon) [1–1000] | 93          | 139, 141–142, 145, 154–170, 172–186, 205, 208, 210, 219, 224, 227, 231, 233, 235, 237, 245, 259, 261, 268, 278, 280, 296, 317, 325–329, 347, 360–362, 366, 370–399, 426, 433 |
| 1000 – 1001     | User home directories     | 2                   | 1000 (`/home/qnxuser`), 1001 (`/home/qnxdriver`)                             |
| 6002            | Init scripts (Bosch) [6000–7000] | 1 (8 entries)  | `firewall.sh`, `hobot-appinit.sh`, `mountall.sh`, `hobot-log-service.sh`, `pre_shutdown.sh`, `secure_pre_shutdown.sh`, `post_shutdown.sh`, `ec_public_key.pem` |
| 6010            | Security policy tools (Bosch) [6000–7000] | 1 (7 entries) | `secpol`, `secpolgenerate`, `secpollaunch`, `secpolmonitor`, `secpolpush`, `secpol.bin`, `pf.conf` |
| 6020            | Shell/boot executables (Bosch) [6000–7000] | 1 (11 entries) | `ksh`, `hbinitrc`, `slm`, `toybox`, `slogger2`, `mqueue`, `pipe`, `waitfor`, `mount`, `sync`, `umount` |
| 6030            | SSH executables (Bosch) [6000–7000] | 1 (7 entries) | `sshd`, `sshd-session`, `sftp-server`, `ssh`, `scp`, `ssh-keygen`, `start_sshd` |
| 6007 – 6144     | Other Platform (Bosch) [6000–7000] | 58            | 6007–6009, 6011–6013, 6018–6019, 6027, 6032, 6036, 6051–6059, 6079–6081, 6090, 6094–6100, 6101–6103, 6106–6109, 6122–6130, 6132–6142, 6144 |

**Total unique UIDs: 159**

### 2.1.1 Subsystem UID Grouping Design

To prevent `ELIBACC` (error 83) boot failures caused by cross-UID library access restrictions,
executables are grouped into logical subsystems with a **shared UID per group**, and all shared
libraries use a **single common UID (100)** in the BSP range.

| Subsystem              | UID  | Range Justification                | Purpose                                       |
|------------------------|------|------------------------------------|-----------------------------------------------|
| Shared libraries       | 100  | BSP (1–1000) — system runtime      | Single UID for all `.so` files ensures any executable can load them |
| Init scripts           | 6002 | QNX Platform (6000–7000)           | Boot-time shell scripts run by ksh            |
| Security policy tools  | 6010 | QNX Platform (6000–7000)           | `secpolgenerate` and related security tools   |
| Shell / boot tools     | 6020 | QNX Platform (6000–7000)           | `ksh`, `hbinitrc`, `toybox`, core boot tools  |
| SSH                    | 6030 | QNX Platform (6000–7000)           | `sshd` and all SSH-related binaries           |

### 2.2 system.build (System Partition)

| Range           | Category                  | Count (unique UIDs) | UIDs Used                                                                     |
|-----------------|---------------------------|---------------------|-------------------------------------------------------------------------------|
| 0               | Root                      | 0 active            | (41 commented-out entries only)                                               |
| 100 – 367       | BSP (Horizon) [1–1000]    | 198                 | 100–153, 171, 187–200, 201–214, 215–267, 269–277, 279, 281–283, 287–289, 291–292, 297–314, 315–359, 367 |
| 900 – 901       | BSP (Horizon) [1–1000]    | 2                   | 900 (Python 3.11 — 936 entries), 901 (Valgrind — 126 entries)                |
| 6000 – 6093     | Platform (Bosch) [6000–7000] | 57               | 6000–6002, 6015–6017, 6020, 6023–6031, 6033–6039, 6041–6059, 6075–6078, 6082–6093 |

**Total unique UIDs: 258**

---

## 3. Violations & Observations

### 3.1 COMPLIANT: No Active uid=0 (Root) for Executables or Libraries

Both files have **no active (uncommented) entries with uid=0 for executables or shared libraries**.

- **hobot_j6b.build:** 2 commented-out entries (`mdma_test`, `spidev_test`); 3 OTA data files use uid=0 (`ota_mode_signature.txt`, `ota_install_status.txt`, `ota_install_result.txt`)
- **system.build:** 41 commented-out entries (screen, smmu, memobj, hiddi, various libs)

### 3.2 COMPLIANT: Shared Libraries Use Common UID (100)

All shared libraries in **hobot_j6b.build** use **uid=100 gid=100** (62 entries). This ensures:
- All executables from any subsystem (6010, 6020, 6030, etc.) can load libraries without `ELIBACC` (error 83)
- Only one cross-UID access rule is needed in `secpol.bin` per subsystem
- UID 100 is within the Horizon BSP range (1–1000) as shared libraries are part of the system runtime layer

### 3.3 COMPLIANT: Subsystem Executables Use Grouped UIDs

Executables with shared dependencies are grouped under a **common UID per logical subsystem** (6010, 6020, 6030, 6002) within the Bosch QNX Platform range (6000–7000), preventing cross-UID link failures between interdependent binaries.

### 3.4 OBSERVATION: UIDs 1000 and 1001 Outside Defined Ranges

In **hobot_j6b.build** (lines 382–383):
```
[uid=1000 gid=1000 type=dir dperms=0755] /home/qnxuser
[uid=1001 gid=1001 type=dir dperms=0755] /home/qnxdriver
```

UIDs 1000 and 1001 fall in a **gap between defined ranges** (BSP ends at 1000, VRTE starts at 2000). These are used for user home directories matching `/etc/passwd` entries (`qnxuser:x:1000:1000`, `qnxdriver:x:1001:1001`).

**Note:** The DAC page does not explicitly define range 1001–1999. uid=1000 is at the boundary of the BSP range.

### 3.5 OBSERVATION: Shared UIDs for Bulk Entries (uid=900, uid=901)

In **system.build**:
- **uid=900** is reused across **936 entries** (all Python 3.11 files and binaries)
- **uid=901** is reused across **126 entries** (all Valgrind files)
