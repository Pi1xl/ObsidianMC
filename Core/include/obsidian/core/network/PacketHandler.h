#pragma once

#include <unordered_map>
#include <functional>
#include <typeindex>
#include <memory>

#include "obsidian/core/Base.h"
#include "obsidian/core/network/Packet.h"

namespace mcx::net {

	class Connection;

	template<typename T>
	using PacketHandlerFn = std::function<void(Ref<T>, Connection&)>;

	class PacketHandlerRegistry
	{
	public:
		template<Packet_t PacketType>
		void Register(PacketHandlerFn<PacketType> handler)
		{
			auto wrapper = [handler](Ref<Packet> pkt, Connection& conn)
			{
				handler(std::static_pointer_cast<PacketType>(pkt), conn);
			};
			m_Handlers[typeid(PacketType)] = wrapper;
		}

		void Handle(Ref<Packet> pkt, Connection& conn);
	private:
		using RawHandlerFn = std::function<void(Ref<Packet>, Connection&)>;
		std::unordered_map<std::type_index, RawHandlerFn> m_Handlers;
	};

}
