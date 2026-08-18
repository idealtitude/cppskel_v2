#include <iostream>

#include "args.h"

int main(int argc, char **argv)
{
	auto pargs = std::make_unique<std::vector<std::string_view>>(argv + 1, argv + argc);
	Args arguments(std::move(pargs));

	std::cout << arguments.status << '\n';

    return 0;
}
