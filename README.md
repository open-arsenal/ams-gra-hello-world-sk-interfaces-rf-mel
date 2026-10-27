# RFMEL (Radio Frequency MEL)

The RF-specific MFA Encapsulation Layer definitions extending the common `mel` library.

RF MEL is header-based and requires C++20. AMS-tailored VITA 49.2 packet support is supplied by a local `ams-vita/` dependency that provides packet views, builders, and fixed-size packet storage for Jobs data buffers.

The `ams-vita/spec/` folder contains the authoritative definition of the AMS GRA VITA 49.2 tailoring used by these packet types.

## Features
- Transmit (TX) and Receive (RX) capabilities
- Element Groups and Datapipes
- RF Commands (Steer, Blanking, Chirp, Calibration)
- Jobs and Waveforms
- Admin bounds, Power Modes, Face IDs
- AMS VITA 49.2 data packet storage types for Jobs interfaces

## Build

Dependencies (`ams-vita` and `ams-math`) are automatically fetched by the build targets if not already present. To build and run the smoke test:

```bash
make test
```

By default, dependencies are cloned from `https://gitlab.com/open-arsenal/ams-gra/hello-world-sk/libraries`.

If `HELLO_WORLD_SK_NAMESPACE` is set, Make clones dependencies from `https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries` (`CI_SERVER_FQDN` defaults to `gitlab.com`).

To use an alternate mirror or namespace directly, override `CI_SERVER_FQDN` and/or `HELLO_WORLD_SK_NAMESPACE`:

```bash
make CI_SERVER_FQDN=custom-mirror.example.com HELLO_WORLD_SK_NAMESPACE=custom/namespace test
```

The container build uses the same target:

```bash
docker build -t rfmel-test -f Containerfile .
```

## License

This project is licensed under the Apache License 2.0 - see the [LICENSE](LICENSE) and [INTENT.md](INTENT.md) files for details.
