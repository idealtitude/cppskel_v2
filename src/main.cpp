#include <iostream>
#include <memory>
#include <print>
#include <string_view>
#include <vector>

#include "args.hpp"
#include "init.hpp"
#include "logger.hpp"
#include "status.hpp"

using std::cerr;
using std::cout;

int main(int argc, char **argv)
{
    // Parsing arguments
    auto pargs =
    std::make_unique<std::vector<std::string_view>>(argv + 1, argv + argc);
    Args arguments(std::move(pargs));

    if (arguments.status.check_status_error())
    {
        Logger log(arguments.status.get_status_data());
        cerr << log << '\n';
        cout << "Do: " << argv[0] << " -h to display the help\n";
        return EXIT_FAILURE;
    }

    // Loading settngs
    const std::string fp{"./data/settings.conf"};
    Init init(fp);

    if (init.status.check_status_error())
    {
        Logger log(init.status.get_status_data());
        cerr << log << '\n';
        return 2;
    }

    // Cf tmp/nested_unordered_maps_iteration.md
    const auto &settings = init.get_settings();

    std::println(
        "\nTesting...\nSection \"section_name\", key: \"some_key\", value: {}",
        settings.at("section_name").at("some_key")
    );

    if (arguments.action.contains("first"))
    {
        std::println(
            "\nTesting...\nArgument first set action with value: {}",
            arguments.action["first"]
        );
    }

    if (arguments.action.contains("input"))
    {
        std::println(
            "\nTesting...\nArgument input set action with value: {}",
            arguments.action["input"]
        );
    }

  return EXIT_SUCCESS;
}
