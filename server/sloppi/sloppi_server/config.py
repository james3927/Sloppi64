"""Environment-driven configuration for the Sloppi server (zero hardcoded secrets)."""
from __future__ import annotations

import os
from dataclasses import dataclass, field
from pathlib import Path

WEB_COOKIE = "sloppi_session"


def _ids(name: str) -> tuple[int, ...]:
    """Comma-separated program ids, decimal or 0x hex."""
    return tuple(int(v, 0) for v in os.getenv(name, "").replace(" ", "").split(",") if v and int(v, 0))


@dataclass(frozen=True)
class Settings:
    db_path: Path
    upload_dir: Path
    http_host: str
    http_port: int
    udp_host: str
    udp_port: int
    public_udp_host: str
    token_ttl_seconds: int
    max_replay_bytes: int
    max_debug_bytes: int
    daily_upload_quota_bytes: int
    public_base_url: str = ""
    startgg_client_id: str = field(default="", repr=False)
    startgg_client_secret: str = field(default="", repr=False)
    startgg_redirect_uri: str = ""
    token_enc_key: str = field(default="", repr=False)
    startgg_api_url: str = "https://api.start.gg/gql/alpha"
    startgg_oauth_authorize_url: str = "https://start.gg/oauth/authorize"
    startgg_oauth_token_url: str = "https://api.start.gg/oauth/access_token"
    startgg_sync_seconds: int = 30
    startgg_rate_limit: int = 60
    startgg_test_link: bool = False
    admin_token: str = field(default="", repr=False)
    telemetry_keep_days: int = 30
    max_logtail_bytes: int = 256 * 1024
    # Release download page and the build ids of the current release (comma-separated, decimal or 0x hex: one build
    # has a second id when its RMG-K netcode is on). With both set, a player on any other build is told on a build
    # mismatch that a newer Sloppi64 is out.
    download_url: str = ""
    # Who answers questions on Discord: a handle, or an https:// link to them or the server ("" = generic text). The setting,
    # SLOPPI_BETA_INVITE, has its name from the time when the beta was invite-only.
    beta_invite: str = ""
    current_build_ids: tuple[int, ...] = ()
    # Programs that may be matched only with themselves, by exact id, though they share a build id with others: how a shared
    # build id is taken back at once if their fights turn out to differ. Same form as above. Empty = nobody is kept apart.
    separate_exact_ids: tuple[int, ...] = ()
    # Discord webhook for "someone is waiting in Quick Play" posts; unset = off. Optional role mention, e.g. <@&123>.
    discord_webhook: str = field(default="", repr=False)
    discord_queue_wait_seconds: float = 30.0
    discord_mention: str = ""
    # Daily ranked summary through the same webhook: local time HH:MM in this zone ("" = off).
    discord_digest_time: str = "20:00"
    discord_digest_tz: str = "Europe/London"
    # New accounts per client IP per minute (website and API together); 0 = no limit (tests). Live default: 5.
    signups_per_minute: int = 0
    # users.id of the server owner, who sees /recordings: the replays of players who agreed to that. "" = nobody does, and nobody is asked.
    owner_id: str = ""

    @classmethod
    def from_env(cls) -> "Settings":
        data_dir = Path(os.getenv("SLOPPI_DATA_DIR", "./data")).resolve()
        return cls(
            db_path=Path(os.getenv("SLOPPI_DB_PATH", str(data_dir / "sloppi.db"))),
            upload_dir=Path(os.getenv("SLOPPI_UPLOAD_DIR", str(data_dir / "uploads"))),
            http_host=os.getenv("SLOPPI_HTTP_HOST", "0.0.0.0"),
            http_port=int(os.getenv("SLOPPI_HTTP_PORT", "8080")),
            udp_host=os.getenv("SLOPPI_UDP_HOST", "0.0.0.0"),
            udp_port=int(os.getenv("SLOPPI_UDP_PORT", "7400")),
            public_udp_host=os.getenv("SLOPPI_PUBLIC_UDP_HOST", "127.0.0.1"),
            token_ttl_seconds=int(os.getenv("SLOPPI_TOKEN_TTL_SECONDS", str(30 * 24 * 3600))),
            max_replay_bytes=int(os.getenv("SLOPPI_MAX_REPLAY_BYTES", str(5 * 1024 * 1024))),
            max_debug_bytes=int(os.getenv("SLOPPI_MAX_DEBUG_BYTES", str(10 * 1024 * 1024))),
            daily_upload_quota_bytes=int(os.getenv("SLOPPI_DAILY_UPLOAD_QUOTA_BYTES", str(50 * 1024 * 1024))),
            public_base_url=os.getenv("SLOPPI_PUBLIC_BASE_URL", "").rstrip("/"),
            startgg_client_id=os.getenv("SLOPPI_STARTGG_CLIENT_ID", ""),
            startgg_client_secret=os.getenv("SLOPPI_STARTGG_CLIENT_SECRET", ""),
            startgg_redirect_uri=os.getenv("SLOPPI_STARTGG_REDIRECT_URI", ""),
            token_enc_key=os.getenv("SLOPPI_TOKEN_ENC_KEY", ""),
            startgg_api_url=os.getenv("SLOPPI_STARTGG_API_URL", cls.startgg_api_url),
            startgg_oauth_authorize_url=os.getenv("SLOPPI_STARTGG_OAUTH_AUTHORIZE_URL", cls.startgg_oauth_authorize_url),
            startgg_oauth_token_url=os.getenv("SLOPPI_STARTGG_OAUTH_TOKEN_URL", cls.startgg_oauth_token_url),
            startgg_sync_seconds=max(1, int(os.getenv("SLOPPI_STARTGG_SYNC_SECONDS", "30"))),
            startgg_rate_limit=int(os.getenv("SLOPPI_STARTGG_RATE_LIMIT", "60")),
            startgg_test_link=os.getenv("SLOPPI_STARTGG_TEST_LINK") == "1",
            admin_token=os.getenv("SLOPPI_ADMIN_TOKEN", ""),
            telemetry_keep_days=max(1, int(os.getenv("SLOPPI_TELEMETRY_KEEP_DAYS", "30"))),
            max_logtail_bytes=int(os.getenv("SLOPPI_MAX_LOGTAIL_BYTES", str(256 * 1024))),
            download_url=os.getenv("SLOPPI_DOWNLOAD_URL", "").strip(),
            beta_invite=os.getenv("SLOPPI_BETA_INVITE", "").strip(),
            current_build_ids=_ids("SLOPPI_CURRENT_BUILD_ID"),
            separate_exact_ids=_ids("SLOPPI_SEPARATE_EXACT_IDS"),
            discord_webhook=os.getenv("SLOPPI_DISCORD_WEBHOOK", "").strip(),
            discord_queue_wait_seconds=float(os.getenv("SLOPPI_DISCORD_QUEUE_WAIT_SECONDS", "30")),
            discord_mention=os.getenv("SLOPPI_DISCORD_MENTION", ""),
            discord_digest_time=os.getenv("SLOPPI_DISCORD_DIGEST_TIME", "20:00").strip(),
            discord_digest_tz=os.getenv("SLOPPI_DISCORD_DIGEST_TZ", "Europe/London").strip(),
            signups_per_minute=max(0, int(os.getenv("SLOPPI_SIGNUPS_PER_MINUTE", "5"))),
            owner_id=os.getenv("SLOPPI_OWNER_ID", "").strip(),
        )
