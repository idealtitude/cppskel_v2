#include <iostream>
#include <memory>
#include <regex>
#include <utility>

#include "file.hpp"
#include "init.hpp"
#include "logger.hpp"

using namespace std::literals::string_literals;

Init::Init(std::string fp):
    settings_path(std::move(fp)), settings()
{
    if (parse_settings())
    {
        status.set_status_data(Case::SUCCESS, "settings parsed successfully"s);
    }
    else
    {
        status.set_status_data(Case::ERROR, "failed to parse settings file"s);
    }
}

Settings Init::get_settings() const
{
    return settings;
}

bool Init::parse_settings()
{
    File file(settings_path, Mode::READ);
    auto content = file.read();

    if (file.status.check_status_error())
    {
        Logger log(file.status.get_status_data());
    	std::cout << log << '\n';
        return false;
    }

    std::regex section_ptn{R"(^\[([a-zA-Z0-9-_.]+)\]$)"};
    std::regex keyval_ptn{R"(^([a-zA-Z0-9-_.]+) ?= ?\"([^\"]+)\"$)"};
    std::smatch m_;
    std::string current_section{};

    for (const auto& line: *content)
    {
        // Check comments and empty lines
        if (line.starts_with('#') || line.length() <= 1)
        {
            continue;
        }

        // Check for sections
        if (std::regex_search(line, m_, section_ptn))
        {
            current_section = std::string(m_[1]);
            settings[current_section] = {};
            continue;
        }

        if (std::regex_search(line, m_, keyval_ptn))
        {
            settings[current_section][std::string(m_[1])] = std::string(m_[2]);
            continue;
        }
    }

    return true;
}
