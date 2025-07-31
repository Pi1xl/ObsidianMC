#include <thread>

#include "obsidian/core/Log.h"
#include "obsidian/server/network/ServerNetworkManager.h"

int main()
{
	mcx::Logger::Init();

	asio::io_context context;
	mcx::server::ServerNetworkManager server(context, 25565);

	MCX_CORE_INFO("omg it works!");

	server.Start();

	while (true)
	{
		context.poll();
		server.Tick();
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	return 0;
}
