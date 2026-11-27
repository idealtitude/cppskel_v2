#ifndef FILE_HPP
#define FILE_HPP

#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>

#include "status.hpp"

namespace fs = std::filesystem;

enum class Mode
{
    READ,
    WRITE
};

class File
{
  public:
    File() = delete;
    File(const std::string& fp, Mode mode);
    ~File() = default;

    Status status;
    std::unique_ptr<std::vector<std::string>> read();
    bool write(const std::vector<std::string>& content);

  private:
    Mode mode;
    fs::path file_path;

    bool check_permissions();
};

#endif // FILE_HPP
