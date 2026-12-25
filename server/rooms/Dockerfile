# Jay-Day's lobby server as a static binary in a minimal image. fetch.py puts the source in ./src first.
# The digest fixes the image. To update: docker buildx imagetools inspect <image>, then test.
FROM golang:1.26@sha256:32e4116251cf38ec753a68834050bf4c973d3fd6678ffc02a0d932d1bcd4b0f3 AS build
WORKDIR /src
COPY . .
RUN CGO_ENABLED=0 go build -trimpath -o /lobby-server ./cmd/lobby-server

FROM gcr.io/distroless/static-debian12@sha256:d75cdd72874d4790092fcb1b058493ecf6bb5bf2b2b897045b00ff01d91843f2
COPY --from=build /lobby-server /lobby-server
USER nonroot
ENTRYPOINT ["/lobby-server"]
