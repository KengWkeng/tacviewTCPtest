#include "tacview_tcp_sender.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

TacviewTCPSender::TacviewTCPSender() : 
    m_socket(INVALID_SOCKET), 
    m_connected(false),
    m_frameNumber(0.0),
    m_currentFrameData(""),
    m_frameReady(false),
    m_longitude(0.0),
    m_latitude(0.0),
    m_altitude(0.0),
    m_roll(0.0),
    m_pitch(0.0),
    m_yaw(0.0) {
    
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed with error: " << result << std::endl;
    }
}

TacviewTCPSender::~TacviewTCPSender() {
    disconnect();
    WSACleanup();
}

bool TacviewTCPSender::initializeAircraft(const std::string& aircraftName,
                                         const std::string& aircraftId,
                                         const std::string& color,
                                         const std::string& host,
                                         int port) {
    m_aircraftName = aircraftName;
    m_aircraftId = aircraftId;
    m_aircraftColor = color;

    // Create server socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed with error: " << WSAGetLastError() << std::endl;
        return false;
    }

    // Bind to port
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed with error: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        return false;
    }

    // Listen for connections
    if (listen(serverSocket, 1) == SOCKET_ERROR) {
        std::cerr << "Listen failed with error: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        return false;
    }

    std::cout << "Waiting for Tacview client to connect on port " << port << "..." << std::endl;

    // Accept connection from Tacview
    sockaddr_in clientAddr;
    int clientAddrLen = sizeof(clientAddr);
    m_socket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrLen);

    // Close server socket as we only need the client connection
    closesocket(serverSocket);

    if (m_socket == INVALID_SOCKET) {
        std::cerr << "Accept failed with error: " << WSAGetLastError() << std::endl;
        return false;
    }

    m_connected = true;

    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
    std::cout << "Tacview client connected from: " << clientIP << ":" << ntohs(clientAddr.sin_port) << std::endl;
    
    if (!sendHandshake()) {
        std::cerr << "Handshake failed" << std::endl;
        disconnect();
        return false;
    }
    
    if (!sendACMIHeader()) {
        std::cerr << "ACMI header send failed" << std::endl;
        disconnect();
        return false;
    }
    
    return true;
}

void TacviewTCPSender::disconnect() {
    if (m_socket != INVALID_SOCKET) {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }
    m_connected = false;
    std::cout << "Disconnected from Tacview server" << std::endl;
}

void TacviewTCPSender::startNewFrame() {
    m_frameNumber += 1.0;
    m_currentFrameData.clear();
    m_frameReady = false;
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "#" << m_frameNumber << "\n";
    m_currentFrameData = oss.str();
    
    std::cout << "Started new frame: " << m_frameNumber << std::endl;
}

void TacviewTCPSender::setTimestamp(double timestamp) {
    m_frameNumber = timestamp;
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "#" << m_frameNumber << "\n";
    
    size_t newlinePos = m_currentFrameData.find('\n');
    if (newlinePos != std::string::npos) {
        m_currentFrameData = oss.str() + m_currentFrameData.substr(newlinePos + 1);
    } else {
        m_currentFrameData = oss.str();
    }
    
    std::cout << "Set timestamp: " << timestamp << std::endl;
}

void TacviewTCPSender::setLongitude(double longitude) {
    m_longitude = longitude;
    std::cout << "Set longitude: " << longitude << std::endl;
}

void TacviewTCPSender::setLatitude(double latitude) {
    m_latitude = latitude;
    std::cout << "Set latitude: " << latitude << std::endl;
}

void TacviewTCPSender::setAltitude(double altitude) {
    m_altitude = altitude;
    std::cout << "Set altitude: " << altitude << " meters" << std::endl;
}

void TacviewTCPSender::setRoll(double roll) {
    m_roll = roll;
    std::cout << "Set roll: " << roll << " degrees" << std::endl;
}

void TacviewTCPSender::setPitch(double pitch) {
    m_pitch = pitch;
    std::cout << "Set pitch: " << pitch << " degrees" << std::endl;
}

void TacviewTCPSender::setYaw(double yaw) {
    m_yaw = yaw;
    std::cout << "Set yaw: " << yaw << " degrees" << std::endl;
}

