#include <thread>

#include "obsidian/core/Log.h"
#include "obsidian/core/network/IoContextOwner.h"
#include "obsidian/server/network/ServerNetworkManager.h"

int main()
{
	using namespace mcx;

	Logger::Init();

	net::IoContextOwner ioContext;
	server::ServerNetworkManager server(ioContext.Io(), 25565);

	server.Start();

	while (true)
	{
		ioContext.Io().poll();
		server.Tick();
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	return 0;
}
