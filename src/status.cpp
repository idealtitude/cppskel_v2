#include "status.hpp"

Status::Status() :
    data(Case::DEFAULT, "")
{}

Status::Status(Case level, const std::string& msg) :
    data(level, msg)
{}

void Status::set_status_data(Case level, const std::string& msg)
{
    std::get<0>(data) = level;
    std::get<1>(data) = msg;
}

const std::tuple<Case, std::string>& Status::get_status_data() const
{
    return data;
}

bool Status::check_status_error() const
{
    return (std::get<0>(data) == Case::ERROR);
}
