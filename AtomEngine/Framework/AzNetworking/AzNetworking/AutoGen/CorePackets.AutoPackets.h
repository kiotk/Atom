/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

#include <AzCore/Preprocessor/Enum.h>
#include <AzCore/RTTI/TypeInfo.h>
#include <AzNetworking/PacketLayer/IPacket.h>
#include <AzNetworking/Serialization/ISerializer.h>
#include <AzNetworking/ConnectionLayer/IConnection.h>
#include <AzNetworking/DataStructures/ByteBuffer.h>

namespace CorePackets
{
    AZ_ENUM_CLASS_WITH_UNDERLYING_TYPE(PacketType, int32_t
    ,   (START, aznumeric_cast<int32_t>(0))
    ,   InitiateConnectionPacket
    ,   ConnectionHandshakePacket
    ,   TerminateConnectionPacket
    ,   HeartbeatPacket
    ,   FragmentedPacket
    ,   MAX
    );

    //! @class InitiateConnectionPacket
    //! @brief This packet is used to initiate a new connection.
    class InitiateConnectionPacket final
        : public AzNetworking::IPacket
    {
    public:
        static constexpr AzNetworking::PacketType Type = aznumeric_cast<AzNetworking::PacketType>(PacketType::InitiateConnectionPacket);

        InitiateConnectionPacket() = default;
        explicit InitiateConnectionPacket
        (
            AzNetworking::UdpPacketEncodingBuffer handshakeBuffer
        );
        ~InitiateConnectionPacket() override = default;

        //! Equality operator, returns true if the current instance is equal to rhs.
        //! @param rhs the InitiateConnectionPacket instance to test for equality against
        //! @return boolean true if equal, false if not
        bool operator ==(const InitiateConnectionPacket& rhs) const;

        //! Inequality operator, returns true if the current instance is not equal to rhs.
        //! @param rhs the InitiateConnectionPacket instance to test for inequality against
        //! @return boolean false if equal, true if not equal
        bool operator !=(const InitiateConnectionPacket& rhs) const;

        //! Sets the value of handshakeBuffer.
        //! @param value the value to set handshakeBuffer to
        void SetHandshakeBuffer(const AzNetworking::UdpPacketEncodingBuffer& value);

        //! Gets the value of handshakeBuffer.
        //! @return the value of handshakeBuffer
        const AzNetworking::UdpPacketEncodingBuffer& GetHandshakeBuffer() const;

        //! Retrieves a non-const reference to the value of handshakeBuffer
        //! @return a non-const reference to the value of handshakeBuffer
        AzNetworking::UdpPacketEncodingBuffer& ModifyHandshakeBuffer();

        //! IPacket interface
        //! @{
        AzNetworking::PacketType GetPacketType() const override;
        AZStd::unique_ptr<AzNetworking::IPacket> Clone() const override;
        bool Serialize(AzNetworking::ISerializer& serializer) override;
        //! @}

    private:

        AzNetworking::UdpPacketEncodingBuffer m_handshakeBuffer;
    };

    //! @class ConnectionHandshakePacket
    //! @brief This packet is used to negotiate the handshake of a new connection.
    class ConnectionHandshakePacket final
        : public AzNetworking::IPacket
    {
    public:
        static constexpr AzNetworking::PacketType Type = aznumeric_cast<AzNetworking::PacketType>(PacketType::ConnectionHandshakePacket);

        ConnectionHandshakePacket() = default;
        explicit ConnectionHandshakePacket
        (
            AzNetworking::UdpPacketEncodingBuffer handshakeBuffer
        );
        ~ConnectionHandshakePacket() override = default;

        //! Equality operator, returns true if the current instance is equal to rhs.
        //! @param rhs the ConnectionHandshakePacket instance to test for equality against
        //! @return boolean true if equal, false if not
        bool operator ==(const ConnectionHandshakePacket& rhs) const;

        //! Inequality operator, returns true if the current instance is not equal to rhs.
        //! @param rhs the ConnectionHandshakePacket instance to test for inequality against
        //! @return boolean false if equal, true if not equal
        bool operator !=(const ConnectionHandshakePacket& rhs) const;

        //! Sets the value of handshakeBuffer.
        //! @param value the value to set handshakeBuffer to
        void SetHandshakeBuffer(const AzNetworking::UdpPacketEncodingBuffer& value);

        //! Gets the value of handshakeBuffer.
        //! @return the value of handshakeBuffer
        const AzNetworking::UdpPacketEncodingBuffer& GetHandshakeBuffer() const;

        //! Retrieves a non-const reference to the value of handshakeBuffer
        //! @return a non-const reference to the value of handshakeBuffer
        AzNetworking::UdpPacketEncodingBuffer& ModifyHandshakeBuffer();

        //! IPacket interface
        //! @{
        AzNetworking::PacketType GetPacketType() const override;
        AZStd::unique_ptr<AzNetworking::IPacket> Clone() const override;
        bool Serialize(AzNetworking::ISerializer& serializer) override;
        //! @}

    private:

        AzNetworking::UdpPacketEncodingBuffer m_handshakeBuffer;
    };

