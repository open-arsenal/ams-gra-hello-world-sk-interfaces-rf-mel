# RFMEL API Headers

Contains the public header files (`.h`) for the `rfmel` library.

The `rfmel` project is entirely header-based and requires C++20. It houses interfaces for RF C2, waveforms, jobs, datapipes, limits, TX/RX configuration, element groups, blanking, and standard RF constants.

Jobs data packet types use AMS VITA 49.2 fixed packet storage from the local `ams-vita/` dependency. Use AMS VITA packet views and builders to parse and construct packet contents; storage capacity and valid packet length are separate values.
