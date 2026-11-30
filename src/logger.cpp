#include <sstream>
#include "logger.hpp"

Logger::Logger(const std::tuple<Case, std::string>& log):
    log(log)
{}

std::string Logger::format_log() const
{
	std::stringstream output{};


    switch (std::get<0>(log))
	{
        case Case::INFO:
            output << "\033[94mInfo:\033[0m ";
            break;
        case Case::WARNING:
			output << "\033[93mWarning:\033[0m ";
			break;
        case Case::ERROR:
			output << "\033[91mError:\033[0m ";
			break;
        case Case::SUCCESS:
			output << "\033[92mOK:\033[0m ";
			break;
        case Case::DEFAULT:
		default:
			output << "\033[1mNotice:\033[0m ";
	}

    output << std::get<1>(log);

	return output.str();
}

std::ostream &operator<<(std::ostream& outstrm, const Logger& log_)
{
    outstrm << log_.format_log();
	return outstrm;
}
