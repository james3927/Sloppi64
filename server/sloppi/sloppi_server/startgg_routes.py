"""HTTP endpoints for players and the tournament organizer."""
from __future__ import annotations

from html import escape
from typing import Annotated

from fastapi import Depends, FastAPI, HTTPException, Request
from fastapi.responses import HTMLResponse, JSONResponse, RedirectResponse
from pydantic import BaseModel, ConfigDict, Field, field_validator

from .config import WEB_COOKIE
from .startgg import WEB_STATE_PREFIX, StartGGError, event_slug
from .startgg_play import SetPlay
from .startgg_sets import BETA_MINUTES, BETA_STOCKS

OAUTH_HEADERS = {"Referrer-Policy": "no-referrer", "Cache-Control": "no-store"}


class ImportEvent(BaseModel):
    model_config = ConfigDict(strict=True)
    event: str = Field(min_length=1, max_length=1024)
    best_of: int = Field(default=3, ge=1, le=99)
    # Locked for the beta (see startgg_sets); still stored so real choices can come later.
    stocks: int = BETA_STOCKS
    time_minutes: int = BETA_MINUTES
    stage_kinds: list[Annotated[int, Field(ge=0, le=255)]] = Field(default=[6, 49, 16], min_length=1, max_length=256)
    region: str = Field(default="default", min_length=1, max_length=64)

    @field_validator("best_of")
    @classmethod
    def odd_length(cls, value):
        if value % 2 == 0:
            raise ValueError("Best of must be odd.")
        return value

    @field_validator("stocks", "time_minutes")
    @classmethod
    def beta_rules(cls, value, info):
        locked = BETA_STOCKS if info.field_name == "stocks" else BETA_MINUTES
        if value != locked:
            raise ValueError(f"Matches are {BETA_STOCKS} stocks and {BETA_MINUTES} minutes during the beta.")
        return value


class TestLink(BaseModel):
    startgg_user_id: int = Field(gt=0, lt=2**63)
    gamer_tag: str = Field(min_length=1)
    access_token: str = Field(min_length=1)


def install_routes(app: FastAPI, require_user, play: SetPlay):
    api = play.api
    auth = Depends(require_user)

    @app.exception_handler(StartGGError)
    async def startgg_error(request: Request, exc: StartGGError):
        if request.url.path in ("/link", "/v1/startgg/oauth/callback"):
            return HTMLResponse(escape(str(exc)), status_code=exc.status, headers=OAUTH_HEADERS)
        return JSONResponse({"detail": str(exc)}, status_code=exc.status)

    @app.post("/v1/startgg/link/start")
    async def start(user=auth):
        return api.start_link(user["id"])

    @app.get("/v1/startgg/link/status")
    async def status(user=auth):
        return api.status(user["id"])

    @app.delete("/v1/startgg/link")
    async def unlink(user=auth):
        await play.unlink(user["id"])
        return {"linked": False}

    @app.get("/link")
    async def link(code: str):
        return RedirectResponse(api.authorize(code), status_code=302, headers=OAUTH_HEADERS)

    @app.get("/v1/startgg/oauth/callback", response_class=HTMLResponse)
    async def callback(request: Request, code: str = "", state: str = ""):
        tag = await api.callback(code, state, session=request.cookies.get(WEB_COOKIE, ""))
        if state.startswith(WEB_STATE_PREFIX):
            return RedirectResponse("/account?linked=1", status_code=303, headers=OAUTH_HEADERS)
        return HTMLResponse(f"Linked as {escape(tag)}. Go back to the game.", headers=OAUTH_HEADERS)

    if api.cfg.startgg_test_link:
        @app.post("/v1/startgg/test/link", include_in_schema=False)
        async def test_link(request: Request, user=auth):
            # Do not echo the token in a request validation error.
            try:
                req = TestLink.model_validate(await request.json())
            except ValueError:
                raise HTTPException(422, "Invalid test link.") from None
            api.save_link(user["id"], req.startgg_user_id, req.gamer_tag,
                          dict(access_token=req.access_token, refresh_token=None, expires_at=None))
            return api.status(user["id"])

    @app.post("/v1/startgg/events")
    async def add_event(req: ImportEvent, user=auth):
        summary, _ = await api.sync(user["id"], slug=event_slug(req.event), rules=req.model_dump(exclude={"event"}))
        return summary

    @app.get("/v1/startgg/events")
    async def events(user=auth):
        return {"events": api.events(user["id"])}

    @app.post("/v1/startgg/events/{event_id}/sync")
    async def sync(event_id: str, user=auth):
        return await play.sync(user["id"], event_id)

    @app.delete("/v1/startgg/events/{event_id}")
    async def delete_event(event_id: str, user=auth):
        api.owned(event_id, user["id"])
        await play.remove_event(event_id)
        return {"status": "deleted"}

    @app.get("/v1/startgg/events/{event_id}/attention")
    async def attention(event_id: str, user=auth):
        return {"sets": api.attention(event_id, user["id"])}

    @app.get("/v1/startgg/my-sets")
    async def mine(user=auth):
        return {"sets": play.my_sets(user["id"])}
