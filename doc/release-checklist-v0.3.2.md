# VargaMesh Core v0.3.2 — Release and rollout checklist

Do not mark unexecuted tests as passed.

- [ ] PR CI and release gates succeed at the final commit.
- [ ] Review the final diff and merge only after successful checks.
- [ ] Exact main SHA passes both CI and release gates.
- [ ] Verify the v0.3.2 coordinator dispatches release-binaries.yml for the exact verified main SHA (or dispatch manually if needed); it creates a draft after Linux/Windows builds and smoke tests.
- [ ] macOS Intel and ARM64 build, runtime smoke tests, asset upload and six-asset check pass.
- [ ] Verify checksums and test an isolated testnet or noncritical mainnet pilot; keep old binaries and a consistent backup.
- [ ] Verify same chain tip and chainwork against independent old nodes; exercise native AuxPoW and legacy mining, pool/explorer RPC and optional limits.
- [ ] Clean stop and downgrade to v0.3.1 with old configuration; validate data compatibility and recovery.
- [ ] Confirm draft points at exact verified SHA, all archives and checksum files are present, then explicitly publish the GitHub draft as latest.
- [ ] Update deployment documentation and Docker packaging separately if needed.

Never publish a partially verified draft or overwrite existing release tags. No hard fork or mandatory update is intended. Do not claim compatibility testing until it has actually been run.
