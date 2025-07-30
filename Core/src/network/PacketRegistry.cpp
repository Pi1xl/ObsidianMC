#include "obsidian/core/network/PacketRegistry.h"

#include "obsidian/core/Log.h"
#include "obsidian/core/network/Connection.h"

namespace mcx::net::registry {

	static std::unordered_map<PacketKey, std::shared_ptr<PacketFormatInfo>> legacyRegistry;
	static std::unordered_map<PacketKey, std::shared_ptr<PacketFormatInfo>> obsidianRegistry;

	void RegisterSharedPacket(std::shared_ptr<PacketFormatInfo> info)
	{
		if (info->LegacyID != PACKET_ID_NONE)
		{
			PacketKey key{ info->Phase, info->Side, info->LegacyID };
			if (legacyRegistry.contains(key))
				throw std::runtime_error("Duplicate packet registration in legacy format");
			legacyRegistry[key] = info;
		}
		if (info->ObsidianID != PACKET_ID_NONE)
		{
			PacketKey key{ info->Phase, info->Side, info->ObsidianID };
			if (obsidianRegistry.contains(key))
				throw std::runtime_error("Duplicate packet registration in Obsidian format");
			obsidianRegistry[key] = info;
		}
	}

	std::shared_ptr<Packet> CreatePacket(ProtocolFormat format, ProtocolPhase phase, ProtocolSide side, PacketID id)
	{
		const auto& registry = format == ProtocolFormat::Legacy ? legacyRegistry : obsidianRegistry;
		PacketKey key{ phase, side, id };
		auto it = registry.find(key);
		if (it == registry.end())
			return nullptr;
		return it->second->Factory();
	}

	void HandlePacket(Connection& conn, std::shared_ptr<Packet> packet, PacketID id)
	{
		const auto& registry = conn.GetFormat() == ProtocolFormat::Legacy ? legacyRegistry : obsidianRegistry;
		PacketKey key{ conn.GetPhase(), conn.GetSide(), id };
		auto it = registry.find(key);
		if (it == registry.end())
			throw std::runtime_error("Packet not registered");

		it->second->Handler(packet, conn);
	}

	void RegisterAll()
	{
		// TODO
	}


}
