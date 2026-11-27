#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <tuple>

#include "status.hpp"

class Logger
{
  public:
    Logger() = delete;
    Logger(const std::tuple<Case, std::string>& log);
    ~Logger() = default;

    friend std::ostream &operator<<(std::ostream& outstrm, const Logger& log);

  private:
    std::tuple<Case, std::string> log;

    std::string format_log() const;
};

#endif // LOGGER_HPP
