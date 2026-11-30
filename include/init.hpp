#ifndef INIT_HPP
#define INIT_HPP


#include <string>
#include <unordered_map>


#include "status.hpp"

using Settings = std::unordered_map<std::string, std::unordered_map<std::string, std::string>>;

class Init
{
  public:
    Init() = delete;
    Init(const std::string& fp);
    ~Init() = default;

    Status status;

    Settings get_settings() const;

  private:
    std::string settings_path;
    Settings settings;

    bool parse_settings();
};

#endif // INIT_HPP
