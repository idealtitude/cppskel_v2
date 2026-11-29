#ifndef ARGS_HPP
#define ARGS_HPP

#include <bitset>
#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

#include "file.hpp"
#include "logger.hpp"
#include "status.hpp"

class Args
{
  public:
	Args() = delete;
	Args(std::unique_ptr<std::vector<std::string_view>> args);
	~Args() = default;

    Status status;

  private:
    std::unique_ptr<std::vector<std::string_view>> args_;
	bool parse_args();
};

#endif // ARGS_HPP
