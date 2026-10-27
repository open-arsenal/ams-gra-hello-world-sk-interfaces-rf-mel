DISTRIBUTION STATEMENT A: Approved for public release: distribution unlimited.

# Common RF MEL VITA 49.2 Control Message Set and Tailoring

This document details the AMS GRA VITA 49.2 tailored packet structures for the Common RF MEL.

## Legend / Terminology

The `Bit Used?` column specifies whether a bit (and if relevant, the related field) is used within the base set:
*   **B (Base Set):** Member of the baseline set. These bit- or sub-fields should be set to the correct value when a packet is assembled. In the body of Control, Ack, and Context packets, CIF bits with `B` indicate that the CIF bit shall be set to 1, and the associated variable field shall be present.
*   **E (Extension Set):** Member of the extended set allowed by standard, but not required in a baseline implementation. In CIFs, bits with `E` should be set to 0 by default, and their related variable fields excluded from base set packets unless explicitly supported.
*   **N (Not Allowed):** Not allowed. The bit/field is not in the base or extension set and is not used. In CIFs, bits with `N` should be set to 0, and related fields excluded.

---

## ControlScheduleRequestPacket

| Requirement | Word # | Bit # | Bit Used? | Default Value | Range | Designation | Function | Time Determined | Time When Payload Value Determined | Field Size (words) | Notes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Mandatory | .header |  |  |  |  |  |  |  |  |  |  |
|  | 1 | 31:28 | B | 0111 | 111 | .type | Packet Type: 0111 => Extension Command Packet | Fixed | N/A |  |  |
|  |  | 27 | B | 1 | 1 | .cBit | Indicates whether CLASS ID is included in the prologue | Fixed | N/A |  |  |
|  |  | 26 | B | 0 | 0 | .isAck | Indicates whether this is an acknowledge packet | Fixed | N/A |  |  |
|  |  | 25 | N | 0 | 0 | .reservedBit25 | Reserved | N/A | N/A |  |  |
|  |  | 24 | B | 0 | 0 | .isCancellation | Indicates whether this is cancellation packet | Fixed | N/A |  |  |
|  |  | 23:22 | B | 11 | 11 | .tsi | Time Stamp Integer indicates: 00 No int seconds time stamp, 01 => UTC, 10 => GPS, 11 => Other | Fixed per VA Definition | N/A |  |  |
|  |  | 21:20 | B | 10 | 10 | .tsf | Time Stamp Fractional indicates: 00 => No frac seconds field, 01 => sample count, 10 => picoseconds, 11 => free running count | Fixed per VA Definition | N/A |  |  |
|  |  | 19:16 | B | 0 | 0:15 | .packetCount | 4-Bit Packet sequence number for this packet type in this streamID | Dynamic | N/A |  |  |
|  |  | 15:0 | B | 32 | 32 | .packetSize | Total number of 32-bit words in this packet including the prologue | Fixed per VA Definition | N/A |  |  |
| Mandatory | .streamId (Stream Identifier) |  |  |  |  |  |  |  |  |  |  |
|  | 2 | 31:0 | B | 0 |  | .sid | The Control packet stream ID uniquely identifies selection of the VA configuration instance (with transmit and receive direction) and is known by the VAA, VAS and the controlling service.  The stream ID is provided by the VAA upon allocation. | VA Initialization | N/A |  |  |
| Mandatory | .classId (Class Identifier) |  |  |  |  |  |  |  |  |  |  |
|  | 3 | 31:27 | E | 0 | 0 | .padBitCount | Number of pad bits (0…31) at the end of the packet to hit a 32-bit word boundary. Not used by Base Set. | Fixed per VA Definition | N/A |  |  |
|  |  | 26:24 | N | 0 | 0 | .reservedBits26t24 | Reserved | N/A | N/A |  |  |
|  |  | 23:0 | B | 0xAAAAAA | 0xAAAAAA | .oui | Organization Number. Organizationally Unique Identifier (OUI),  "A 24-bit number that uniquely identifies a vendor, manufacturer, or other organization globally or worldwide". | Fixed per VA Definition | N/A |  |  |
|  | 4 | 31:24 | B | 0x04 | 4:5 | .infoClassCode_Type | 0 => Unknown; 1 => TxComm, 2 => RxComm, 3 => Sensor;  4 => TxComm base set; 5 => RxComm Base Set; 6 => TxComm extended set 1; 7 => RxComm extended set 1; 8 => TxComm  extended set 2; 9 => RxComm extended set 2; (10-255) => TBD | Fixed per VA Definition | N/A |  |  |
|  |  | 23:16 | B | 0x00 | 0:2^8-1 | .infoClassCode_Version | Version number of information class | Fixed per VA Definition | N/A |  |  |
|  |  | 15:8 | B | 0x0A | 0x0A | .packetClassCode_Type | Defined PacketTypes:  0x00 => undefined,  0x0A => Base Set Control ScheduleRequest, 0x0B => Base Set Schedule Acknowledge (AckR),  0x0C => Base Set Execution Acknowledge (AckX), 0x0D => Base Set Data, 0x0E => Base Set DataContext | Fixed per VA Definition | N/A |  |  |
|  |  | 7:0 | B | 0x05 | 0:2^8-1 | .packetClassCode_Version | Version of Packet Class definition for specified type | Fixed per VA Definition | N/A |  |  |
| Mandatory | .timeStamp (Time Stamp) |  |  |  |  |  | Requested event start time |  |  |  |  |
|  | 5 | 31:0 | B | 0 | 0:2^32-1 | .tsi | Integer time stamp, UTC seconds since midnight, Jan. 1, 2019 | Dynamic within per VA limits | N/A |  |  |
|  | 6 | 63:32 | B | 0 | 0:2^64-1 | .tsf | Fractional time stamp most-significant (Upper 32 bits); format indicated by header.tsf, picoseconds since last seconds update | Dynamic within per VA limits | N/A |  |  |
|  | 7 | 31:0 | B | 0 |  |  | Fractional time stamp least-significant (Lower 32 bits); format indicated by header.tsf, picoseconds since last seconds update | Dynamic within per VA limits | N/A |  |  |
| Mandatory | .cam (Control/Ack Mode Field) |  |  |  |  |  |  |  |  |  |  |
|  | 8 | 31 | E | 0 | 0:1 | .ce | Indicates whether the controllee identifier is present | Fixed per VA Definition | N/A |  |  |
|  |  | 30 | E | 0 | 0:1 | .ie | Indicates the controllee identifier format: 0 => 32-bit ID, 1 => 128-bit UUID | Fixed per VA Definition | N/A |  |  |
|  |  | 29 | E | 0 | 0:1 | .cr | Indicates whether the controller identifier is present | Fixed per VA Definition | N/A |  |  |
|  |  | 28 | E | 0 | 0:1 | .ir | Indicates the controller identifier format: 0 => 32-bit ID, 1 => 128-bit UUID | Fixed per VA Definition | N/A |  |  |
|  |  | 27 | B | 0 | 0 | .p | Partial packet execution permitted. 1 => parameters that did not cause errors or warnings will be exectued, and parameters that did cause errors or warnings will be exectued if they were corrected. 0 => any uncorrected errors or warnings will cause the entire packet to be rejected. The Baseset does not support warnings, and packets that cause errors will not be executed totally or in part. | Fixed per VA Definition | N/A | If [p,w,er] = [0,1,0] then schedule request is cancelled if any errors are generated. Currently warnings are not supported. If warnings are generated in a future extension [p,w,er] = [0,1,0] cancels  schedule request if warning condition was not corrected. Otherwise schedule request proceeds. See Table 8.3.1.2-1 of [2] |  |
|  |  | 26 | E | 0 | 0:1 | .w | Indicates action taken when a warning occurs. 1 =>  the MFA will try to correct parameters that caused warnings, 0 => it will not. How the MFA behaves when there are uncorrected warnings is determined by p (bit 27). The Base Set does not support warnings. | Fixed per VA Definition | N/A |  |  |
|  |  | 25 | B | 0 | 0 | .er | Indicates action taken when an error occurs. 1 =>  the MFA will try to correct parameters that caused errors, 0 =>  it will not. How the MFA behaves when there are uncorrected errors is determined by p (bit 27). The Base Set does not support attempts to correct errors, and packets that cause errors will not be executed totally or in part. | Fixed per VA Definition | N/A |  |  |
| : |  | 24:23 | B | 10 | 10 | .actionBits | Action Bit Field: 00 => no action, 01 => dry run mode, 10 => execute, 11 => reserved | Fixed: 10 (execute) - required <br> Other values optional | N/A |  |  |
|  |  | 22 | E | 0 | 0 | .nack | Provide AckV or AckX only on warnings or errors (respond only with negative acklowledements) | Fixed per VA Definition | N/A |  |  |
|  |  | 21 | N | 0 | 0 | .reservedBit21 | Reserved | N/A | N/A |  |  |
|  |  | 20 | E | 0 | 0 | .reqV | Validation Ack packet requested | Dynamic (if allowed by VA) | N/A |  |  |
|  |  | 19 | B | 1 | 1 | .reqX | Execution Ack packet requested | Dynamic (if allowed by VA) | N/A |  |  |
|  |  | 18 | N | 0 | 0 | .reqS | Query-State Ack packet requested | Dynamic (if allowed by VA) | N/A |  |  |
|  |  | 17 | E | 0 | 0 | .reqW | Request warning fields in execution and validation ack packets | Dynamic (if allowed by VA) | N/A | Base Set does not support Warning Reports |  |
|  |  | 16 | B | 1 | 1 | .reqEr | Request error fields in execution ack packets | Dynamic (if allowed by VA) | N/A |  |  |
|  |  | 15 | B | 1 | 1 | .reqR | Information-Response Ack packet requested (see Change Notes) | Dynamic (if allowed by VA) | N/A |  |  |
|  |  | 14:12 | E | 0 | 0:7 | .timingControl | Timing Control: refer to documentation for details,  000 => indicates "it is at the discretion of the controllee when the control fields are executed" | Fixed | N/A |  |  |
|  |  | 11:8 | N | 0 | 0 | .ackBits | Acknowledge bits (zero in control packets) |  |  |  |  |
|  |  | 7:4 | B | 1 | 1 | .schReqType | Schedule request type: 0 => No schedule request. Message is for informational purposes only. The timeStamp indicates the time after which the scheduler can expect to reveive schedule requests using the configuration described in this packet. 1 =>  Requesting execute starting at timeStamp for dwell seconds; 2 => Requesting execute starting between timeStamp + earlyStartTime and timeStamp + lateStartTime for dwell seconds; 3 => Execute when possible starting now, until pre-empted by higher priority access, or duration is exceeded, or request is cancelled, return to execution at conclusion of pre-empting event (hoover mode); 4-14 => TBD, 15 => Cancel previous request (used in cancellation message). | Limited per VA Definition | N/A |  |  |
|  |  | 3 | N | 0 | 0 | .reqStatusChange |  |  |  |  |  |
|  | 2:0 | N | 0 | 0 | .reservedBits2t0 | Reserved |  |  |  |  |  |
| Mandatory | .messgeId (Unique Message Identifier) |  |  |  |  |  |  |  |  |  |  |
|  | 9 | 31:0 | B | 0 | See Function Note |  | Used to distinguish Control packets with the same Stream ID and Class ID and to associate Control with Ack Packets. This is a continuously increasing message counter (starting at 1) for each unique control packet. | Dynamic | N/A |  |  |
| Forbidden | .controlleeId (Controllee Identifier, format is either 32-bit or 128-bit and is indicated by .cam.ie) |  |  |  |  |  |  |  |  |  |  |
|  | N/A | 31:0 | N | 0 | 0 |  | Unique 32-bit controlee Identifier | Per VA Definition | N/A |  |  |
|  | N/A | 127:96 | N | 0 | 0 |  | Controllee UUID Most Significant Bits | Per VA Definition | N/A |  |  |
|  | N/A | 95:64 | N | 0 | 0 |  |  | Per VA Definition | N/A |  |  |
|  | N/A | 63:32 | N | 0 | 0 |  |  | Per VA Definition | N/A |  |  |
|  | N/A | 31:0 | N | 0 | 0 |  | Controllee UUID Least Significant Bits | Per VA Definition | N/A |  |  |
| Forbidden | .controllerId (Controller Identifier, format is either 32-bit or 128-bit and is indicated by .cam.ir) |  |  |  |  |  |  |  |  |  |  |
|  | N/A | 31:0 | N | 0 | 0 |  | Unique 32-bit controller Identifier | Per VA Definition | N/A |  |  |
|  | N/A | 127:96 | N | 0 | 0 |  | Controller UUID Most Significant Bits | Per VA Definition | N/A |  |  |
|  | N/A | 95:64 | N | 0 | 0 |  |  | Per VA Definition | N/A |  |  |
|  | N/A | 63:32 | N | 0 | 0 |  |  | Per VA Definition | N/A |  |  |
|  | N/A | 31:0 | N | 0 | 0 |  | Controller UUID Least Significant Bits | Per VA Definition | N/A |  |  |
| Mandatory | .cif0 (Control Indicator Field 0, Legacy Fields) |  |  |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 10 | 31 | B | 1 | 1 | .cfci | Context field change indicator: Control packets are only sent when something needs to be changed so this should be set to 1 | Fixed | N/A | 0 |  |
|  |  | 30 | N | 0 | 0 | .rpi | Reference point identifier |  |  |  |  |
|  |  | 29 | B | 1 | 1 | .bandWidth | 3 dB Bandwidth. | Fixed per VA Definition | Dynamic if allowed per VA Definition | 2 |  |
|  |  | 28 | E | 0 | 0 | .ifRefFreq | IF reference frequency.  This is the digital frequency  of the IF or baseband signal. ifRefFreq translates to/from rfRefFreq + rfRefFreqOffset during frequency conversion.  For real data samples it is in the range 0 - Fs/2, for complex data samples it is in the range -Fs/2 - +Fs/2 |  |  | 2 |  |
|  |  | 27 | B | 1 | 1 | .rfRefFreq | RF reference frequency.  This is usually the center of the analog superchannel and will always be a large positive number. If rfRefFreqOffset=0, rfRefFreq translatetes to ifRefFreq during frequency converslin. | Fixed per VA Definition | Dynamic within limits of VA definition | 2 |  |
|  |  | 26 | E | 0 | 0 | .rfRefFreqOffset | Offset from RF Ref Freq of RF frequency that translates to/from IF Ref Freq. rfRefFreq+rfRefFreqOffset translatetes to/from ifRefFreq during frequency conversion. If rfRefFreqOffset is not provided its value is set to 0. | Fixed per VA Definition | Dynamic within limits of VA definition | 2 |  |
|  |  | 25 | E | 0 | 0 | .ifBandOffset | IF band offset: IF band center = ifRefFreq + ifBandOffset. ifBandOffset may be positive or negative depending on IF band center relative to ifRefFreq. |  |  | 2 |  |
|  |  | 24 | E | 0 | 0 | .refLevel | Reference level relates digital signal amplitude to analog signal power. An analog Reference Point and location for the digital Described Signal must be defined in system documentation. The Reference Level is the AC power of a single analog sine wave at the reference point that produces a unit-scale digital sine wave as the Described Signal. Note that a unit scale sine wave for N-bit two's complement data is defined as one with amplitude ranging from -2^(N-1) to +2^(N-1), which exceeds the available range of an N-bit two's comlement number at its peak value. | Fixed per VA Definition | Fixed or dyanmic, within limits, per VA definition | 1 |  |
|  |  | 23 | B | 1 | 1 | .gain | Gain bits 31:16 are not used in the base set and shall be set to 0. Bits 15:0 should be used in Base Set Rx Schedule Requests to control signal amplitude into the MFA ADC. Gain shall not be used on Tx, as it will conflict with EIRP (figure of merit, CIF 4/29). Gain bits 15:0 shall be set to 0 in Tx Schdule Reqeusts. | Fixed per VA Definition | Dynamic within limits of VA definition | 1 |  |
|  |  | 22 | N | 0 | 0 | .overRangeCount | Over-range count |  |  |  |  |
|  |  | 21 | B | 1 | 1 | .sampleRate | Sample rate in Hz | Fixed per VA Definition | Fixed or dyanmic, within limits, per VA definition | 2 |  |
|  |  | 20 | N | 0 | 0 | .tsa | Time stamp adjustment |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .tsCalTime | Time stamp calibration time |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .temp | Temperature |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .deviceId | Device identifier |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .sei | State and Event Indicator. Eight predefined indicator bits with corresponding enable bits, plus 8 user-defined bits. Bits 28 and 16 indicate whether AGC is used. See [2] Table 9.10.8-1. Not currently in use. |  |  |  |  |
|  |  | 15 | B | 1 | 1 | .dataFormat | Signal data packet payload format.  We should always send the data packet format |  |  | 2 |  |
|  |  | 14 | N | 0 | 0 | .gps | Formatted GPS |  |  |  |  |
|  |  | 13 | N | 0 | 0 | .ins | Formatted INS |  |  |  |  |
|  |  | 12 | N | 0 | 0 | .ecef | ECEF ephemeris |  |  |  |  |
|  |  | 11 | N | 0 | 0 | .relativeEphemeris | Relative ephemeris |  |  |  |  |
|  |  | 10 | N | 0 | 0 | .ephemerisRefId | Ephermeris reference ID |  |  |  |  |
|  |  | 9 | N | 0 | 0 | .gpsAscii | GPS ASCII |  |  |  |  |
|  |  | 8 | N | 0 | 0 | .contextAssocLists | Context association lists |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .cif7enable | Field attributes enable | Fixed: 0 | N/A |  |  |
|  |  | 6 | N | 0 | 0 | .reservedBit6 | Reserved |  |  |  |  |
|  |  | 5 | N | 0 | 0 | .reservedBit5 | Reserved |  |  |  |  |
|  |  | 4 | B | 1 | 1 | .cif4enable | Extension Fields | Fixed per VA Definition | N/A |  |  |
|  |  | 3 | B | 1 | 1 | .cif3enable | Temporal, environmental | Fixed per VA Definition | N/A |  |  |
|  |  | 2 | B | 1 | 1 | .cif2enable | Identifiers (tags) | Fixed per VA Definition | N/A |  |  |
|  |  | 1 | B | 1 | 1 | .cif1enable | Spatial, Signal spectral, I/O, Ctl | Fixed per VA Definition | N/A |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |  |  |
| Mandatory | .cif1 (Control Indicator Field 1, Spatial, Signal, Spectral, I/O, Ctl) |  |  |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 11 | 31 | E | 0 | 0 | .phaseOffset | Phase offset | Fixed per VA Definition | Dynamic if supported and within limits set by VA definition |  |  |
|  |  | 30 | B | 1 | 1 | .polarization | Polarization: Upper bits 31:16 indicate polarization ellipse tilt angle, lower bits 15:0 indicate ellipse eccentricity. Both are measured in radians. Tilt angle is the angle of the polarization-ellipse major axis  measured counter-clockwise from the array/antenna plane positive x-axis [2,4], with the x-axis defined in system documentation. Ellipticity describes the eccentricity of the polarization ellipse, including direction of rotation where appropriate. Linear polarization is described by ellipticity = π/4. For tilt = 0 linear polarization is horizontal, and for tilt = π/2 linear polarization is vertical, thus horzontal polarization is parallel to the antenna x-axis, and vertical polarization parallel to the antenna y-axis, both as defined in system documentation.  Ellipticity = 0 indicates right-handed circular polarization, and ellipticity = π/2 indicates left-handed circular polaraization, where left- or right-handed rotation shall be defined  from the point of view of an abserver at the receiver looking toward the transmitter [2,4].  Note that the direction in which tilt angle is measured, and the definitions of left- and right-handed rotation are inconsistent with IEEE standards [3]. | Fixed per VA Definition | Dynamic if supported and within limits set by VA definition | 1 |  |
|  |  | 29 | B | 1 | 1 | .pointing3d | 3-D pointing vector. Indicates pointing beam direction relative to the assigned aperture boresight. 3D pointing has two subfields: Bits 31:16 are elevation, bits 15:0 are azimuth, both in the antenna frame of reference. Define antenna boresight as the z-axis, the x axis is orthogonal to z and "horizontal" in the frame of reference defined by the antenna. The y axis points "up" in the antenna frame and is 90° clockwise from the x axis when looking out along boresight. Elevation is measured up (positive y direction) from the x-z plain to the pointing vector. Azimuth is measured in the x-z plain, between the projection of the pointing vector onto the x-z plain and boresight.  Positive azimuth angles are mesured clockwise from boresight when looking down (from positive y toward the x-z plain). | Fixed per VA Definition | Dynamic if supported and within limits set by VA definition | 1 |  |
|  |  | 28 | E | 0 | Struct | .pointing3dStruct | 3-D pointing vector structure |  |  | 0 | 3-D pointing vector and 3-D pointing vector structure are mutually exclusive |
|  |  | 27 | E | 0 | 0 | .spatialScanType | Spatial scan type |  |  |  |  |
|  |  | 26 | E | 0 | 0 | .spatialReftype | Spatial reference type |  |  | 2 | Bits 3:2 can be used to define beam pointing frame of reference: 00 => NED, Az/El in NED frame, 01 =>  Not Allowed, 10 => Platform Centered (body frame), 11 => array centered, azimuth and elevation. This field affects the definition of polarization, pointing3D, and beamwidth. |
|  |  | 25 | B | 1 | 1 | .beamWidth | Beamwidth: Indicate the desired beamwidth. Schedule Reqeust Interpretation may be specified in Service Contract or AIF. Possible interpretations are: 1) exact value within limits of accuracy 2) maximum value 3) minimum value. Default exact value  (TBR). Context shall be exact value. | Fixed per VA Definition | Dynamic within limits set by VA definition | 1 |  |
|  |  | 24 | N | 0 | 0 | .range | Range (distance) |  |  |  |  |
|  |  | 23:21 | N | 0 | 0 | .reservedBit23 | Reserved |  |  |  |  |
|  |  | 22 | N | 0 | 0 | .reservedBit22 | Reserved |  |  |  |  |
|  |  | 21 | N | 0 | 0 | .reservedBit21 | Reserved |  |  |  |  |
|  |  | 20 | N | 0 | 0 | .ber | Eb/No BER |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .threshold | Threshold |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .compressionPoint | Compression point |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .ip2and3 | 2nd and 3rd order intercept points |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .snr | SNR/Noise figure |  |  |  |  |
|  |  | 15 | E | 0 | 0 | .auxFreq | Auxiliary frequency |  |  |  |  |
|  |  | 14 | E | 0 | 0 | .auxGain | Auxiliary gain |  |  |  |  |
|  |  | 13 | E | 0 | 0 | .auxBandwidth | Auxiliary bandwidth |  |  |  |  |
|  |  | 12 | N | 0 | 0 | .reservedBit12 | Reserved |  |  |  |  |
|  |  | 11 | N | 0 | 0 | .cifArray | Array of CIFs |  |  |  |  |
|  |  | 10 | E | 0 | 0 | .spectrum | Spectrum |  |  |  |  |
|  |  | 9 | E | 0 | 0 | .scanStep | Sector/scan step |  |  |  |  |
|  |  | 8 | N | 0 | 0 | .reservedBit8 | Reserved |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .indexList | Index list |  |  |  |  |
|  |  | 6 | N | 0 | 0 | .discreteIo32 | Discrete I/O (32 bit) |  |  |  |  |
|  |  | 5 | N | 0 | 0 | .discreteIo64 | Discrete I/O (64 bit) |  |  |  |  |
|  |  | 4 | N | 0 | 0 | .healthStatus | Health status |  |  |  |  |
|  |  | 3 | N | 0 | 0 | .v49compliance | VITA 49 specification compliance - identifies version of VITA 49 spec implemented, 1 => V49.0, 2 => V49.1, 3=> V49A, 4 => V49.2 |  |  |  |  |
|  |  | 2 | N | 0 | 0 | .version | VITA 49 Version and build code - year, day, sub-version, user defined info. |  |  |  |  |
|  |  | 1 | N | 0 | 0 | .bufferSize | Buffer size |  |  |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |  |  |
| Mandatory | .cif2 (Control Indicator Field 2, Identifiers (tags)) |  |  |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 12 | 31 | N | 0 | 0 | .bind | Bind |  |  |  |  |
|  |  | 30 | E | 0 | 0 | .citedSid | The Cited Stream ID comes from the MEL or VAS in an AckR message and may be unknown to the Skill, or may change due to aircraft maneuvers or other reasons. When it is present, and this control packet is controlling one data stream (either because the activity only has one data stream per direction, or this control packet only refers to one stream in a set of mulitple streams) then the Cited Stream  ID is the SID for that data stream. When  the packet controls mulitple [parallel] data streams the contents of .citedSID may be a 32-bit index pointing at one entry in a list of SIDs for data-stream-sets.  When the .dataAddressStructure field (4/23) has a different list of SID's, .dataAddressStructure shall take precedence. | Fixed per VA Definition | Dynamic selection among a pre-negotiated set | 0 | This value may not be known to Skill at time of schedule request. It is required in the associated AckR packet |
|  |  | 29 | N | 0 | 0 | .sibSid | Sibling Stream Id |  |  |  |  |
|  |  | 28 | N | 0 | 0 | .parentSid |  |  |  |  |  |
|  |  | 27 | N | 0 | 0 | .childSid | Children Stream Id |  |  |  |  |
|  |  | 26 | E | 0 | '0:1 | .citedMsgId | Cited message ID |  |  |  |  |
|  |  | 25 | N | 0 | 0 | .controlleeId | Controllee ID |  |  |  |  |
|  |  | 24 | N | 0 | 0 | .controlleeUuid | Controlee UUID |  |  |  |  |
|  |  | 23 | N | 0 | 0 | .controllerId | Controller ID |  |  |  |  |
|  |  | 22 | N | 0 | 0 | .controllerUuid | Controller UUID |  |  |  |  |
|  |  | 21 | E | 0 | 0:1 | .infoSource | Information source is a pointer to the Configuration Object or Antenna Information File (AIF) that describes the VA (Virtual Aperture) being controlled by this packet. In order to ensure the Configuration Object index is unique, the most significant 16 bits  (bits 31:16) of this field indicate the MEL, and the least significant 16 bits (bits 15:0) indicate the Config Obj. or AIF index for that MEL. |  |  |  |  |
|  |  | 20 | N | 0 | 0 | .trackId | Track ID |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .countryCode | Country code |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .operator | Operator |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .platformClass | Platform class |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .platformInst | Platform instance |  |  |  |  |
|  |  | 15 | N | 0 | 0 | .platformDisp | Platform display |  |  |  |  |
|  |  | 14 | N | 0 | 0 | .emsDeviceClass | EMS device class |  |  |  |  |
|  |  | 13 | N | 0 | 0 | .emsDeviceType | EMS device type |  |  |  |  |
|  |  | 12 | N | 0 | 0 | .emsDeviceInst | EMS device instance |  |  |  |  |
|  |  | 11 | N | 0 | 0 | .modClass | Modulation class | Fixed per VA Definition | Dynamic within limits set by VA definition |  |  |
|  |  | 10 | N | 0 | 0 | .modType | Modulation type | Fixed per VA Definition | Dynamic within limits set by VA definition |  |  |
|  |  | 9 | N | 0 | 0 | .functionId | Function ID |  |  |  |  |
|  |  | 8 | E | 0 | 0:1 | .modeID | Mode ID: User defined, used by communication capability  to control local functions in MFA, e.g., EMCON | Fixed per VA Definition | Dynamic |  |  |
|  |  | 7 | N | 0 | 0 | .eventId | Event ID:  This field is used by the Multi-Function Capability  as in the VITA 49.2 specification and is a generic16 bit field. |  |  |  |  |
|  |  | 6 | B | 1 | 1 | .funcPriorityId | Function priority ID for resolving conflicting requests to use MFA resources. Unsigned 32-bit integer, larger values indicate  higher priority. | Fixed per VA Definition | Dynamic within limits of overall VA priority | 1 |  |
|  |  | 5 | N | 0 | 0 | .commPriorityId | Communication priority ID for determining access to internal data network when network becomes overloaded. Unsigned 32-bit integer. Bigger is higher priority. |  |  |  |  |
|  |  | 4 | N | 0 | 0 | .rfFootprint | RF footprint |  |  |  |  |
|  |  | 3 | N | 0 | 0 | .rfFootprintRange | RF footprint range |  |  |  |  |
|  |  | 2 | N | 0 | 0 | .reservedBit2 | Reserved |  |  |  |  |
|  |  | 1 | N | 0 | 0 | .reservedBit1 | Reserved |  |  |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |  |  |
| Mandatory | .cif3 (Control Indicator Field 3, Temporal, Environmental) |  |  |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 13 | 31 | N | 0 | 0 | .tsDetails | Time stamp details |  |  |  |  |
|  |  | 30 | N | 0 | 0 | .tsSkew | Time stamp skew |  |  |  |  |
|  |  | 29 | N | 0 | 0 | .reservedBit29 | Reserved |  |  |  |  |
|  |  | 28 | N | 0 | 0 | .reservedBit28 | Reserved |  |  |  |  |
|  |  | 27 | N | 0 | 0 | .riseTime | Rise time |  |  |  |  |
|  |  | 26 | N | 0 | 0 | .fallTime | Fall time |  |  |  |  |
|  |  | 25 | N | 0 | 0 | .offsetTime | Offset time |  |  |  |  |
|  |  | 24 | N | 0 | 0 | .pulseWidth | Pulse width |  |  |  |  |
|  |  | 23 | N | 0 | 0 | .period | Period |  |  |  |  |
|  |  | 22 | N | 0 | 0 | .duration | Duration |  |  |  |  |
|  |  | 21 | B | 1 | 1 | .dwell | Dwell duration in femtoseconds, where Dwell is the duration of a requested transmitter or receiver event, i.e. the transmitter or receiver has exclusive use of an assigned aperture. If Schedule Request type schReqType=1, a dwell shall begin at the Schedule Request TimeStamp and last for Dwell femtoseconds. For receive events all data samples received during a dwell will be sent to the requesting skill. For transmit events the aperture may transmit one or more data bursts during a dwell, with burst durations defined by the data packet time stamp and size, provided all bursts are entirely contained within the dwell. The dwell value ranges from 0 to ~9223 s ( ~154 minutes). | Fixed per VA Definition | Dynamic | 2 |  |
|  |  | 20 | E | 0 | '0:1 | .jitter | Jitter |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .reservedBit19 | Reserved |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .reservedBit18 | Reserved |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .age | Age |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .shelfLife | Shelf life |  |  |  |  |
|  |  | 15:8 | N | 0 | 0 | .reservedBits15t8 | Reserved |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .airTemp | Air temperature |  |  |  |  |
|  |  | 6 | N | 0 | 0 | .seaGroundTemp | Sea/ground temperature |  |  |  |  |
|  |  | 5 | N | 0 | 0 | .humidity | Humidity |  |  |  |  |
|  |  | 4 | N | 0 | 0 | .barPressure | Barometric pressure |  |  |  |  |
|  |  | 3 | N | 0 | 0 | .seaState | Sea and swell state |  |  |  |  |
|  |  | 2 | N | 0 | 0 | .tropState | Tropospheric state |  |  |  |  |
|  |  | 1 | N | 0 | 0 | .netId | Network ID |  |  |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | reserved |  |  |  |  |
| Mandatory | .cif4 (Control Indicator Field 4 - Extension Fields) |  |  |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 14 | 31 | N | 0 | 0 | reserved |  | Fixed per VA Definition | Dynamic |  |  |
|  |  | 30 | N | 0 | 0 |  | Reserved for future cif extensions |  |  |  |  |
|  | 14 | 29 | B | 1 | 1 | .rfFigureOfMerit | Requested input G/T (dB/K) range for Rx, requested EIRP (dBm) range on Tx.  The MFA shall, to the best of its ability, meet the EIRP or G/T request in the lower 16 bits of this word (bits 15:0) at any pointing angle inside the documented aperture Field of Regard. Calculation of EIRP or G/T values  supported by an MFA shall include the effects of scan angle, beamwidth, and frequency, as appropriate. The EIRP calculation shall include polarization mismatch only if transmit polarization realized is different from polarization requested, in which case it shall be assumed the receiver is configured for the requested polarization. G/T calculation shall not include the effects of external noise. The MFA shall provide an EIRP  as close to the requested value (bits 15:0) as possible without exceeding it. If the maximum available EIRP is below the lower limit in bits 31:16, the MFA shall reject the schedule request. Requests with pointing angle and/or other parameters that result in G/T below the value provided in the upper 16 bits (bits 31:16) shall be rejected by the scheduler. Configurations producing G/T greater than the requested value (bits 15:0) may be allowed.  Note that VITA 49.2 defines polariation angles and rotation from the point of view of an observer at the receiver, rather than at the transmitter as in [3]. |  |  | 1 |  |
|  |  | 28 | E | 0 | 0 | .earlyStartTime | Earliest allowd start time for flexible schedule request, offset from time stamp | Fixed per VA Definition | Dynamic within limits set by VA definition | 2 |  |
|  |  | 27 | E | 0 | 0 | .lateStartTime | Latest allowed start time for flexible schedule request, offset from time stamp | Fixed per VA Definition | Dynamic within limits set by VA definition | 2 |  |
|  |  | 26 | E | 0 | 0 | .rejectReason | 32 bit enumeration of reasons that this control was rejected by the scheduler. The first 8 bits indicated the requested parameter that caused a failure. Bits 31:29 are the failed parameter CIF # as a 3-bit unsigned integer, except that bits 31:29 = 111 indicates the failure is not tied to a specific parameter. Bits 28:24 indicate the failed parameter CIF Bit # as a 5-bit unsigned integer, and are all 0 if bits 31:29 = 111. Bits 23:0 form a 24-bit unsigned integer that describes the failure mode. See the Reject Reason Enumeration tab . |  |  | 1 | rejectReason describes the reason a Schedule Request was rejected by the VAS, i.e. was not scheduled. In this case .schX (Ack Packet CAM bit 10) = 0 indicationg schedule failure. Failures that occur after a request was schduled (schX=1) are reported by AckX packets. |
|  |  | 25 | E | 0 | 0 | .maxDataPacketDwell | fractional time format giving period of time represented by data packet - can be used to reduce data delay during long Rx dwells |  |  | 2 |  |
|  |  | 24 | B | 1 | 1 | .addressGroupIndex | Provides a look-up index that points to a collection of MFP address for data and Ack packets associated with this Schedule Reqeust. That is one or more data packet stream(s) with SID matching the Control SID, or  SID's identified by the SID or index in the field (2/30) .citedSID. Plus AckR and AckX packet streams with SID matching the Control SID.  The corresponding MFA addresses are in the same field (CIF 4, Bit 24) of the corresponding AckR packet. |  |  | 1 | AGI points to a table with variable a number of entries. Minimum entry is a default address. Every packet sent to the Skill for which an address has not been specified will be sent to the default address. Other possible values include but are not limited to Data Address Index (DAI), Control Address Index (CAI), and Context Address Index) (XAI). |
|  |  | 23 | E | 0 | 0 | .dataAddressStructure | An array of records listing all the data streams associated with this control packet stream by data stream SID and MFP address. When present it may replace the information in (2/30) .citedSID and always replaces the information in (4/24) dataAddressIndex. The corresponding MFA addresses are contained in the same field location (4/23) of the AckR packet returned in response to this packet. This array provides greater flexibility than using .citedSId and .dataAddressIndex at the cost of variable-length control packets. The array header consists of the 3 mandatory header words (see reference or Change Notes) plus a variable number of records consisting of 1 or 2 words (SID, MFP Address Index) or  (MFP Address Index) as indicated in header word 3. |  |  |  | Data Address Index and Data Address Structure both indicate the MFP data addresses to which received data should be provided. These two fields are mutually exclusive, consequently at most one field may have a non-zero CIF bit |
|  |  | 22 | E | 0 | 0 | .dataAddressTime | If the data address(es) of 4/24 or 4/23 are not immediately applicable (e.g., If the MFA must switche antenna faces during a stream of VITA data packets transporting one long Rx/Tx packet, the MFA scheduler may send a new AckR packet with the new MFA port addresses with some lead time before the change), The .dataAddressTime parameter indicates when the data address information in 4/24 or 4/23 becomes applicable. Offset from time stamp. |  |  |  |  |
|  |  | 21 | B | 1 | 1 | .txDigitalInputPower | Bits 15:0 contain Nominal power level of digital TX signal input to MFA for transmission, dBfs, where "full scale power" shall be defined as the power of a complex digital sinusoid with amplitude equal to full scale. Set to 0 for Rx. Set bits 31:16 to 0. |  |  | 1 | This parameter combined with rfFigureOfMerit (EIRP) may be used by the MFA to calculate required MFA internal gain during  transmission.  The value supplied may be a long-term average (multiple Tx bursts), the measured power of the digital data burst being scheduled, or an  arbitrary value. For example, if short-term TX EIRP is variable, and the Skill implements rapid power control by varying the amplitude of the digital signal it inputs to the MFA,   then  txDigitalInputPower should be set to a value such that maximum expected MFA input digital power results in an RF transmit power value no greater than the specified maxium EIRP. |
|  |  | 20:0 | N | 0 | 0 |  | Reserved for future cif extensions |  |  |  |  |
| Forbiden | .cif7 (Control Indicator Field 7,  Attributes) |  |  |  |  |  |  |  |  |  |  |
|  | N/A | 31 | N | 0 | 0 | .curVal | Current value |  |  |  |  |
|  |  | 30 | N | 0 | 0 | .avgVal | Average value |  |  |  |  |
|  |  | 29 | N | 0 | 0 | .medVal | Median value |  |  |  |  |
|  |  | 28 | N | 0 | 0 | .std | Standard deviation |  |  |  |  |
|  |  | 27 | N | 0 | 0 | .maxVal | Maximum value |  |  |  |  |
|  |  | 26 | N | 0 | 0 | .minVal | Minimum value |  |  |  |  |
|  |  | 25 | N | 0 | 0 | .precision | Precision |  |  |  |  |
|  |  | 24 | N | 0 | 0 | .accuracy | Accuracy |  |  |  |  |
|  |  | 23 | N | 0 | 0 | .velocity | 1st Derivative (velocity) |  |  |  |  |
|  |  | 22 | N | 0 | 0 | .acceleration | 2nd Derivative (acceleration) |  |  |  |  |
|  |  | 21 | N | 0 | 0 | .jerk | 3rd Derivative (jerk) |  |  |  |  |
|  |  | 20 | N | 0 | 0 | .probability | Probability |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .belief | Belief |  |  |  |  |
|  |  | 18:0 | N | 0 | 0 | .reservedBits18t0 | Reserved |  |  |  |  |
| Mandatory | .payloadFields |  |  |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 15:30 |  |  |  | Payload Felds with CIF Bit = 1, in CIF-Bit order |  |  |  |  | May contain additional fields form Extension Set |  |


