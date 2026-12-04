#include <cstdlib>
#include <format>
#include <functional>
#include <iostream>
#include <memory>
#include <print>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <vector>

#include "args.hpp"
#include "init.hpp"
#include "logger.hpp"
#include "status.hpp"

#ifndef RELEASE
#define DATA_PATH "./data/"
#else
#define DATA_PATH "~/.config/app/"
#endif

using std::cerr;
using std::cout;

void parse_args(std::unique_ptr<std::vector<std::string_view>> args_, std::unordered_map<std::string, std::string>& action, bool& result)
{
	Args arguments(std::move(args_));

    if (arguments.status.check_status_error())
    {
        Logger log(arguments.status.get_status_data());
        cerr << log << '\n';
        cout << "Do: app -h to display the help\n";
        result = false;
    }
    else
    {
	    action = arguments.action;
	    result = true;
    }
}

void init_app(const std::string& fp, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& settings, bool& result)
{
	Init init(fp);

    if (init.status.check_status_error())
    {
        Logger log(init.status.get_status_data());
        cerr << log << '\n';
        result = false;
    }
    else
    {
	    // Cf tmp/nested_unordered_maps_iteration.md
	    settings = init.get_settings();
	    result = true;
    }
}

int main(int argc, char **argv)
{
    // Parsing arguments
    auto pargs = std::make_unique<std::vector<std::string_view>>(argv + 1, argv + argc);
    std::unordered_map<std::string, std::string> action;
    bool args_result = false;

    // Get settings
    const std::string fp{std::format("{}settings.conf", DATA_PATH)};
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> settings;
    bool init_result = false;

    std::thread argparse(parse_args, std::move(pargs), std::ref(action), std::ref(args_result));
    std::thread initapp(init_app, fp, std::ref(settings), std::ref(init_result));

    argparse.join();
    initapp.join();

    if (!args_result)
    {
    	return EXIT_FAILURE;
    }

    if (!init_result)
    {
    	return 2;
    }

    // Temporary checks
    if (action.contains("noop"))
    {
        std::println(
            "\nTesting...\nArgument noop: {}",
            action["noop"]
        );

        return EXIT_SUCCESS;
    }

    std::println(
        "Testing...\nSection \"section_name\", key: \"some_key\", value: {}",
        settings.at("section_name").at("some_key")
    );

    if (action.contains("first"))
    {
        std::println(
            "\nTesting...\nArgument first set action with value: {}",
            action["first"]
        );
    }
    if (action.contains("input"))
    {
        std::println(
            "\nTesting...\nArgument input set action with value: {}",
            action["input"]
        );
    }

    return EXIT_SUCCESS;
}