    //! @class TerminateConnectionPacket
    //! @brief This packet is used to gracefully terminate an existing connection.
    class TerminateConnectionPacket final
        : public AzNetworking::IPacket
    {
    public:
        static constexpr AzNetworking::PacketType Type = aznumeric_cast<AzNetworking::PacketType>(PacketType::TerminateConnectionPacket);

        TerminateConnectionPacket() = default;
        explicit TerminateConnectionPacket
        (
            AzNetworking::DisconnectReason disconnectReason
        );
        ~TerminateConnectionPacket() override = default;

        //! Equality operator, returns true if the current instance is equal to rhs.
        //! @param rhs the TerminateConnectionPacket instance to test for equality against
        //! @return boolean true if equal, false if not
        bool operator ==(const TerminateConnectionPacket& rhs) const;

        //! Inequality operator, returns true if the current instance is not equal to rhs.
        //! @param rhs the TerminateConnectionPacket instance to test for inequality against
        //! @return boolean false if equal, true if not equal
        bool operator !=(const TerminateConnectionPacket& rhs) const;

        //! Sets the value of disconnectReason.
        //! @param value the value to set disconnectReason to
        void SetDisconnectReason(const AzNetworking::DisconnectReason& value);

        //! Gets the value of disconnectReason.
        //! @return the value of disconnectReason
        const AzNetworking::DisconnectReason& GetDisconnectReason() const;

        //! Retrieves a non-const reference to the value of disconnectReason
        //! @return a non-const reference to the value of disconnectReason
        AzNetworking::DisconnectReason& ModifyDisconnectReason();

        //! IPacket interface
        //! @{
        AzNetworking::PacketType GetPacketType() const override;
        AZStd::unique_ptr<AzNetworking::IPacket> Clone() const override;
        bool Serialize(AzNetworking::ISerializer& serializer) override;
        //! @}

    private:

        AzNetworking::DisconnectReason m_disconnectReason = AzNetworking::DisconnectReason::None;
    };

    //! @class HeartbeatPacket
    //! @brief This packet is used to keep an established connection alive.
    class HeartbeatPacket final
        : public AzNetworking::IPacket
    {
    public:
        static constexpr AzNetworking::PacketType Type = aznumeric_cast<AzNetworking::PacketType>(PacketType::HeartbeatPacket);

        HeartbeatPacket() = default;
        explicit HeartbeatPacket
        (
            bool requestResponse
        );
        ~HeartbeatPacket() override = default;

        //! Equality operator, returns true if the current instance is equal to rhs.
        //! @param rhs the HeartbeatPacket instance to test for equality against
        //! @return boolean true if equal, false if not
        bool operator ==(const HeartbeatPacket& rhs) const;

        //! Inequality operator, returns true if the current instance is not equal to rhs.
        //! @param rhs the HeartbeatPacket instance to test for inequality against
        //! @return boolean false if equal, true if not equal
        bool operator !=(const HeartbeatPacket& rhs) const;

        //! Sets the value of requestResponse.
        //! @param value the value to set requestResponse to
        void SetRequestResponse(const bool& value);

        //! Gets the value of requestResponse.
        //! @return the value of requestResponse
        const bool& GetRequestResponse() const;

        //! Retrieves a non-const reference to the value of requestResponse
        //! @return a non-const reference to the value of requestResponse
        bool& ModifyRequestResponse();

        //! IPacket interface
        //! @{
        AzNetworking::PacketType GetPacketType() const override;
        AZStd::unique_ptr<AzNetworking::IPacket> Clone() const override;
        bool Serialize(AzNetworking::ISerializer& serializer) override;
        //! @}

    private:

        bool m_requestResponse = false;
    };

