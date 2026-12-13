# Bitcoin Core 31.x maintenance review

Reviewed 2026-12-13 against VargaMesh 277b7d1f83d1f3c1a548a5d02144bfe2e48c8f78.
This records source changes on the maintenance branch. It does not certify a
release or establish which binaries are deployed.

Compared the complete file lists for upstream [31.1 to 31.2](https://github.com/bitcoin/bitcoin/compare/v31.1...v31.2)
and [31.2 to 31.3](https://github.com/bitcoin/bitcoin/compare/v31.2...v31.3).
Upstream source revisions used for the comparison were 9be056a8a72b,
241537a69756 and 107ecee166a4 respectively. The 31.1 tag is a comparison
point, not a claim of exact ancestry.

## Applied on this branch

| Bitcoin Core PR | Scope | Regression coverage |
| --- | --- | --- |
| [35878](https://github.com/bitcoin/bitcoin/pull/35878) | Transaction announcement deduplication, already in 277b7d1 | p2p_tx_download.py |
| [35168](https://github.com/bitcoin/bitcoin/pull/35168) | Skip pruned entries when rebuilding the unlinked-block map | feature_prune_stale_fork.py |
| [36199](https://github.com/bitcoin/bitcoin/pull/36199) | Exclude RFC 9637 documentation addresses | netbase_tests and updated fuzz source |
| [36665](https://github.com/bitcoin/bitcoin/pull/36665) | Align select exception monitoring with poll | Platform-specific select coverage still needed |
| [36667](https://github.com/bitcoin/bitcoin/pull/36667) | Bound time spent with a paused send buffer | General v1/v2 timeout tests only. They do not specifically exercise a full send buffer |
| [36599](https://github.com/bitcoin/bitcoin/pull/36599) | Synchronize validation callbacks in an IBD test | p2p_ibd_txrelay.py |

## Other 31.2 changes

- Existing equivalents observed for #35209 in src/validation.cpp (transaction data outlives queue control), #35465 in src/validation.cpp and src/dbwrapper.cpp (periodic compaction), and bitcoin-core/leveldb#61 in src/leveldb/db/version_set.cc (seek compaction disabled).
- Review #34873, #35406, #35678, #36312 and #36309 together in a separate private-broadcast change. The queue cap and RPC errors affect clients. Verify retry, limits and compatibility before adoption.
- Keep #34779 (version signalling), #35691 (Bitcoin seed removal), #35766 (seed service assumptions) and #36201 (embedded AS map) outside this patch. Verify VMESH deployment rules, actual seed capabilities and map provenance separately.
- Test #36177 with existing VMESH proxy configurations before changing parsing. Review #36669 as a separate flat-file and large-offset migration with restart and rollback coverage.
- Evaluate #35769 and #36218 in ZeroMQ dependency builds and Darwin builds respectively. Defer test tooling #35914, #35937, #36045 and #35679 to their corresponding fuzz, sanitizer and musl jobs.
- Bitcoin-specific documentation, packaging, version bumps, OpenRC examples and CI runner changes are outside the runtime patch. This includes #35908, #35928, #36377, #36441, #35978 and the CI items in the 31.3 release notes. The 31.2 to 31.3 tag diff has only one source change under src/, already covered above.

## Verification before rollout

Run the repository build and CTest, then run the following against that build.

```sh
python3 build/test/functional/test_runner.py --jobs=3 \
    feature_prune_stale_fork.py p2p_ibd_txrelay.py p2p_tx_download.py \
    feature_vmesh_mining_status.py feature_vmesh_auxpow_rpc.py p2p_timeouts.py
```

Check Windows and macOS, wallet-enabled builds and a pilot with rollback before production deployment.
