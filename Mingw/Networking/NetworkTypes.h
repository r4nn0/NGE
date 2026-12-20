
#pragma once

#include <cstdint>

enum class NetworkRole : uint8_t
{
    None,
    Host,
    Client
};

enum class NetworkState : uint8_t
{
    Disconnected,
    Initializing,
    Connecting,
    Connected,
    Disconnecting
};

enum class NetworkEventType : uint8_t
{
    Connected,
    Disconnected,
    PlayerJoined,
    PlayerLeft
};

using PeerID = uint32_t;
using NetworkID = uint32_t;
