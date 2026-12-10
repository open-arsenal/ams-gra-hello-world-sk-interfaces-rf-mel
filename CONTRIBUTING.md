# Contributing to RF MEL

## Prerequisites

Install the following tools for container builds and version control:

- [Podman](https://podman.io/getting-started/installation) (or Docker)
- Git
- GNU Make


Install the following host tools to run Make targets natively:

- CMake 3.15 or newer (required by [`CMakeLists.txt`](CMakeLists.txt))
- A C++20 compiler such as `g++` or `clang++` (matching `cxx_std_20` in [`CMakeLists.txt`](CMakeLists.txt))
- Boost development headers (`Boost::boost`, required when building `ams-math`)
- `ctest` (included with CMake and invoked by `make test`)
- `cppcheck` (invoked by `make lint` for static analysis of C++ headers)


For containerized verification and continuous integration, [`Containerfile`](Containerfile) defines a multi-stage build on the AlmaLinux builder and micro runtime base images configured in [`Containerfile`](Containerfile) and [`.gitlab-ci.yml`](.gitlab-ci.yml). The `dev` stage installs the C++ build and static analysis toolchain (see [`Containerfile`](Containerfile)), and the `deps` stage fetches `ams-vita` at `AMS_VITA_REF` and `ams-math` at `AMS_MATH_REF`. The `builder` stage runs `make gate` inside `/build`. The `runtime` stage copies `/build/include/` into `/usr/local/include/`.


## Building and testing locally

Radio Frequency (RF) Multi-Function Aperture (MFA) Encapsulation Layer (MEL) uses [`Makefile`](Makefile) as its verification entry point. By default, [`Makefile`](Makefile) sets `BUILD_DIR ?= build`, `CMAKE ?= cmake`, `CTEST ?= ctest`, and `CPPCHECK ?= cppcheck`. It also sets `CI_SERVER_FQDN ?= gitlab.com` and `HELLO_WORLD_SK_NAMESPACE ?= open-arsenal/ams-gra/hello-world-sk`.


If `ams-vita/` or `ams-math/` is missing, `make deps` copies `/build/ams-vita` or `/build/ams-math` when present. Otherwise, it clones `https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries/ams-vita.git` and `https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries/ams-math.git` using plain HTTPS (authenticating via the host Git configuration when needed).

```bash
# Run the full verification gate (check and audit) before opening a Merge Request (MR)
make gate

# Run the host verification gate alias
make host-gate

# Run tests and C++ static analysis
make check

# Populate the ams-vita and ams-math dependency directories if missing
make deps

# Configure the CMake build tree in build/
make configure

# Configure and build the CMake targets
make build
make all

# Build and run the CTest suite (test_job_data_format)
make test

# Run cppcheck static analysis across include/
make lint

# Verify that required root governance files exist
make audit

# Override the mirror or namespace when cloning ams-vita and ams-math
make CI_SERVER_FQDN=custom-mirror.example.com HELLO_WORLD_SK_NAMESPACE=custom/namespace gate

# Remove the build/ directory
make clean
```

| Target | Command / behavior |
|---|---|
| `make gate` | Runs `check` (`test` and `lint`) and `audit`. Run this target before opening an MR. |
| `make host-gate` | Alias for `make gate`. |
| `make check` | Runs `test` and `lint`. |
| `make deps` | If `ams-vita` or `ams-math` is absent, copies `/build/ams-vita` or `/build/ams-math` when present or clones `libraries/ams-vita.git` and `libraries/ams-math.git` from `https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)`. |
| `make configure` | Runs `deps`, then configures the CMake build directory (`cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON`). |
| `make build` / `make all` | Runs `configure` and builds the CMake targets (`cmake --build build --parallel`). |
| `make test` | Runs `build`, then executes CTest (`ctest --test-dir build --output-on-failure`), including `test_job_data_format`. |
| `make lint` | Runs `configure`, then runs `cppcheck --enable=warning,style,performance,portability --check-level=exhaustive --error-exitcode=1 --language=c++ --suppress=syntaxError --suppress=unusedStructMember --suppress=returnByReference --suppress=useStlAlgorithm --suppress=missingOverride --suppress=passedByValue -I include/` across all `.h` and `.hpp` files under `include/`. |
| `make audit` | Verifies that `LICENSE` (or `LICENSE.md`), `INTENT.md`, `README.md`, and `CONTRIBUTING.md` exist at the repository root. |
| `make clean` | Removes the `build` directory (`rm -rf build`). |


### Containerized verification and image builds

Run Podman with [`Containerfile`](Containerfile) to verify changes in the container environment or build the runtime image:

```bash
# Build the builder stage and run make gate inside the container
podman build --target builder -t rf-mel-builder:local -f Containerfile .

# Build the multi-stage runtime image containing /usr/local/include/rfmel
podman build -t rf-mel -f Containerfile .
```


## Code style and testing guidelines

### Code style and linting

- Keep `rfmel` as a C++20 header-only `INTERFACE` library in [`CMakeLists.txt`](CMakeLists.txt) linking against `ams_vita` and `ams_math`. Place public headers under `include/rfmel/` in `namespace ams::iface::rfmel`.
- Begin every header file (`.h` or `.hpp`) with `#pragma once`.
- Keep all headers self-contained and warning-free under `make lint` (`cppcheck` with `--enable=warning,style,performance,portability --check-level=exhaustive --error-exitcode=1`). Keep headers warning-free when compiled with `-Wall -Wextra -Wpedantic -Werror` in [`tests/CMakeLists.txt`](tests/CMakeLists.txt).
- Mark value-returning getters and query methods `[[nodiscard]]` and `const`. Add `noexcept` to non-throwing overrides such as `std::exception::what()`.
- Document classes, enumerations, functions, and member fields with Doxygen comments (`/// @class`, `/// @enum`, `/// @brief`, `/// @Required`, `/// @RequiredIfTransmit`, `/// @Optional`, and `///<`).


### Testing guidelines

- Test observable behavior and interface contracts rather than internal implementation details. Cover packet storage capacities (`DataPacketSmall`, `DataPacketMedium`, `DataPacketLarge`, `DataPacketExtraLarge`), packet builders and views (`ams::iface::vita::FixedDataPacket`, `DataPacketView`), and variant types (`JobDataPointer`, `JobTransmitVector`).
- Register C++ unit tests under `tests/` with CTest in [`tests/CMakeLists.txt`](tests/CMakeLists.txt). In [`CMakeLists.txt`](CMakeLists.txt), `RFMEL_BUILD_TESTS` defaults to `ON` for top-level builds, and `make test` runs `ctest --test-dir build --output-on-failure`.
- Do not grep source code, logs, or command output as test assertions.
- Do not test file existence or repository directory structure in C++ unit tests.
- Cover one logical concept per test with a descriptive name.


## Merge request guidelines

Before opening an MR, verify the following items:

1. **Full gate passes:** Run `make gate`. Confirm that `check` (`test` and `lint`) and `audit` succeed.
2. **Static analysis is clean:** Run `make lint`. Confirm that `cppcheck` reports zero errors across `include/`.
3. **Container build succeeds:** If you modify headers, tests, build files, or [`Containerfile`](Containerfile), run `podman build -t rf-mel -f Containerfile .`.
4. **Documentation is updated:** If you change public interfaces, VITA 49.2 packet tailoring, or build workflows, update [`README.md`](README.md), [`include/README.md`](include/README.md), [`docs/AMS_GRA_VITA_49-2_Tailoring.md`](docs/AMS_GRA_VITA_49-2_Tailoring.md), and Doxygen comments.
5. **Commit messages are clear:** Describe what changed and why.


On merge requests and the default branch, the CI pipeline ([`.gitlab-ci.yml`](.gitlab-ci.yml) via `ci-components/hwsk-service`) runs these stages:

- Builds `amd64` and `arm64` builder images (`build-builder-amd64` and `build-builder-arm64`) with two-tier content-addressable caching (`builder:dev-<hash>-<arch>` for the `dev` toolchain stage and `builder:base-<hash>-<arch>` for the `deps` stage).
- Runs `make gate` in the `validate` stage (`validate-amd64` and `validate-arm64`).
- Builds `amd64` and `arm64` runtime images (`build-runtime-amd64` and `build-runtime-arm64`).
- Runs container scanning, secret detection, Static Application Security Testing (SAST), and Infrastructure as Code (IaC) SAST in the `security` stage.
- Assembles multi-architecture builder and runtime manifests (`manifest-builder` and `manifest-runtime`).
- Generates CycloneDX Software Bill of Materials (SBOM) artifacts (`sbom-amd64` and `sbom-arm64`).


All required CI jobs must pass before merge.


## Licensing

RF MEL is licensed under the Apache License 2.0. See [`LICENSE`](LICENSE) and [`INTENT.md`](INTENT.md).


`make audit` verifies that `LICENSE` (or `LICENSE.md`), `INTENT.md`, `README.md`, and `CONTRIBUTING.md` exist at the repository root.
