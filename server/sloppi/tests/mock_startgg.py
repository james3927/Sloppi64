"""Standalone local start.gg stub. Run from tests with python -m uvicorn mock_startgg:app."""
from __future__ import annotations

import json
import os
import secrets
from pathlib import Path
from urllib.parse import urlencode

from fastapi import FastAPI, HTTPException, Request
from fastapi.responses import RedirectResponse

EXAMPLE = Path(__file__).parent / "fixtures" / "startgg_event.json"


def create_mock(path: Path | None = None) -> FastAPI:
    mock = FastAPI()
    fixture = json.loads(Path(path or os.getenv("MOCK_STARTGG_FIXTURE", EXAMPLE)).read_text(encoding="utf-8"))
    mock.state.fixture = fixture
    mock.state.reported = []
    mock.state.refreshes = 0
    mock.state.calls = 0
    mock.state.fail_report = False
    mock.state.report_auth = None
    mock.state.rate_limited = False

    @mock.get("/oauth/authorize")
    async def authorize(redirect_uri: str, state: str):
        return RedirectResponse(redirect_uri + "?" + urlencode({"code": secrets.token_urlsafe(16), "state": state}))

    @mock.post("/oauth/access_token")
    @mock.post("/oauth/refresh")
    async def token(request: Request, body: dict):
        refresh = request.url.path.endswith("/refresh")
        grant, field = ("refresh_token", "refresh_token") if refresh else ("authorization_code", "code")
        if body.get("grant_type") != grant or not body.get(field):
            raise HTTPException(400, "Invalid grant")
        if refresh:
            mock.state.refreshes += 1
        return dict(access_token=secrets.token_urlsafe(20), refresh_token=secrets.token_urlsafe(20), expires_in=3600)

    @mock.post("/gql/alpha")
    async def graphql(request: Request, body: dict):
        mock.state.calls += 1
        auth = request.headers.get("authorization", "")
        if mock.state.rate_limited:
            raise HTTPException(429, "Rate limited", headers={"Retry-After": "60"})
        if not auth.startswith("Bearer ") or auth == "Bearer denied":
            raise HTTPException(403, "Permission denied")
        query = body["query"]
        variables = body.get("variables") or {}
        event = fixture["event"]
        nodes = event["sets"]["nodes"]
        if "reportBracketSet" in query:
            if mock.state.fail_report:
                return {"errors": [{"message": "Report refused"}]}
            for node in nodes:
                if str(node["id"]) == str(variables["setId"]):
                    if variables["winnerId"] not in [s["entrant"]["id"] for s in node["slots"]]:
                        return {"errors": [{"message": "Unknown entrant"}]}
                    mock.state.report_auth = auth
                    mock.state.reported.append(variables)
                    node["state"] = 3
                    return {"data": {"reportBracketSet": [{"id": node["id"], "state": 3}]}}
            return {"errors": [{"message": "Unknown set"}]}
        if "currentUser" in query:
            return {"data": {"currentUser": fixture["currentUser"]}}
        if "event(" in query:
            if variables["slug"] != event["slug"]:
                return {"data": {"event": None}}
            size = variables["perPage"]
            offset = (variables["page"] - 1) * size
            page = dict(nodes=nodes[offset:offset+size], pageInfo={"totalPages": (len(nodes)+size-1)//size})
            return {"data": {"event": dict(event, sets=page)}}
        return {"errors": [{"message": "Unknown GraphQL request"}]}

    @mock.get("/_mock/reported")
    async def reported():
        return mock.state.reported

    return mock


app = create_mock()
