
#pragma once
#include <winsock2.h>
#include "NetworkTypes.h"
#include "UDPTransport.h"
#include "Packet.h"
#include <iostream>
#include <deque>
#include <mutex>
#include <vector>
#include <cstdint>
#include <string>

class NetworkManager
{
public:

    NetworkManager() = default;
    ~NetworkManager();

    NetworkManager(const NetworkManager&) = delete;
    NetworkManager& operator=(const NetworkManager&) = delete;

    bool Initialize(uint16_t);

    void Shutdown();

    void Update(float deltaTime);

    bool Host(uint32_t maxPlayers);

    bool Join(const std::string& roomCode);

    void Disconnect();

    bool IsInitialized() const;
    bool IsConnected() const;
    bool IsHost() const;
    void DiscoverHosts();

    NetworkRole GetRole() const;
    NetworkState GetState() const;

private:

    bool m_Initialized = false;

    NetworkRole m_Role = NetworkRole::None;
    NetworkState m_State = NetworkState::Disconnected;

    uint32_t m_MaxPlayers = 0;

    UDPTransport::Endpoint m_PeerEndpoint;
    bool m_HasPeer = false;

    struct IncomingPacket{
        std::vector<uint8_t> data;
        UDPTransport::Endpoint sender;
    };

    void OnPacketReceived(
        const std::vector<uint8_t>& data,
        const UDPTransport::Endpoint& sender
    );

    void ProcessPacket(const IncomingPacket& packet);

    UDPTransport m_UDPTransport;

    std::mutex m_IncomingMutex;
    std::deque<IncomingPacket> m_IncomingPackets;
};
