# VMESH deep reorganization monitoring

The active chain logs a warning when a completed reorganization replaces
three or more blocks after initial block download. It records the depth,
common fork height, old and new tip hashes and heights.

Example filter for a native Linux node:

```sh
grep -F 'VMESH deep reorg:' /var/lib/vargamesh/debug.log
```

For continuous local observation:

```sh
tail -F /var/lib/vargamesh/debug.log | grep --line-buffered -F 'VMESH deep reorg:'
```

Adapt the log path to the configured data directory. This is diagnostic
logging, not an RPC status field, persistent counter, notification service,
or a consensus rule. It does not stop reorganizations, prove a double spend,
or change chain selection. During initial sync and manual invalidation, this
particular warning is not guaranteed. Operators should independently verify
affected deposits and transactions against the active chain, investigate
peer connectivity and chainwork, and apply their own confirmation policy.
A three-block threshold is an operational signal, not a security guarantee.

The wallet-free mining-status functional test exercises an isolated
three-block regtest reorganization and verifies successful chain selection.
