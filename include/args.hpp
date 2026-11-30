#ifndef ARGS_HPP
#define ARGS_HPP

#include <memory>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "status.hpp"

class Args
{
  public:
	Args() = delete;
	Args(std::unique_ptr<std::vector<std::string_view>> args);
	~Args() = default;

    Status status;
    std::unordered_map<std::string, std::string> action;

  private:
    std::unique_ptr<std::vector<std::string_view>> args_;
	bool parse_args();
};

#endif // ARGS_HPP
