#include "Packet.h"

#include <cstring>
#include <vector>

std::vector<uint8_t> SerializeHeader(const PacketHeader& header)
{
    std::vector<uint8_t> data(sizeof(PacketHeader));

    std::memcpy(data.data(), &header, sizeof(PacketHeader));

    return data;
}

bool DeserializeHeader(
    const std::vector<uint8_t>& data,
    PacketHeader& header)
{
    if (data.size() < sizeof(PacketHeader))
        return false;

    std::memcpy(&header, data.data(), sizeof(PacketHeader));

    if (header.magic != 0x454E474E)
        return false;

    if (header.version != 1)
        return false;

    return true;
}