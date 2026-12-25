import socket
import sys

import pytest

from sloppi_server.udp_rendezvous import open_udp_socket


@pytest.mark.skipif(sys.platform != "win32", reason="Windows reports ICMP port-unreachable as a read error")
def test_dead_peer_does_not_break_reads():
    sock = open_udp_socket("127.0.0.1", 0)
    sock.settimeout(0.5)
    try:
        dead = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        dead.bind(("127.0.0.1", 0))
        dead_addr = dead.getsockname()
        dead.close()
        sock.sendto(b"x", dead_addr)
        client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        client.sendto(b"hello", sock.getsockname())
        data, _ = sock.recvfrom(16)  # Raised ConnectionResetError before the fix.
        assert data == b"hello"
        client.close()
    finally:
        sock.close()
