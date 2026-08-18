#ifndef STATUS_H
#define STATUS_H

#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>

enum class Level: int { ERROR, OK, INFO, WARNING, DEFAULT};

struct Status
{
    Status();
    Status(bool state, const std::string& msg, Level lvl);
    ~Status() = default;

    std::tuple<bool, std::string, Level> data;

    bool check_state();
    void update_status(bool state, const std::string& msg, Level lvl);
    void reset_status();
    std::string format_status_data() const;
    friend std::ostream &operator<<(std::ostream& outstrm, const Status& status);
};

#endif // STATUS_H
