#pragma once

#include <unordered_map>
#include <functional>
#include <typeindex>
#include <memory>

#include "obsidian/core/network/Packet.h"

namespace mcx::net::handler {

	class mcx::net::Connection;

	template<Packet_t T>
	using PacketHandlerFn = std::function<void(std::shared_ptr<T>, Connection&)>;
	using RawHandlerFn = std::function<void(std::shared_ptr<Packet>, Connection&)>;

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
		using RawHandlerFn = std::function<void(std::shared_ptr<Packet>, Connection&)>;
		std::unordered_map<std::type_index, RawHandlerFn> m_Handlers;
	};

}
