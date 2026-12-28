# Changelog

## 0.3.3 — P2P security update

- Backport Bitcoin Core #35878 (CVE-2026-117348). Deduplicate transaction announcements within each inventory message.
- Run the P2P transaction download suite in Linux CI and verify downloaded draft archives against both checksum manifests.
- [Upgrade notes](doc/release-notes/release-notes-v0.3.3.md)

## 0.3.2 — Security & Network Hardening (release candidate)

### Security and reliability
- Bound native AuxPoW RPC template cache by count (128) and serialized size (64 MiB).
- Separate lookup pruning from insertion eviction; use monotonic 15-minute expiry and recheck active tip under consistent lock ordering.
- Add optional inbound IP and network-group connection caps; correctly count direct local/private IPv4 and IPv6 peers while preserving NoBan and onion exceptions.
- Add optional authenticated RPC token buckets per username with batch accounting and HTTP 429 responses.
- Log completed active-chain reorganizations of at least three blocks after initial sync, without altering chain selection.
- Preserve existing BIP324, ASMap and upstream peer-management safeguards.

### Testing and packaging
- Add cache and RPC limiter unit tests, oversized proof and RPC batch tests, inbound admission and deep-reorg functional tests.
- Retry transient seed probe timeouts and distinguish TCP connection from P2P handshake errors.
- Address newer Windows CMake directory-directive diagnostics without disabling other developer errors.
- Update version and platform packaging; prepare a draft release with exact-commit CI/security gates and checksum files.
- Require Linux, Windows and both macOS architectures plus operator compatibility and rollback checks before public release.

### Compatibility
- No intended consensus, proof-of-work, chain ID, wallet or database-format changes.
- New options default to disabled. Review [network hardening](doc/vmesh-network-hardening.md) and [release notes](doc/release-notes/release-notes-v0.3.2.md).
- Full mixed-version mining and downgrade verification remains a release prerequisite. See the [VPS pilot](doc/vmesh-v032-vps-pilot.md).

## 0.1.0 — Initial VargaMesh Mainnet

### Network identity

- established independent VargaMesh product identity
- established VargaMesh runtime identity
- established VargaMesh mainnet network identity
- established VargaMesh address and HD-key identity
- established independent VargaMesh mainnet genesis block
- isolated inherited Bitcoin public test-network identity
- changed the P2P user agent from `Satoshi` to `VargaMesh`

### Consensus

- introduced ASERTI3-2D difficulty calculation
- configured 120-second target block spacing
- established VargaMesh monetary parameters
- reset inherited mainnet trust assumptions
- implemented AuxPoW proof structures and validation
- added AuxPoW block-header serialization
- preserved AuxPoW proofs through header synchronization
- added height-dependent AuxPoW validation
- added AuxPoW-capable mining-template support

### User-facing identity

- VargaMesh daemon and CLI executable names
- VMESH currency identity
- VargaMesh wallet/address terminology
- VargaMesh GUI identity
- VargaMesh payment URI identity
- VargaMesh packaging names
- VargaMesh generated manpage names
