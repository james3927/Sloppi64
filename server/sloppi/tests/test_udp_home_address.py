"""The home network address a player's game sends goes only to players behind the same public address."""
import socket
from unittest.mock import MagicMock

from sloppi_server.udp_rendezvous import (HELLO_STRUCT, MAGIC, PEER_INFO_STRUCT, PKT_HELLO, ROOM_KEY, SloppiUDPProtocol)

TOKEN = 77
HOMES = ("192.168.1.10", "192.168.1.20", "192.168.1.42")  # the public copy's check allows these example addresses
NONE = ("0.0.0.0", 0)


def _peer_infos(publics: list[str]) -> dict[tuple[int, int], tuple[str, int, str, int]]:
    """Each player says hello from publics[slot] with a home address; (told, about) -> the public and home address told."""
    proto = SloppiUDPProtocol()
    proto.transport = MagicMock()
    keys = tuple(range(1, len(publics) + 1)) if len(publics) > 2 else ()
    proto.register_session(TOKEN, keys)
    addresses = [(ip, 9000 + slot) for slot, ip in enumerate(publics)]
    for slot, address in enumerate(addresses):
        hello = HELLO_STRUCT.pack(MAGIC, PKT_HELLO, slot, 7000 + slot, TOKEN, socket.inet_aton(HOMES[slot]))
        proto.datagram_received(hello + (ROOM_KEY.pack(keys[slot]) if keys else b""), address)
    told = {}
    for (packet, destination), _ in proto.transport.sendto.call_args_list:
        _, _, about, port, _, ip, home_ip, home_port = PEER_INFO_STRUCT.unpack(packet)
        told[addresses.index(destination), about] = (socket.inet_ntoa(ip), port, socket.inet_ntoa(home_ip), home_port)
    return told


def test_same_public_address_gets_the_home_address():
    told = _peer_infos(["203.0.113.5", "203.0.113.5"])
    assert told[0, 1] == ("203.0.113.5", 9001, HOMES[1], 7001)
    assert told[1, 0] == ("203.0.113.5", 9000, HOMES[0], 7000)


def test_different_public_addresses_do_not():
    told = _peer_infos(["203.0.113.5", "198.51.100.7"])
    assert told[0, 1] == ("198.51.100.7", 9001, *NONE)
    assert told[1, 0] == ("203.0.113.5", 9000, *NONE)


def test_room_of_three_with_both():
    told = _peer_infos(["203.0.113.5", "203.0.113.5", "198.51.100.7"])
    assert set(told) == {(a, b) for a in range(3) for b in range(3) if a != b}
    assert {pair for pair, info in told.items() if info[2:] != NONE} == {(0, 1), (1, 0)}
    assert told[0, 1][2:] == (HOMES[1], 7001) and told[1, 0][2:] == (HOMES[0], 7000)
