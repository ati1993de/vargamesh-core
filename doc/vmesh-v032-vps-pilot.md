# v0.3.2 isolated VPS compatibility and downgrade pilot

This test deliberately does not stop or replace a production node. Use an x86_64 Linux VPS with sufficient free disk, RAM and bandwidth to synchronize an additional mainnet chain. Do not copy a live chainstate database or real wallets. The release is still a draft; an authenticated repository owner must download the archive and checksum manifest using GitHub CLI or the release UI.

## 1. Stage and verify the candidate

Run in Bash. If necessary download the two files from the draft release UI instead of using gh. Never paste an authentication token into a support chat.

```bash
umask 077
WORK="$HOME/vmesh-v032-pilot"
mkdir -p "$WORK"
cd "$WORK"
gh release download v0.3.2 -R ati1993de/vargamesh-core -p 'vargamesh-core-0.3.2-linux-x86_64.tar.gz' -p SHA256SUMS
grep -E '  vargamesh-core-0\.3\.2-linux-x86_64\.tar\.gz$' SHA256SUMS | sha256sum -c -
echo 'af22a0fa10d93a195af9a0878ecaa10f1482d39e7f8988459fe3c677d9a47aca  vargamesh-core-0.3.2-linux-x86_64.tar.gz' | sha256sum -c -
tar -xzf vargamesh-core-0.3.2-linux-x86_64.tar.gz
NEW="$WORK/vargamesh-core-0.3.2-linux-x86_64/bin"
"$NEW/vargameshd" --version
"$NEW/vargamesh-cli" --version
```

Stop if either checksum fails or the expected versions do not match. The pinned digest is from the release packaging log and GitHub asset metadata, not a signature.

## 2. Start a separate mainnet node

Check capacity and ensure the pilot RPC port is unused. Run the pilot as a non-root service account where practical. The existing production node must remain running. This pilot uses no wallet, no incoming P2P, loopback RPC and a fresh data directory. It does not expose RPC publicly.

```bash
OLD_D="$(command -v vargameshd)"
OLD_C="$(command -v vargamesh-cli)"
"$OLD_D" --version
"$OLD_C" --version
df -h "$WORK"
free -h
ss -lntp | grep ':49667 ' || true

DATA="$WORK/mainnet-data"
mkdir -p "$DATA"
CONF="$WORK/pilot.conf"
cat > "$CONF" <<'EOF'
server=1
listen=0
listenonion=0
disablewallet=1
rpcport=49667
rpcbind=127.0.0.1
EOF

NEWCLI=("$NEW/vargamesh-cli" "-datadir=$DATA" "-conf=$CONF")
OLDCLI=("$OLD_C" "-datadir=$DATA" "-conf=$CONF")
"$NEW/vargameshd" -datadir="$DATA" -conf="$CONF" -daemonwait
"${NEWCLI[@]}" getblockchaininfo
"${NEWCLI[@]}" getnetworkinfo
"${NEWCLI[@]}" getvmeshminingstatus
```

If port 49667 is already occupied, choose another unused port before starting. Confirm the old executable really is v0.3.1. Allow initial sync to finish; do not treat a successful startup as a synchronized node.

## 3. Compare with the production reference

Set PROD to the existing node's correct CLI, datadir and configuration. Example for a native Linux installation (adapt paths if different):

```bash
PROD=("$OLD_C" -datadir=/var/lib/vargamesh -conf=/etc/vargamesh/vargamesh.conf)
"${PROD[@]}" getblockchaininfo
"${NEWCLI[@]}" getblockchaininfo
H1=$("${PROD[@]}" getblockcount)
H2=$("${NEWCLI[@]}" getblockcount)
H=$((H1 < H2 ? H1 : H2))
A=$("${PROD[@]}" getblockhash "$H")
B=$("${NEWCLI[@]}" getblockhash "$H")
printf 'Common height: %s\nReference: %s\nPilot: %s\n' "$H" "$A" "$B"
test "$A" = "$B"
"${PROD[@]}" getblockheader "$A" true
"${NEWCLI[@]}" getblockheader "$B" true
```

Check equal chainwork at the common height and nonzero peers, and that initialblockdownload is false on the pilot. At a transient fork, recheck after convergence. This checks mixed-version chain sync, not actual mining reward acceptance.

## 4. Downgrade the pilot only

Cleanly stop the pilot and verify that the process has exited. Preserve the pilot data directory offline before starting the old version. Use a separate backup location with sufficient space. Do not back up or change production data using these commands.

```bash
"${NEWCLI[@]}" stop
# Verify the pilot process has exited before copying or starting another daemon:
pgrep -af vargameshd
# After confirming shutdown:
cp -a "$DATA" "$WORK/mainnet-data-before-downgrade"
"$OLD_D" -datadir="$DATA" -conf="$CONF" -daemonwait
"${OLDCLI[@]}" getblockchaininfo
"${OLDCLI[@]}" getnetworkinfo
"${OLDCLI[@]}" getblockhash "$H"
"${OLDCLI[@]}" getblockheader "$A" true
"${OLDCLI[@]}" stop
```

Verify the old node can read the same data, sync and retain the reference hash/chainwork. If it cannot start, preserve logs and data, stop the pilot and restore the offline copy to a separate directory. Do not delete the original production chainstate. Do not start both versions against the same directory.

## 5. Remaining integration checks

The wallet-free, outbound-only pilot cannot establish wallet rollback, inbound caps under real traffic, or actual accepted AuxPoW shares/blocks. Test those separately with a dedicated testnet/pool and an isolated wallet backup. Enable new settings individually; remove them before any v0.3.1 downgrade. Record all results, including failures, and complete the release checklist before public release.

No command in this procedure publishes a release or changes the production service. This procedure has not yet been executed on the operator's VPS.
