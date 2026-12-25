import logging

from sloppi_server.app import _RedactTokens


def test_websocket_token_is_redacted_from_access_log():
    record = logging.LogRecord("uvicorn.access", logging.INFO, __file__, 1, '%s - "%s" %s',
                               ("127.0.0.1:5000", "WebSocket /v1/ws?token=abc-DEF_123&build_id=7", "[accepted]"), None)
    _RedactTokens().filter(record)
    text = record.getMessage()
    assert "abc-DEF_123" not in text
    assert "token=<redacted>&build_id=7" in text
