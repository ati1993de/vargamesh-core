#!/usr/bin/env python3
# Copyright (c) 2026 VargaMesh developers
# Distributed under the MIT software license.
"""Negative/argument tests for native VMESH AuxPoW RPCs on isolated regtest.

Regtest intentionally has no VMESH AuxPoW chain ID. Valid positive proofs must
be tested on the dedicated VMESH testnet, per doc/native-auxpow-rpc.md.
"""

import base64
import http.client
import json
from urllib.parse import unquote, urlparse

from test_framework.address import key_to_p2wpkh
from test_framework.p2p import P2PInterface
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal, assert_raises_rpc_error


class VMeshAuxpowRpcTest(BitcoinTestFramework):
    def set_test_params(self):
        self.num_nodes = 1
        self.setup_clean_chain = True
        self.noban_tx_relay = False
        self.supports_cli = False

    def run_test(self):
        node = self.nodes[0]

        self.log.info("Legacy API fails safely without an explicit payout address")
        assert_raises_rpc_error(
            -8, "Missing VMESH payout address", node.getauxblock,
        )

        self.log.info("Payout address validation rejects invalid addresses")
        assert_raises_rpc_error(
            -5, "Invalid VMESH payout address", node.createauxblock, "not-a-vmesh-address",
        )

        # Fixed regtest address: this RPC test must work in wallet-free builds.
        payout = key_to_p2wpkh(bytes.fromhex(
            "0279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798"
        ))

        self.log.info("AuxPoW templates are rejected when the algorithm is not enabled")
        assert_raises_rpc_error(
            -25, "AuxPoW is not active", node.createauxblock, payout,
        )

        self.log.info("Malformed legacy arguments are rejected")
        assert_raises_rpc_error(
            -8, "Provide both hash and auxpow", node.getauxblock, "00" * 32,
        )

        self.log.info("Invalid proof hex cannot be deserialized")
        assert_raises_rpc_error(
            -22, "Invalid/truncated AuxPoW proof",
            node.submitauxblock, "00" * 32, "00",
        )

        self.log.info("Oversized proof is rejected before deserialization on both RPCs")
        oversized = "00" * (128 * 1024 + 1)
        for submit in (node.submitauxblock, node.getauxblock):
            assert_raises_rpc_error(
                -8, "AuxPoW proof exceeds the RPC size limit",
                submit, "00" * 32, oversized,
            )

        self.log.info("Legacy getauxblock correctly honors configured payout address")
        self.restart_node(0, extra_args=[f"-auxpowaddress={payout}"])
        assert_raises_rpc_error(
            -25, "AuxPoW is not active", self.nodes[0].getauxblock,
        )

        self.log.info("RPC budget rejects an oversized batch before executing any calls")
        self.restart_node(0, extra_args=["-vmeshrpcrate=100"])
        node = self.nodes[0]
        url = urlparse(node.url)
        credentials = f"{unquote(url.username)}:{unquote(url.password)}"
        headers = {"Authorization": "Basic " + base64.b64encode(credentials.encode()).decode()}
        batch = [{"jsonrpc": "2.0", "id": 0, "method": "setnetworkactive", "params": [False]}]
        batch += [{"jsonrpc": "2.0", "id": i, "method": "getblockcount", "params": []}
                  for i in range(1, 201)]
        conn = http.client.HTTPConnection(url.hostname, url.port, timeout=10)
        try:
            conn.request("POST", "/", json.dumps(batch), headers)
            response = conn.getresponse()
            assert_equal(response.status, 429)
            assert_equal(response.getheader("Retry-After"), "1")
            response.read()
        finally:
            conn.close()
        assert_equal(node.getnetworkinfo()["networkactive"], True)

        for option in ("-vmeshinboundperip=1", "-vmeshinboundpergroup=1"):
            self.log.info(f"Testing inbound connection limit: {option}")
            self.restart_node(0, extra_args=[option, "-debug=net"])
            node = self.nodes[0]
            node.add_p2p_connection(P2PInterface(), supports_v2_p2p=False)
            with node.assert_debug_log(expected_msgs=[
                "VMESH inbound diversity limit reached; connection dropped",
            ], timeout=10):
                node.add_p2p_connection(P2PInterface(), expect_success=False, supports_v2_p2p=False)
            assert_equal(node.getnetworkinfo()["connections_in"], 1)
            node.disconnect_p2ps()


if __name__ == "__main__":
    VMeshAuxpowRpcTest(__file__).main()
