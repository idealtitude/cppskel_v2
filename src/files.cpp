#include "files.h"

Files::Files(const std::string& fp):
	status(), current_file(fp), file_content()
{}

std::unique_ptr<std::vector<std::string>> Files::get_content()
{
	return std::make_unique<std::vector<std::string>>(file_content);
}

bool Files::read_file()
{
	std::ifstream fd;
	fd.open(current_file);

	if (!fd.is_open())
	{
		std::string msg = "can not open file " + current_file;
		status.update_status(true, msg, Level::ERROR);
		return false;
	}

	std::string line;
	while (std::getline(fd, line))
	{
		file_content.push_back(line);
	}

	return true;
}

bool Files::write_file()
{
	if (file_content.size() == 0)
	{
		status.update_status(true, "the content is empty", Level::WARNING);
		return false;
	}

	std::ofstream fd;
	fd.open(current_file);

	if (!fd.is_open())
	{
		std::string msg = "can not open file " + current_file;
		status.update_status(true, msg, Level::ERROR);
		return false;
	}

	for (const auto& line: file_content)
	{
		fd << line << '\n';
	}

	return true;
}
