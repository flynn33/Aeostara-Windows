# Windows SDK migration to ASH-Model 1.1.0

The [RC2 baseline](../../AEOSTARA_BASELINE_REFERENCE.md) replaces the codeword order, state identities and recovery rules used in [RC1](ASH_CONFORMANCE_RC1.md). Both versions implement a binary doubly even [9,4,4] code. The embedding in the nine state coordinates matters when applications exchange numbers or replay actions.

## Reading and writing state

Keep the original nine observed bits in order. The first bit is the most significant. All 512 well-formed states have identities, including those outside the 16 masks. The new masks preserve the eighth coordinate and eight of them toggle the ninth. For example, transition `APS-TRANSITION-CW-09` now takes `APS-REALM-000` to `APS-REALM-305`. Applying it a second time returns to zero. Realm 306 remains valid as an observation. Using 306 as a transition mask fails.

1. Retain a backup of the paired application, SDK and stored records. Keep the originating version with each record.
2. Rebuild requests and transition indexes from the original observations, explicit mappings and versioned action identifiers. Reconstruct old actions only when their original message or rank is trustworthy. Never swap two coordinates indiscriminately on stored observations. An integer from a historical example may be insufficient to establish intent.
3. Regenerate hashes, orbit indexes, witness IDs, classifications and plans. Obtain a new policy decision before a write. Discard stale authorizations and plans. If validation fails, restore the prior application, SDK and records together.

## Assessment and execution

The public functions in `AeostaraCore/SemanticMapping.h` support independent assessment. Supply a complete `OperationalContext` and explicit runtime mode to `assessState`. Missing or invalid context blocks the decision. In normal mode a stable state needs no action. For a unique reachable target, or a reachable preference among several targets, check the selected mask and use `verifyCorrection` with a fresh observation of the result. A result of `RECOVERY_FAILED` calls for a new fallback decision. Never persist the predicted target as proof of success.

| Class | Recovery category |
|---|---|
| STABLE | NO_ACTION |
| UNSTABLE | TARGET_RESOLUTION_REQUIRED |
| CORRECTABLE | APPLY_CORRECTION |
| DEGRADED | FALLBACK_REQUIRED |
| CONTAINED | CONTAINMENT_ACTIVE |
| FAILED | EXTERNAL_ESCALATION_REQUIRED |
| SAFE_HALT | TERMINAL_NO_RECOVERY |

An unresolved target blocks mutation. Reassess with an explicit allowed preference. For a degraded assessment, `selectFallback` checks the current context and applies the configured candidate order. Policy 001 uses ascending rank, 002 uses descending verification sequence, and both break ties by realm ID. Policy 999 escalates directly to containment. Assessment and fallback selection are read-only. The host owns terminal-state persistence.

The optional adopted application profiles supply their own recognized states and mapping rules. Native execution still requires explicit intent, matching evidence, policy approval, target isolation, verified backup and durable audit. Structural schema validity alone cannot authorize execution.

## Verification

The generated contract descriptors cover the 61 pinned schemas. `AshModelConformanceTests` independently generates the code, checks the full state space and checks all 8,192 state and mask pairs. Run it with the contract, semantic, lifecycle, CLI, architecture and diagnostic tests under the [build presets](BUILD_AND_TEST.md). The [installed client](../../examples/sdk-client/README.md) exercises the public API on synthetic inputs. Source and package qualification each require their own results. RC1 measurements belong only to that historical build.
