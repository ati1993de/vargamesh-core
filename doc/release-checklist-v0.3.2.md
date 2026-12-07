# VargaMesh Core v0.3.2 — Release and rollout checklist

Do not mark unexecuted tests as passed.

- [x] PR CI and release gates succeed at the final commit.
- [x] Merge after successful checks (PR #12; not an independent security audit).
- [x] Exact main SHA passes both CI and release gates.
- [x] Verify the v0.3.2 coordinator dispatches release-binaries.yml for the exact verified main SHA (or dispatch manually if needed); it creates a draft after Linux/Windows builds and smoke tests.
- [x] Both macOS native runtime smoke jobs, asset upload and six-asset check pass. Aggregate workflow status is inconsistent; see evidence below.
- [ ] Verify checksums and test an isolated testnet or noncritical mainnet pilot; keep old binaries and a consistent backup.
- [ ] Verify same chain tip and chainwork against independent old nodes; exercise native AuxPoW and legacy mining, pool/explorer RPC and optional limits.
- [ ] Clean stop and downgrade to v0.3.1 with old configuration; validate data compatibility and recovery.
- [ ] Confirm draft points at exact verified SHA, all archives and checksum files are present, then explicitly publish the GitHub draft as latest.
- [ ] Update deployment documentation and Docker packaging separately if needed.

Never publish a partially verified draft or overwrite existing release tags. No hard fork or mandatory update is intended. Do not claim compatibility testing until it has actually been run.

## Verification record — 2026-12-07

Artifact source commit: `0c3f6652b9a82ab937df2f0ccf9cb839bdfd1605`. Later documentation changes do not change these binaries or their target.

- [Main CI](https://github.com/ati1993de/vargamesh-core/actions/runs/47893156521) and [release gates](https://github.com/ati1993de/vargamesh-core/actions/runs/47893156337): success.
- [Linux and Windows release workflow](https://github.com/ati1993de/vargamesh-core/actions/runs/47896686397): success.
- [macOS ARM64 smoke](https://github.com/ati1993de/vargamesh-core/actions/runs/47899873973/job/146913513082), [Intel smoke](https://github.com/ati1993de/vargamesh-core/actions/runs/47899873973/job/146913513120) and [upload and completeness check](https://github.com/ati1993de/vargamesh-core/actions/runs/47899873973/job/146913548734): success. The parent run reports startup_failure; root cause unresolved. Do not describe the parent as green.
- All four archive SHA-256 digests in packaging logs match GitHub asset metadata; both checksum manifests are uploaded. An independent download and local checksum test is still required.
- Draft release ID 472782315 contains all six expected assets and targets the tested commit. Public publication and operator tests remain pending.

Perform the [isolated VPS pilot](vmesh-v032-vps-pilot.md) before publishing. No production service has been changed by these documentation updates.