bool TacviewTCPSender::finishFrameAndSend() {
    if (!m_connected) {
        std::cerr << "Not connected to server" << std::endl;
        return false;
    }
    
    std::ostringstream frameData;
    frameData << m_aircraftId << ",T=" 
              << std::fixed << std::setprecision(4) << m_longitude << "|"
              << std::fixed << std::setprecision(4) << m_latitude << "|"
              << std::fixed << std::setprecision(2) << m_altitude << "|"
              << std::fixed << std::setprecision(6) << m_roll << "|"
              << std::fixed << std::setprecision(6) << m_pitch << "|"
              << std::fixed << std::setprecision(1) << m_yaw
              << ",Name=" << m_aircraftName
              << ",Color=" << m_aircraftColor << "\n";
    
    m_currentFrameData += frameData.str();
    m_frameReady = true;
    
    if (send(m_socket, m_currentFrameData.c_str(), static_cast<int>(m_currentFrameData.length()), 0) == SOCKET_ERROR) {
        std::cerr << "Send failed with error: " << WSAGetLastError() << std::endl;
        return false;
    }
    
    std::cout << "Frame " << m_frameNumber << " sent successfully" << std::endl;
    std::cout << "Data: " << m_currentFrameData << std::endl;
    
    return true;
}

bool TacviewTCPSender::sendHandshake() {
    // Create handshake data exactly like Python version
    std::string handshake = "XtraLib.Stream.0\nTacview.RealTimeTelemetry.0\nHost username\n";
    handshake += '\0';  // Add null terminator

    std::cout << "Sending handshake (" << handshake.length() << " bytes)" << std::endl;

    if (send(m_socket, handshake.c_str(), static_cast<int>(handshake.length()), 0) == SOCKET_ERROR) {
        std::cerr << "Handshake send failed with error: " << WSAGetLastError() << std::endl;
        return false;
    }

    std::cout << "Handshake sent, waiting for response..." << std::endl;

    // Give Tacview some time to respond
    Sleep(100);

    char buffer[1024];
    int bytesReceived = recv(m_socket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived == SOCKET_ERROR) {
        std::cerr << "Handshake receive failed with error: " << WSAGetLastError() << std::endl;
        return false;
    }

    if (bytesReceived == 0) {
        std::cerr << "Connection closed by Tacview during handshake" << std::endl;
        return false;
    }

    buffer[bytesReceived] = '\0';
    std::string response(buffer);

    std::cout << "Received handshake response (" << bytesReceived << " bytes): " << response << std::endl;

    if (response.find("XtraLib.Stream.0") == std::string::npos) {
        std::cerr << "Invalid handshake response - expected XtraLib.Stream.0" << std::endl;
        return false;
    }

    std::cout << "Handshake successful" << std::endl;
    return true;
}

bool TacviewTCPSender::sendACMIHeader() {
    std::time_t now = std::time(nullptr);
    std::tm* utc_tm = std::gmtime(&now);
    
    std::ostringstream header;
    header << "FileType=text/acmi/tacview\n"
           << "FileVersion=2.2\n"
           << "0,ReferenceTime=" << std::put_time(utc_tm, "%Y-%m-%dT%H:%M:%SZ") << "\n"
           << "0,RecordingTime=" << std::put_time(utc_tm, "%Y-%m-%dT%H:%M:%SZ") << "\n"
           << "0,Title=C++ TCP Tacview Test\n"
           << "0,DataRecorder=TacviewTCPSender 1.0.0\n"
           << "0,DataSource=C++ Test Application\n"
           << "0,Author=C++ Developer\n"
           << "0,ReferenceLongitude=37\n"
           << "0,ReferenceLatitude=37\n";
    
    std::string headerStr = header.str();
    
    if (send(m_socket, headerStr.c_str(), static_cast<int>(headerStr.length()), 0) == SOCKET_ERROR) {
        std::cerr << "ACMI header send failed with error: " << WSAGetLastError() << std::endl;
        return false;
    }
    
    std::cout << "ACMI header sent successfully" << std::endl;
    return true;
}

bool TacviewTCPSender::isConnected() const {
    return m_connected;
}

double TacviewTCPSender::getCurrentFrame() const {
    return m_frameNumber;
}
