# TrafficSim

A small C++17 single-lane traffic simulator. Vehicles follow the
[Intelligent Driver Model](https://en.wikipedia.org/wiki/Intelligent_driver_model)
and stop for a fixed-time traffic light.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/trafficsim 10 120   # 10 vehicles, 120 simulated seconds
```

GoogleTest is taken from the system if installed, otherwise downloaded at
configure time. Turn the tests off with `-DTRAFFICSIM_BUILD_TESTS=OFF`.

## Docker

```sh
docker build -t trafficsim .
docker run --rm trafficsim 20 300
```

The build stage runs the test suite, so a failing test fails the image build.

## Layout

| Path | Contents |
| --- | --- |
| `include/trafficsim/` | Public headers: `Vehicle`, `TrafficLight`, `Simulation` |
| `src/` | Library implementation |
| `app/main.cpp` | Command-line demo |
| `tests/` | GoogleTest unit tests |
| `.github/workflows/ci.yml` | CI: Linux (GCC, Clang), macOS, Windows, plus a Docker build |
