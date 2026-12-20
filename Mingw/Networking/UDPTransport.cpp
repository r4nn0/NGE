
#include "UDPTransport.h"

#include <iostream>
#include <utility>

UDPTransport::UDPTransport()
    : m_Socket(m_Context)
{
}

UDPTransport::~UDPTransport()
{
    Stop();
}

bool UDPTransport::Start(uint16_t port)
{
    if (m_Running.load())
        return false;

    asio::error_code error;

    m_Context.restart();

    // Open IPv4 UDP socket.
    m_Socket.open(
        asio::ip::udp::v4(),
        error
    );

    if (error)
    {
        std::cerr << "Socket open failed: "
                  << error.message() << '\n';

        return false;
    }

    // Bind socket to local port.
    m_Socket.bind(
        Endpoint(asio::ip::udp::v4(), port),
        error
    );

    if (error)
    {
        std::cerr << "Socket bind failed: "
                  << error.message() << '\n';

        m_Socket.close();
        return false;
    }

    m_LocalPort = m_Socket.local_endpoint().port();

    m_Running.store(true);

    // Begin receiving packets.
    Receive();

    // Start networking thread.
    m_NetworkThread = std::thread([this]()
    {
        m_Context.run();
    });

    return true;
}

void UDPTransport::Stop()
{
    if (!m_Running.exchange(false))
        return;

    // Stop all asynchronous operations.
    m_Context.stop();

    // Wait for networking thread.
    if (m_NetworkThread.joinable())
        m_NetworkThread.join();

    asio::error_code error;

    m_Socket.close(error);

    m_LocalPort = 0;
}

void UDPTransport::Send(
    const std::vector<uint8_t>& data,
    const Endpoint& endpoint)
{
    if (!m_Running.load())
        return;

    // Keep packet memory alive until transmission completes.
    auto packet = std::make_shared<std::vector<uint8_t>>(data);

    asio::post(m_Context,
        [this, packet, endpoint]()
        {
            if (!m_Running.load())
                return;

            m_Socket.async_send_to(
                asio::buffer(*packet),
                endpoint,

                [packet](const asio::error_code& error,
                         std::size_t bytes)
                {
                    if (error)
                    {
                        std::cerr << "UDP send failed: "
                                  << error.message() << '\n';
                    }
                }
            );
        }
    );
}

void UDPTransport::Receive()
{
    if (!m_Running.load())
        return;

    m_Socket.async_receive_from(
        asio::buffer(m_ReceiveBuffer),
        m_ReceiveEndpoint,

        [this](const asio::error_code& error,
               std::size_t bytes)
        {
            if (error)
            {
                if (error != asio::error::operation_aborted)
                {
                    std::cerr << "UDP receive failed: "
                              << error.message() << '\n';
                }
            }
            else
            {
                if (m_ReceiveCallback)
                {
                    std::vector<uint8_t> packet(
                        m_ReceiveBuffer.begin(),
                        m_ReceiveBuffer.begin() + bytes
                    );

                    Endpoint sender = m_ReceiveEndpoint;

                    m_ReceiveCallback(packet, sender);
                }
            }

            // Continue receiving.
            if (m_Running.load())
                Receive();
        }
    );
}

void UDPTransport::SetReceiveCallback(
    ReceiveCallback callback)
{
    // Configure before Start().
    m_ReceiveCallback = std::move(callback);
}

uint16_t UDPTransport::GetLocalPort() const
{
    return m_LocalPort;
}

bool UDPTransport::IsRunning() const
{
    return m_Running.load();
}
