# VMESH optional network hardening

VargaMesh inherits Bitcoin Core peer eviction, outbound network-group diversity,
address processing limits, discouraged-peer handling and BIP324 transport.
These mechanisms remain active as before.

Example for a public seed or standalone node (adapt to actual traffic):

```ini
# Existing Core option; requires embedded ASMap support or use an explicit file.
asmap=1
v2transport=1
vmeshinboundperip=8
# Optional, conservative shared network-group limit; default disabled.
vmeshinboundpergroup=0
# Optional per-authenticated-user RPC limit.
vmeshrpcrate=100
```

All three new limits default to zero (disabled) for compatibility. Inbound
limits count current direct IPv4/IPv6 connections before allocating a new
peer. They do not ban addresses, affect outbound connections or change
consensus. NoBan peers and onion listeners are exempt. A network group
uses Core's existing grouping (ASMap if configured). NATs and shared ASNs
can contain many legitimate peers; avoid overly strict group limits.
ASMap can improve diversity but cannot guarantee eclipse resistance.
Do not replace automatic outbound discovery with a single trusted peer.

RPC limits use a monotonic per-authenticated-username token bucket with
burst capacity twice the configured rate. A batch charges one token per
entry before execution; malformed requests cost one token. A batch larger
than the burst cannot succeed while that limit is configured. A denied
request returns HTTP 429; clients should back off. The limiter does not
weight expensive RPCs or limit unauthenticated traffic, REST, or HTTP
queue allocation. Separate pool, explorer and administration credentials
and use rpcwhitelist where appropriate. Keep RPC loopback/private;
do not expose RPC to the public internet.

A node cannot stop volumetric DDoS traffic before it reaches its network
interface. Provider-side DDoS mitigation, firewall rules and monitoring
are separate requirements. These settings are defense in depth, not a
guarantee against DDoS, Sybil or eclipse attacks.

Changes are non-consensus and do not require a fork. Validate on testnet,
including pool and explorer workloads, before enabling on mainnet.
