"""Archive Sloppi telemetry by UTC day. Set SLOPPI_ADMIN_TOKEN in the environment."""
from __future__ import annotations

import argparse
import hashlib
import http.client
import json
import os
import re
import sys
import tempfile
from collections import defaultdict
from datetime import datetime, timezone
from pathlib import Path
from urllib.parse import urlsplit
from uuid import UUID

PREFIX = "/v1/admin/telemetry"


def atomic_write(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    f = tempfile.NamedTemporaryFile(dir=path.parent, delete=False)
    tmp = Path(f.name)
    try:
        with f:
            f.write(data)
            f.flush()
            os.fsync(f.fileno())
        tmp.replace(path)
    finally:
        tmp.unlink(missing_ok=True)


def encode(obj: object) -> bytes:
    return (json.dumps(obj, sort_keys=True, separators=(",", ":"), allow_nan=False) + "\n").encode()


def save_reports(path: Path, reports: list[dict]) -> None:
    # Replace the daily file as a whole so a crash can never leave a partial JSON line.
    old = path.read_bytes() if path.exists() else b""
    rows = {r["id"]: r for r in map(json.loads, old.splitlines())}
    for report in reports:
        rows[report["id"]] = report
    data = b"".join(encode(row) for row in rows.values())
    if old != data:
        atomic_write(path, data)
    if path.read_bytes() != data:
        raise OSError(f"Could not verify {path}")


def save_upload(day: Path, item: dict, request) -> None:
    # Legacy uploads may lack a match, or have untrusted form text as their match id.
    mid = item["match_id"] or "unassigned"
    if not re.fullmatch(r"[A-Za-z0-9_-]{1,80}", mid):
        mid = "unassigned"
    uid = str(UUID(item["id"]))
    kind = item["kind"]
    if kind not in ("debug", "replay", "logtail"):
        raise ValueError("Unknown upload kind")
    directory = day / mid
    if not directory.resolve().is_relative_to(day.resolve()):
        raise ValueError("Invalid match directory")
    path = directory / f"{kind}-{uid}.bin"

    def verified(data: bytes) -> bool:
        return len(data) == item["size_bytes"] and hashlib.sha256(data).hexdigest() == item["sha256"]

    if not path.is_file() or not verified(path.read_bytes()):
        data = request("GET", f"/uploads/{uid}")
        if not verified(data):
            raise OSError(f"Checksum or size mismatch for {uid}")
        atomic_write(path, data)
    if not verified(path.read_bytes()):
        raise OSError(f"Could not verify {path}")
    meta = path.with_suffix(".json")
    metadata = encode(item)
    if not meta.exists() or meta.read_bytes() != metadata:
        atomic_write(meta, metadata)
    if meta.read_bytes() != metadata:
        raise OSError(f"Could not verify {meta}")


def pull(server: str, dest: Path, prune: bool) -> None:
    token = os.environ.get("SLOPPI_ADMIN_TOKEN", "")
    if not token or not token.isascii() or not token.isprintable():
        raise ValueError("Set SLOPPI_ADMIN_TOKEN to a nonempty printable ASCII value")
    server = server.rstrip("/")
    url = urlsplit(server)
    if (url.scheme not in ("https", "http") or not url.hostname or url.username is not None
            or url.query or url.fragment):
        raise ValueError("Expected a server URL without credentials, query or fragment")
    transport = http.client.HTTPSConnection if url.scheme == "https" else http.client.HTTPConnection
    conn = transport(url.hostname, url.port, timeout=60)

    def request(method: str, path: str) -> bytes:
        # Do not follow redirects with the admin header.
        conn.request(method, url.path + PREFIX + path, headers={"Authorization": "Bearer " + token})
        response = conn.getresponse()
        data = response.read()
        if response.status != (204 if method == "DELETE" else 200):
            raise OSError(f"{method} {path} returned HTTP {response.status}")
        return data

    state = dest / "cursor.json"
    cursors = json.loads(state.read_bytes()) if state.exists() else {"server": server, "downloaded": 0, "pruned": 0}
    if cursors["server"] != server:
        raise ValueError("Destination belongs to a different server")
    cursor = cursors["pruned" if prune else "downloaded"]
    count = 0
    try:
        while True:
            page = json.loads(request("GET", f"?cursor={cursor}&limit=100"))
            if not page["items"]:
                break
            if type(page["cursor"]) is not int or page["cursor"] <= cursor:
                raise ValueError("Invalid server cursor")
            daily = defaultdict(list)
            for item in page["items"]:
                day = dest / datetime.fromtimestamp(item["created_at"], timezone.utc).date().isoformat()
                if item["type"] == "report" and type(item["id"]) is int:
                    daily[day / "reports.jsonl"].append(item)
                elif item["type"] == "upload":
                    save_upload(day, item, request)
                else:
                    raise ValueError("Invalid telemetry entry")
            for path, reports in daily.items():
                save_reports(path, reports)
            # No deletes or cursor advance until every artifact in the page has been read back.
            if prune:
                for item in page["items"]:
                    request("DELETE", f"/{item['type']}s/{item['id']}")
                cursors["pruned"] = page["cursor"]
            cursor = page["cursor"]
            cursors["downloaded"] = max(cursor, cursors["downloaded"])
            atomic_write(state, encode(cursors))
            count += len(page["items"])
    finally:
        conn.close()
    print(f"Verified {count} items" + (" and pruned them" if prune else ""))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--server", required=True)
    parser.add_argument("--dest", type=Path, required=True)
    parser.add_argument("--prune", action="store_true", help="delete only after verifying the local archive")
    args = parser.parse_args()
    try:
        pull(args.server, args.dest, args.prune)
    except (OSError, ValueError, KeyError, http.client.HTTPException) as exc:
        print(f"Pull failed: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
