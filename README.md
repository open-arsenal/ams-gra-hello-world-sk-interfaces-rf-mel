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

Populate `ams-vita/` with the AMS VITA library, then build and run the smoke test:

```bash
make test
```

The container build uses the same target:

```bash
docker build -t rfmel-test -f Containerfile .
```

## License

This project is licensed under the Apache License 2.0 - see the [LICENSE](LICENSE) and [INTENT.md](INTENT.md) files for details.
