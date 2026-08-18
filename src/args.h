#ifndef ARGS_H
#define ARGS_H

#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

#include "status.h"

class Args
{
  public:
	Args() = delete;
	Args(std::unique_ptr<std::vector<std::string_view>> args);
	~Args() = default;

	Status status;

  private:
	std::unique_ptr<std::vector<std::string_view>> _args;
	bool parse_args();
};

#endif // ARGS_H
