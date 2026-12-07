# VargaMesh Core v0.3.2 — Security & Network Hardening

**Non-mandatory update; no intended consensus change or hard fork.**
This is a release candidate until all checks in the rollout checklist are complete.

## Changes

- Native AuxPoW RPC cache: 128 templates maximum, 64 MiB serialized-template budget (not exact heap usage), monotonic 15-minute lifetime, no eviction on lookup, synchronized active-tip recheck.
- Optional per-IP and network-group limits for incoming direct IPv4/IPv6 connections. Existing NoBan and onion exceptions remain. Correctly count loopback and private IP peers.
- Optional per-authenticated-user JSON-RPC rate limiting; batch entries count individually, burst twice the configured rate; HTTP 429 on rejection before execution.
- Deep-reorg warning for completed active-chain reorganizations of at least three blocks after initial sync. Monitoring only, no chain-selection changes.
- Seed diagnostics, retry logic, CMake compatibility and regression tests.

## Configuration

All new limits default to zero (disabled). Test independently before enabling:

```ini
vmeshinboundperip=8
vmeshinboundpergroup=0
vmeshrpcrate=100
```

See [network hardening](../vmesh-network-hardening.md) and [reorg monitoring](../vmesh-reorg-monitoring.md).
These changes are defense in depth, not a guarantee against volumetric DDoS, eclipse, Sybil or majority-hashrate attacks.

## Upgrade and rollback

Stop the daemon cleanly, back up data and configuration, retain the previous binaries, verify the release checksums, and start with existing configuration. Test peer sync, RPC clients, explorer and native/legacy mining paths. Enable optional limits individually.
For rollback stop cleanly, restore the previous binaries and configuration (remove new options), and verify chain state; restore the consistent backup if needed.
No database-format change is intended; actual downgrade and mixed-version mining tests are required before fleet deployment.

## Platform packages

All four expected platform archives and both checksum manifests are present in the draft for source commit 0c3f6652b9a82ab937df2f0ccf9cb839bdfd1605. The public release and live operator pilot are pending. See the [verification record](../release-checklist-v0.3.2.md) and [VPS pilot](../vmesh-v032-vps-pilot.md). Verify published SHA256SUMS and SHA256SUMS-macOS against downloads. Do not treat absent assets or checksums as verified.
Docker packaging is not included in this release workflow; existing Docker versions remain unchanged.
See the [release checklist](../release-checklist-v0.3.2.md) and [changelog](../../CHANGELOG.md).
