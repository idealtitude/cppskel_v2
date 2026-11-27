#ifndef STATUS_HPP
#define STATUS_HPP

#include <memory>
#include <tuple>
#include <string>

enum class Case
{
    INFO,
    WARNING,
    ERROR,
    SUCCESS,
    DEFAULT
};

class Status
{
  public:
    Status();
    Status(Case level, const std::string& msg);
    ~Status() = default;

    void set_status_data(Case level, const std::string& msg);
    const std::tuple<Case, std::string>& get_status_data() const;
    bool check_status_error() const;

  private:
    std::tuple<Case, std::string> data;
};

#endif // STATUS_HPP
