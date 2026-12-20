#pragma once

#include <cstdint>
#include <vector>
enum class PacketType : uint8_t
{
    DiscoveryRequest = 1,
    HostAdvertisement = 2,
    ConnectRequest = 3,
    ConnectAccept = 4,
    Disconnect = 5,
    Ping = 6,
    Pong = 7
};

struct PacketHeader
{
    uint32_t magic = 0x454E474E; // "ENGN"
    uint8_t version = 1;
    PacketType type;
};
std::vector<uint8_t> SerializeHeader(const PacketHeader& header);

bool DeserializeHeader(const std::vector<uint8_t>& data, PacketHeader& header);