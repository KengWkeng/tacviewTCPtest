#pragma once

#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

/**
 * TacviewTCPSender class for sending aircraft telemetry data to Tacview via TCP
 *
 * Usage:
 * 1. Create TacviewTCPSender object
 * 2. Call initializeAircraft() to initialize aircraft info and connect to server
 * 3. Loop to send data:
 *    - startNewFrame() to begin new data frame
 *    - setTimestamp() to set timestamp (optional)
 *    - setLongitude(), setLatitude(), setAltitude() to set position
 *    - setRoll(), setPitch(), setYaw() to set attitude
 *    - finishFrameAndSend() to complete and send data frame
 */
class TacviewTCPSender {
public:
    /**
     * Constructor - initializes Winsock and member variables
     */
    TacviewTCPSender();

    /**
     * Destructor - cleans up resources and closes connection
     */
    ~TacviewTCPSender();

    /**
     * Initialize aircraft info and start TCP server (waits for Tacview to connect)
     * @param aircraftName Aircraft name (e.g. "F16")
     * @param aircraftId Aircraft ID (e.g. "A0100")
     * @param color Aircraft color (e.g. "Red", "Blue")
     * @param host Not used (server binds to all interfaces)
     * @param port Port to listen on (default 5555)
     * @return true on success, false on failure
     */
    bool initializeAircraft(const std::string& aircraftName,
                           const std::string& aircraftId,
                           const std::string& color = "Red",
                           const std::string& host = "127.0.0.1",
                           int port = 5555);

    /**
     * Disconnect from server
     */
    void disconnect();

    /**
     * Start new data frame - auto-increments frame number and clears current frame data
     */
    void startNewFrame();

    /**
     * Set timestamp for current frame
     * @param timestamp Timestamp in seconds
     */
    void setTimestamp(double timestamp);

    /**
     * Set longitude
     * @param longitude Longitude in degrees
     */
    void setLongitude(double longitude);

    /**
     * Set latitude
     * @param latitude Latitude in degrees
     */
    void setLatitude(double latitude);

    /**
     * Set altitude
     * @param altitude Altitude in meters (MSL)
     */
    void setAltitude(double altitude);

    /**
     * Set roll angle
     * @param roll Roll angle in degrees (positive = right roll)
     */
    void setRoll(double roll);

    /**
     * Set pitch angle
     * @param pitch Pitch angle in degrees (positive = nose up)
     */
    void setPitch(double pitch);

    /**
     * Set yaw angle
     * @param yaw Yaw angle in degrees (clockwise relative to true north)
     */
    void setYaw(double yaw);

    /**
     * Complete current frame data and send to server
     * @return true on success, false on failure
     */
    bool finishFrameAndSend();

    /**
     * Check if connected to server
     * @return true if connected, false if not connected
     */
    bool isConnected() const;

    /**
     * Get current frame number
     * @return Current frame number
     */
    double getCurrentFrame() const;

private:
    // TCP socket related
    SOCKET m_socket;
    bool m_connected;

    // Aircraft information
    std::string m_aircraftName;
    std::string m_aircraftId;
    std::string m_aircraftColor;

    // Current frame data
    double m_frameNumber;
    std::string m_currentFrameData;
    bool m_frameReady;

    // Aircraft state data
    double m_longitude;
    double m_latitude;
    double m_altitude;
    double m_roll;
    double m_pitch;
    double m_yaw;

    /**
     * Send handshake information
     * @return true on success, false on failure
     */
    bool sendHandshake();

    /**
     * Send ACMI header information
     * @return true on success, false on failure
     */
    bool sendACMIHeader();
};
