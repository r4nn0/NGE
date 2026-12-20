
#include "NetworkManager.h"

NetworkManager::~NetworkManager()
{
    Shutdown();
}

bool NetworkManager::Initialize(uint16_t port)
{
    if (m_Initialized)
        return true;

    m_UDPTransport.SetReceiveCallback(
        [this](const std::vector<uint8_t>& data,
               const UDPTransport::Endpoint& sender)
        {
            OnPacketReceived(data, sender);
        }
    );

    if (!m_UDPTransport.Start(port))
        return false;

    m_Initialized = true;
    return true;
}

void NetworkManager::Shutdown()
{
    if (!m_Initialized)
        return;

    Disconnect();

    m_UDPTransport.Stop();

    {
        std::lock_guard<std::mutex> lock(m_IncomingMutex);
        m_IncomingPackets.clear();
    }

    m_Initialized = false;
}
void NetworkManager::ProcessPacket(const IncomingPacket& packet)
{
    PacketHeader header;

    if (!DeserializeHeader(packet.data, header))
    {
        std::cout << "Received invalid packet\n";
        return;
    }

    switch (header.type)
    {
        case PacketType::DiscoveryRequest:{
            if (m_Role != NetworkRole::Host)
                break;

            PacketHeader response;
            response.type = PacketType::HostAdvertisement;

            m_UDPTransport.Send(
                SerializeHeader(response),
                packet.sender
            );

            std::cout << "Host discovery request received!\n";
            break;
        }
        case PacketType::HostAdvertisement:
        {
            if (m_Role != NetworkRole::Client ||
                m_State != NetworkState::Connecting)
                break;

            std::cout << "Host found! Sending connection request...\n";

            m_PeerEndpoint = packet.sender;
            m_HasPeer = true;

            PacketHeader request;
            request.type = PacketType::ConnectRequest;

            m_UDPTransport.Send(
                SerializeHeader(request),
                m_PeerEndpoint
            );

            break;
        }
        case PacketType::ConnectRequest:
        {
            if (m_Role != NetworkRole::Host)
                break;

            // Our initial implementation supports one remote player.
            if (m_HasPeer)
            {
                std::cout << "Host is already occupied\n";
                break;
            }

            m_PeerEndpoint = packet.sender;
            m_HasPeer = true;

            PacketHeader response;
            response.type = PacketType::ConnectAccept;

            m_UDPTransport.Send(
                SerializeHeader(response),
                m_PeerEndpoint
            );

            m_State = NetworkState::Connected;

            std::cout << "Player connected!\n";
            break;
        }

        case PacketType::ConnectAccept:
        {
            if (m_Role != NetworkRole::Client ||
                m_State != NetworkState::Connecting ||
               !m_HasPeer || packet.sender != m_PeerEndpoint)
                break;

            m_State = NetworkState::Connected;

            std::cout << "Successfully connected to host!\n";
            break;
        }

        case PacketType::Disconnect:
            std::cout << "Disconnect packet received!\n";
            break;

        case PacketType::Ping:
            std::cout << "Ping received!\n";
            break;

        case PacketType::Pong:
            std::cout << "Pong received!\n";
            break;

        default:
            std::cout << "Unknown packet type\n";
            break;
    }
}
void NetworkManager::Update(float deltaTime)
{
    std::deque<IncomingPacket> packets;

    {
        std::lock_guard<std::mutex> lock(m_IncomingMutex);
        packets.swap(m_IncomingPackets);
    }

    for (const IncomingPacket& packet : packets)
    {
        ProcessPacket(packet);
    }
}

bool NetworkManager::Host(uint32_t maxPlayers)
{
    if (!m_Initialized)
        return false;

    if (m_State != NetworkState::Disconnected)
        return false;

    if (maxPlayers < 2)
        return false;

    m_MaxPlayers = maxPlayers;

    m_Role = NetworkRole::Host;
    m_State = NetworkState::Initializing;

    // UDP transport initialization will go here.

    return true;
}

bool NetworkManager::Join(const std::string& roomCode)
{
    if (!m_Initialized || m_State != NetworkState::Disconnected)
        return false;
    
    (void)roomCode;

    m_Role = NetworkRole::Client;
    m_State = NetworkState::Connecting;

    DiscoverHosts();

    return true;
}

void NetworkManager::Disconnect()
{
    if (m_State == NetworkState::Disconnected)
        return;

    m_State = NetworkState::Disconnecting;

    // Close connections.
    // Stop transports.
    // Clear peers.

    m_Role = NetworkRole::None;
    m_MaxPlayers = 0;

    m_State = NetworkState::Disconnected;
}

bool NetworkManager::IsInitialized() const
{
    return m_Initialized;
}

bool NetworkManager::IsConnected() const
{
    return m_State == NetworkState::Connected;
}

bool NetworkManager::IsHost() const
{
    return m_Role == NetworkRole::Host;
}

NetworkRole NetworkManager::GetRole() const
{
    return m_Role;
}

NetworkState NetworkManager::GetState() const
{
    return m_State;
}
void NetworkManager::OnPacketReceived(
    const std::vector<uint8_t>& data,
    const UDPTransport::Endpoint& sender)
{
    std::lock_guard<std::mutex> lock(m_IncomingMutex);

    m_IncomingPackets.push_back({ data, sender });
}
void NetworkManager::DiscoverHosts()
{
    PacketHeader header;
    header.type = PacketType::DiscoveryRequest;

    auto packet = SerializeHeader(header);

    UDPTransport::Endpoint endpoint(
        asio::ip::address_v4::loopback(),
        27015
    );

    m_UDPTransport.Send(packet, endpoint);
}