## ScheduleAckAckRPacket

| Requirement | Word # | Bit # | Bit Used? | Default Value | Range | Designation | Function | Time Determined | Time When Payload Value Determined | Field Size (words) | Notes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Mandatory | .header |  |  |  |  |  |  |  |  |  | Header Bits mirror values in associated Extension Control Packet |
| 1 | 31:28 | B | 0111 | 0111 | .type | Packet Type: 0111 => Extension Command Packet | Fixed | N/A |  |  |  |
|  | 27 | B | 1 | 1 | .cBit | Indicates whether CLASS ID is included in the prologue | Fixed | N/A |  |  |  |
|  | 26 | B | 1 | 1 | .isAck | Indicates THAT THIS IS an acknowledge packet | Fixed | N/A |  |  |  |
|  | 25 | N | 0 | 0 | .reservedBit25 | Reserved | N/A | N/A |  |  |  |
|  | 24 | N | 0 | 0 | .isCancellation | Indicates whether this is cancellation packet | Fixed | N/A |  |  |  |
|  | 23:22 | B | 11 | 11 | .tsi | Indicates: 00 No int seconds time stamp, 01 => UTC, 10 => GPS, 11 => Other | Fixed per VA Definition | N/A |  |  |  |
|  | 21:20 | B | 10 | 10 | .tsf | Indicates: 00 => No frac seconds field, 01 => sample count, 10 => picoseconds, 11 => free running count | Fixed per VA Definition | N/A |  |  |  |
|  | 19:16 | B | 0 | 0:15 | .packetCount | 4-Bit Packet sequence number for this packet type in this streamID | Dynamic | N/A |  |  |  |
|  | 15:0 | B | 15 | 15 | .packetSize | Total number of 32-bit words in the packet including the prologue | Fixed per VA Definition | N/A |  |  |  |
| Mandatory | .streamId (Stream Identifier) |  |  |  |  |  |  |  |  |  |  |
| 2 | 31:0 | B | 1 |  | .sid | See Control and Context SID definitions.  Data SIDs will match the applicable control SIDs |  |  |  |  |  |
| Mandatory | .classId (Class Identifier) |  |  |  |  |  |  |  |  |  |  |
| 3 | 31:27 | E | 0 | 0 | .padBitCount | Number of pad bits (0…31) at the end of the packet to hit a 32-bit word boundary. Not used by Base Set | Fixed per VA Definition | N/A |  |  |  |
|  | 26:24 | N | 0 | 0 | .reservedBits26t24 | Reserved | N/A | N/A |  |  |  |
|  | 23:0 | B | 0xAAAAAA | 0xAAAAAA | .oui | Organizationally Unique Identifier (OUI) | Fixed per VA Definition | N/A |  |  |  |
|  | 4 | 31:24 | B | 0x04 | 4:5 | .infoClassCode_Type | 0 => Unknown; 1 => TxComm, 2 => RxComm, 3 => Sensor;  4 => TxComm base set; 5 => RxComm Base Set; 6 => TxComm extended set 1; 7 => RxComm extended set 1; 8 => TxComm  extended set 2; 9 => RxComm extended set 2; (10-255) => TBD | Fixed per VA Definition | N/A |  |  |
|  |  | 23:16 | B | 0x00 | 0:2^8-1 | .infoClassCode_Version | Version number of information class | Fixed per VA Definition | N/A |  |  |
|  |  | 15:8 | B | 0x0B | 0x0B | .packetClassCode_Type | Defined PacketTypes:  0x00 => undefined, 0x0A => Base Set Control ScheduleRequest, 0x0B => Base Set Schedule Acknowledge (AckR),  0x0C => Base Set Execution Acknowledge (AckX), 0x0D => Base Set Data, 0x0E => Base Set DataContext | Fixed per VA Definition | N/A |  |  |
|  |  | 7:0 | B | 0x05 | 0:2^8-1 | .packetClassCode_Version | Version of Packet Class definition for specified type | Fixed per VA Definition | N/A |  |  |
| Mandatory | .timeStamp (Time Stamp) |  |  |  |  |  | Requested event start time |  |  |  | When a self-scheduling MFA is responding to a Control Packet that requested a flexible schedule time (.flexShedReq=1 in CAM bit 7), and the MFA was able to schedule the requested access, the time stamp shall indicate the scheduled time for execution of the control. |
| 5 | 31:0 | B | 0 | 0:2^32-1 | .tsi | Integer time stamp, UTC seconds since midnight Jan 1, 2019 | Dynamic within per VA limits | N/A |  |  |  |
| 6 | 31:0 | B | 0 | 0:2^64-1 | .tsf | Fractional time stamp most-significant (Upper 32 bits); format indicated by Header.tsf, 10 = picoseceonds (UCI) since last second | Dynamic within per VA limits | N/A |  |  |  |
| 7 | 31:0 | B | 0 |  |  | Fractional time stamp least-significant (Lower 32 bits); format indicated by Header.tsf, 10 = picoseceonds (UCI) since last second | Dynamic within per VA limits | N/A |  |  |  |
| Mandatory | .cam (Control/Ack Mode Field) |  |  |  |  |  |  |  |  |  |  |
| 8 | 31 | E | 0 | 0 | .ce | Matches values in Control Packet being Acknowledged |  |  |  |  |  |
|  | 30 | E | 0 | 0 | .ie | Matches values in Control Packet being Acknowledged |  |  |  |  |  |
|  |  | 29 | E | 0 | 0 | .cr | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 28 | E | 0 | 0 | .ir | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 27 | E | 0 | 0 | .p | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 26 | E | 0 | 0 | .w | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 25 | E | 0 | 0 | .er | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 24:23 | B | 10 | 10 | .actionBits | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 22 | E | 0 | 0 | .nack | Matches values in Control Packet being Acknowledged  - setting bit 22 (Nack) to 1 does not change this Ack Message to a Nack message |  |  |  |  |
|  |  | 21 | N | 0 | 0 | .reservedBit21 | Reserved |  |  |  |  |
|  | 20 | E | 0 | 0 | .ackV | 1 = > Indicates this is a Validation Ack packet, 0 => otherwise. AckV, AckX, AckR, and AckS are mutually exclusive. | Fixed | N/A |  |  |  |
|  | 19 | B | 0 | 0 | .ackX | 1 = > Indicates this is an Execution Ack packet, 0 => otherwise. AckV, AckX, AckR, and AckS are mutually exclusive. | Fixed | N/A |  |  |  |
|  | 18 | N | 0 | 0 | .ackS | 1 => Indicates this is a Query-State Ack packet, 0 => otherwise. AckV, AckX, AckR, and AckS are mutually exclusive. | Fixed | N/A |  |  |  |
|  | 17 | E | 0 | 0 | .ackW | 1 => Indicates warnings were generated, may be used with AckV, AckX, or AckR | Dynamic | N/A |  |  |  |
|  | 16 | B | 0 | 0:1 | .ackEr | 1 => Indicates errors were generated. May be used in AckX or AckR, not applicable in AckV Packets. AckEr=1 in an AckR packet makes it a NackR packet. | Dynamic | N/A |  |  |  |
|  | 15 | B | 1 | 1 | .ackR | 1 => Indicates this is an Information-Response Ack (AckR) packet, 0 => otherwise. AckV, AckX, AckR, and AckS are mutually exclusive. | Fixed | N/A |  |  |  |
|  | 14:12 | E | 0 | 0 | .timingControl | Timing Control: refer to documentation for details, 000 => indicates "it is at the discretion of the controllee when the control fields are executed" | Fixed | N/A |  |  |  |
|  | 11 | E | 0 | 0 | .ackP | Indicates partial response tp selected CIFs | Dynamic | N/A |  |  |  |
|  | 10 | B | 1 | 0:1 | .schX | 0 => one or more fields can NOT be scheduled for execution at time in timestamp, 1 => all fields can be scheduled for execution at time in timestamp.  A self-scheduling MFA may send an AckR packet with .schX = 0 if the access requested by a Control Packet could not be scheduled. If a request was scheduled and an AckR packet was sent with .schX = 1, after which the packet was bumped from the schedule by a higher priority request, a second AckR or an AckV packet with .schX = 0 may be sent. An AckX packet with .schX = 0 shall be sent if the control packet was not executed due to schedule conflicts, e.g., the allowed (range of) execution time(s) has passed. | Dynamic | N/A |  |  |  |
|  | 9:8 | N | 0 | 0 | .ReservedBits9to8 |  |  |  |  |  |  |
|  | 7:4 | B | 1 | 1 | .schReqType | Matches values in Control Packet being Acknowledged |  |  |  |  |  |
|  | 3 | E | 0 | 0 | .reqStatusChange | The status of the Control Packet Schedule Request being acknowledged has changed. For example if a schedule request was previously denied for some reason, e.g. a local pre-emption in the MFA, that reason has gone away. Some configurations for this example are: .reqStatusChange=1, .schX=1 => request status has changed and the request has now been scheduled at the .timeStamp of this message; .reqStatusChange=1, .schX=0, .rejectReason=7 (try request again) => request status has changed but the VAS was unable to schedule the request (possibly because the requested schedule time window is over), send a new request. Other uses of .reqStatusChange can be described in the packet class type description. | Dynamic | N/A |  |  |  |
| 2:0 | N | 0 | 0 | .ReservedBits2to0 | Reserved |  |  |  |  |  |  |
| Mandatory | .messgeId (Unique Message Identifier) |  |  |  |  |  |  |  |  |  |  |
| 9 | 31:0 | B | 0 | 0:2^32-1 |  | Same as Message Id of Control Packet being acknowledged |  |  |  |  |  |
| Forbidden | .controlleeId (Controllee Identifier, format is either 32-bit or 128-bit and is indicated by .cam.ie) |  |  |  | 0 |  |  |  |  |  |  |
| 10 | 31:0 | N | 1 | 0 |  |  |  | Same as contollee ID, if any,  of the Control Packet being acknowledged |  |  |  |
| 10 | 31:0 | N | 0 | 0 |  |  |  | Same as contollee UUID, if any,  of the Control Packet being acknowledged |  |  |  |
| 11 | 31:0 | N | 0 | 0 |  |  |  |  |  |  |  |
| 12 | 31:0 | N | 1 | 0 |  |  |  |  |  |  |  |
| 13 | 31:0 | N | 0 | 0 |  |  |  |  |  |  |  |
| Forbidden | .controllerId (Controller Identifier, format is either 32-bit or 128-bit and is indicated by .cam.ir) |  |  |  |  |  |  |  |  |  |  |
| 14 | 31:0 | N | 0 | 0 |  |  |  | Same as contoller ID, if any,  of the Control Packet being acknowledged |  |  |  |
| 14 | 31:0 | N |  | 0 |  |  |  | Same as contoller UUID, if any, of the Control Packet being acknowledged |  |  |  |
| 15 | 31:0 | N | 0 | 0 |  |  |  |  |  |  |  |
| 16 | 31:0 | N | 0 | 0 |  |  |  |  |  |  |  |
| 17 | 31:0 | N | 0 | 0 |  |  |  |  |  |  |  |
| Mandatory | .cif0 (Control Indicator Field 0, Legacy Fields) |  |  |  |  |  |  |  |  |  | CIF 0 structure, default and range may be the same as in the associated  Extension Control packet, or it may only contain fields needed by the AckR. Fields flagged in this page as present are information being sent from the MFA to the MFP, not error or warning flags as in AckV and AckX, and not sending back values previously set by the MFP in a Control Packet as in AckS. |
|  | 10 | 31 | E | 0 | 0 | .cfci | Context field change indicator: Control packets are only sent when something needs to be changed so this should be set to 1 |  |  | 0 |  |
|  |  | 30 | N | 0 | 0 | .rpi | Reference point identifier |  |  |  |  |
|  |  | 29 | E | 0 | 0 | .bandWidth | 3 dB Bandwidth |  |  | 2 |  |
|  |  | 28 | E | 0 | 0 | .ifRefFreq | IF reference frequency.  This is the digital frequency offset within the superchannel of the transmission burst.  It is referenced to the center of the superchannel.  Hence the ifRefFreq can be positive or negative. |  |  | 2 |  |
|  |  | 27 | E | 0 | 0 | .rfRefFreq | RF reference frequency.  This is the center of the superchannel and will always be a large positive number. |  |  | 2 |  |
|  |  | 26 | E | 0 | 0 | .rfRefFreqOffset | Offset from RF Ref Freq of RF frequency that translates to/from IF Ref Freq |  |  | 2 |  |
|  |  | 25 | E | 0 | 0 | .ifBandOffset | IF band offset |  |  |  |  |
|  |  | 24 | E | 0 | 0 | .refLevel | Reference level relates digital signal amplitude to analog signal power. An analog Reference Point and location for the digital Described Signal must be defined in system documentation. The Reference Level is the AC power of a single analog sine wave at the reference point that produces a unit-scale digital sine wave as the Described Signal. Note that a unit scale sine wave for N-bit two's complement data is defined as one with amplitude ranging from -2^(N-1) to +2^(N-1), which exceeds the available range of an N-bit two's comlement number at its peak value. |  |  |  |  |
|  |  | 23 | E | 0 | 0 | .gain | Gain bits 31:16 are not used in the base set and shall be set to 0. Bits 15:0 should be used in Base Set Rx Schedule Requests to control signal amplitude into the MFA ADC. Gain shall not be used on Tx, as it will conflict with EIRP (figure of merit, CIF 4/29). Gain bits 15:0 shall be set to 0 in Tx Schdule Reqeusts. |  |  | 1 |  |
|  |  | 22 | N | 0 | 0 | .overRangeCount | Over-range count |  |  |  |  |
|  |  | 21 | E | 0 | 0 | .sampleRate | Sample rate in Hz |  |  | 2 |  |
|  |  | 20 | N | 0 | 0 | .tsa | Time stamp adjustment |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .tsCalTime | Time stamp calibration time |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .temp | Temperature |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .deviceId | Device identifier |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .sei | State and Event Indicator. Eight predefined indicator bits with corresponding enable bits, plus 8 user-defined bits. Bits 28 and 16 indicate whether AGC is in use. See [2] Table 9.10.8-1. Not currently in use. |  |  |  |  |
|  |  | 15 | E | 0 | 0 | .dataFormat | Signal data packet payload format.  We should always send the data packet format |  |  | 2 |  |
|  |  | 14 | N | 0 | 0 | .gps | Formatted GPS |  |  |  |  |
|  |  | 13 | N | 0 | 0 | .ins | Formatted INS |  |  |  |  |
|  |  | 12 | N | 0 | 0 | .ecef | ECEF ephemeris |  |  |  |  |
|  |  | 11 | N | 0 | 0 | .relativeEphemeris | Relative ephemeris |  |  |  |  |
|  |  | 10 | N | 0 | 0 | .ephemerisRefId | Ephermeris reference ID |  |  |  |  |
|  |  | 9 | N | 0 | 0 | .gpsAscii | GPS ASCII |  |  |  |  |
|  |  | 8 | N | 0 | 0 | .contextAssocLists | Context association lists |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .cif7enable | Field attributes enable |  |  |  |  |
|  |  | 6:5 | N | 0 | 0 | .reservedBits6t5 | Reserved |  |  |  |  |
|  |  | 4 | B | 1 | 1 | .cif4enable | Extension Fields |  |  |  |  |
|  |  | 3 | E | 0 | 0 | .cif3enable | Temporal, environmental |  |  |  |  |
|  |  | 2 | B | 1 | 1 | .cif2enable | Identifiers (tags) |  |  |  |  |
|  |  | 1 | E | 0 | 0 | .cif1enable | Spatial, Signal spectral, I/O, Ctl |  |  |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |  |  |
| Extension | .cif1 |  |  |  |  |  |  |  |  |  | CIF 1 Is not used by the baseline AckR packet |
|  | N/A | 31 | E | 0 | 0 | .phaseOffset | Phase offset |  |  |  |  |
|  |  | 30 | E | 0 | 0 | .polarization | Polarization: Upper bits 31:16 indicate polarization ellipse tilt angle, lower bits 15:0 indicate ellipse eccentricity. Both are measured in radians. Tilt angle is the angle of the polarization-ellipse major axis  measured counter-clockwise from the array/antenna plane positive x-axis [2,4], with the x-axis defined in system documentation. Ellipticity describes the eccentricity of the polarization ellipse, including direction of rotation where appropriate. Linear polarization is described by ellipticity = π/4. For tilt = 0 linear polarization is horizontal, and for tilt = π/2 linear polarization is vertical, thus horzontal polarization is parallel to the antenna x-axis, and vertical polarization parallel to the antenna y-axis, both as defined in system documentation.  Ellipticity = 0 indicates right-handed circular polarization, and ellipticity = π/2 indicates left-handed circular polaraization, where left- or right-handed rotation shall be defined  from the point of view of an abserver at the receiver looking toward the transmitter [2,4].  Note that the direction in which tilt angle is measured, and the definitions of left- and right-handed rotation are inconsistent with IEEE standards [3]. |  |  | 1 |  |
|  |  | 29 | E | 0 | 0 | .pointing3d | 3-D pointing vector. Indicates pointing beam direction relative to the assigned aperture boresight. 3D pointing has two subfields: Bits 31:16 are elevation, bits 15:0 are azimuth, both in the antenna frame of reference. Define antenna boresight as the z-axis, the x axis is orthogonal to z and "horizontal" in the frame of reference defined by the antenna. The y axis points "up" in the antenna frame and is 90° clockwise from the x axis when looking out along boresight. Elevation is measured up (positive y direction) from the x-z plain to the pointing vector. Azimuth is measured in the x-z plain, between the projection of the pointing vector onto the x-z plain and boresight.  Positive azimuth angles are mesured clockwise from boresight when looking down (from positive y toward the x-z plain). |  |  | 1 |  |
|  |  | 28 | E | 0 | 0 | .pointing3dStruct | 3-D pointing vector structure |  |  |  |  |
|  |  | 27 | N | 0 | 0 | .spatialScanType | Spatial scan type |  |  |  |  |
|  |  | 26 | E | 0 | 0 | .spatialReftype | Spatial reference type |  |  |  |  |
|  |  | 25 | E | 0 | 0 | .beamWidth | Beamwidth: Indicate the desired beamwidth. Schedule Request  Interpretation may be specified in Service Contract or AIF. Possible interpretations are: 1) exact value within limits of accuracy 2) maximum value 3) minimum value. Default exact value  (TBR). Context shall be exact value. |  |  | 1 |  |
|  |  | 24 | N | 0 | 0 | .range | Range (distance) |  |  |  |  |
|  |  | 23:21 | N | 0 | 0 | .reservedBits23t21 | Reserved |  |  |  |  |
|  |  | 20 | N | 0 | 0 | .ber | Eb/No BER |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .threshold | Threshold |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .compressionPoint | Compression point |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .ip2and3 | 2nd and 3rd order intercept points |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .snr | SNR/Noise figure |  |  |  |  |
|  |  | 15 | E | 0 | 0 | .auxFreq | Auxiliary frequency |  |  |  |  |
|  |  | 14 | E | 0 | 0 | .auxGain | Auxiliary gain |  |  |  |  |
|  |  | 13 | E | 0 | 0 | .auxBandwidth | Auxiliary bandwidth |  |  |  |  |
|  |  | 12 | N | 0 | 0 | .reservedBit12 | Reserved |  |  |  |  |
|  |  | 11 | N | 0 | 0 | .cifArray | Array of CIFs |  |  |  |  |
|  |  | 10 | E | 0 | 0 | .spectrum | Spectrum |  |  |  |  |
|  |  | 9 | E | 0 | 0 | .scanStep | Sector/scan step |  |  |  |  |
|  |  | 8 | N | 0 | 0 | .reservedBit8 | Reserved |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .indexList | Index list |  |  |  |  |
|  |  | 6 | N | 0 | 0 | .discreteIo32 | Discrete I/O (32 bit) |  |  |  |  |
|  |  | 5 | N | 0 | 0 | .discreteIo64 | Discrete I/O (64 bit) |  |  |  |  |
|  |  | 4 | N | 0 | 0 | .healthStatus | Health status |  |  |  |  |
|  |  | 3 | N | 0 | 0 | .v49compliance | VITA 49 specification compliance - identifies version of VITA 49 spec implemented, 1 => V49.0, 2 => V49.1, 3=> V49A, 4 => V49.2 |  |  |  |  |
|  |  | 2 | N | 0 | 0 | .version | VITA 49 Version and build code - year, day, sub-version, user defined info. |  |  |  |  |
|  |  | 1 | N | 0 | 0 | .bufferSize | Buffer size |  |  |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |  |  |
| Mandatory | .cif2 |  |  |  |  |  |  |  |  |  | CIF 2 structure, default and range may be the same as in the associated  Extension Control packet, or it may only contain fields needed by the AckR.  Fields flagged in this page as present are information being sent from the MFA to the MFP, not error or warning flags as in AckV and AckX, and not sending back values previously set by the MFP in a Control Packet as in AckS. |
|  | 11 | 31 | N | 0 | 0 | .bind | Bind |  |  |  |  |
|  |  | 30 | B | 1 | 1 | .citedSid | Cited Stream Id - Used to provide data stream ID to Skill. This field may be present to provide a Data Stream SID or index a list of Data Stream SIDs that go with the MFA addresses provided in (4/24) .dataAddressIndex or (4/23) .dataAddressStructure. | Fixed per VA Definition | Dynamic selection among a pre-negotiated set | 1 |  |
|  |  | 29 | N | 0 | 0 | .sibSid | Sibling Stream Id |  |  |  |  |
|  |  | 28 | N | 0 | 0 | .parentSid |  |  |  |  |  |
|  |  | 27 | N | 0 | 0 | .childSid | Children Stream Id |  |  |  |  |
|  |  | 26 | E | 0 | 0 | .citedMsgId | Cited message ID |  |  |  |  |
|  |  | 25 | N | 0 | 0 | .controlleeId | Controllee ID |  |  |  |  |
|  |  | 24 | N | 0 | 0 | .controlleeUuid | Controlee UUID |  |  |  |  |
|  |  | 23 | N | 0 | 0 | .controllerId | Controller ID |  |  |  |  |
|  |  | 22 | N | 0 | 0 | .controllerUuid | Controller UUID |  |  |  |  |
|  |  | 21 | E | 0 | 0 | .infoSource | Information source is a pointer to the Configuration Object or Antenna Information File (AIF) that describes the VA (Virtual Aperture) being controlled by this packet. In order to ensure the Configuration Object index is unique, the most significant 16 bits  (bits 31:16) of this field indicate the MEL, and the least significant 16 bits (bits 15:0) indicate the Config Obj. or AIF index for that MEL. |  |  |  |  |
|  |  | 20 | N | 0 | 0 | .trackId | Track ID |  |  |  |  |
|  |  | 19 | N | 0 | 0 | .countryCode | Country code |  |  |  |  |
|  |  | 18 | N | 0 | 0 | .operator | Operator |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .platformClass | Platform class |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .platformInst | Platform instance |  |  |  |  |
|  |  | 15 | N | 0 | 0 | .platformDisp | Platform display |  |  |  |  |
|  |  | 14 | N | 0 | 0 | .emsDeviceClass | EMS device class |  |  |  |  |
|  |  | 13 | N | 0 | 0 | .emsDeviceType | EMS device type |  |  |  |  |
|  |  | 12 | N | 0 | 0 | .emsDeviceInst | EMS device instance |  |  |  |  |
|  |  | 11 | N | 0 | 0 | .modClass | Modulation class |  |  |  |  |
|  |  | 10 | N | 0 | 0 | .modType | Modulation type |  |  |  |  |
|  |  | 9 | N | 0 | 0 | .functionId | Function ID |  |  |  |  |
|  |  | 8 | E | 0 | 0 | .modeID | Mode ID: User defined, used by communication capability  to control local functions in MFA, e.g., EMCON |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .eventId | Event ID:  This field is used by the Multi-Function Capability  as in the VITA 49.2 specification and is a generic16 bit field. |  |  |  |  |
|  |  | 6 | E | 0 | 0 | .funcPriorityId | Function priority ID for resolving conflicting requests to use MFA resources. Unsigned 32-bit integer, larger values indicate  higher priority. |  |  |  |  |
|  |  | 5 | E | 0 | 0 | .commPriorityId | Communication priority ID for determining access to internal data network when network becomes overloaded. Unsigned 32-bit integer. Bigger is higher priority. |  |  |  |  |
|  |  | 4 | N | 0 | 0 | .rfFootprint | RF footprint |  |  |  |  |
|  |  | 3 | N | 0 | 0 | .rfFootprintRange | RF footprint range |  |  |  |  |
|  |  | 2:0 | N | 0 | 0 | .reservedBits2t0 | Reserved |  |  |  |  |
| Extension | .cif3 |  |  |  |  |  |  |  |  |  | CIF 3 is not used in the Baseline AckR packet |
|  | N/A | 31 | N | 0 | 0 | .tsDetails | Time stamp details |  |  |  |  |
|  |  | 30 | N | 0 | 0 | .tsSkew | Time stamp skew |  |  |  |  |
|  |  | 29 | N | 0 | 0 | .reservedBits29t28 | Reserved |  |  |  |  |
|  |  | 27 | N | 0 | 0 | .riseTime | Rise time |  |  |  |  |
|  |  | 26 | N | 0 | 0 | .fallTime | Fall time |  |  |  |  |
|  |  | 25 | N | 0 | 0 | .offsetTime | Offset time |  |  |  |  |
|  |  | 24 | N | 0 | 0 | .pulseWidth | Pulse width |  |  |  |  |
|  |  | 23 | N | 0 | 0 | .period | Period |  |  |  |  |
|  |  | 22 | N | 0 | 0 | .duration | Duration |  |  |  |  |
|  |  | 21 | E | 0 | '0:1 | .dwell | Dwell duration in femtoseconds, where Dwell is the duration of a requested transmitter or receiver event, i.e. the transmitter or receiver has exclusive use of an assigned aperture. If Schedule Request type schReqType=1, a dwell shall begin at the Schedule Request TimeStamp and last for Dwell femtoseconds. For receive events all data samples received during a dwell will be sent to the requesting skill. For transmit events the aperture may transmit one or more data bursts during a dwell, with burst durations defined by the data packet time stamp and size, provided all bursts are entirely contained within the dwell. The dwell value ranges from 0 to ~9223 s ( ~154 minutes). |  |  | 2 |  |
|  |  | 20 | E | 0 | '0:1 | .jitter | Jitter |  |  |  |  |
|  |  | 19:18 | N | 0 | 0 | .reservedBits19t18 | Reserved |  |  |  |  |
|  |  | 17 | N | 0 | 0 | .age | Age |  |  |  |  |
|  |  | 16 | N | 0 | 0 | .shelfLife | Shelf life |  |  |  |  |
|  |  | 15:8 | N | 0 | 0 | .reservedBits15t8 | Reserved |  |  |  |  |
|  |  | 7 | N | 0 | 0 | .airTemp | Air temperature |  |  |  |  |
|  |  | 6 | N | 0 | 0 | .seaGroundTemp | Sea/ground temperature |  |  |  |  |
|  |  | 5 | N | 0 | 0 | .humidity | Humidity |  |  |  |  |
|  |  | 4 | N | 0 | 0 | .barPressure | Barometric pressure |  |  |  |  |
|  |  | 3 | N | 0 | 0 | .seaState | Sea and swell state |  |  |  |  |
|  |  | 2 | N | 0 | 0 | .tropState | Tropospheric state |  |  |  |  |
|  |  | 1 | N | 0 | 0 | .netId | Network ID |  |  |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | reserved |  |  |  |  |
| Mandatory | .cif4 |  |  |  |  |  |  |  |  |  | CIF 4 structure, default and range may be the same as in the associated  Extension Control packet, or it may only contain fields needed by the AckR.  Fields flagged in this page as present are information being sent from the MFA to the MFP, not error or warning flags as in AckV and AckX, and not sending back values previously set by the MFP in a Control Packet as in AckS. |
|  | 12 | 31 | E | 0 | 0 | .shortTermKey | This is the TRANSEC short term key for the burst |  |  |  |  |
|  |  | 30 | N | 0 | 0 |  | Reserved for future cif extensions |  |  |  |  |
|  |  | 29 | E | 0 | 0 | .rfFigureOfMerit | Bits 31:15 unused, set to 0. Bits 15:0 contain Input G/T (dB/K) to be used for Rx, or Target EIRP (dBm) to be used for Tx.  See Schedule Request for description of rfFigureOfMerit there. |  |  |  |  |
|  |  | 28 | E | 0 | 0 | .earlyStartTime | Earliest allowd start time for flexible schedule request, offset from time stamp |  |  | 2 |  |
|  |  | 27 | E | 0 | 0 | .lateStartTime | Latest allowed start time for flexible schedule request, offset from time stamp |  |  | 2 |  |
|  |  | 26 | B | 1 | 1 | .rejectReason | 32 bit enumeration of reasons that this control was rejected by the scheduler. The first 8 bits indicated the requested parameter that caused a failure. Bits 31:29 are the failed parameter CIF # as a 3-bit unsigned integer, except that bits 31:29 = 111 indicates the failure is not tied to a specific parameter. Bits 28:24 indicate the failed parameter CIF Bit # as a 5-bit unsigned integer, and are all 0 if bits 31:29 = 111.  Bits 23:0 form a 24-bit unsigned integer that describes the failure mode. See the Reject Reason Enumeration tab . | Dynamic | Dynamic selection among standard set | 1 | rejectReason describes the reason a Schedule Request was rejected by the VAS, i.e. was not scheduled. In this case .schX (Ack Packet CAM bit 10) = 0 indicates schedule failure and Reject Reason explains why. Failures that occur after a request was schduled (schX=1) are reported by AckX packets. <br>  <br>  Base-set v1.3.2 redifines enum in Bits 23:0 previously defined by AMS GRA:   <br> The reject reason definition includes a new set of enumurations, but includes the previous AMS GRA extend values:  <br> Reasource does not exist = redefined as => 3 <br> Resource is Not Working = redefined as => 4 <br> Requested param outside supported range => 16 <br> Insufficient lead time => 8 <br> Resourec Conflict => 6 |
|  |  | 25 | E | 0 | 0 | .maxDataPacketDwell | fractional time format given period of time represented by data packet | Fixed | N/A | 2 |  |
|  |  | 24 | B | 1 | 1 | .addressGroupIndex | Provides a look-up index that points to a collection of MFA address for packets associated with the Schedule Reqeust being acknowledged. That is one or more data packet stream(s) with SID matching the Control SID, or  SID's identified by the SID or index in the field (2/30) .citedSID.  The corresponding MFP addresses for data and Acks are in the same field (CIF 4, Bit 24) of the corresponding Schedule Request packet. |  |  | 1 | AGI points to a table with variable number of entries. Minimum entry is a default address. Every packet sent to the MFA for which an address has not been specified will be sent to the default address. Other possible values are Data Address Index (DAI), and Control Address Index (CAI). |
|  |  | 23 | E | 0 | 0 | .dataAddressStructure | An array of records listing all the data streams associated with the Control Packet this AckR packet is responding to, by data stream SID and MFA address. When present it may replace the information in (2/30) .citedSID and always replaces the information in (4/24) dataAddressIndex. The corresponding MFP addresses are contained in the same field location (4/25) of the Control Packet this packet is responding to. This array provides greater flexibility than using .citedSId and .dataAddressIndex at the cost of variable-length Control and AckR packets. The array header consists of the 3 mandatory header words (see reference or Change Notes) plus a variable number of records consisting of 2 or 1 words (SID, MFP Address Index) or (MFP Address Index), as indicated in header word 3. |  |  | Var. | Data Address Index and Data Address Structure both indicate the MFP data addresses to which received data should be provided. These two fields are mutually exclusive, consequently at most one field may have a non-zero CIF bit |
|  |  | 22 | E | 0 | 0 | .dataAddressTime | If the data address(es) of 4/24 or 4/23 are not immediately applicable (e.g., If the MFA must switche antenna faces during a stream of VITA data packets transporting one long Rx/Tx packet, the MFA scheduler may send a new AckR packet with the new MFA port addresses with some lead time before the change), The .dataAddressTime parameter indicates when the data address information in 4/24 or 4/23 becomes applicable. Offset from time stamp. |  |  | 2 |  |
|  |  | 21 | E | 0 | 0 | .txDigitalInputPower | Bits 15:0 contain Nominal power level of digital TX signal input to MFA for transmission, dBfs, where "full scale power" shall be defined as the power of a complex digital sinusoid with amplitude equal to full scale. Set to 0 for Rx. Set bits 31:16 to 0. |  |  |  |  |
|  |  | 20:0 | N | 0 | 0 |  | Reservd for future extensions |  |  |  |  |
| Forbidden | .cif7 |  |  |  |  |  |  |  |  |  |  |
|  | N/A | 31:0 | N | 0 | 0 |  |  |  |  |  |  |
| Mandatory | .payloadFields |  |  |  |  |  |  |  |  |  |  |
|  | 13:15 |  |  |  |  |  | Information fields as indicated by flags in Context Indicator Fields |  |  | May contain additional fields from Extension Set |  |


