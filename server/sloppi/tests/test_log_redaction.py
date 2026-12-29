import logging

from sloppi_server.app import _RedactTokens


def test_websocket_token_is_redacted_from_access_log():
    record = logging.LogRecord("uvicorn.access", logging.INFO, __file__, 1, '%s - "%s" %s',
                               ("127.0.0.1:5000", "WebSocket /v1/ws?token=abc-DEF_123&build_id=7", "[accepted]"), None)
    _RedactTokens().filter(record)
    text = record.getMessage()
    assert "abc-DEF_123" not in text
    assert "token=<redacted>&build_id=7" in text


def test_sign_in_code_is_redacted_from_access_log():
    for path in ("/pair?code=ACD-EFH", "/login?next=/pair&code=ACD-EFH"):
        record = logging.LogRecord("uvicorn.access", logging.INFO, __file__, 1, '%s - "%s %s HTTP/%s" %d',
                                   ("127.0.0.1:5000", "GET", path, "1.1", 200), None)
        _RedactTokens().filter(record)
        text = record.getMessage()
        assert "ACD-EFH" not in text and "code=<redacted> HTTP/1.1" in text and text.endswith("200")
