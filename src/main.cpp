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

int main(int argc, char **argv)
{
  auto pargs =
      std::make_unique<std::vector<std::string_view>>(argv + 1, argv + argc);
  Args arguments(std::move(pargs));

  if (arguments.status.check_status_error())
  {
    Logger log(arguments.status.get_status_data());
    cerr << log << '\n';
    return 1;
  }

  const std::string fp{"./data/settings.conf"};
  Init init(fp);

  if (init.status.check_status_error())
  {
    Logger log(init.status.get_status_data());
    cerr << log << '\n';
    return 2;
  }

  const auto &settings = init.get_settings();

  std::print(
      "\nTesting...\nSection \"section_name\", key: \"some_key\", value: {}\n",
      settings.at("section_name").at("some_key"));

  // Important! Remember how to handle nested unordered_maps
  // for (const auto& [section_name, section_map] : settings)
  // {
  //     std::print("Section {}:\n", section_name);

  //     for (const auto& [key, val] : section_map)
  //     {
  //         std::print("  Key: {}, value: {}\n", key, val);
  //     }
  // }

  return 0;
}