## ExecutionAckAckXPacket

| Requirement | Word # | Bit # | Bit Used? | Default Value | Range | Designation | Function | Time Determined | Time When Payload Value Determined | Field Size (words) | Notes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Mandatory | .header |  |  |  |  |  |  |  |  |  | These fields must mirror the corresponding control packet |
|  | 1 | 31:28 | B | 0111 | 0111 | .type | Packet Type: 0111 => Extension Command Packet | Fixed | N/A |  |  |
|  |  | 27 | B | 1 | 1 | .cBit | Indicates whether CLASS ID is included in the prologue | Fixed | N/A |  |  |
|  |  | 26 | B | 1 | 1 | .isAck | Indicates THAT THIS IS an acknowledge packet | Fixed | N/A |  |  |
|  |  | 25 | N | 0 | 0 | .reservedBit25 | Reserved | N/A | N/A |  |  |
|  |  | 24 | B | 0 | 0 | .isCancellation | Indicates whether this is cancellation packet | Fixed | N/A |  |  |
|  |  | 23:22 | B | 11 | 11 | .tsi | Indicates: 00 No int seconds time stamp, 01 => UTC, 10 => GPS, 11 => Other | Fixed per VA Definition | N/A |  |  |
|  |  | 21:20 | B | 10 | 10 | .tsf | Indicates: 00 => No frac seconds field, 01 => sample count, 10 => picoseconds, 11 => free running count | Fixed per VA Definition | N/A |  |  |
|  |  | 19:16 | B | 0 | 0:15 | .packetCount | 4-Bit Packet sequence number for this packet type in this streamID | Dynamic | N/A |  |  |
|  |  | 15:0 | B | Variable | 0:2^16-1 | .packetSize | Total number of 32-bit words in the packet including the prologue | Fixed per VA Definition | N/A |  |  |
| Mandatory | .streamId (Stream Identifier) |  |  |  |  |  |  |  |  |  |  |
|  | 2 | 31:0 | B | 0 |  | .sid | See Control and Context SID definitions.  Data SIDs will match the applicable control SIDs | VA Initialization | N/A |  | See Control Tab |
| Mandatory | .classId (Class Identifier) |  |  |  |  |  |  |  |  |  | Packet Class Identifier bits should match Extension Control Packet Class ID bits |
|  | 3 | 31:27 | E | 0 | 0 | .padBitCount | Number of pad bits (0…31) at the end of the packet to hit a 32-bit word boundary. Not used by Base Set. | Fixed per VA Definition | N/A |  |  |
|  |  | 26:24 | N | 0 | 0 | .reservedBits26t24 | Reserved | N/A | N/A |  |  |
|  |  | 23:0 | B | 0xAAAAAA | 0xAAAAAA | .oui | Organization Number. Organizationally Unique Identifier (OUI),  "A 24-bit number that uniquely identifies a vendor, manufacturer, or other organization globally or worldwide" | Fixed per VA Definition | N/A |  |  |
| 4 | 31:24 | B | 0x04 | 4:5 | .infoClassCode_Type | 0 => Unknown; 1 => TxComm, 2 => RxComm, 3 => Sensor;  4 => TxComm base set; 5 => RxComm Base Set; 6 => TxComm extended set 1; 7 => RxComm extended set 1; 8 => TxComm  extended set 2; 9 => RxComm extended set 2; (10-255) => TBD | Fixed per VA Definition | N/A |  |  |  |
|  | 23:16 | B | 0x00 | 0:2^8-1 | .infoClassCode_Version | Version number of information class | Fixed per VA Definition | N/A |  |  |  |
|  |  | 15:8 | B | 0x0C | 0x0C | .packetClassCode_Type | Defined PacketTypes:  0x00 => undefined, 0x0A => Base Set Control ScheduleRequest, 0x0B => Base Set Schedule Acknowledge (AckR),  0x0C => Base Set Execution Acknowledge (AckX), 0x0D => Base Set Data, 0x0E => Base Set DataContext | Fixed per VA Definition | N/A |  |  |
|  | 7:0 | B | 0x05 | 0:2^8-1 | .packetClassCode_Version | Version of Packet Class definition for specified type | Fixed per VA Definition | N/A |  |  |  |
| Mandatory | .timeStamp (Time Stamp) |  |  |  |  |  | When an AckX packets is acknowledging execution of a packet, or failure of a packet that began to execute but did not finish, the time stamp shall be the time exection began. When an AckX packet is acknowledging failure of a packet that did not begin to execute, but whose execution time has passed, the time stamp shall be the scheduled execution time. |  |  |  |  |
|  | 5 | 31:0 | B | 0 | 0:2^32-1 | .tsi | Integer time stamp, UTC seconds since midnight, Jan. 1, 2019 | Dynamic within per VA limits | N/A |  |  |
|  | 6 | 31:0 | B | 0 | 0:2^64-1 | .tsf | Fractional time stamp most-significant (Upper 32 bits); format indicated by Header.tsf, picoseconds since last seconds update | Dynamic within per VA limits | N/A |  |  |
|  | 7 | 31:0 | B | 0 |  |  | Fractional time stamp least-significant (Lower 32 bits); format indicated by Header.tsf, picoseconds since last seconds update | Dynamic within per VA limits | N/A |  |  |
| Mandatory | .cam (Control/Ack Mode Field) |  |  |  |  |  |  |  |  |  |  |
|  | 8 | 31 | E | 0 | 0 | .ce | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 30 | E | 0 | 0 | .ie | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 29 | E | 0 | 0 | .cr | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 28 | E | 0 | 0 | .ir | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 27 | E | 0 | 0 | .p | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 26 | E | 0 | 0 | .w | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 25 | E | 0 | 0 | .er | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 24:23 | B | 10 | 10 | .actionBits | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 22 | E | 0 | 0 | .nack | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 21 | N | 0 | 0 | .reservedBit21 | Matches value in Control Packet being Acknowledged |  |  |  |  |
|  |  | 20 | B | 0 | 0 | .ackV | 1 = > Indicates this is a Validation Ack packet, 0 => otherwise. AckV, AckX, and AckS are mutually exclusive. | Fixed | N/A |  |  |
|  |  | 19 | B | 1 | 1 | .ackX | 1 = > Indicates this is an Execution Ack packet, 0 => otherwise. AckV, AckX, and AckS are mutually exclusive. | Fixed | N/A |  |  |
|  |  | 18 | N | 0 | 0 | .ackS | 1 => Indicates this is a Query-State Ack packet, 0 => otherwise. AckV, AckX, and AckS are mutually exclusive. | Fixed | N/A |  |  |
|  |  | 17 | E | 0 | 0 | .ackW | Indicates whether warnings were generated | Dynamic | N/A |  |  |
|  |  | 16 | B | 0 | 0:1 | .ackEr | Indicates whether errors were generated | Dynamic | N/A |  | In AckX packets that support the Baseline Error Reporting format this bit indicates the presence of non-zero bits in EIFs. In the Baseline Error Reporting Format EIFs are always present independent of the value of ackEr. |
|  |  | 15 | B | 0 | 0 | .ackR | 1 => Indicates this is an Information-Response Ack (AckR) packet, 0 => otherwise | Fixed | N/A |  |  |
|  | 14:12 | E | 0 | 0 | .timingControl | 000 => Executed the controls fields with no regard to timestamp constraints <br> 001 => Executed within the device timing precision window <br> 010 => Executed within device timing precision  window or within late window <br> 011 => Executed within device timing precision window or withing early timing  window <br> 100 => Executed within application timing execution window <br> 101 => reserved <br> 110 => reserved <br> 111 => Did not execute some controls | TBD | N/A |  |  |  |
|  |  | 11 | E | 0 | 0 | .ackP | Indicates validation Partially completed (This Class is not using this bit) | Dynamic | N/A |  |  |
|  |  | 10 | B | 1 | 0:1 | .schX | 0 => one or more fields can NOT be scheduled for execution at time in timestamp, 1 => all fields can be scheduled for execution at time in timestamp.  A self-scheduling MFA may send an AckR packet with .schX = 0 if the access requested by a Control Packet could not be scheduled. If a request was scheduled and an AckR packet was sent with .schX = 1, after which the packet was bumped from the schedule by a higher priority request, a second AckR or an AckV packet with .schX = 0 may be sent. An AckX packet with .schX = 0 shall be sent if the control packet was not executed due to schedule conflicts, e.g., the allowed (range of) execution time(s) has passed. | Dynamic | N/A |  | AMS GRA extention allows for AckR or AckV packet response to schedule conflicts |
|  |  | 9:8 | N | 0 | 0 | .ReservedBits9to8 | Reserved |  |  |  |  |
|  |  | 7:4 | E | 0 | 0:15 | .schReqType | Matches values in Control Packet being Acknowledged |  |  |  |  |
|  |  | 3 | E | 0 | 0 | .reqStatusChange | This doesn't really make sense in an AckV or AckX packet. Set to 0. | Fixed | N/A |  |  |
|  |  | 2:0 | N | 0 | 0 | .ReservedBits2t0 | Reserved |  |  |  |  |
| Mandatory | .messgeId (Unique Message Identifier) |  |  |  |  |  |  |  |  |  |  |
|  | 9 | 31:0 | B | 0 | see note |  |  |  |  |  | Same as Message Id of Control Packet being acknowledged |
| Forbidden | .controlleeId (Controllee Identifier, format is either 32-bit or 128-bit and is indicated by .cam.ie) |  |  |  |  |  |  |  |  |  |  |
|  |  | 10 | 31:0 | N | 0 | 0 |  |  |  |  |  |
|  |  | 10 | 127:96 | N | 0 | 0 | 0:2^128-1 |  |  |  |  |
|  |  | 11 | 95:64 | N | 0 | 0 |  |  |  |  |  |
|  |  | 12 | 63:32 | N | 0 | 0 |  |  |  |  |  |
|  |  | 13 | 31:0 | N | 0 | 0 |  |  |  |  |  |
| Forbidden | .controllerId (Controller Identifier, format is either 32-bit or 128-bit and is indicated by .cam.ir) |  |  |  |  |  |  |  |  |  |  |
|  |  | 14 | 31:0 | N | 0 | 0 |  |  |  |  |  |
|  |  | 14 | 127:96 | N | 0 | 0 | 0:2^128-1 |  |  |  |  |
|  |  | 15 | 95:64 | N | 0 | 0 |  |  |  |  |  |
|  |  | 16 | 63:32 | N | 0 | 0 |  |  |  |  |  |
|  |  | 17 | 31:0 | N | 0 | 0 |  |  |  |  |  |
| Forbidden | .wif0 (Warning Indicator Field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | The Base Set does not use WIFs.  WIFs shall be present if .ackW = 1 above, and .reqW = 1 in the corresponding Control Packet. WIF 0 structure is the same as in the associated Extension Control packet CIF 0 Structure. A WIF bit shall be set to 1 only when there is a warning for the associated field.  Associated field warnings all follow the 32-bit warning/error format below. |
|  | N/A | 31:0 | E | 0 | 0:1 | .<various> | Warning fields follow the 32-bit warning/error format below. |  |  |  |  |
| Forbidden | .wif1 (Warning Indicator Field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | The Base Set does not use WIFs.  WIFs shall be present if .ackW = 1 above, and .reqW = 1 in the corresponding Control Packet. WIF 1 structure is the same as in the associated Extension Control packet CIF 1 Structure. A WIF bit shall be set to 1 only when there is a warning for the associated field.  Associated field warnings all follow the 32-bit warning/error format below. |
|  | N/A | 31:0 | E | 0 | 0:1 | .<various> | Warning fields follow the 32-bit warning/error format below. |  |  |  |  |
| Forbidden | .wif2 (Warning Indicator Field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | The Base Set does not use WIFs.  WIFs shall be present if .ackW = 1 above, and .reqW = 1 in the corresponding Control Packet. WIF 2 structure is the same as in the associated Extension Control packet CIF 2 Structure. A WIF bit shall be set to 1 only when there is a warning for the associated field.  Associated field warnings all follow the 32-bit warning/error format below. |
|  | N/A | 31:0 | E | 0 | 0:1 | .<various> | Warning fields follow the 32-bit warning/error format below. |  |  |  |  |
| Forbidden | .wif3 (Warning Indicator Field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | The Base Set does not use WIFs.  WIFs shall be present if .ackW = 1 above, and .reqW = 1 in the corresponding Control Packet. WIF 3 structure is the same as in the associated Extension Control packet CIF 3 Structure. A WIF bit shall be set to 1 only when there is a warning for the associated field.  Associated field warnings all follow the 32-bit warning/error format below. |
|  | N/A | 31:0 | E | 0 | '0:1 | .<various> | Warning fields follow the 32-bit warning/error format below. |  |  |  |  |
| Optional | .wif4 (Warning Indicator Field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | The Base Set does not use WIFs.  WIFs shall be present if .ackW = 1 above, and .reqW = 1 in the corresponding Control Packet. WIF 4 structure is the same as in the associated Extension Control packet CIF 4 Structure. A WIF bit shall be set to 1 only when there is a warning for the associated field.  Associated field warnings all follow the 32-bit warning/error format below. |
|  | N/A | 31:0 | E | 0 | '0:1 | .<various> | Warning fields follow the 32-bit warning/error format below. |  |  |  |  |
| Forbidden | .wif7 (Warning Indicator Field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | The Base Set does not use WIFs.  WIFs shall be present if .ackW = 1 above, and .reqW = 1 in the corresponding Control Packet. WIF 7 structure is the same as in the associated Extension Control packet CIF 7 Structure. A WIF bit shall be set to 1 only when there is a warning for the associated field.  Associated field warnings all follow the 32-bit warning/error format below. |
|  | N/A | 31:0 | E | 0 | 0:1 | .<various> | Warning fields follow the 32-bit warning/error format below. |  |  |  |  |
| Optional | .eif0 (Error indicator field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | EIF0 shall  be present in AckX packets when an error condition occurs. The error may be associated with any field, or may not be assoicated with a specific field. When there is no error reported, EIF 0 it is not present. EIF 0 structure is the same as in the associated Extension Control (Schedule Request) packet CIF 0 Structure. An EIF bit shall be set to 1 when there is an error message for an associated field.  Associated-field error messages all follow the 32-bit warning/error format below. |
|  | 10 | 31 | B | 0 | 0:1 | .cfci | An Error has occurred with no correspoinding Payload Field |  |  |  | 1 => an Error Payload Field is included below describing an error  that does not correspond to any of the Command Payload Fields supported |
|  |  | 29 | B | 0 | 0:1 | .bandWidth | 3 dB Bandwidth |  |  |  |  |
|  |  | 27 | B | 0 | 0:1 | .rfRefFreq | RF reference frequency.  This is usually the center of the analog superchannel and will always be a large positive number. If rfRefFreqOffset=0, rfRefFreq translatetes to ifRefFreq during frequency converslin. |  |  |  |  |
|  |  | 23 | B | 0 | 0:1 | .gain | Gain bits 31:16 are not used in the base set and shall be set to 0. Bits 15:0 should be used in Base Set Rx Schedule Requests to control signal amplitude into the MFA ADC. Gain shall not be used on Tx, as it will conflict with EIRP (figure of merit, CIF 4/29). Gain bits 15:0 shall be set to 0 in Tx Schdule Reqeusts. |  |  |  |  |
|  |  | 21 | B | 0 | 0:1 | .sampleRate | Sample rate in Hz |  |  |  |  |
|  |  | 15 | B | 0 | 0:1 | .dataFormat | Signal data packet payload format.  We should always send the data packet format |  |  |  |  |
|  |  | 4 | B | 0 | 0:1 | .eif4enble | Indicates presence of EIF 4 in packet |  |  |  | EIF 4 is  present when a CIF 4 Parameter causes an error |
|  |  | 3 | B | 0 | 0:1 | .eif3enble | Indicates presence of EIF 3 in packet |  |  |  | EIF 3 is  present when a CIF3 Parameter causes an error |
|  |  | 2 | B | 0 | 0:1 | .eif2enble | Indicates presence of EIF 2 in packet |  |  |  | EIF 2 is  present when a CIF 2 Parameter causes an error |
|  |  | 1 | B | 0 | 0:1 | .eif1enble | Indicates presence of EIF 1 in packet |  |  |  | EIF 1 is  present when a CIF 1 Parameter causes an error |
| Optional | .eif1 (Error indicator field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | EIF1 shall  be present in AckX packets when a CIF 1 field causes an error. EIF 1 structure is the same as in the associated Extension Control (Schedule Request) packet CIF 1 Structure. An EIF bit shall be set to 1 when there is an error message for an associated field. Associated-field error messages all follow the 32-bit warning/error format below. |
|  | 11 | 30 | B | 0 | 0:1 | .polarization | Polarization: Upper bits 31:16 indicate polarization ellipse tilt angle, lower bits 15:0 indicate ellipse eccentricity. Both are measured in radians. Tilt angle is the angle of the polarization-ellipse major axis  measured counter-clockwise from the array/antenna plane positive x-axis [2,4], with the x-axis defined in system documentation. Ellipticity describes the eccentricity of the polarization ellipse, including direction of rotation where appropriate. Linear polarization is described by ellipticity = π/4. For tilt = 0 linear polarization is horizontal, and for tilt = π/2 linear polarization is vertical, thus horzontal polarization is parallel to the antenna x-axis, and vertical polarization parallel to the antenna y-axis, both as defined in system documentation.  Ellipticity = 0 indicates right-handed circular polarization, and ellipticity = π/2 indicates left-handed circular polaraization, where left- or right-handed rotation shall be defined  from the point of view of an abserver at the receiver looking toward the transmitter [2,4].  Note that the direction in which tilt angle is measured, and the definitions of left- and right-handed rotation are inconsistent with IEEE standards [3]. |  |  |  |  |
|  |  | 29 | B | 0 | 0:1 | .pointing3d | 3-D pointing vector. Indicates pointing beam direction relative to the assigned aperture boresight. 3D pointing has two subfields: Bits 31:16 are elevation, bits 15:0 are azimuth, both in the antenna frame of reference. Define antenna boresight as the z-axis, the x axis is orthogonal to z and "horizontal" in the frame of reference defined by the antenna. The y axis points "up" in the antenna frame and is 90° clockwise from the x axis when looking out along boresight. Elevation is measured up (positive y direction) from the x-z plain to the pointing vector. Azimuth is measured in the x-z plain, between the projection of the pointing vector onto the x-z plain and boresight.  Positive azimuth angles are mesured clockwise from boresight when looking down (from positive y toward the x-z plain). |  |  |  |  |
|  |  | 25 | B | 0 | 0:1 | .beamWidth | Beamwidth: Indicate the desired beamwidth |  |  |  |  |
| Optional | .eif2 (Error indicator field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | EIF2 shall  be present in AckX packets when a CIF 2 field causes an error. EIF 2 structure is the same as in the associated Extension Control (Schedule Request) packet CIF 2 Structure. An EIF bit shall be set to 1 when there is an error message for an associated field. Associated-field error messages all follow the 32-bit warning/error format below. |
|  | 12 | 6 | B | 0 | 0:1 | .funcPriorityId | Function priority ID for resolving conflicting requests to use MFA resources. Unsigned 32-bit integer, bigger is higher priority |  |  |  |  |
| Optional | .eif3 (Error indicator field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | EIF3 shall  be present in AckX packets when a CIF 3 field causes an error. EIF 3 structure is the same as in the associated Extension Control (Schedule Request) packet CIF 3 Structure. An EIF bit shall be set to 1 when there is an error message for an associated field. Associated-field error messages all follow the 32-bit warning/error format below. |
|  | 13 | 21 | B | 0 | 0:1 | .dwell | Dwell duration in femtoseconds, where Dwell is the duration of a requested transmitter or receiver event, i.e. the transmitter or receiver has exclusive use of an assigned aperture. If Schedule Request type schReqType=1, a dwell shall begin at the Schedule Request TimeStamp and last for Dwell femtoseconds. For receive events all data samples received during a dwell will be sent to the requesting skill. For transmit events the aperture may transmit one or more data bursts during a dwell, with burst durations defined by the data packet time stamp and size, provided all bursts are entirely contained within the dwell. The dwell value ranges from 0 to ~9223 s ( ~154 minutes). |  |  |  |  |
| OPtional | .eif4 (Error indicator field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | EIF4 shall  be present in AckX packets when a CIF 4 field causes an error. EIF 4 structure is the same as in the associated Extension Control (Schedule Request) packet CIF 4 Structure. An EIF bit shall be set to 1 when there is an error message for an associated field. Associated-field error messages all follow the 32-bit warning/error format below. |
|  | 14 | 29 | B | 0 | 0:1 | .rfFigureOfMerit | Requested input G/T (dB/K) range for Rx, requested EIRP (dBm) range on Tx.  The MFA shall, to the best of its ability, meet the EIRP or G/T request in the lower 16 bits of this word (bits 15:0) at any pointing angle inside the documented aperture Field of Regard. Calculation of EIRP or G/T values  supported by an MFA shall include the effects of scan angle, beamwidth, and frequency, as appropriate. The EIRP calculation shall include polarization mismatch only if transmit polarization realized is different from polarization requested, in which case it shall be assumed the receiver is configured for the requested polarization. G/T calculation shall not include the effects of external noise. The MFA shall provide an EIRP  as close to the requested value (bits 15:0) as possible without exceeding it. If the maximum available EIRP is below the lower limit in bits 31:16, the MFA shall reject the schedule request. Requests with pointing angle and/or other parameters that result in G/T below the value provided in the upper 16 bits (bits 31:16) shall be rejected by the scheduler. Configurations producing G/T greater than the requested value (bits 15:0) may be allowed.  Note that VITA 49.2 defines polariation angles and rotation from the point of view of an observer at the receiver, rather than at the transmitter as in [3]. |  |  |  |  |
|  |  | 24 | B | 0 | 0:1 | .addressGroupIndex | Provides a look-up index that points to a collection of MFP address for data and Ack packets associated with this Schedule Reqeust. That is one or more data packet stream(s) with SID matching the Control SID, or  SID's identified by the SID or index in the field (2/30) .citedSID. Plus AckR and AckX packet streams with SID matching the Control SID.  The corresponding MFA addresses are in the same field (CIF 4, Bit 24) of the corresponding AckR packet. |  |  |  |  |
|  |  | 21 | B | 1 | 0:1 | .txDigitalInputPower | Bits 15:0 contain Nominal power level of digital TX signal input to MFA for transmission, dBfs, where "full scale power" shall be defined as the power of a complex digital sinusoid with amplitude equal to full scale. Set to 0 for Rx. Set bits 31:16 to 0. |  |  |  |  |
| Forbidden | .eif7 (Error indicator field has same structure as Control Packet's Control Indicator Fields) |  |  |  |  |  |  |  |  |  | EIF7 is not supported in the Baseline AckX packet |
|  | N/A | 31:0 | A | 0 | 0:1 | .<various> | Error fields follow the 32-bit warning/error format below. |  |  |  |  |
| Forbidden | .wifPayloadFields  (The following is an example of a warning field whose presence is indicated by the WIFs) |  |  |  |  |  |  |  |  |  | Warning Payload Fields are not supported in the Base Set |
|  | N/A | 31 |  | 0 |  | .notExecuted | Field not executed due to warning or error |  |  |  |  |
|  |  | 30 |  | 0 |  | .deviceFailure | Field not executed properly  due to a device failure |  |  |  |  |
|  |  | 29 |  | 0 |  | .erroneousField | Device does support the field |  |  |  |  |
|  |  | 28 |  | 0 |  | .outOfRange | Supplied field value is beyond the capability or operational range of this device |  |  |  |  |
|  |  | 27 |  | 0 |  | .unsupportedPrecision | Supplied field value specifies a level of precision beyond the capability of this device |  |  |  |  |
|  |  | 26 |  | 0 |  | .invalidValue | Field had an invalid setting beyond those specified above |  |  |  |  |
|  |  | 25 |  | 0 | 6.9444444444444447E-4 | .badTimestamp | Controllee was unable to meet the timestamp requirement specified by the [T2,T1,T0] bits for the specified field. |  |  |  |  |
|  |  | 24 |  | 0 | 0:1 | .hazardousPowerLevels | Supplied field will cause transmission of hazardous power levels |  |  |  |  |
|  |  | 23 |  | 0 | 0:1 | .distortion | Supplied field will cause components to be over driven eading to distortion |  |  |  |  |
|  |  | 22 |  | 0 | 0:1 | .inBandPowerCompliance | Supplied field will place the in-band power levels out of compliance |  |  |  |  |
|  |  | 21 |  | 0 |  | .outoFBandPowerCompliance | supplied field will place the out-of-band power levels out of compliance |  |  |  |  |
|  |  | 20 |  | 0 | 0:1 | .coSiteInterference | Supplied field will cause co-site interference between transmitter and receiver at same location |  |  |  |  |
|  |  | 19 |  | 0 | 0:1 | .regionalInterference | Supplied field will cause interference between devices in same operational region |  |  |  |  |
|  |  | 18:13 |  | 0 | 0 | .reservedBits18t13 | Reserved |  |  |  |  |
|  |  | 12:1 |  | 0 | 0:1 | .<various> | User specified custom error types |  |  |  |  |
|  |  | 0 |  | 0 | 0 | .reservedBit0 | Reserved |  |  |  |  |
| Variable | A variable number of .errorPayloadFields are included to describes errors flagged in EIF Fields, ordered identically to the EIF field error flags (See Error Payload Field Tab for more info) |  |  |  |  |  |  |  |  |  | An Error Payload Field shall be present in an AckX packet for every non-zero EIF bit associeated with an . Error payload fields are provided in the same order as the EIF bits. |
|  | 15 | 31 | B | 0 | 0:1 | .notExecuted | Field not executed due to warning or error |  |  |  |  |
|  |  | 30 | B | 0 | 0:1 | .deviceFailure | Field not executed properly  due to a device failure |  |  |  |  |
|  |  | 29 | B | 0 | 0:1 | .erroneousField | Device does support the field |  |  |  |  |
|  |  | 28 | B | 0 | 0:1 | .outOfRange | Supplied field value is beyond the capability or operational range of this device |  |  |  |  |
|  |  | 27 | B | 0 | 0:1 | .unsupportedPrecision | Supplied field value specifies a level of precision beyond the capability of this device |  |  |  |  |
|  |  | 26 | B | 0 | 0:1 | .invalidValue | Field had an invalid setting beyond those specified above |  |  |  |  |
|  |  | 25 | B | 0 | 0:1 | .badTimestamp | Controllee was unable to meet the timestamp requirement specified by the [T2,T1,T0] bits for the specified field. |  |  |  |  |
|  |  | 24 | B | 0 | 0:1 | .hazardousPowerLevels | Supplied field will cause transmission of hazardous power levels |  |  |  |  |
|  |  | 23 | B | 0 | 0:1 | .distortion | Supplied field will cause components to be over driven eading to distortion |  |  |  |  |
|  |  | 22 | B | 0 | 0:1 | .inBandPowerCompliance | Supplied field will place the in-band power levels out of compliance |  |  |  |  |
|  |  | 21 | B | 0 | 0:1 | .outoFBandPowerCompliance | supplied field will place the out-of-band power levels out of compliance |  |  |  |  |
|  |  | 20 | B | 0 | 0:1 | .coSiteInterference | Supplied field will cause co-site interference between transmitter and receiver at same location |  |  |  |  |
|  |  | 19 | B | 0 | 0:1 | .regionalInterference | Supplied field will cause interference between devices in same operational region |  |  |  |  |
|  |  | 18 | B | 0 | 0 | .reserved |  |  |  |  |  |
|  |  | 17:15 | B | 0 | 0:4 | .eifNo | Number of EIF containing error flag this error payload field reports on |  |  |  | See Error Payload Field tab |
|  |  | 14:10 | B | 0 | 0:31 | .eifBitNo | Bit Number within EIF of error flag this error payload field reports on |  |  |  |  |
|  |  | 9:0 | B | 0 | 0:1023 | .errorEnumIndex | Index into Error Enumeration List: see Error Payload Field Tab |  |  |  |  |


## ExtensionDataContextPacket

| Requirement | Word # | Bit # | Bit Used? | Default Value | Range | Designation | Function | Field Size (words) | Notes |
|---|---|---|---|---|---|---|---|---|---|
| Mandatory | .header |  |  |  |  |  |  |  |  |
|  | 1 | 31:28 | B | 0101 | 0101 | .type | Packet Type: 0101 => Extension Context Packet |  |  |
|  |  | 27 | B | 1 | 1 | .cBit | Indicates whether CLASS ID is included in the prologue |  |  |
|  |  | 26 | N | 0 | 0 | .reservedBit26 | Reserved |  |  |
|  |  | 25 | N | 0 | 0 | .notV49p0Packet | Not a V49.0 Packet |  |  |
|  |  | 24 | B | 0 | 0 | .timeStampMode | Timestamp Mode, 0=> fine, 1=>coarse (see 7.1.1, 7.1.3 and Permission 7.1.4-2) |  |  |
|  |  | 23:22 | B | 11 | 11 | .tsi | Indicates: 00 No int seconds time stamp, 01 => UTC, 10 => GPS, 11 => Other |  |  |
|  |  | 21:20 | B | 10 | 10 | .tsf | Indicates: 00 => No frac seconds field, 01 => sample count, 10 => picoseconds, 11 => free running count |  |  |
|  |  | 19:16 | B | 0 | 0:15 | .packetCount | 4-Bit Packet type sequence number |  |  |
|  |  | 15:0 | B | 29 | 29 | .packetSize | Total number of 32-bit words in the packet including the prologue |  |  |
| Mandatory | .streamId (Stream Identifier) |  |  |  |  |  |  |  |  |
|  | 2 | 31:0 | B | 0 |  | .sid | Stream ID provided in associated AckR packets used to schedule access. May match associated data stream. Or not. |  | See Control Tab |
| Mandatory | .classId (Class Identifier) |  |  |  |  |  |  |  |  |
|  | 3 | 31:27 | E | 0 | 0 | .padBitCount | Number of pad bits (0…31) at the end of the packet to hit a 32-bit word boundary. Not used by Base Set. |  |  |
|  |  | 26:24 | N | 0 | 0 | .reservedBits26t24 | Reserved |  |  |
|  |  | 23:0 | B | 0xAAAAAA | 0xAAAAAA | .oui | Organization Number. Organizationally Unique Identifier (OUI),  "A 24-bit number that uniquely identifies a vendor, manufacturer, or other organization globally or worldwide" |  |  |
|  | 4 | 31:24 | B | 0x05 | 4:5 | .infoClassCode_Type | 0 => Unknown; 1 => TxComm, 2 => RxComm, 3 => Sensor;  4 => TxComm base set; 5 => RxComm Base Set; 6 => TxComm extended set 1; 7 => RxComm extended set 1; 8 => TxComm  extended set 2; 9 => RxComm extended set 2; (10-255) => TBD |  |  |
|  |  | 23:16 | B | 0x00 | 0:2^8-1 | .infoClassCode_Version | Version number of information class |  |  |
|  |  | 15:8 | B | 0x0E | 0x0E | .packetClassCode_Type | Defined PacketTypes:  0x00 => undefined, 0x0A => Base Set Control ScheduleRequest, 0x0B => Base Set Schedule Acknowledge (AckR),  0x0C => Base Set Execution Acknowledge (AckX), 0x0D => Base Set Data, 0x0E => Base Set DataContext |  |  |
|  |  | 7:0 | B | 0x05 | 0:2^8-1 | .packetClassCode_Version | Version of Packet Class definition for specified type |  |  |
| Mandatory | .timeStamp (Time Stamp) |  |  |  |  |  | Scheduled event start time |  |  |
|  | 5 | 31:0 | B | 0 | 0:2^32-1 | .tsi | Integer time stamp, UTC seconds since midnight, Jan. 1, 2019 |  |  |
|  | 6 | 63:32 | B | 0 | 0:2^64-1 | .tsf | Fractional time stamp most-significant (Upper 32 bits); format indicated by header.tsf, picoseconds since last seconds update |  |  |
|  | 7 | 31:0 | B | 0 |  |  | Fractional time stamp least-significant (Lower 32 bits); format indicated by header.tsf, picoseconds since last seconds update |  |  |
| Mandatory | .cif0 (Control Indicator Field 0, Legacy Fields) |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 8 | 31 | B | 1 | 1 | .cfci | Context field change indicator: Control packets are only sent when something needs to be changed so this should be set to 1 | 0 |  |
|  |  | 30 | N | 0 | 0 | .rpi | Reference point identifier |  |  |
|  |  | 29 | B | 1 | 1 | .bandWidth | 3 dB Bandwidth | 2 |  |
|  |  | 28 | E | 0 | 0 | .ifRefFreq | IF reference frequency.  This is the digital frequency offset within the superchannel of the transmission burst.  It is referenced to the center of the superchannel.  Hence the ifRefFreq can be positive or negative. | 2 |  |
|  |  | 27 | B | 1 | 1 | .rfRefFreq | RF reference frequency.  This is the center of the superchannel and will always be a large positive number. | 2 |  |
|  |  | 26 | E | 0 | 0 | .rfRefFreqOffset | Offset from RF Ref Freq of RF frequency that translates to/from IF Ref Freq | 2 |  |
|  |  | 25 | E | 0 | 0 | .ifBandOffset | IF band offset |  |  |
|  |  | 24 | E | 0 | 0 | .refLevel | CIF0/24 Reference level relates digital signal amplitude to analog signal power. An analog Reference Point and location for the digital Described Signal must be defined in system documentation. The Reference Level is the AC power of a single analog sine wave at the reference point that produces a unit-scale digital sine wave as the Described Signal. Note that a unit scale sine wave for N-bit two's complement data is defined as one with amplitude ranging from -2^(N-1) to +2^(N-1), which exceeds the available range of an N-bit two's comlement number at its peak value. |  |  |
|  |  | 23 | B | 1 | 1 | .gain | Gain bits 31:16 are not used in the base set and shall be set to 0. Bits 15:0 should be used in Base Set Rx Schedule Requests to control signal amplitude into the MFA ADC. Context Packet Gain Bits 15:0 shall be used to indicate the MFA  Gain setting, which may differ from the requested value. Gain Bits shall not be used on Tx, as it will conflict with EIRP (figure of merit, CIF 4/29). Gain bits 15:0 shall be set to 0 in Tx Schdule Reqeust and Context Packets. | 1 |  |
|  |  | 22 | N | 0 | 0 | .overRangeCount | Over-range count |  |  |
|  |  | 21 | B | 1 | 1 | .sampleRate | Sample rate in Hz | 2 |  |
|  |  | 20 | N | 0 | 0 | .tsa | Time stamp adjustment |  |  |
|  |  | 19 | N | 0 | 0 | .tsCalTime | Time stamp calibration time |  |  |
|  |  | 18 | N | 0 | 0 | .temp | Temperature |  |  |
|  |  | 17 | N | 0 | 0 | .deviceId | Device identifier |  |  |
|  |  | 16 | N | 0 | 0 | .sei | State and Event Indicator. Eight predefined indicator bits with corresponding enable bits, plus 8 user-defined bits. Bits 28 and 16 indicate whether AGC is in use. See [2] Table 9.10.8-1. Not currently in use. |  |  |
|  |  | 15 | B | 1 | 1 | .dataFormat | Signal data packet payload format.  We should always send the data packet format | 2 |  |
|  |  | 14 | N | 0 | 0 | .gps | Formatted GPS |  |  |
|  |  | 13 | N | 0 | 0 | .ins | Formatted INS |  |  |
|  |  | 12 | N | 0 | 0 | .ecef | ECEF ephemeris |  |  |
|  |  | 11 | N | 0 | 0 | .relativeEphemeris | Relative ephemeris |  |  |
|  |  | 10 | N | 0 | 0 | .ephemerisRefId | Ephermeris reference ID |  |  |
|  |  | 9 | N | 0 | 0 | .gpsAscii | GPS ASCII |  |  |
|  |  | 8 | N | 0 | 0 | .contextAssocLists | Context association lists |  |  |
|  |  | 7 | N | 0 | 0 | .cif7enable | Field attributes enable |  |  |
|  |  | 6:5 | N | 0 | 0 | .reservedBits6t5 | Reserved |  |  |
|  |  | 4 | B | 1 | 1 | .cif4enable | Extension Fields |  |  |
|  |  | 3 | B | 1 | 1 | .cif3enable | Temporal, environmental |  |  |
|  |  | 2 | B | 1 | 1 | .cif2enable | Identifiers (tags) |  |  |
|  |  | 1 | B | 1 | 1 | .cif1enable | Spatial, Signal spectral, I/O, Ctl |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |
| Mandatory | .cif1 (Control Indicator Field 1, Spatial, Signal, Spectral, I/O, Ctl) |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 9 | 31 | E | 0 | 0:1 | .phaseOffset | Phase offset |  |  |
|  |  | 30 | B | 1 | 1 | .polarization | Polarization: Upper bits 31:16 indicate polarization ellipse tilt angle, lower bits 15:0 indicate ellipse eccentricity. Both are measured in radians. Tilt angle is the angle of the polarization-ellipse major axis  measured counter-clockwise from the array/antenna plane positive x-axis [2,4], with the x-axis defined in system documentation. Ellipticity describes the eccentricity of the polarization ellipse, including direction of rotation where appropriate. Linear polarization is described by ellipticity = π/4. For tilt = 0 linear polarization is horizontal, and for tilt = π/2 linear polarization is vertical, thus horzontal polarization is parallel to the antenna x-axis, and vertical polarization parallel to the antenna y-axis, both as defined in system documentation.  Ellipticity = 0 indicates right-handed circular polarization, and ellipticity = π/2 indicates left-handed circular polaraization, where left- or right-handed rotation shall be defined  from the point of view of an abserver at the receiver looking toward the transmitter [2,4].  Note that the direction in which tilt angle is measured, and the definitions of left- and right-handed rotation are inconsistent with IEEE standards [3]. | 1 |  |
|  |  | 29 | B | 1 | 1 | .pointing3d | 3-D pointing vector. Indicates pointing beam direction relative to the assigned aperture boresight. 3D pointing has two subfields: Bits 31:16 are elevation, bits 15:0 are azimuth, both in the antenna frame of reference. Define antenna boresight as the z-axis, the x axis is orthogonal to z and "horizontal" in the frame of reference defined by the antenna. The y axis points "up" in the antenna frame and is 90° clockwise from the x axis when looking out along boresight. Elevation is measured up (positive y direction) from the x-z plain to the pointing vector. Azimuth is measured in the x-z plain, between the projection of the pointing vector onto the x-z plain and boresight.  Positive azimuth angles are mesured clockwise from boresight when looking down (from positive y toward the x-z plain). | 1 |  |
|  |  | 28 | E | 0 | 0 | .pointing3dStruct | 3-D pointing vector structure |  |  |
|  |  | 27 | N | 0 | 0 | .spatialScanType | Spatial scan type |  |  |
|  |  | 26 | E | 0 | 0 | .spatialReftype | Spatial reference type |  | Bits 3:2 can be used to define beam pointing frame of reference: 00 => NED, Az/El in NED frame, 01 =>  Not Allowed, 10 => Platform Centered (body frame), 11 => array centered, azimuth and elevation. This field affects the definition of polarization, pointing3D, and beamwidth. |
|  |  | 25 | B | 1 | 1 | .beamWidth | Beamwidth: Indicate the desired beamwidth. Schedule Request Interpretation specified in Service Contract or AIF. Possible interpretations are: 1) exact value within limits of accuracy 2) maximum value 3) minimum value. Default exact value  (TBR). Context shall be exact value. | 1 |  |
|  |  | 24 | N | 0 | 0 | .range | Range (distance) |  |  |
|  |  | 23:21 | N | 0 | 0 | .reservedBits23t21 | Reserved |  |  |
|  |  | 20 | N | 0 | 0 | .ber | Eb/No BER |  |  |
|  |  | 19 | N | 0 | 0 | .threshold | Threshold |  |  |
|  |  | 18 | N | 0 | 0 | .compressionPoint | Compression point |  |  |
|  |  | 17 | N | 0 | 0 | .ip2and3 | 2nd and 3rd order intercept points |  |  |
|  |  | 16 | N | 0 | 0 | .snr | SNR/Noise figure |  |  |
|  |  | 15 | N | 0 | 0 | .auxFreq | Auxiliary frequency |  |  |
|  |  | 14 | N | 0 | 0 | .auxGain | Auxiliary gain |  |  |
|  |  | 13 | N | 0 | 0 | .auxBandwidth | Auxiliary bandwidth |  |  |
|  |  | 12 | N | 0 | 0 | .reservedBit12 | Reserved |  |  |
|  |  | 11 | N | 0 | 0 | .cifArray | Array of CIFs |  |  |
|  |  | 10 | E | 0 | 0 | .spectrum | Spectrum |  |  |
|  |  | 9 | E | 0 | 0 | .scanStep | Sector/scan step |  |  |
|  |  | 8 | N | 0 | 0 | .reservedBit8 | Reserved |  |  |
|  |  | 7 | N | 0 | 0 | .indexList | Index list |  |  |
|  |  | 6 | N | 0 | 0 | .discreteIo32 | Discrete I/O (32 bit) |  |  |
|  |  | 5 | N | 0 | 0 | .discreteIo64 | Discrete I/O (64 bit) |  |  |
|  |  | 4 | N | 0 | 0 | .healthStatus | Health status |  |  |
|  |  | 3 | N | 0 | 0 | .v49compliance | VITA 49 specification compliance - identifies version of VITA 49 spec implemented, 1 => V49.0, 2 => V49.1, 3=> V49A, 4 => V49.2 |  |  |
|  |  | 2 | N | 0 | 0 | .version | VITA 49 Version and build code - year, day, sub-version, user defined info. |  |  |
|  |  | 1 | N | 0 | 0 | .bufferSize | Buffer size |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | Reserved |  |  |
| Mandatory | .cif2 (Control Indicator Field 2, Identifiers (tags)) |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 10 | 31 | N | 0 | 0 | .bind | Bind |  |  |
|  |  | 30 | E | 0 | 0 | .citedSid | Cited Stream Id - When this control packet is controlling one data stream (either because the activity only has one data stream per direction, or this control packet only refers to one stream in a set of mulitple streams) then the Cited Stream  ID is the SID for that data stream. When  the packet controls mulitple [parallel] data streams the contents of .citedSID may be a 32-bit index pointing at one entry in a list of SIDs for data-stream-sets.  When the .dataAddressStructure field (4/23) has a different list of SID's, .dataAddressStructure shall take precedence. | 1 |  |
|  |  | 29 | N | 0 | 0 | .sibSid | Sibling Stream Id |  |  |
|  |  | 28 | N | 0 | 0 | .parentSid | Parent Stream Id |  |  |
|  |  | 27 | N | 0 | 0 | .childSid | Children Stream Id |  |  |
|  |  | 26 | E | 0 | 0 | .citedMsgId | Cited message ID: Include the message ID associated with the control message that requested the sample stream described by this Context Packet |  |  |
|  |  | 25 | N | 0 | 0 | .controlleeId | Controllee ID |  |  |
|  |  | 24 | N | 0 | 0 | .controlleeUuid | Controlee UUID |  |  |
|  |  | 23 | N | 0 | 0 | .controllerId | Controller ID |  |  |
|  |  | 22 | N | 0 | 0 | .controllerUuid | Controller UUID |  |  |
|  |  | 21 | E | 0 | 0 | .infoSource | Information source is a pointer to the Configuration Object or Antenna Information File (AIF) that describes the VA (Virtual Aperture) being controlled by this packet. In order to ensure the Configuration Object index is unique, the most significant 16 bits  (bits 31:16) of this field indicate the MEL, and the least significant 16 bits (bits 15:0) indicate the Config Obj. or AIF index for that MEL. |  |  |
|  |  | 20 | N | 0 | 0 | .trackId | Track ID |  |  |
|  |  | 19 | N | 0 | 0 | .countryCode | Country code |  |  |
|  |  | 18 | N | 0 | 0 | .operator | Operator |  |  |
|  |  | 17 | N | 0 | 0 | .platformClass | Platform class |  |  |
|  |  | 16 | N | 0 | 0 | .platformInst | Platform instance |  |  |
|  |  | 15 | N | 0 | 0 | .platformDisp | Platform display |  |  |
|  |  | 14 | N | 0 | 0 | .emsDeviceClass | EMS device class |  |  |
|  |  | 13 | N | 0 | 0 | .emsDeviceType | EMS device type |  |  |
|  |  | 12 | N | 0 | 0 | .emsDeviceInst | EMS device instance |  |  |
|  |  | 11 | N | 0 | 0 | .modClass | Modulation class |  |  |
|  |  | 10 | N | 0 | 0 | .modType | Modulation type |  |  |
|  |  | 9 | N | 0 | 0 | .functionId | Function ID |  |  |
|  |  | 8 | E | 0 | 0 | .modeID | Mode ID: User defined, used by communication capability  to control local functions in MFA, e.g., EMCON |  |  |
|  |  | 7 | N | 0 | 0 | .eventId | Event ID:  This field is used by the Multi-Function Capability  as in the VITA 49.2 specification and is a generic16 bit field. |  |  |
|  |  | 6 | B | 1 | 1 | .funcPriorityId | Function priority ID for resolving conflicting requests to use MFA resources. Unsigned 32-bit integer, larger values indicate  higher priority. | 1 |  |
|  |  | 5 | N | 0 | 0 | .commPriorityId | Communication priority ID for determining access to internal data network when network becomes overloaded. Unsigned 32-bit integer. Bigger is higher priority. |  |  |
|  |  | 4 | N | 0 | 0 | .rfFootprint | RF footprint |  |  |
|  |  | 3 | N | 0 | 0 | .rfFootprintRange | RF footprint range |  |  |
|  |  | 2:0 | N | 0 | 0 | .reservedBits2t0 | Reserved |  |  |
| Mandatory | .cif3 (Control Indicator Field 3, Temporal, Environmental) |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 11 | 31 | N | 0 | 0 | .tsDetails | Time stamp details |  |  |
|  |  | 30 | N | 0 | 0 | .tsSkew | Time stamp skew |  |  |
|  |  | 29 | N | 0 | 0 | .reservedBits29t28 | Reserved |  |  |
|  |  | 27 | N | 0 | 0 | .riseTime | Rise time |  |  |
|  |  | 26 | N | 0 | 0 | .fallTime | Fall time |  |  |
|  |  | 25 | N | 0 | 0 | .offsetTime | Offset time |  |  |
|  |  | 24 | N | 0 | 0 | .pulseWidth | Pulse width |  |  |
|  |  | 23 | N | 0 | 0 | .period | Period |  |  |
|  |  | 22 | N | 0 | 0 | .duration | Duration |  |  |
|  |  | 21 | B | 1 | 1 | .dwell | Dwell duration in femtoseconds, where Dwell is the duration of a requested transmitter or receiver event, i.e. the transmitter or receiver has exclusive use of an assigned aperture. If Schedule Request type schReqType=1, a dwell shall begin at the Schedule Request TimeStamp and last for Dwell femtoseconds. For receive events all data samples received during a dwell will be sent to the requesting skill. For transmit events the aperture may transmit one or more data bursts during a dwell, with burst durations defined by the data packet time stamp and size, provided all bursts are entirely contained within the dwell. The dwell value ranges from 0 to ~9223 s ( ~154 minutes). | 2 |  |
|  |  | 20 | E | 0 | 0 | .jitter | Jitter |  |  |
|  |  | 19:18 | N | 0 | 0 | .reservedBits19t18 | Reserved |  |  |
|  |  | 17 | N | 0 | 0 | .age | Age |  |  |
|  |  | 16 | N | 0 | 0 | .shelfLife | Shelf life |  |  |
|  |  | 15:8 | N | 0 | 0 | .reservedBits15t8 | Reserved |  |  |
|  |  | 7 | N | 0 | 0 | .airTemp | Air temperature |  |  |
|  |  | 6 | N | 0 | 0 | .seaGroundTemp | Sea/ground temperature |  |  |
|  |  | 5 | N | 0 | 0 | .humidity | Humidity |  |  |
|  |  | 4 | N | 0 | 0 | .barPressure | Barometric pressure |  |  |
|  |  | 3 | N | 0 | 0 | .seaState | Sea and swell state |  |  |
|  |  | 2 | N | 0 | 0 | .tropState | Tropospheric state |  |  |
|  |  | 1 | N | 0 | 0 | .netId | Network ID |  |  |
|  |  | 0 | N | 0 | 0 | .reservedBit0 | reserved |  |  |
| Mandatory | .cif4 (Control Indicator Field 4 - Extension Fields) |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | 12 | 31 | N | 0 | 0 | .shortTermKey | This is the TRANSEC short term key for the burst |  |  |
|  |  | 30 | N | 0 | 0 |  | Reserved for future cif extensions |  |  |
|  |  | 29 | B | 1 | 1 | .rfFigureOfMerit | Bits 31:15 unused, set to 0. Bits 15:0 contain Input G/T (dB/K) to be used for Rx, or Target EIRP (dBm) to be used for Tx.  See Schedule Request for description of rfFigureOfMerit there. | 1 |  |
|  |  | 28 | E | 0 | 0:1 | .earlyStartTime | Earliest allowd start time for flexible schedule request, offset from time stamp |  |  |
|  |  | 27 | E | 0 | 0:1 | .lateStartTime | Latest allowed start time for flexible schedule request, offset from time stamp |  |  |
|  |  | 26 | E | 0 | 0:1 | .rejectReason | 32 bit enumeration of reasons that this control was rejected by the scheduler. See Reject Reason Enumeraton tab. | 1 |  |
|  |  | 25 | E | 0 | 0:1 | .maxDataPacketDwell | fractional time format giving maximum Rx time interval between data packets. Can be used to reduce data delay during long Rx dwells | 2 |  |
|  |  | 24 | B | 1 | 1 | .addressGroupIndex | Provides a look-up index that points to a collection of MFP address for data and Ack packets associated with this Schedule Reqeust. That is one or more data packet stream(s) with SID matching the Control SID, or  SID's identified by the SID or index in the field (2/30) .citedSID. Plus AckR and AckX packet streams with SID matching the Control SID.  The corresponding MFA addresses are in the same field (CIF 4, Bit 24) of the corresponding AckR packet. | 1 | AGI points to a table with variable number of entries. Minimum entry is a default address. Every packet sent to the MFA for which an address has not been specified will be sent to the default address. Other possible values are Data Address Index (DAI), and Control Address Index (CAI). |
|  |  | 23 | E | 0 | 0 | .dataAddressStructure | An array of records listing all the data streams associated with this control packet stream by data stream SID and MFP address. When present it may replace the information in (2/30) .citedSID and always replaces the information in (4/24) dataAddressIndex. The corresponding MFA addresses are contained in the same field location (4/23) of the AckR packet returned in response to this packet. This array provides greater flexibility than using .citedSId and .dataAddressIndex at the cost of variable-length control packets. The array header consists of the 3 mandatory header words (see reference or Change Notes) plus a variable number of records consisting of 1 or 2 words (SID, MFP Address Index) or  (MFP Address Index) as indicated in header word 3. |  |  |
|  |  | 22 | E | 0 | 0 | .dataAddressTime | If the data address(es) of 4/24 or 4/23 are not immediately applicable (e.g., If the MFA must switche antenna faces during a stream of VITA data packets transporting one long Rx/Tx packet, the MFA scheduler may send a new AckR packet with the new MFA port addresses with some lead time before the change), The .dataAddressTime parameter indicates when the data address information in 4/24 or 4/23 becomes applicable. Offset from time stamp. |  |  |
|  |  | 21 | E | 0 | 0:1 | .txDigitalInputPower | Nominal power level of digital TX signal input to MFA for transmission, dBfs, where "full scale power" shall be defined as the power of a complex digital sinusoid with amplitude equal to full scale. |  |  |
|  |  | 20:0 | N | 0 | 0 |  | Reserved for future cif extensions |  |  |
| Forbidden | .cif7 (Control Indicator Field 7,  Attributes) |  |  |  |  |  |  |  | See Cotrol-Context Payload Formats |
|  | N/A | 31 | N | 0 |  | .curVal | Current value |  |  |
|  |  | 30 | N | 0 |  | .avgVal | Average value |  |  |
|  |  | 29 | N | 0 |  | .medVal | Median value |  |  |
|  |  | 28 | N | 0 |  | .std | Standard deviation |  |  |
|  |  | 27 | N | 0 |  | .maxVal | Maximum value |  |  |
|  |  | 26 | N | 0 |  | .minVal | Minimum value |  |  |
|  |  | 25 | N | 0 |  | .precision | Precision |  |  |
|  |  | 24 | N | 0 |  | .accuracy | Accuracy |  |  |
|  |  | 23 | N | 0 |  | .velocity | 1st Derivative (velocity) |  |  |
|  |  | 22 | N | 0 |  | .acceleration | 2nd Derivative (acceleration) |  |  |
|  |  | 21 | N | 0 |  | .jerk | 3rd Derivative (jerk) |  |  |
|  |  | 20 | N | 0 |  | .probability | Probability |  |  |
|  |  | 19 | N | 0 |  | .belief | Belief |  |  |
|  |  | 18:0 | N | 0 | 0 | .reservedBits18t0 | Reserved |  |  |
| Mandatory | .payloadFields |  |  |  |  |  |  |  | Information fields as indicated by flags in Control Indicator Fields |
|  |  |  |  |  |  |  | Payload Fields with CIF bit  = 1, in CIF-Bit order. Included payload fields shall match size and format of corresponding payload fields in Extension Control Packet. |  |  |


## Data Packet

| Requirement | Word # | Bit # | Bit Used? | Default Value | Range | Designation | Function | Time Determined | Time When Payload Value Determined | Field Size (words) | Notes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Mandatory | .header |  |  |  |  |  |  |  |  |  |  |
| 1 | 31:28 | B | 0001 | 0001 | .type | Packet Type: 0001 => Signal Data Packet with Stream Identifier; Type 0000 =>  Signal Data Packet without Stream Identifier | Fixed | N/A |  |  |  |
|  | 27 | B | 1 | 1 | .cBit | Indicates whether CLASS ID is included in the prologue | Fixed | N/A |  |  |  |
|  | 26 | B | 1 | 1 | .tBit | Indicates whether this packet has a trailer word | Fixed | N/A |  |  |  |
|  | 25 | E | 0 | 0 | .notV49p0Packet | Indicates whether this is a VITA 49.0 compliant packet | N/A | N/A |  |  |  |
|  | 24 | E | 0 | 0 | .sBit | Indicates whether packet contains spectrum data | Fixed | N/A |  |  |  |
|  | 23:22 | B | 11 | 11 | .tsi | Indicates: 00 No int seconds time stamp, 01 => UTC, 10 => GPS, 11 => Other | Fixed per VA Definition | N/A |  |  |  |
|  | 21:20 | B | 10 | 10 | .tsf | Indicates: 00 => No frac seconds field, 01 => sample count, 10 => picoseconds, 11 => free running count | Fixed per VA Definition | N/A |  |  |  |
|  | 19:16 | B | 0 | 0:15 | .packetCount | 4-Bit Packet sequence number for this packet type in this streamID | Dynamic | N/A |  |  |  |
|  | 15:0 | B | Variable | 0:2^16-1 | .packetSize | Total number of 32-bit words in the packet including the prologue | Fixed per VA Definition | N/A |  |  |  |
| Mandatory | .streamId (Stream Identifier) |  |  |  |  |  |  |  |  |  |  |
| 2 | 31:0 | B | 1 |  | .sid | Stream ID provided in associated AckR packets used to schedule access. | VA Initialization | N/A |  |  |  |
| Mandatory | .classId (Class Identifier) |  |  |  |  |  |  |  |  |  |  |
| 3 | 31:27 | N | 0 | 0:2^5-1 | .padBitCount | Number of pad bits (0…31) at the end of the packet to hit a 32-bit word boundary. Not used by Base Set.  16-bit I/Q samples always fill each word. | Fixed per VA Definition | N/A |  |  |  |
|  | 26:24 | N | 0 | 0 | .reservedBits26t24 | Reserved | N/A | N/A |  |  |  |
|  | 23:0 | B | 0xAAAAAA | 0xAAAAAA | .oui | Organizationally Unique Identifier (OUI) | Fixed per VA Definition | N/A |  |  |  |
|  | 4 | 31:24 | B | 0x04 | 4:5 | .infoClassCode_Type | 0 => Unknown; 1 => TxComm, 2 => RxComm, 3 => Sensor;  4 => TxComm base set; 5 => RxComm Base Set; 6 => TxComm extended set 1; 7 => RxComm extended set 1; 8 => TxComm  extended set 2; 9 => RxComm extended set 2; (10-255) => TBD | Fixed per VA Definition | N/A |  |  |
|  |  | 23:16 | B | 0x00 | 0:2^8-1 | .infoClassCode_Version | Version number of information class | Fixed per VA Definition | N/A |  |  |
|  |  | 15:8 | B | 0x0D | 0x0D | .packetClassCode_Type | Defined PacketTypes:  0x00 => undefined, 0x0A => Base Set Control ScheduleRequest, 0x0B => Base Set Schedule Acknowledge (AckR),  0x0C => Base Set Execution Acknowledge (AckX), 0x0D => Base Set Data, 0x0E => Base Set DataContext |  |  |  |  |
|  |  | 7:0 | B | 0x05 | 0:2^8-1 | .packetClassCode_Version | Version of Packet Class definition for specified type |  |  |  |  |
| Mandatory | .timeStamp (Time Stamp) |  |  |  |  |  | Sample time of first data sample in packet |  |  |  |  |
| 5 | 31:0 | B | 1 | 0:2^32-1 | .tsi | UTC seconds since midnight, Jan. 1, 2019 | Dynamic within per VA limits | N/A |  |  |  |
| 6 | 31:0 | B | 0 | 0:2^32-1 | .tsf | Most-significant (Upper 32 bits) pico seconds since last seconds update | Dynamic within per VA limits | N/A |  |  |  |
| 7 | 31:0 | B | 0 | 0:2^32-1 |  | Least-significant (Lower 32 bits) pico seconds since last seconds update | Dynamic within per VA limits | N/A |  |  |  |
| Mandatory | .dataPayload (Signal Data Payload Words) |  |  |  |  |  |  |  |  |  |  |
|  | Variable |  |  |  |  | N words  of data payload, |  |  |  | See Payload Formats tab for specific data format information |  |
| Mandatory | .trailer |  |  |  |  |  |  |  |  |  |  |
| N+1 | 31 | E | 0 | 0 | .calibratedTimeIndicatorEnable | Enables whether bit 19 indicates a valid status |  |  |  |  |  |
|  | 30 | E | 0 | 0 | .validDataIndicatorEnable | Enables whether bit 18 indicates a valid status |  |  |  |  |  |
|  | 29 | E | 0 | 0 | .referenceLockIndicatorEnable | Enables whether bit 17 indicates a valid status |  |  |  |  |  |
|  | 28 | E | 0 | 0 | .agcIndicatorEnable | Enables whether bit 16 indicates a valid status |  |  |  |  |  |
|  | 27 | E | 0 | 0 | .detectedSignalIndicatorEnable | Enables whether bit 15 indicates a valid status |  |  |  |  |  |
|  | 26 | E | 0 | 0 | .spectralInversionIndicatorEnable | Enables whether bit 14 indicates a valid status |  |  |  |  |  |
|  | 25 | E | 0 | 0 | .overRangeIndicatorEnable | Enables whether bit 13 indicates a valid status |  |  |  |  |  |
|  | 24 | E | 0 | 0 | .sampleLossIndicatorEnable | Enables whether bit 12 indicates a valid status |  |  |  |  |  |
| 23:22 | B | 11 | 0:3 | .sampleFrameIndicatorEnables | Enables whether bits 11:10 below (.sampleFrameIndicators) contain valid status bits. Bits 23:22 => 11 then Bits 11:10 indicate the packet's role in transporting a large (multi-packet) data frame, where bits 23:22 => 11 and bits 11:10 => 00 indicates a single packet caries the entire data frame. Bits 23:22 => any value but 11 then 11:10 are not valid indicators. |  |  |  |  |  |  |
| 21:20 | N | 0 | 0 | .userDefinedIndicatorEnables | 1 => Enables user-defined bits 9:8 (.userDefinedIndicators) to indicate user defined  status. |  |  |  |  |  |  |
| 19 | E | 0 | 0:1 | .calibratedTimeIndicator | 0 => (and bit 31 => 1) indicates the Timestamp is free running and may be inaccurate. 1 => the Timestamp in the Signal Data Packet is calibrated to some external reference |  |  |  |  |  |  |
| 18 | E | 0 | 0:1 | .validDataIndicator | 1 => (and bit 30 => 1) indicates that the Data in the packet is valid. 0 =>  (and bit 30 => 1) indicates some condition exists that may invalidate the Data. |  |  |  |  |  |  |
| 17 | E | 0 | 0 | .referenceLockIndicator | 1 =>(and bit 29 => 1), shall indicate that any phase-locked loops affecting the Data are locked and stable. 0 =>  (and bit 29 => 1) indicates at least one PLL is not locked and stable. |  |  |  |  |  |  |
| 16 | E | 0 | 0 | .agcIndicator | 1 => (and bit 28 => 1),  indicates that AGC is active.  0 => (and bit 28 => 1),  indicates MGC. |  |  |  |  |  |  |
| 15 | E | 0 | 0 | .detectedSignalIndicator | 1 => (and bit 27 => 1), indicates the data contained in the packet contains some detected signal. 0 =>  (and bit 27 => 1), indicates the packet does not contain some detected signal. |  |  |  |  |  |  |
| 14 | N | 0 | 0 | .spectralInversionIndicator | 1 => (and bit 26 => 1),indicates  the signal conveyed in the data payload has an inverted spectrum with respect to the spectrum of the signal at the system Reference Point. |  |  |  |  |  |  |
| 13 | E | 0 | 0 | .overRangeIndicator | 1 => (and bit 25 => 1),indicates that at least one Data Sample in the payload is invalid due to the signal exceeding the range of the Data Item. |  |  |  |  |  |  |
| 12 | E | 0 | 0 | .sampleLossIndicator | 1 => (and bit 24 => 1), indicates the packet contains at least one sample discontinuity due to processing errors and/or buffer overflow. |  |  |  |  |  |  |
| 11:10 | B | 00 | 00, 01, <br> 10, 11 | .sampleFrameIndicators | When bits 23:22 => '11' then bits 11:10 indicate this data packet's position in a data frame spanning mulitple data packets. Bits 11:10 = '00' => sample frame is one data packet, '01' => First data packet of a sample frame, '10' => Middle data packet of a sample frame, '11' => Final data packet of a sample frame. If a data stream is preempted in the middle of a data frame spanning mulitple data packets, bits 11:10 in the last data packet sent shall be '11'. |  |  |  |  |  |  |
| 9:8 | N | 0 | 0 | .userDefinedIndicators | 00, 01, 10, 11 are user defined status states of the data packet. |  |  |  |  |  |  |
| 7 | N | 0 | 0 | .eBit | Associated Context Packet Count Enable. When the E bit is set to 1, the Associated Context Packet Count shall provide a count of all of transmitted Context packets that are directly or indirectly associated with the Signal Data packet, OR a count of some special subset of these. When the E bit is cleared, the Associated Context Packet Count is undefined. |  |  |  |  |  |  |
| 6:0 | N | 0 | 0 | .assocContextPacketCount | When used, the 7-bit Associated Context Packet Count field shall contain an unsigned number in the range of zero to 127 inclusive. The lsb of the number shall be the right-most bit in the field. |  |  |  |  |  |  |


## Control-Context Payload Formats

| CIF/Bit # | Field Bit # | Bits Used | Default Value | Range | Designation | Function |
|---|---|---|---|---|---|---|
|  | Supported data formats are 16 bit and 8bit I&Q Signed Integers, values for payload format values are shown below. |  |  |  |  |  |
|  | Note: Hidden rows are fields unused by Base Set |  |  |  |  |  |
| 0/29 | 63:32 |  |  |  | .bandWidth | CIF0/29 3 dB Bandwidth in Hz.  The Bandwidth field shall use the 64-bit, two’s-complement format.  This field has an integer and a fractional part with the radix point to the right of bit 20 in the second 32-bit word. |
|  | 31:0 |  |  |  |  |  |
|  | 63:32 |  |  |  | .ifRefFreq | CIF0/28 IF reference frequency in Hz.  The IF reference frequency field shall use the 64-bit, two’s-complement format.  This field has an integer and a fractional part with the radix point to the right of bit 20 in the second 32-bit word.  For real data samples it is in the range 0  to Fs/2, for complex data samples it is in the range -Fs/2 to +Fs/2. |
|  | 31:0 |  |  |  |  |  |
| 0/27 | 63:32 |  |  |  | .rfRefFreq | CIF0/27 RF reference frequency in Hz.  The RF reference frequency field shall use the 64-bit, two’s-complement format.  This field has an integer and a fractional part with the radix point to the right of bit 20 in the second 32-bit word. |
|  | 31:0 |  |  |  |  |  |
|  | 63:32 |  |  |  | .rfRefFreqOffset | CIF0/26 RF Frequency of Interest offset from RF Reference Frequency in Hz. The RF Reference Frequency Offset field shall use the 64-bit, two’s-complement format.  This field has an integer and a fractional part with the radix point to the right of bit 20 in the second 32-bit word. |
|  | 31:0 |  |  |  |  |  |
|  | 31:0 |  |  |  | .refLevel | CIF0/24  The upper 16 bits of this field are reserved and shall be set to zero. The Reference Level value shall be expressed in two’s-complement format in the lower 16 bits of this field. This field has an integer and a fractional part, with the radix point to the right of bit 7. |
|  | 63:32 |  |  |  | .ifBandOffset | CIF0/25 Offset of IF band center from ifRefFreq in Hz. The RF reference frequency field shall use the 64-bit, two’s-complement format.  This field has an integer and a fractional part with the radix point to the right of bit 20 in the second 32-bit word. Value may be postivie or negative. |
|  | 31:0 |  |  |  |  |  |
|  | 31:16 |  |  |  | Reserved | CIF0/24 |
|  | 15:0 |  |  |  | .refLevel | CIF0/24 Reference Level, units dBm. Reference Level value shall be expressed in two’s-complement format in the lower 16 bits of the Reference Level field. This subfield has an integer and a fractional part, with the radix point to the right of bit 7 of the subfield. Referemce Level relates digital signal amplitude to analog signal power. An analog Reference Point and location for the digital Described Signal must be defined in system documentation. The Reference Level is the AC power of a single analog sine wave at the reference point that produces a unit-scale digital sine wave as the Described Signal. Note that a unit scale sine wave for N-bit two's complement data is defined as one with amplitude ranging from -2^(N-1) to +2^(N-1), which exceeds the available range of an N-bit two's comlement number at its peak value. |
|  | 31:16 |  |  |  | .gain.stage2gain | CIF0/23 This field is unused in our implementation |
|  | 15:0 |  |  |  | .gain.stage1gain | CIF0/23 The Stage 1 Gain subfield shall be expressed in units of decibels (dB). The Stage 1 Gain value shall be expressed in two’s-complement format in the lower 16 bits of the Gain field. This subfield has an integer and a fractional part, with the radix point to the right of bit 7 of the subfield. Gain is defined as the ratio of Described Signal power (output) to signal power at the Reference Point (input), in dB. The Reference Point and Described Signal location must be defined in system documentation. Typical values are the antenna feed and ADC/DAC analog input/output. Gain may apply to pairs of analog signals, or pairs of digital signals, but not to mixed-format signal pairs. If digital signals have different digital resolution at the Refence Point and Described Signal, signal power at each location is normalized by the power of a full-scale sinusoid before calculating Gain. |
| 0/23 | 31:16 |  |  |  | .gain | Bits 31:16 (Sometimes called Stage 2 gain, or back-end gain) is not used in the Base Set and shall be set to all zeros. When used in an extension set it is measured in dB. This subfield has an integer and a fractional part, with the radix point to the right of bit 7 of the subfield. It's value ranges from -256 to +255 in 1/128 dB steps. |
|  | 15:0 |  |  |  |  | Bits 15:0 (Sometimes called Stage 1 gain, or front-end gain, or total gain) is present in  base Set Schedule Requests and Context Packets. It is measured in dB.  This subfield has an integer and a fractional part, with the radix point to the right of bit 7 of the subfield. It's value ranges from -256 to +255 in 1/128 dB steps. This sub-field is used in Schedule Requests and Context Packets for Rx data.When not used, e.g. Tx data or Rx data for systems that do not use gain to control signal amplitude into the ADC, it shall be set to all zeros. |
| 0/21 | 63:32 |  |  |  | .sampleRate | CIF0/21 The value of the Sample Rate field shall be expressed in units of Hertz. The Sample Rate field shall use the 64-bit, two’s-complement format shown in Figure 9.5.12-1. This field has an integer and a fractional part, with the radix point to the right of bit 20 in the second 32-bit word. |
|  | 31:0 |  |  |  |  |  |
|  | 31:20 |  |  |  | .sei.enables | CIF0/16 State and Event Indicator Field.  We will use the user-defined bits as follows: 7:2 => 000000; bit 1: 0 => this slot is not the first slot in the slot set, 1 => this slot is the first slot in the slot set; bit 0:  0 => this is not the last slot in the slot set, 1 => this is the last slot in the slot set.  Note, if there is only one slot in the slot set, then both bits will be set to 1.  The middle slots in the slot set will be indicated by 00 |
|  | 19:8 |  |  |  | .sei.indicators |  |
|  | 7:0 |  |  |  | .sei.userDefined |  |
| 0/16 | 31:0 |  |  |  | .sei | State and Event Indicator. Eight predefined indicator bits with corresponding enable bits, plus 8 user-defined bits. Bits 28 and 16 indicate whether AGC is in use. See [2] Table 9.10.8-1. Not currently in use. |
| 0/15 | 63:32 |  |  |  | .dataFormat | CIF0/15 Specifies the packing and content of the samples of the paired Data Packet Stream.  See below for more details for subfields of this field. |
|  | 31:0 |  |  |  |  |  |
| 1/30 | 31:16 |  |  |  | .polarization.tiltAngle | CIF 1/30,  16-bit 2's complement number with radix to the right of bit 29,  in radians. Antenna polarization  tilt angle, θ, on the Poincaré sphere. For θ=0 the polariztion ellipse major axis is horizontal, for θ=π/2 the polarization ellipse major axis is vertical. Note that the direction in which θ is measured, defined in [2,4], is not consistent with IEEE standards [3]. |
|  | 15:0 |  |  |  | .polarization.ellipticity | CIF 1/30 16-bit 2's complement number with radix to the right of bit 13, in radians. Antenna polarization eccentricity angle, χ, on the Poincaré sphere.  When χ=0 the signal is right-hand circularly polarized, χ=π/4 indicates linear polarization, and χ=π/2 indicates left-hand curcular polarization, as defined in [2,4]. Note that ellipticity in [2,4] is defined  from the point of view of an abserver at the receiver looking toward the transmitter, which makes the definitions of left- and right- handedness the reverse of IEEE standards [3]. |
| 1/29 | 31:16 |  |  |  | .pointing3d.pointingElevation_degrees | CIF1/29 Bits 31-16 - 16-bit 2's complement number with radix to the right of bit 23. It ranges from -90 to +90 degrees with minmum step size 1/128 degree. Define antenna boresight as the z-axis, the x axis is orthogonal to z and "horizontal" in the frame of reference defined by the antenna. The y axis points "up" in the antenna frame and is 90° clockwise from the x axis when looking out along boresight. Elevation is measured up (positive y direction) from the x-z plain to the pointing vector. |
|  | 15:0 |  |  |  | .pointing3d.pointingAzimuth_degrees | CIF1/29 bits 15:0 -  16-bit unsigned fixed-point number with radix to the right of bit 7, degrees. It ranges from 0 to 511.9921875 degrees with minimum step size 1/128 degree. Define antenna boresight as the z-axis, the x axis is orthogonal to z and "horizontal" in the frame of reference defined by the antenna. The y axis points "up" in the antenna frame and is 90° clockwise from the x axis when looking out along boresight.  Azimuth is measured in the x-z plain, between the projection of the pointing vector onto the x-z plain and boresight.  Positive azimuth angles are mesured clockwise from boresight when looking down (from positive y toward the x-z plain). |
| 1/26 | 31:16 |  |  |  | .spatialRefType | User Defined Spatial Identifier - not used |
|  | 15:4 |  |  |  |  | Reserved |
|  | 3:2 |  |  |  |  | Frame of Reference: 00 => NED, El above North-East plane, Az clockwise from true North when looking down, 01 => ECEF in VITA spec, not allowed by VITA 49.2, 10 => Platform Centered, elevation above Longitudinal-Transverse plane, azimuth clockwise from longitudeinal vector when looking down, 11 => Array Centered, elevation up from horizontal plane, azimuth in horizontal plain, clockwise from biresight when looking down. Not used in Base Set. |
|  | 1:0 |  |  |  |  | Beam Type - not used |
| 1/25 | 31:16 |  |  |  | .beamWidthHorizontal | CIF1/25 16-bit 2's complement with radix to the right of bit 23, horizontal beam width in degrees.The frame of Reference is aligned with the beam pointing frame of reference, i.e. horizontal beamwidth is measured parellel to the plane in which beam-pointing azimuth is measured and orthogonal to the beam pointing direction. |
|  | 15:0 |  |  |  | .beamWidthVertical | CIF1/25 16-bit 2's complement with radix to the right of bit 7, vertical beam width in degrees. With vertical   beamwidth measued orthogonal to horizontal beamwidth and orthogonal to the beam pointing direction. |
| 2/26 | 31:0 |  |  |  | .citedSid | CIF2/26 32-bit number with the stream ID of the associated data packet. |
| 2/8 | 31:16 |  |  |  | .modeId | CIF2/8 Reserved part of the Generic16 bit field. |
|  | 15:0 |  |  |  |  | CIF2/8 Mode ID: Used by Multi-Function Capability to indicate possible modes to the MFA. |
|  | 31:0 |  |  |  | .eventId | CIF2/7 The field is used by the Multi-Function Capability  as in the VITA 49.2 specification and is a generic16 bit field. |
| 2/6 | 31:0 |  |  |  | .funcPriorityId | CIF2/6 The Function Priority ID field shall convey the priority of an operation within a Command Packet via a Generic16 bit Identifier field. The field is interpreted as an unsigned integer with higher values indicating higher priority. |
| 3/21 | 63:32 |  |  |  | .dwell_femtoseconds | CIF3/21 Dwell shall use the Fractional Time format of Rule 9.7-1 (not the same as a fractional timestamp) It shall be a 64-bit two’s complement integer occupying two consecutive 32-bit words in the packet as shown in Figure 9.7-3. The most significant 32 bits shall be in the first of these two words. The LSB of the Dwell Fractional Time field shall be 1 femtosecond. Dwell value may range from 0 to ~9223 s (~154 minutes). |
|  | 31:0 |  |  |  |  |  |
|  | 63:32 |  |  |  | .jitter | CIF 3/20 Maximum magnitude of time error for time fields (other than timestamp) in Control Packet, expressed in Fractional Time Format (64-bit two's complement integer expressing time interval in femtoseconds) |
|  | 31:0 |  |  |  |  |  |
|  | 255:0 |  |  | 8 | .shortTermKey | 8  32 bit integers with transec key. |
| 4/29 | 31:16 |  |  |  | .rfFigureOfMerit_LowerBound | rfFigureOfMerit_LowerBound, subfield 31:16, two’s-complement format in the upper 16 bits of the field. This subfield has an integer and a fractional part with the radix point to the right of bit 23 of the subfield. It's value ranges from -256 to +255 in 1/128 dB or dB/K steps as appropriate. In Schedule Reqeust shall indicate the minimum acceptable EIRP on transmit in dBm, or G/T on receive in dB/K.   If the MFA cannot support service with EIRP or G/T at or above the Lower Bound, a schedule request shall be rejected. In Context or AckR this sub-field is not used and shall be set to 0. |
|  | 15:0 |  |  |  | .rfFigureOfMerit_Requested | rfFigureOfMerit_Requested subfield 15:0,  two’s-complement format in the lower 16 bits of the field. This subfield has an integer and a fractional part, with the radix point to the right of bit 7 of the subfield. It's value ranges from -256 to +255 in 1/128 dB or dB/K steps as appropriate. In Schedule Request shall indicate requested EIRP on transmit in dBm, or G/T on receive in dB/K. The MFA shall support the requested Tx service with EIRP as close as possible to the requested value without exceeding it. The MFA shall support the requested Rx service with G/T as close below the requested value as possible, and may support service with G/T above the requested value. In Context or AckR (if used) shall indicate value used (Context) or to be used (AckR). |
| 4/28 | 63:32 |  |  |  | .earlyStartTime | CIF 4/28 this field shall use the Fractional Time format of Rule 9.7-1 (not the same as a fractional timestamp) It shall be a 64-bit two’s complement integer occupying two consecutive 32-bit words in the packet as shown in Figure 9.7-3. The most significant 32 bits shall be in the first of these two words. The LSB of the Early Start Time Fractional Time field shall be 1 femtosecond. |
|  | 31:0 |  |  |  |  |  |
| 4/27 | 63:31 |  |  |  | .lateStartTime | CIF 4/27 this field shall use the Fractional Time format of Rule 9.7-1 (not the same as a fractional timestamp) It shall be a 64-bit two’s complement integer occupying two consecutive 32-bit words in the packet as shown in Figure 9.7-3. The most significant 32 bits shall be in the first of these two words. The LSB of the Late Start Time Fractional Time field shall be 1 femtosecond. |
|  | 31:0 |  |  |  |  |  |
| 4/26 | 31:0 |  |  |  | .rejectReason | 32 bit unsigned integer enumeration of reason that control was rejected. See Reject Reason Enumeration Tab. |
| 4/25 | 63:32 |  |  |  | .maxDataPacketDwell | CIF 4/25 MaxDataPacketDwell shall use the Fractional Time format of Rule 9.7-1 (not the same as a fractional timestamp) It shall be a 64-bit two’s complement integer occupying two consecutive 32-bit words in the packet as shown in Figure 9.7-3. The most significant 32 bits shall be in the first of these two words. The lsb of each word shall be on the right. The LSB of the Dwell Fractional Time field shall be 1 femtosecond. |
|  | 31:0 |  |  |  |  |  |
| 4/24 | 31:0 |  |  |  | .addressGroupIndex (AGI) | CIF 4/24 32-bit unsigned integer, Provides a look-up index that points to a collection of MFP or MFA address for data, control, and Ack packets associated with this Schedule Reqeust. That is one or more data packet stream(s) with SID matching the Control SID, or  SID's identified by the SID or index in the field (2/30) .citedSID. Plus Control, AckR and AckX packet streams with SID matching the Control SID.  The corresponding MFA addresses are in the same field (CIF 4, Bit 24) of the corresponding AckR packet. of one or more associated data streams. |
|  | 32*(3+N)-1 or 32*(3+2N)-1 depending    on structure implementation |  |  |  | .dataAddressStructure | Array of records with structure: |
|  |  |  |  |  |  | Word 1: Total Size of the Array in 32-bit words = 3+Nx2 (if SIDs are provided) or = 3+N (if SIDs are not provided), where N is the number of data streams |
|  |  |  |  |  |  | word 2: Header Size (8 bit) = 0, NumWords/Record (12 bits) = 1 or 2, NumRecords (12 bits) = N (variable) |
|  |  |  |  |  |  | word 3: Kind of like a CIF for this Array, bit 31 (MSB) may be 0 or 1 indicating whether SIDs are provided or should be obtained using the index in .citedSID, bit 30 = 1 indicating the mandatory (when this structure is used) MFP address indeces are present, and bits 29:0 = 0. |
|  |  |  |  |  |  | If word 3, bit 31 = 0 the remainder of this structure is N words containing 32-bit  unsigned integers |
|  |  |  |  |  |  | If word 3, bit 31 = 1 the remainder of this structuer is 2N words containing 32-bit unsigned integers. |
| 4/22 | 63:32 |  |  |  | .dataAddressTime | fractional time format (64-bit 2's complement number). |
|  | 31:0 |  |  |  |  |  |
| 4/21 | 31:16 |  |  |  | reserved |  |
| 4/21 | 15:0 |  |  |  | .txDigitalInputPower | CIF 4/21 subfield 15:0 shall indicate nominal power level of digital TX signal input to the MFA for transmission, in units of dBfs, where "full scale power" shall be defined as the power of a complex digital sinusoid with amplitude equal to full scale. This parameter shall be expressed in two’s-complement format in the lower 16 bits of the field. This subfield has an integer and a fractional part, with the radix point to the right of bit 7 of the subfield. It's value ranges from -256 to +255 in 1/128 dBfs. |
| Data Format Field (CIF 0/15) for Complex 16-bit data (Base Set Data Format) |  |  |  |  |  | Field Value 0xA00003CF 0x00000000 |
| Word # | Bit # | Sub-Field Value |  |  |  |  |
| 1 | 31 | 1 |  |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |
|  | 30:29 | 01 |  |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |
|  | 28:24 | 00000 |  |  | .dataFormat.dataItemFormat | 00000 => Data are signed fixed-point integers using the two's complement format. |
|  | 23 | 0 |  |  | .dataFormat.repeat | 0 => Sample Component repeating is not in use, 1 => Sample Component repeating is in use. |
|  | 22:20 | 000 |  |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. |
|  | 19:16 | 0000 |  |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. |
|  | 15:12 | 0000 |  |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |
|  | 11:6 | 001111 |  |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. |
|  | 5:0 | 001111 |  |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. |
| 2 | 31:16 | 0x0000 |  |  | .dataFormat.repeatCount | Not used |
|  | 15:0 | 0x0000 |  |  | .dataFormat.vectorSize | Not used |


## Reject Reason Enumeraton

| The Reject Reason Field  in AckR messages (CIF 4/16) indicates why a schedule request was rejected by the VAS. The first two sub-fields indicate the CIF (bits 31:29) and the CIF bit value (bits 28:24) of the parameter whose value resulted in rejection. If rejection is not tied to a specific parameter (e.g. Malformed Packet) the first 8 bits take on value '11100000'. |
|---|
| Bits 23:0 of the Reject Reason Field is an index into the Reject Reason Enumeration. The RREI index value is obtained by interpreting bit field as a  24-bit unsigned integer, with bit 23 as the MSB and bit 0 as the LSB. As indicated in the table below, higher index values are reserved for use by the MFA integrator to define MFA-specific values. |
| Baseline Reject Reason Field Contents Definition |
| Bit Number |
| 31:29 |
| 28:24 |
| 23:0 |
| RREI |
| 0 |
| 1 |
| 2 |
| 3 |
| 4 |
| 5 |
| 6 |
| 7 |
| 8 |
| 9 |
| 10 |
| 11 |
| 12 |
| 13 |
| 14 |
| 15 |
| 16 |
| 17 |
| 18 |
| 19 |
| 20:(2^23-1 = 8388607) |
| (2^23):(2^24-1) |


## Error Payload Fields

| Error Payload Fields |
|---|
| An error condition occurs when the MFA is not able to perform an activity scheduled by the VAS. The Error Payload Field  in AckX messages indicates the cause of an Error Condition, usually with reference to a particular Payload Field in the related Schedule Request. |
| Ref [2] defines a standard 32-bit Error Payload Field  used for every warning or error report. Bits 31:19 in the VITA 49.2 Error Payload Field are flags indicating particular errors [2]. In [2] bits 17:0 are Reserved or User Defined. In this Baseline packet packet standard bits 17:0 have been redefined as shown below. |
| Baseline Error Payload Field Contents Definition |
| Bit Number |
| 31 |
| 30 |
| 29 |
| 28 |
| 27 |
| 26 |
| 25 |
| 24 |
| 23 |
| 22 |
| 21 |
| 20 |
| 19 |
| 18 |
| 17:15 |
| 14:10 |
| 9:0 |
| The EEI is a 10-bit unsigned integer with bit 9 as the MSB and bit 0 as the LSB. Each EEI value points to a different element of the Error Enumeration. As shown, higher index values are reserved for use by the MFA integrator to indicate MFA-specific errors. |
| EEI |
| 0 |
| 1 |
| 2 |
| 3 |
| 4 |
| 5 |
| 6 |
| 7 |
| 8:511 |
| 512:1022 |


## Data Format

| Bit # | Bits Used | Default | Range | Designation | Function | Reference |
|---|---|---|---|---|---|---|
| Supported data formats are 16 bit and 8bit I&Q Signed Integers, values for payload format values are shown below. |  |  |  |  |  |  |
| The Data Packet Payload Format Field  (CIF 0, Bit 15) Definition  (Default = complex cartesian 16-bit signed integers) |  |  |  |  |  |  |
| 31 | B | 1 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | B | 01 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | B | 00000 |  | .dataFormat.dataItemFormat | Type of data items in the paired Data Packet Stream.  See table 1 below for the data item format codes. |  |
| 23 | B | 0 |  | .dataFormat.repeat | 0 => Sample Component repeating is not in use, 1 => Sample Component repeating is in use |  |
| 22:20 | B | 000 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | B | 0000 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | B | 0000 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | B | 001111 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | B | 001111 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | B | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time. |  |
| 15:0 | B | 0…0 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. |  |
| Data Packet Payload Format Field for .dataFormat Complex Cartesian 16-bit signed integer samples: (0x200003CF, 0x00000000) |  |  |  |  |  |  |
| 31 | B | 0 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | B | 01 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | B | 00000 |  | .dataFormat.dataItemFormat | Signed Fixed-Point |  |
| 23 | B | 0 |  | .dataFormat.repeat | 0 => Sample Compent repeating is not in use, 1 => Sample Component repeating is in use. |  |
| 22:20 | B | 000 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | B | 0000 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | B | 0000 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | B | 001111 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | B | 001111 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | B | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time.  leaving this at 0 and using v49.2 header packet size to determine number of samples. |  |
| 15:0 | B | 0…0 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field.   leaving this at 0 and using v49.2 header packet size to determine number of samples. |  |
| Data Packet Payload Format Field for .dataFormat Complex Cartesian 8-bit signed integer samples: (0xA00001C7, 0x00000000) |  |  |  |  |  |  |
| 31 | E | 1 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | E | 01 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | E | 00000 |  | .dataFormat.dataItemFormat | Indicate IEEE-754 Double-Precision Floating Point.  Type of data items in the paired Data Packet Stream.  See table 1 below for the data item format codes. |  |
| 23 | E | 0 |  | .dataFormat.repeat | 0 => Sample Compent repeating is not in use, 1 => Sample Component repeating is in use. |  |
| 22:20 | E | 000 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | E | 0000 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | E | 0000 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | E | 000111 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | E | 000111 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | E | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time. |  |
| 15:0 | E | 0…0 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. |  |
| Data Packet Payload Format Field for for arbitrary bit sequence treated as .dataFormat Real 1-bit unsigned integer samples Packed into 32-bit words: (0x90000000, 0x00000000) - Not currently supported by |  |  |  |  |  |  |
| 31 | E | 1 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | E | 00 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | E | 10000 |  | .dataFormat.dataItemFormat | Unsigned fixed-point single bit.  Type of data items in the paired Data Packet Stream.  See table 1 below for the data item format codes. |  |
| 23 | E | 0 |  | .dataFormat.repeat | 0 => Sample Compent repeating is not in use, 1 => Sample Component repeating is in use. |  |
| 22:20 | E | 0 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | E | 0 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | E | 0 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | E | 0 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | E | 0 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | E | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time. |  |
| 15:0 | E | 0…0 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. |  |
| Data Packet Payload Format Field for .dataFormat Complex Cartesian 32-bit Floating-point samples: (0x2E0007DF, 0x00000000) - Not currently supported by |  |  |  |  |  |  |
| 31 | E | 0 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | E | 01 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | E | 01110 |  | .dataFormat.dataItemFormat | Indicate IEEE-754 Single-Precision Floating Point.  Type of data items in the paired Data Packet Stream.  See table 1 below for the data item format codes. |  |
| 23 | E | 0 |  | .dataFormat.repeat | 0 => Sample Compent repeating is not in use, 1 => Sample Component repeating is in use |  |
| 22:20 | E | 000 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | E | 0000 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | E | 0000 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | E | 011111 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | E | 011111 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | E | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time. |  |
| 15:0 | E | 0…0 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. |  |
| Data Packet Payload Format Field for .dataFormat Complex Cartesian 64-bit Floating-point samples: (0x2F000FFF, 0x00000000) - Not currently supported by |  |  |  |  |  |  |
| 31 | E | 0 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | E | 01 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | E | 01111 |  | .dataFormat.dataItemFormat | Indicate IEEE-754 Double-Precision Floating Point.  Type of data items in the paired Data Packet Stream.  See table 1 below for the data item format codes. |  |
| 23 | E | 0 |  | .dataFormat.repeat | 0 => Sample Compent repeating is not in use, 1 => Sample Component repeating is in use. |  |
| 22:20 | E | 000 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | E | 0000 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | E | 0000 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | E | 111111 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | E | 111111 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | E | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time. |  |
| 15:0 | E | 0…0 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. |  |
| Data Packet Payload Format Field for .dataFormat 64-Channel Complex Cartesian 32-bit Floating-point samples with no channel tagging: (0x2E0007DF, 0x0000001F) - Not currently supported by |  |  |  |  |  |  |
| 31 | E | 0 |  | .dataFormat.packBit | 0 => Processing Efficient Packing, 1 => Link efficient packing |  |
| 30:29 | E | 01 |  | .dataFormat.realOrComplex | 00 => Real, 01 => Complex Cartesian, 10 => Complex Polar, 11 => Reserved |  |
| 28:24 | E | 01110 |  | .dataFormat.dataItemFormat | Indicate IEEE-754 Single-Precision Floating Point.  Type of data items in the paired Data Packet Stream.  See table 1 below for the data item format codes. |  |
| 23 | E | 0 |  | .dataFormat.repeat | 0 => Sample Compent repeating is not in use, 1 => Sample Component repeating is in use |  |
| 22:20 | E | 000 |  | .dataFormat.eventTagSize | Shall contain an unsigned number equal to the Event-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 19:16 | E | 0000 |  | .dataFormat.channelTagSize | Shall contain an unsigned number equal to the Channel-Tag size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 15:12 | E | 0000 |  | .dataFormat.dataItemFracSize | Shall apply specifically to the VRT Signed/Unsigned Fixed-Point Non-Normalized numeric formats. 0000 => for all other numeric formats, maintaining compatibility with V49.0. Shall express the number of bits in the fraction of a non-normalized number of the format “integer.fraction” where the total size of the number is given by the “Data Item Size” field.  The “Data Item Fraction Size” field shall not be greater than the Data Item Size – 1. |  |
| 11:6 | E | 011111 |  | .dataFormat.itemPackingFieldSize | Shall contain an unsigned number that is one less than the actual Item Packing Field size used in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 5:0 | E | 011111 |  | .dataFormat.dataItemSize | Shall contain an unsigned number that is one less than the actual Data Item size in the paired Data Packet Stream. The LSB of the field shall be the rightmost bit in the field. |  |
| 31:16 | E | 0…0 |  | .dataFormat.repeatCount | Shall contain an unsigned number that is one less than the actual Repeat Count used in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. The “Repeat Count” refers to either the Channel Repeating count or the Sample Component Repeating count. Only one of these repeat methods may be used at one time. |  |
| 15:0 | E | 000000000011111 |  | .dataFormat.vectorSize | Shall contain an unsigned number that is one less than the actual Vector size in the paired Data Packet Stream. The lsb of the field shall be the rightmost bit in the field. |  |
|  |  | Table 1: Data Item Formats (bits 28:24) |  |  |  |  |
|  |  | Decimal | Binary | Data Item Type |  |  |
|  |  | 0 | 00000 | Signed Fixed-Point |  |  |
|  |  | 1 | 00001 | Signed VRT, 1-bit exponent |  |  |
|  |  | 2 | 00010 | Signed VRT, 2-bit exponent |  |  |
|  |  | 3 | 00011 | Signed VRT, 3-bit exponent |  |  |
|  |  | 4 | 00100 | Signed VRT, 4-bit exponent |  |  |
|  |  | 5 | 00101 | Signed VRT, 5-bit exponent |  |  |
|  |  | 6 | 00110 | Signed VRT, 6-bit exponent |  |  |
|  |  | 7 | 00111 | Signed Fixed-Point Non-Normalized |  |  |
|  |  | 8 | 01000 | Reserved |  |  |
|  |  | 9 | 01001 | Reserved |  |  |
|  |  | 10 | 01010 | Reserved |  |  |
|  |  | 11 | 01011 | Reserved |  |  |
|  |  | 12 | 01100 | Reserved |  |  |
|  |  | 13 | 01101 | IEEE-754 Half-Precision Floating-Point |  |  |
|  |  | 14 | 01110 | IEEE-754 Single-Precision Floating-Point |  |  |
|  |  | 15 | 01111 | IEEE-754 Double-Precision Floating-Point |  |  |
|  |  | 16 | 10000 | Unsigned Fixed-Point |  |  |
|  |  | 17 | 10001 | Unsigned VRT, 1-bit exponent |  |  |
|  |  | 18 | 10010 | Unsigned VRT, 2-bit exponent |  |  |
|  |  | 19 | 10011 | Unsigned VRT, 3-bit exponent |  |  |
|  |  | 20 | 10100 | Unsigned VRT, 4-bit exponent |  |  |
|  |  | 21 | 10101 | Unsigned VRT, 5-bit exponent |  |  |
|  |  | 22 | 10110 | Unsigned VRT, 6-bit exponent |  |  |
|  |  | 23 | 10111 | Unsigned Fixed-Point Non-Normalized |  |  |
|  |  | 24 | 11000 | Reserved |  |  |
|  |  | 25 | 11001 | Reserved |  |  |
|  |  | 26 | 11010 | Reserved |  |  |
|  |  | 27 | 11011 | Reserved |  |  |
|  |  | 28 | 11100 | Reserved |  |  |
|  |  | 29 | 11101 | Reserved |  |  |
|  |  | 30 | 11110 | Reserved |  |  |
|  |  | 31 | 11111 | Reserved |  |  |