    //! @class FragmentedPacket
    //! @brief This packet is used to segment a packet that exceeds a connections MTU.
    class FragmentedPacket final
        : public AzNetworking::IPacket
    {
    public:
        static constexpr AzNetworking::PacketType Type = aznumeric_cast<AzNetworking::PacketType>(PacketType::FragmentedPacket);

        FragmentedPacket() = default;
        explicit FragmentedPacket
        (
            AzNetworking::SequenceId unfragmentedSequence
        ,   AzNetworking::SequenceId fragmentSequence
        ,   uint8_t chunkIndex
        ,   uint8_t chunkCount
        ,   AzNetworking::ChunkBuffer chunkBuffer
        );
        ~FragmentedPacket() override = default;

        //! Equality operator, returns true if the current instance is equal to rhs.
        //! @param rhs the FragmentedPacket instance to test for equality against
        //! @return boolean true if equal, false if not
        bool operator ==(const FragmentedPacket& rhs) const;

        //! Inequality operator, returns true if the current instance is not equal to rhs.
        //! @param rhs the FragmentedPacket instance to test for inequality against
        //! @return boolean false if equal, true if not equal
        bool operator !=(const FragmentedPacket& rhs) const;

        //! Sets the value of unfragmentedSequence.
        //! @param value the value to set unfragmentedSequence to
        void SetUnfragmentedSequence(const AzNetworking::SequenceId& value);

        //! Gets the value of unfragmentedSequence.
        //! @return the value of unfragmentedSequence
        const AzNetworking::SequenceId& GetUnfragmentedSequence() const;

        //! Retrieves a non-const reference to the value of unfragmentedSequence
        //! @return a non-const reference to the value of unfragmentedSequence
        AzNetworking::SequenceId& ModifyUnfragmentedSequence();

        //! Sets the value of fragmentSequence.
        //! @param value the value to set fragmentSequence to
        void SetFragmentSequence(const AzNetworking::SequenceId& value);

        //! Gets the value of fragmentSequence.
        //! @return the value of fragmentSequence
        const AzNetworking::SequenceId& GetFragmentSequence() const;

        //! Retrieves a non-const reference to the value of fragmentSequence
        //! @return a non-const reference to the value of fragmentSequence
        AzNetworking::SequenceId& ModifyFragmentSequence();

        //! Sets the value of chunkIndex.
        //! @param value the value to set chunkIndex to
        void SetChunkIndex(const uint8_t& value);

        //! Gets the value of chunkIndex.
        //! @return the value of chunkIndex
        const uint8_t& GetChunkIndex() const;

        //! Retrieves a non-const reference to the value of chunkIndex
        //! @return a non-const reference to the value of chunkIndex
        uint8_t& ModifyChunkIndex();

        //! Sets the value of chunkCount.
        //! @param value the value to set chunkCount to
        void SetChunkCount(const uint8_t& value);

        //! Gets the value of chunkCount.
        //! @return the value of chunkCount
        const uint8_t& GetChunkCount() const;

        //! Retrieves a non-const reference to the value of chunkCount
        //! @return a non-const reference to the value of chunkCount
        uint8_t& ModifyChunkCount();

        //! Sets the value of chunkBuffer.
        //! @param value the value to set chunkBuffer to
        void SetChunkBuffer(const AzNetworking::ChunkBuffer& value);

        //! Gets the value of chunkBuffer.
        //! @return the value of chunkBuffer
        const AzNetworking::ChunkBuffer& GetChunkBuffer() const;

        //! Retrieves a non-const reference to the value of chunkBuffer
        //! @return a non-const reference to the value of chunkBuffer
        AzNetworking::ChunkBuffer& ModifyChunkBuffer();

        //! IPacket interface
        //! @{
        AzNetworking::PacketType GetPacketType() const override;
        AZStd::unique_ptr<AzNetworking::IPacket> Clone() const override;
        bool Serialize(AzNetworking::ISerializer& serializer) override;
        //! @}

    private:

        AzNetworking::SequenceId m_unfragmentedSequence = AzNetworking::InvalidSequenceId;
        AzNetworking::SequenceId m_fragmentSequence = AzNetworking::InvalidSequenceId;
        uint8_t m_chunkIndex = 0;
        uint8_t m_chunkCount = 0;
        AzNetworking::ChunkBuffer m_chunkBuffer;
    };

}

#include "CorePackets.AutoPackets.inl"
