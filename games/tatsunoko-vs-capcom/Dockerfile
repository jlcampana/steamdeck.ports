# Tatsunoko vs. Capcom (TvC Stars, versión Linux nuestra): la imagen común más
# cairo y pango (el menú de opciones del juego y los PNG de las texturas HD,
# que en Windows hace GDI+).
FROM steamdeck-ports/ubuntu-build:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
        libcairo2-dev libpango1.0-dev \
    && rm -rf /var/lib/apt/lists/*
