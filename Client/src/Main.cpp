#include "obsidian/core/Log.h"

int main()
{
	mcx::Logger::Init();

	MCX_TRACE("Obsidian Client started");
	return 0;
}
