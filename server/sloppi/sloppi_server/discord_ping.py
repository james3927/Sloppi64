"""Post once to a Discord webhook when a player has waited in a Quick Play queue."""
from __future__ import annotations

import asyncio
import logging
import re
from typing import Any, Callable

import httpx

log = logging.getLogger("sloppi.discord")
_ROLE = re.compile(r"<@&(\d+)>")
_MARKDOWN = re.compile(r"([\*_~`|>#@:\[\]()-])")


def escape(text: str) -> str:
    return _MARKDOWN.sub(lambda m: "\\" + m.group(1), text)


class QueuePing:
    """Off unless a webhook URL is set. One timer per queue entry; a new wait (a new entry) gets its own post."""

    def __init__(self, url: str, wait_seconds: float = 30.0, mention: str = "", transport=None) -> None:
        self.url, self.wait, self.mention = url, wait_seconds, mention.strip()
        self.http = httpx.AsyncClient(transport=transport, timeout=10, trust_env=False) if url else None
        self.tasks: set[asyncio.Task] = set()

    @property
    def enabled(self) -> bool:
        return self.http is not None

    def watch(self, mode: str, tag: str, still_waiting: Callable[[], bool], region: str = "global") -> None:
        if not self.enabled:
            return
        task = asyncio.create_task(self._after_wait(mode, tag, still_waiting, region))
        self.tasks.add(task)
        task.add_done_callback(self.tasks.discard)

    async def _after_wait(self, mode: str, tag: str, still_waiting: Callable[[], bool], region: str = "global") -> None:
        await asyncio.sleep(self.wait)
        if still_waiting():
            await self.post(self.message(mode, tag, region))

    def message(self, mode: str, tag: str, region: str = "global") -> dict[str, Any]:
        name = escape(tag)  # Tags are player-chosen: no markdown, links or pings.
        where = "" if region == "global" else f" ({region.upper()})"  # region is normalized, never player text
        text = f"{name} is waiting in {mode.capitalize()} Quick Play{where}. Hop on Sloppi64!"
        role = _ROLE.fullmatch(self.mention)
        if role:
            return {"content": f"{self.mention} {text}", "allowed_mentions": {"parse": [], "roles": [role.group(1)]}}
        return {"content": text, "allowed_mentions": {"parse": []}}

    async def post(self, body: dict[str, Any]) -> None:
        try:
            r = await self.http.post(self.url, json=body)
            if r.status_code >= 400:
                log.warning("Discord queue ping failed: HTTP %s", r.status_code)
        except httpx.HTTPError as e:
            log.warning("Discord queue ping failed: %s", type(e).__name__)

    async def aclose(self) -> None:
        for task in list(self.tasks):
            task.cancel()
        await asyncio.gather(*self.tasks, return_exceptions=True)
        if self.http is not None:
            await self.http.aclose()
