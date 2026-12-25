"""Leaderboard wipe: dry run writes nothing; apply backs up first, then resets ratings (and optionally more)."""
import sqlite3
from pathlib import Path

from sloppi_server.db import Database
from sloppi_server.reset_leaderboard import FRESH, main


def _seed(path: Path) -> dict[str, str]:
    db = Database(path)
    users = {tag: db.create_user(tag, "supersecret1") for tag in ("MARIO", "FALCO", "D7TESTA")}
    ids = {tag: u["id"] for tag, u in users.items()}
    m = db.create_match("ranked", ids["MARIO"], ids["FALCO"], 1, 6)
    db.conn.execute("UPDATE ratings SET rating = 1720.5, rd = 80, volatility = 0.059, wins = 7, losses = 2 "
                    "WHERE user_id = ?", (ids["MARIO"],))
    db.conn.execute("INSERT INTO ratings (user_id, mode, rating, rd, volatility, wins, losses, updated_at) "
                    "VALUES (?, 'unranked', 1400, 120, 0.06, 1, 4, 0)", (ids["FALCO"],))
    db.conn.commit()
    db.close()
    return {**{t: users[t]["friend_code"] for t in users}, "match": m}


def _snapshot(path: Path) -> dict:
    c = sqlite3.connect(path)
    try:
        return {
            "ratings": sorted(c.execute("SELECT user_id, mode, rating, rd, volatility, wins, losses FROM ratings")),
            "matches": c.execute("SELECT COUNT(*) FROM matches").fetchone()[0],
            "live_users": sorted(r[0] for r in c.execute("SELECT friend_code FROM users WHERE deleted_at IS NULL")),
        }
    finally:
        c.close()


def test_dry_run_writes_nothing(tmp_path, capsys):
    db = tmp_path / "sloppi.db"
    codes = _seed(db)
    before = _snapshot(db)
    assert main(["--db", str(db), "--reset-ratings", "--matches", "--delete-account", codes["D7TESTA"]]) == 0
    out = capsys.readouterr().out
    assert "DRY RUN" in out and "nothing written" in out
    assert "'ranked': 1" in out and "'unranked': 1" in out and f"account to delete: {codes['D7TESTA']}" in out
    assert _snapshot(db) == before
    assert not list(tmp_path.glob("**/sloppi-pre-leaderboard-reset-*.db"))


def test_apply_needs_backup_dir(tmp_path):
    db = tmp_path / "sloppi.db"
    _seed(db)
    assert main(["--db", str(db), "--apply"]) == 2


def test_apply_resets_ratings_only_and_backs_up(tmp_path):
    db = tmp_path / "sloppi.db"
    _seed(db)
    before = _snapshot(db)
    assert main(["--db", str(db), "--reset-ratings", "--apply", "--backup-dir", str(tmp_path / "bk")]) == 0
    after = _snapshot(db)
    fresh = (FRESH["rating"], FRESH["rd"], FRESH["volatility"], 0, 0)
    assert [r[2:] for r in after["ratings"]] == [fresh] * len(before["ratings"])
    assert after["matches"] == before["matches"] == 1
    assert after["live_users"] == before["live_users"]
    (backup,) = (tmp_path / "bk").glob("sloppi-pre-leaderboard-reset-*.db")
    assert _snapshot(backup) == before  # the backup holds the old leaderboard


def test_deleting_an_account_keeps_everyone_elses_ratings(tmp_path):
    db = tmp_path / "sloppi.db"
    codes = _seed(db)
    d = Database(db)
    gone, mario = d.get_user_by_code(codes["D7TESTA"])["id"], d.get_user_by_code(codes["MARIO"])["id"]
    d.conn.execute("INSERT INTO ratings (user_id, mode, rating, updated_at) VALUES (?, 'ranked:au', 1650, 0)", (mario,))
    d.conn.commit()
    d.close()
    before = _snapshot(db)
    assert main(["--db", str(db), "--apply", "--backup-dir", str(tmp_path / "bk"),
                 "--delete-account", codes["D7TESTA"]]) == 0
    after = _snapshot(db)
    assert after["ratings"] == [r for r in before["ratings"] if r[0] != gone]
    assert after["matches"] == before["matches"]
    assert after["live_users"] == [c for c in before["live_users"] if c != codes["D7TESTA"]]


