# syntax=docker/dockerfile:1

# ---- Build stage: compile, run the tests, install --------------------------
FROM ubuntu:24.04 AS build

RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        build-essential cmake ninja-build ca-certificates \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .

RUN cmake -S . -B build -G Ninja \
        -DCMAKE_BUILD_TYPE=Release \
        -DTRAFFICSIM_WARNINGS_AS_ERRORS=ON \
 && cmake --build build \
 && ctest --test-dir build --output-on-failure \
 && cmake --install build --prefix /opt/trafficsim

# ---- Runtime stage: just the binary -----------------------------------------
FROM ubuntu:24.04 AS runtime

RUN useradd --system --no-create-home trafficsim
COPY --from=build /opt/trafficsim/bin/trafficsim /usr/local/bin/trafficsim

USER trafficsim
ENTRYPOINT ["trafficsim"]
CMD ["10", "120"]
