#include "status.h"

Status::Status():
	data(std::make_tuple<bool, std::string, Level>(false, "", Level::DEFAULT))
{}

Status::Status(bool state, const std::string& msg, Level lvl):
	data(std::make_tuple<bool, std::string, Level>(state, msg, lvl))
{}

bool Status::check_state()
{
	return std::get<0>(data);
}

void Status::update_status(bool state, const std::string& msg, Level lvl)
{
	std::get<0>(data) = state;
	std::get<1>(data) = msg;
	std::get<2>(data) = lvl;
}

void Status::reset_status()
{
	std::get<0>(data) = false;
	std::get<1>(data) = "";
	std::get<2>(data) = Level::DEFAULT;
}

std::string Status::format_status_data() const
{
	std::stringstream output{};

	switch (std::get<2>(data))
	{
		case Level::ERROR:
			output << "\033[91mError:\033[0m ";
			break;
		case Level::OK:
			output << "\033[92mOK:\033[0m ";
			break;
		case Level::INFO:
			output << "\033[94mInfo:\033[0m ";
			break;
		case Level::WARNING:
			output << "\033[93mWarning:\033[0m ";
			break;
		case Level::DEFAULT:
		default:
			output << "\033[1mNotice:\033[0m ";
	}

	output << std::get<1>(data);

	return output.str();
}

std::ostream &operator<<(std::ostream& outstrm, const Status& status)
{
	outstrm << status.format_status_data();
	return outstrm;
}