def test_apply_without_saying_what_changes_nothing(tmp_path):
    db = tmp_path / "sloppi.db"
    _seed(db)
    before = _snapshot(db)
    assert main(["--db", str(db), "--apply", "--backup-dir", str(tmp_path / "bk")]) == 2
    assert _snapshot(db) == before


def test_apply_with_matches_and_test_accounts(tmp_path):
    db = tmp_path / "sloppi.db"
    codes = _seed(db)
    assert main(["--db", str(db), "--apply", "--backup-dir", str(tmp_path / "bk"), "--matches",
                 "--delete-account", codes["D7TESTA"].lower()]) == 0
    after = _snapshot(db)
    assert after["matches"] == 0
    assert codes["D7TESTA"] not in after["live_users"] and codes["MARIO"] in after["live_users"]


def test_unknown_account_stops_before_writing(tmp_path):
    db = tmp_path / "sloppi.db"
    _seed(db)
    before = _snapshot(db)
    assert main(["--db", str(db), "--apply", "--backup-dir", str(tmp_path / "bk"), "--delete-account", "NOPE#000"]) == 2
    assert _snapshot(db) == before
    assert not (tmp_path / "bk").exists()


def test_list_test_accounts(tmp_path, capsys):
    db = tmp_path / "sloppi.db"
    codes = _seed(db)
    assert main(["--db", str(db), "--list-test-accounts"]) == 0
    out = capsys.readouterr().out
    assert codes["D7TESTA"] in out and codes["MARIO"] not in out


def test_delete_shared_password_accounts(tmp_path, capsys):
    from sloppi_server.db import SHARED_GAME_PASSWORD, hash_password
    path = tmp_path / "s.db"
    db = Database(path)
    old = db.create_user("OLDGAME", "placeholder-pw")
    kept = db.create_user("WEBSITE", "own-password-1")
    db.conn.execute("UPDATE users SET password_hash = ? WHERE id = ?", (hash_password(SHARED_GAME_PASSWORD), old["id"]))
    db.conn.commit()
    db.close()
    assert main(["--db", str(path), "--delete-shared-password-accounts"]) == 0
    assert f"account to delete: {old['friend_code']}" in capsys.readouterr().out
    assert main(["--db", str(path), "--apply", "--backup-dir", str(tmp_path / "b"),
                 "--delete-shared-password-accounts"]) == 0
    db = Database(path)
    assert db.get_user_by_id(old["id"]) is None and db.get_user_by_id(kept["id"]) is not None
    db.close()


def test_delete_all_accounts(tmp_path):
    path = tmp_path / "s.db"
    db = Database(path)
    a, b = db.create_user("ONE", "password-one"), db.create_user("TWO", "password-two")
    db.close()
    assert main(["--db", str(path), "--apply", "--backup-dir", str(tmp_path / "b"), "--delete-all-accounts"]) == 0
    db = Database(path)
    assert db.get_user_by_id(a["id"]) is None and db.get_user_by_id(b["id"]) is None
    assert any((tmp_path / "b").iterdir())
    db.close()


def test_apply_drops_regional_ladders(tmp_path):
    db = tmp_path / "sloppi.db"
    ids = _seed(db)
    d = Database(db)
    uid = d.get_user_by_code(ids["MARIO"])["id"]
    d.conn.execute("INSERT INTO ratings (user_id, mode, rating, updated_at) VALUES (?, 'ranked:au', 1650, 0)", (uid,))
    d.conn.commit()
    d.close()
    assert main(["--db", str(db), "--reset-ratings", "--apply", "--backup-dir", str(tmp_path / "bk")]) == 0
    assert not [r for r in _snapshot(db)["ratings"] if ":" in r[1]]
