# The digest fixes the image. To update: docker buildx imagetools inspect <image>, then test.
FROM python:3.12-slim@sha256:d348349087e79cfc52b4a3eda389c62ff9cee8f71f01cafb9e0f4e3e7eb70c14

WORKDIR /app
COPY requirements.txt .
RUN pip install --no-cache-dir --require-hashes -r requirements.txt

COPY sloppi_server ./sloppi_server

ENV SLOPPI_DATA_DIR=/var/lib/sloppi \
    SLOPPI_HTTP_HOST=0.0.0.0 \
    SLOPPI_HTTP_PORT=8080 \
    SLOPPI_UDP_HOST=0.0.0.0 \
    SLOPPI_UDP_PORT=7400

EXPOSE 8080/tcp 7400/udp

CMD ["uvicorn", "sloppi_server.app:app", "--host", "0.0.0.0", "--port", "8080"]
