#include "args.h"

Args::Args(std::unique_ptr<std::vector<std::string_view>> args):
	status(), _args(std::move(args))
{
	if (!parse_args())
	{
		status.update_status(true, "can not parse arguments", Level::ERROR);
	}
}

bool Args::parse_args()
{
	std::size_t index = 1;

	for (const auto& arg: *_args)
	{
		if (arg == "-h" || arg == "--help")
		{
			std::cout << "Help asked...\n";
			break;
		}

		if (arg == "-v" || arg == "--version")
		{
			std::cout << "0.0.0" << '\n';
			break;
		}

		std::cout << "arg " << index << ": " << arg << '\n';
		index++;
	}

	return true;
}
