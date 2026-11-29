#include <fstream>
#include <iostream>
//#include <sstream>

#include "file.hpp"

File::File(const std::string& fp, Mode mode):
    status(), mode(mode), file_path(fp)
{
    if (check_permissions())
    {
        std::string msg = std::string("file ") + file_path.c_str();

        if (mode == Mode::READ)
        {
            msg += " is readable";
        }
        else
        {
            msg += " is writable";
        }

        status.set_status_data(Case::SUCCESS, msg);
    }
}

bool File::check_permissions()
{
    if (!fs::exists(file_path) && !fs::is_regular_file(file_path))
	{
        status.set_status_data(Case::ERROR, std::string("file does not exist or is not a regular file -> ") + file_path.c_str());

        return false;
    }

    fs::perms permissions = fs::status(file_path).permissions();

    if (
        mode == Mode::READ &&
        !((permissions & fs::perms::owner_read) != fs::perms::none)
    )
	{
        status.set_status_data(Case::ERROR, std::string("read permission denied for file: ") + file_path.c_str());
        return false;
    }

    if (
        mode == Mode::WRITE &&
        !((permissions & fs::perms::owner_write) != fs::perms::none)
    )
	{
        status.set_status_data(Case::ERROR, std::string("write permission denied: ") + file_path.c_str());
        return false;
    }

    return true;
}

std::unique_ptr<std::vector<std::string>> File::read()
{
	std::vector<std::string> file_content;
	std::string line;
    std::ifstream file;
    file.open(file_path, std::ifstream::in);

    if (!file.is_open())
    {
        status.set_status_data(Case::ERROR, std::string("can not open file"));
        return nullptr;
    }

	while (std::getline(file, line))
	{
		file_content.push_back(line);
	}

    file.close();

    return std::make_unique<std::vector<std::string>>(file_content);
}

bool File::write(const std::vector<std::string>& content)
{
    std::ofstream file;
    file.open(file_path, std::ios::out);

    if (!file.is_open())
    {
        status.set_status_data(Case::ERROR, std::string("can not open file"));
        return false;
    }

	for (const auto& line: content)
	{
		file << line << '\n';
	}

    file.close();
    return true;
}

void File::easy_print()
{
	auto content = read();

	if (!content)
	{
		std::cerr << "help file is empty\n";
		return;
	}

	for (const auto& line: *content)
	{
		std::cout << line << '\n';
	}
}
