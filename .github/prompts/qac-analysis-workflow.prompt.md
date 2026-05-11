---
description: Run a QAC static analysis workflow — scan, fix warnings, and verify fixes. Guides you through scan type, variant, and component selection interactively.
---

# QAC Analysis & Fix Workflow

You are guiding the user through a complete QAC static analysis cycle: **scan → fix → build → verify**.
Collect all required inputs interactively before proceeding.

### Skills vs Agents reference

**Skills** are instruction sets you follow directly (read and execute inline):

| Skill | Purpose |
|---|---|
| `qac-delta` | Run a delta (diff) QAC scan |
| `qac-full` | Run a full QAC scan |
| `qac-fix-warnings` | Interactive orchestrator — walks warnings one-by-one, delegates to sub-skills |
| `qacpp-warn-fetch` | Fetch documentation for a single warning ID |
| `qacpp-warn-fix` | Propose and apply a code fix for a single warning |
| `qacpp-warn-suppress` | Decide suppressibility and write suppression directive for a single warning |
| `qacpp-level-info` | Look up severity level, rule class, and suppressibility |
| `qacpp-dataflow-warning` | Classify dataflow warnings and recommend fix or suppress |

**Agents** are autonomous subagents you spawn via `runSubagent` (they run independently and return results):

| Agent | Purpose |
|---|---|
| `qacpp-fix-standalone` | Top-level orchestrator for bulk fixing — 8-phase parallel pipeline |
| `qacpp-fetch-agent` | Fetches docs for one warning ID (spawned by `qacpp-fix-standalone` Phase 2) |
| `qacpp-analysis-agent` | Analyses warnings in one source file (spawned by `qacpp-fix-standalone` Phase 3) |
| `qacpp-verify-solutions` | Verifies proposed fixes for risk and classifies them (spawned by `qacpp-fix-standalone` Phase 4) |
| `qacpp-fix-agent` | Fixes/suppresses warnings in one source file (spawned by `qacpp-fix-standalone` Phase 6) |
| `qacpp-review-agent` | Reviews applied changes in one file (spawned by `qacpp-fix-standalone` Phase 7) |

User input (may be empty or partial):

$ARGUMENTS

---

## Step 1: Collect inputs

Ask the user the following questions using clickable options. Skip any question whose answer is
already provided in `$ARGUMENTS`.

### Q1 — Scan type

> **What type of QAC scan do you want to run?**

| Option | Description |
|---|---|
| **Delta (diff)** | Only warnings introduced by your branch vs `origin/develop`. Requires `CONAN_LOGIN_USERNAME` and `CONAN_PASSWORD`. |
| **Full** | All warnings for a variant/component. Good for baseline analysis. |
| **Skip scan (use existing report)** | Jump straight to fixing using an existing CSV report file. |

Use the `qac-delta` **skill** for the delta scan and the `qac-full` **skill** for the full scan. If the user selects "Skip scan", ask them to provide the path to the existing CSV report file.

### Q2 — Build variant

> **Which build variant?**

| Option | Default? |
|---|---|
| `ghsarm_ppj_mpc4_base_b1_rel_app` | yes |
| `ghsarm_cpj_isuzu_mpc4S_plus_b1_rel_app` | |
| `ghsarm_cpj_nissan_l21c_mpc4_base_b1_rel_app` | |
| `ghsarm_cpj_nissan_pk2c_mpc4_base_b1_rel_app` | |
| `ghsarm_Release_sbl` | |
| **See README for full list** | |

If the user selects **"See README for full list"** or provides an unrecognised variant name, read
`README.md` in the workspace root to discover all buildable variants. Look for sections that list
CMake presets, conan profiles, or build commands (e.g. lines matching `ghsarm_` or `cmake --preset`).
Present the discovered variants to the user and ask them to pick one.


### Q3 — Component filter (optional)

> **Filter to a specific component?** (leave empty for all)

Common components: `ov_cubas`, `ov_dia`,`ov_evm`, `ov_fct`, `ov_globaltime`, `ov_net`, `ov_os`, `ov_ota`, `ov_pdm`, `ov_prm`,`ov_sec`, `ov_sysconfig`, `ov_uss`, `ov_valin`, `ov_valout`, `fv_dia`, `fv_evm`,`fv_net`, `fv_ota`, `fv_pdm`, `fv_sec`,`fv_valin`, `fv_valout`

If the user provides a component name, construct the regex filter as `.*<component>.*`
(e.g., `ov_dia` becomes `.*ov_dia.*`).

### Q4 — Fix approach (ask after scan completes or when using existing report)

> **How would you like to fix warnings?**

| Option | Best for | Description |
|---|---|---|
| **Interactive** (`qac-fix-warnings` **skill**) | Few warnings | Walk through each warning one-by-one; uses `qacpp-warn-fetch`/`qacpp-warn-fix`/`qacpp-warn-suppress` skills |
| **Bulk** (`qacpp-fix-standalone` **agent**) | Many warnings | Parallel 8-phase pipeline via subagents: fetch → analyse → verify → approve → fix → review → report |
| **Review only** | Just exploring | Show the summary and severity breakdown without fixing anything |

---

## Step 2: Run the scan

Based on the collected inputs, execute the appropriate skill:

