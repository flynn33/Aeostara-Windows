# Changelog

All notable changes to Aeostara will be documented in this file.

## [0.1.0-rc.2]

- Bind all 61 contracts to the Aeostara 2.0 development revision and use ASH-Model 1.1.0 for the 16 transition masks, 512 realms and 32 orbits.
- Require explicit target resolution for ambiguous corrections. Add context-bound assessment, correction checks and fallback selection.
- Update the public client, conformance vectors and compiler requirement to MSVC 19.44.35230. Rebuild clients against the matching headers and libraries. Follow the [migration guide](docs/windows/ASH_CONFORMANCE.md) before reusing stored data.

## [0.1.0-rc.1] - 2026-10-11

### Windows SDK

- Native C++20 static Core SDK with x64 v143 Debug /MDd and Release /MD artifacts, curated public headers, relocatable CMake integration and native local-feed NuGet packaging.
- Owned strict bounded JSON and exact decimal canonicalization replace the previous public/runtime JSON dependency. Public serialization now uses `Aeostara::Json`.
- Owner-adopted immutable JSON-to-ASH supplement supplies complete opt-in mapping and recovery bindings while preserving pinned platform-neutral ASH semantics. Missing evidence returns truthful typed failures.
- Pure projection/classification/planning are separated from authorized native execution. Actual plan/policy/target/backup evidence, checked verification and truthful restoration replace arbitrary difference-driven healing.
- Bounded lean diagnostics ship in both installed configurations; development evidence is confined to source development builds. Explicit paired redacted incident exports report incomplete writes and unavailable causes.
- Public synthetic CMake/MSBuild client exercises authorized healing, pre-mutation policy rejection and verified restoration after forced failure.
- Apache License, Version 2.0 notices keep copyright with James Daley, allow commercial use, and require attribution and a record of changes.

This is a qualified compiler/runtime release candidate. Representative target-machine storage/ACL/crash validation remains deployment work. Actual acceptance evidence and release asset hashes are recorded by the release manifest.
## [0.1.0] - 2026-03-20

### Added

- **Core Contracts**: 11 structs (ObservedState, DesiredState, EncodedState, DriftEvent, RepairAction, RepairPlan, VerificationResult, RollbackPlan, AuditEvent, ModuleManifest, Invariant) with nlohmann/json serialization
- **JsonPath**: Dot-path get/set/exists/flatten/unflatten for nested JSON
- **InvariantParser**: Load invariant rules from JSON files
- **DriftAnalyzer**: Compare encoded states, emit ValueChanged/KeyAdded/KeyRemoved drift events
- **RepairPlanner**: Generate deterministic repair plans with FNV-1a hashed plan IDs
- **PolicyEvaluator**: Expression-based invariant evaluation (==, !=, >, <, >=, <=) gating repair execution
- **BackupManager**: Timestamped file backups via IFileSystem abstraction
- **Verifier**: Post-repair verification against desired state and invariants
- **RollbackManager**: Automatic rollback from backup on verification failure
- **JsonLinesAuditTrail**: Append-only .jsonl audit logging
- **JsonConfigAdapter**: JSON config file read/encode/repair adapter
- **HealingEngine**: Central orchestrator implementing the full healing flow
- **CLI**: `aeostara validate|diff|heal` commands with `--desired`, `--invariants`, `--audit` options
- **Module-ready interfaces**: IHealingEngine, IConfigAdapter, IBackupProvider, IAuditSink, IFileSystem
- **CppUnitTest suite**: 14 test files covering all core components and 5 acceptance scenarios
- **Architecture enforcement tests**: Verify no Forsetti includes, all classes final, correct namespace, copyright headers
- **PowerShell verification scripts**: verify-aeostara-guardrails.ps1, check-architecture.ps1

### Technical Details

- C++20, CMake 3.28+, MSVC 2022, vcpkg
- Single dependency: nlohmann/json
- /W4 /WX (warnings as errors)
- JSON-only configuration scope
- Namespace: `Aeostara` (standalone, no Forsetti dependency)
