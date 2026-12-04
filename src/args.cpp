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
        cerr << log << '\n';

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
        cerr << log << '\n';

        return;
    }

    auto version_content = version_file.read();

    if (!version_content)
    {
        std::cerr << "VERSION file is empty\n";
        return;
    }

    for (const auto &line : *version_content)
    {
        cout << line << '\n';
    }
}

Args::Args(std::unique_ptr<std::vector<std::string_view>> args)
    : status(), action(), args_(std::move(args))
{
    if (!parse_args())
    {
        status.set_status_data(
            Case::ERROR,
            std::string("couldn't parse arguments")
        );
    }
}

bool Args::parse_args()
{
    // Adjust to the number of arguments to check
    std::bitset<4> valid_args{0x0};
    std::size_t arg_pos = 0;
    bool skip_arg = false;
    auto arguments = *args_;

    auto out_of_bounds = [&](std::size_t next_idx) -> bool {
        return next_idx >= (arguments.size() - 1);
    };

    for (const auto &arg : arguments)
    {
        if (skip_arg)
        {
            skip_arg = false;
            arg_pos++;
            continue;
        }

        // Check first positional arguments starts with arg_pos 0
        // Remove if no positional argument(s) specified
        // Repeat for any additional positional argumenent wiith arg_pos = N + 1
        if (arg_pos == 0 && !arg.starts_with('-'))
        {
            valid_args.set(0, true);
            action["first"] = arg;
            arg_pos++;
            continue;
        }
        // if (arg_pos == 1) for next positional argument, if any

        // Then check optional arguments; exemple:
        // If no positional ragument(s) are required, remove `&& arg_pos ...`
        if (arg_pos > 0 && (arg == "-i" || arg == "--input"))
        {
            if (out_of_bounds(arg_pos))
            {
                // Error, end of vector; reset valid_args, so that the method return false
                valid_args.reset();
                break;
            }

            // Adjust valid_args at intialisation for more tests
            valid_args.set(1, true);
            action["input"] = arguments[arg_pos + 1];
            skip_arg = true;
            arg_pos++;
            continue;
        }

        if (arg == "-h" || arg == "--help")
        {
            valid_args.set(2, true);
            action["noop"] = "help";
            print_help();
            break;
        }

        if (arg == "-v" || arg == "--version")
        {
            valid_args.set(3, true);
            action["noop"] = "version";
            print_version();
            break;
        }

        arg_pos++;
    }

    if (valid_args.none())
    {
        return false;
    }

    return true;
}
