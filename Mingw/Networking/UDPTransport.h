
#pragma once

#include <asio.hpp>

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <thread>
#include <vector>

class UDPTransport
{
public:

    using Endpoint = asio::ip::udp::endpoint;

    using ReceiveCallback = std::function<void(
        const std::vector<uint8_t>&,
        const Endpoint&
    )>;

    UDPTransport();
    ~UDPTransport();

    UDPTransport(const UDPTransport&) = delete;
    UDPTransport& operator=(const UDPTransport&) = delete;

    bool Start(uint16_t port);

    void Stop();

    void Send(
        const std::vector<uint8_t>& data,
        const Endpoint& endpoint
    );

    void SetReceiveCallback(ReceiveCallback callback);

    uint16_t GetLocalPort() const;

    bool IsRunning() const;

private:

    void Receive();

    asio::io_context m_Context;

    asio::ip::udp::socket m_Socket;

    Endpoint m_ReceiveEndpoint;

    std::array<uint8_t, 65536> m_ReceiveBuffer{};

    ReceiveCallback m_ReceiveCallback;

    std::thread m_NetworkThread;

    std::atomic<bool> m_Running{ false };

    uint16_t m_LocalPort = 0;
};
