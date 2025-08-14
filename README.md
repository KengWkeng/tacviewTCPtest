# Tacview TCP Test Project

This project demonstrates how to send aircraft telemetry data to Tacview using TCP communication in C++.

## Project Structure

- `tacview_tcp_sender.h` - Header file for the TacviewTCPSender class
- `tacview_tcp_sender.cpp` - Implementation of the TCP sender module
- `tacviewTCPtest.cpp` - Main program demonstrating usage
- `tacviewTCPtest.h` - Main program header
- `CMakeLists.txt` - CMake build configuration

## Features

### TacviewTCPSender Class
- **TCP Connection Management**: Establishes and manages TCP connection to Tacview
- **ACMI Protocol Support**: Implements Tacview ACMI 2.2 format
- **Real-time Data Streaming**: Sends aircraft position and attitude data in real-time
- **Error Handling**: Comprehensive error checking and reporting

### Main Program
- **Random Flight Simulation**: Generates realistic aircraft movement patterns
- **Continuous Data Streaming**: Sends data frames every second
- **Debug Output**: Detailed console output for monitoring

## Usage Instructions

### 1. Setup Tacview Server
1. Launch Tacview application
2. Go to `Options` -> `Telemetry`
3. Enable `Real-time telemetry`
4. Set `Port` to `5555`
5. Click `Start Server` or ensure Tacview is listening on port 5555

### 2. Build and Run
```bash
# Build the project
mkdir build
cd build
cmake ..
cmake --build .

# Run the executable
./tacviewTCPtest
```

### 3. Expected Output
```
=== Tacview TCP Test Program ===
Initializing aircraft and connecting to Tacview server...
Connected to Tacview server 127.0.0.1:5555
Handshake successful
ACMI header sent successfully
Connection successful! Starting telemetry data transmission...
Press Ctrl+C to stop program
Started new frame: 1.00
Set longitude: 123.4001
Set latitude: 25.4998
Set altitude: 5010.26 meters
Set roll: 2.3 degrees
Set pitch: -0.8 degrees
Set yaw: 358.5 degrees
Frame 1.00 sent successfully
...
```

## API Reference

### TacviewTCPSender Class Methods

#### Initialization
- `TacviewTCPSender()` - Constructor
- `~TacviewTCPSender()` - Destructor
- `bool initializeAircraft(name, id, color, host, port)` - Initialize aircraft and connect

#### Data Frame Management
- `void startNewFrame()` - Begin new data frame
- `void setTimestamp(double timestamp)` - Set frame timestamp
- `bool finishFrameAndSend()` - Complete and send frame

#### Position and Attitude
- `void setLongitude(double longitude)` - Set longitude in degrees
- `void setLatitude(double latitude)` - Set latitude in degrees  
- `void setAltitude(double altitude)` - Set altitude in meters MSL
- `void setRoll(double roll)` - Set roll angle in degrees
- `void setPitch(double pitch)` - Set pitch angle in degrees
- `void setYaw(double yaw)` - Set yaw angle in degrees

#### Utility
- `bool isConnected()` - Check connection status
- `double getCurrentFrame()` - Get current frame number
- `void disconnect()` - Close connection

## Data Format

The program sends data in Tacview ACMI 2.2 format:
```
#1.00
A0100,T=123.4001|25.4998|5010.26|2.300000|-0.800000|358.5,Name=F16,Color=Red
```

Where:
- `#1.00` - Frame timestamp
- `A0100` - Aircraft ID
- `T=` - Transform data (Longitude|Latitude|Altitude|Roll|Pitch|Yaw)
- `Name=F16` - Aircraft name
- `Color=Red` - Aircraft color

## Troubleshooting

### Connection Errors
- **Error 10061**: Connection refused - Tacview server not running or not listening on port 5555
- **Error 10060**: Connection timeout - Check firewall settings
- **Invalid IP address**: Ensure using correct IP format (e.g., "127.0.0.1")

### Build Errors
- Ensure Visual Studio 2022 with C++20 support is installed
- Verify CMake version 3.8 or higher
- Check that Winsock2 libraries are available

## Requirements

- Windows 10/11
- Visual Studio 2022 with C++20 support
- CMake 3.8+
- Tacview (for receiving data)
- Winsock2 (included with Windows)

## License

This project is provided as-is for educational and testing purposes.
