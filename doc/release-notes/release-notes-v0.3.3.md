# VargaMesh Core v0.3.3

## P2P security update

This release backports [Bitcoin Core #35878](https://github.com/bitcoin/bitcoin/pull/35878) for [CVE-2026-117348](https://bitcoincore.org/en/2026/11/20/disclose-orphan-inv-stall/). The node processes duplicate transaction announcements only once per inventory message. This reduces the risk of temporary stalls in block and transaction processing. Linux CI now runs the transaction download regression suite.

We recommend upgrading networked nodes. No consensus, chain ID, mining RPC, wallet format or default port changes are intended. No hard fork is required for this fix.

## Installation

Download the archive for Linux x86_64, Windows x86_64, macOS Intel (x86_64) or macOS Apple Silicon (arm64). Verify its SHA-256 digest against **SHA256SUMS** for Linux and Windows or **SHA256SUMS-macOS** for macOS. These are command-line packages.

Stop the node cleanly, back up wallet data and configuration, and retain the previous binaries. Replace the executables, restart with the existing data directory and configuration, and check the version, peer connections and chain tip. Pool operators should verify mining RPCs on one node before a wider rollout.
