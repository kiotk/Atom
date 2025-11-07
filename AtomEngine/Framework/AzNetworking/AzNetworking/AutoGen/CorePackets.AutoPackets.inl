/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#pragma once

namespace CorePackets
{
    inline bool InitiateConnectionPacket::operator !=(const InitiateConnectionPacket &rhs) const
    {
        return !(*this == rhs);
    }

    inline void InitiateConnectionPacket::SetHandshakeBuffer(const AzNetworking::UdpPacketEncodingBuffer& value)
    {
        m_handshakeBuffer = value;
    }

    inline const AzNetworking::UdpPacketEncodingBuffer& InitiateConnectionPacket::GetHandshakeBuffer() const
    {
        return m_handshakeBuffer;
    }

    inline AzNetworking::UdpPacketEncodingBuffer& InitiateConnectionPacket::ModifyHandshakeBuffer()
    {
        return m_handshakeBuffer;
    }

    inline bool ConnectionHandshakePacket::operator !=(const ConnectionHandshakePacket &rhs) const
    {
        return !(*this == rhs);
    }

    inline void ConnectionHandshakePacket::SetHandshakeBuffer(const AzNetworking::UdpPacketEncodingBuffer& value)
    {
        m_handshakeBuffer = value;
    }

    inline const AzNetworking::UdpPacketEncodingBuffer& ConnectionHandshakePacket::GetHandshakeBuffer() const
    {
        return m_handshakeBuffer;
    }

    inline AzNetworking::UdpPacketEncodingBuffer& ConnectionHandshakePacket::ModifyHandshakeBuffer()
    {
        return m_handshakeBuffer;
    }

    inline bool TerminateConnectionPacket::operator !=(const TerminateConnectionPacket &rhs) const
    {
        return !(*this == rhs);
    }

    inline void TerminateConnectionPacket::SetDisconnectReason(const AzNetworking::DisconnectReason& value)
    {
        m_disconnectReason = value;
    }

    inline const AzNetworking::DisconnectReason& TerminateConnectionPacket::GetDisconnectReason() const
    {
        return m_disconnectReason;
    }

    inline AzNetworking::DisconnectReason& TerminateConnectionPacket::ModifyDisconnectReason()
    {
        return m_disconnectReason;
    }

    inline bool HeartbeatPacket::operator !=(const HeartbeatPacket &rhs) const
    {
        return !(*this == rhs);
    }

    inline void HeartbeatPacket::SetRequestResponse(const bool& value)
    {
        m_requestResponse = value;
    }

    inline const bool& HeartbeatPacket::GetRequestResponse() const
    {
        return m_requestResponse;
    }

    inline bool& HeartbeatPacket::ModifyRequestResponse()
    {
        return m_requestResponse;
    }

    inline bool FragmentedPacket::operator !=(const FragmentedPacket &rhs) const
    {
        return !(*this == rhs);
    }

    inline void FragmentedPacket::SetUnfragmentedSequence(const AzNetworking::SequenceId& value)
    {
        m_unfragmentedSequence = value;
    }

    inline const AzNetworking::SequenceId& FragmentedPacket::GetUnfragmentedSequence() const
    {
        return m_unfragmentedSequence;
    }

    inline AzNetworking::SequenceId& FragmentedPacket::ModifyUnfragmentedSequence()
    {
        return m_unfragmentedSequence;
    }

    inline void FragmentedPacket::SetFragmentSequence(const AzNetworking::SequenceId& value)
    {
        m_fragmentSequence = value;
    }

    inline const AzNetworking::SequenceId& FragmentedPacket::GetFragmentSequence() const
    {
        return m_fragmentSequence;
    }

    inline AzNetworking::SequenceId& FragmentedPacket::ModifyFragmentSequence()
    {
        return m_fragmentSequence;
    }

    inline void FragmentedPacket::SetChunkIndex(const uint8_t& value)
    {
        m_chunkIndex = value;
    }

    inline const uint8_t& FragmentedPacket::GetChunkIndex() const
    {
        return m_chunkIndex;
    }

    inline uint8_t& FragmentedPacket::ModifyChunkIndex()
    {
        return m_chunkIndex;
    }

    inline void FragmentedPacket::SetChunkCount(const uint8_t& value)
    {
        m_chunkCount = value;
    }

    inline const uint8_t& FragmentedPacket::GetChunkCount() const
    {
        return m_chunkCount;
    }

    inline uint8_t& FragmentedPacket::ModifyChunkCount()
    {
        return m_chunkCount;
    }

    inline void FragmentedPacket::SetChunkBuffer(const AzNetworking::ChunkBuffer& value)
    {
        m_chunkBuffer = value;
    }

    inline const AzNetworking::ChunkBuffer& FragmentedPacket::GetChunkBuffer() const
    {
        return m_chunkBuffer;
    }

    inline AzNetworking::ChunkBuffer& FragmentedPacket::ModifyChunkBuffer()
    {
        return m_chunkBuffer;
    }

}

