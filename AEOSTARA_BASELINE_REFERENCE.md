# Aeostara Windows SDK 0.1.0-rc.2 baseline

| Authority | Version | Git commit |
|---|---|---|
| [Aeostara](https://github.com/flynn33/aeostara/tree/22cf8e5d15f8738ac39abfed1b0337fd135dd12a) | 2.0.0-dev.1, revision 2026-12-15.2 | `22cf8e5d15f8738ac39abfed1b0337fd135dd12a` |
| [ASH Pattern System](https://github.com/flynn33/ASH-Pattern-System/tree/72b0a4e3dbf1f16f04c4a97a2f4626d8ddc48123) | 2.0.0-dev.1 | `72b0a4e3dbf1f16f04c4a97a2f4626d8ddc48123` |

The ASH-Model 1.1.0 codeword set is `ash-model-1.1.0-aps-2.0.0-dev.1`. Its ordered compact JSON array has SHA-256 `75e5d01a2a6909c36295a08733c2a89feb6dfd76944a75e3ec70fdbd20c6de65`. The [pinned base manifest](https://github.com/flynn33/aeostara/blob/22cf8e5d15f8738ac39abfed1b0337fd135dd12a/conformance/manifest.json) binds the source assets. A version string alone cannot identify these development snapshots.

See [migration and conformance](docs/windows/ASH_CONFORMANCE.md) before reusing application data. The [adopted supplement](docs/semantics/ADOPTION.md) continues to supply application-specific bindings. The prior SDK and its original pins remain available at [0.1.0-rc.1](https://github.com/flynn33/Aeostara-Windows/tree/sdk/windows/v0.1.0-rc.1).

## Reproduction

Use a clean sibling checkout at the specified Aeostara commit. Run `python ci/generate_base_contracts.py ../aeostara-main --check` and the [native test presets](docs/windows/BUILD_AND_TEST.md). The SDK has no runtime dependency on the sibling checkout or Python.
