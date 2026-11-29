#include <bitset>
#include <iostream>

#include "args.hpp"
#include "file.hpp"
#include "logger.hpp"

using std::cerr;
using std::cout;

static void print_help()
{
	File help_file("./data/help.txt", Mode::READ);

	if (help_file.status.check_status_error())
	{
		Logger log(help_file.status.get_status_data());
		std::cout << log << '\n';

		return;
	}

	auto help_content = help_file.read();

	if (!help_content)
	{
		cerr << "help file is empty\n";
		return;
	}

	for (const auto &line : *help_content)
	{
		std::cout << line << '\n';
	}
}

static void print_version()
{
	File version_file("./VERSION", Mode::READ);

	if (version_file.status.check_status_error())
	{
		Logger log(version_file.status.get_status_data());
        cout << log << '\n';

        return;
	}

	auto version_content = version_file.read();

	if (!version_content)
	{
		std::cerr << "VERSION file is empty\n";
		return;
	}

	for (const auto& line: *version_content)
	{
		std::cout << line << '\n';
	}
}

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
	std::size_t index = 0;
	bool skip_arg = false;
	auto arguments = *args_;

	for (const auto& arg: arguments)
	{
		if (skip_arg)
		{
			skip_arg = false;
			continue;
		}

		if (arg == "-h" || arg == "--help")
		{
			valid_args[0] = true;
			print_help();
			break;
		}

		if (arg == "-v" || arg == "--version")
		{
			valid_args[1] = true;
			print_version();
			break;
		}

		// Example of argument with value
		if (arg == "-f" || arg == "--file")
		{
			auto next_arg = arguments[index + 1];
			cout << "next_args: " << next_arg << '\n';
			skip_arg = true;
			index++;
			continue;
		}

		return false;
	}

	// Final arguments parsing check
	if (!valid_args.any())
	{
		return false;
	}

	return true;
}
