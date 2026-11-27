#include "args.hpp"

Args::Args(std::unique_ptr<std::vector<std::string_view>> args):
	status(), args_(std::move(args))
{
	if (!parse_args())
	{
		status.set_status_data(Case::ERROR, std::string("couldn't parsed arguments"));
	}
}

bool Args::parse_args()
{
	// Adjust to the number of arguments to check
	std::bitset<4> valid_args;
	std::size_t index = 1;

	for (const auto& arg: *args_)
	{
		if (arg == "-h" || arg == "--help")
		{
			valid_args[0] = true;
			break;
		}

		if (arg == "-v" || arg == "--version")
		{
			valid_args[1] = true;
			break;
		}

		index++;
		return false;
	}

	// Final arguments parsing check
	if (!valid_args.any())
	{
		return false;
	}

	return true;
}
