"""Regional ladders: a ranked game moves only its region's rating."""
from sloppi_server.db import Database, normalize_region, rating_key


def test_normalize_region_and_keys():
    assert [normalize_region(v) for v in ("US", " au ", "global", "default", None, "eu")] == \
        ["us", "au", "global", "global", "global", "global"]
    assert rating_key("ranked", "global") == "ranked"
    assert rating_key("ranked", "AU") == "ranked:au"


def test_leaderboard_reads_the_region_ladder(tmp_path):
    db = Database(tmp_path / "s.db")
    a = db.create_user("AUSSIE", "supersecret1")
    b = db.create_user("YANK", "supersecret1")
    db._apply_glicko2(a["id"], b["id"], rating_key("ranked", "au"), 1.0, 0.0)
    au = {e["friend_code"]: e for e in db.get_leaderboard("ranked", region="au")}
    glb = {e["friend_code"]: e for e in db.get_leaderboard("ranked")}
    assert au[a["friend_code"]]["wins"] == 1 and au[b["friend_code"]]["losses"] == 1
    assert glb[a["friend_code"]]["wins"] == 0 and glb[a["friend_code"]]["rating"] == 1500.0
    assert db.get_leaderboard("ranked", region="us") == []


def test_match_stores_region(tmp_path):
    db = Database(tmp_path / "s.db")
    a = db.create_user("ONE", "supersecret1")
    b = db.create_user("TWO", "supersecret1")
    mid = db.create_match("ranked", a["id"], b["id"], 1, 6, region="US")
    assert db.conn.execute("SELECT region FROM matches WHERE id = ?", (mid,)).fetchone()[0] == "us"
    old = db.create_match("ranked", a["id"], b["id"], 1, 6)
    assert db.conn.execute("SELECT region FROM matches WHERE id = ?", (old,)).fetchone()[0] == "global"


def test_leaderboard_page_has_region_tabs(tmp_path):
    from fastapi.testclient import TestClient
    from sloppi_server.app import create_app
    from tests.test_sloppi_server import make_settings
    with TestClient(create_app(make_settings(tmp_path), start_udp=False)) as client:
        page = client.get("/leaderboard?region=au").text
        assert 'href="/leaderboard?region=us"' in page and "Top 50 · AU" in page
        assert 'href="/leaderboard?region=au" aria-current="page"' in page
        assert "Top 50 · Global" in client.get("/leaderboard?region=<script>").text
        api = client.get("/v1/leaderboard?region=us").json()
        assert api["region"] == "us" and api["entries"] == []


def test_ladder_labels():
    from sloppi_server.web import ladder_label
    assert ladder_label("ranked") == "Ranked · Global" and ladder_label("ranked:au") == "Ranked · AU"
