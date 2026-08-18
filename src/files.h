#ifndef FILES_H
#define FILES_H

#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "status.h"

class Files
{
  public:
	Files() = delete;
	Files(const std::string& fp);
	~Files() = default;

	Status status;
	std::unique_ptr<std::vector<std::string>> get_content();
	bool read_file();
	bool write_file();

  private:
	std::string current_file;
	std::vector<std::string> file_content;

};

#endif // FILES_H