### If Delta scan:
1. First check credentials:
   ```bash
   echo "CONAN_LOGIN_USERNAME=${CONAN_LOGIN_USERNAME:+SET}" && echo "CONAN_PASSWORD=${CONAN_PASSWORD:+SET}"
   ```
   If either is not set, stop and tell the user to export them.

2. Use the `qac-delta` **skill**:
   - Base: `bash ./tools/quality_check/run_quality_checks.sh -v <variant> -qac -delta`
   - With filter: add `-cf "<filter>"`
   - Results: `build/<variant>/qac/diff/`

### If Full scan:
1. Use the `qac-full` **skill**:
   - Base: `bash ./tools/quality_check/run_quality_checks.sh -v <variant> -qac`
   - With filter: add `-cf "<filter>"`
   - Results: `build/<variant>/qac/full/`

### If using existing report:
1. Ask for the CSV path, or discover it:
   ```bash
   find $(pwd)/reports/ -name "qacli-view-analysis.csv" 2>/dev/null
   ```
   or
   ```bash
   find $(pwd)/build/<variant>/qac/ -name "*.csv" 2>/dev/null
   ```

---

## Step 3: Present the summary

After the scan (or after locating an existing report):

1. Parse the CSV results.
2. Present the severity breakdown:

   | Severity | Active | Suppressed | Action Required |
   |----------|--------|------------|-----------------|
   | 1 | n | n | Fix (never suppress) |
   | 2 | n | n | Fix or suppress (Given rationale only) |
   | 3 | n | n | Fix or suppress (Free rationale) |
   | 4 | n | n | Fix or suppress (Free rationale) |
   | 5 | n | n | Fix (never suppress) |
   | 6 | n | n | Fix (never suppress) |
   | 7 | n | n | Fix (never suppress) |
   | 8 | n | n | Fix (never suppress) |
   | 9 | n | n | Fix (never suppress) |

   **Active** = unsuppressed warnings requiring action. **Suppressed** = already suppressed in code.
   (Severities 0, 6, 9 are excluded — no action required.)

3. Show top affected files and most frequent rule IDs.
4. Ask the user **Q4** (fix approach) if not already answered.

---

## Step 4: Fix warnings

Give the user an option to select - which level of warnings to be fixed
- it can be a single level (e.g., only 5) or multiple levels (e.g., 2, 3, 4) or all levels (2, 3, 4, 5, 7, 8).

### Interactive mode (skills only — no subagents)
Use the `qac-fix-warnings` **skill** with the collected parameters:
- It orchestrates these **skills** sequentially: `qacpp-warn-fetch` → `qacpp-level-info` → `qacpp-warn-fix` / `qacpp-warn-suppress`
- Walks through each warning with the user deciding fix vs suppress.

### Bulk mode (agent pipeline — uses subagents)
Invoke the `qacpp-fix-standalone` **agent** via `runSubagent` with the CSV path:
- Phase 1: Parse & deduplicate
- Phase 2: Parallel doc fetch (`qacpp-fetch-agent` **agent** per warning)
- Phase 3: Parallel code analysis (`qacpp-analysis-agent` **agent** per file)
- Phase 4: Solution verification (`qacpp-verify-solutions` **agent**)
- Phase 5: User approval of each proposed fix
- Phase 6: Parallel fixing (`qacpp-fix-agent` **agent** per file)
- Phase 7: Parallel review (`qacpp-review-agent` **agent** per file)
- Phase 8: Final report (qacpp_fix_results.yaml)

### Review only mode
Present the full summary and let the user explore — no edits made.

---

## Step 5: Build verification

After fixes are applied, confirm the build is clean:

Target build APP one box
```bash
conan install . -pr:h tools/conan/profiles/ghsarm_ppj_mpc4_base_b1_rel_app --build=missing
cmake --preset ghsarm_ppj_mpc4_base_b1_rel_app
cmake --build --preset ghsarm_ppj_mpc4_base_b1_rel_app
```

Check the exit code and output for error keywords (`error`, `Error`, `ERROR`, `failed`, `FAILED`).
If the build fails, report the error and do NOT proceed to verification scan.

---

## Step 6: Verification scan (match initial scan type)

Re-run the **same scan type selected initially** to confirm fixes are effective:

- If initial scan was **Delta**:
   ```bash
   bash ./tools/quality_check/run_quality_checks.sh -v <variant> -qac -delta
   ```
- If initial scan was **Full**:
   ```bash
   bash ./tools/quality_check/run_quality_checks.sh -v <variant> -qac
   ```
(use the same component filter if one was used)

For delta verification, results compare against `origin/develop`, showing warnings remaining from your changes.

Present a before/after comparison:
- Warnings before fix: N
- Warnings after fix: M
- Resolved: N - M
- Remaining: M (list them if any)

If remaining warnings exist, offer to loop back to Step 4 for another fix iteration.

---

## Rules

- Severity 5, 6, 7, 8, 9: always fix, never suppress.
- Severity 1, 2, 3, 4: disregard, no action.
- `rbSupNever` rule class: always fix regardless of severity.
- Always prefer fixing over suppression.
- Always build-verify before running the verification scan.
- Always use delta scan for the verification step, even if the initial scan was full.
