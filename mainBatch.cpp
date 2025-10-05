#include "batch/args.h"
#include "batch/executor.h"

#include <iostream>

int main(int argc, char* argv[])
{
	ARGS::parse(argc, argv);

	if (not ARGS::helpAsked()) try
	{
		EXECUTION::run(ARGS::getSize(), ARGS::getCoins(), ARGS::getPath());
	}
	catch(const std::exception& e)
	{
		std::cout << e.what() << '\n';
		return 1;
	}

#if defined _WIN32 || defined _W64
	system("pause");
#endif
	
	return 0;
}
