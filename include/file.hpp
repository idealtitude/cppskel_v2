#ifndef FILE_HPP
#define FILE_HPP

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "status.hpp"

namespace fs = std::filesystem;

enum class Mode: std::uint8_t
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
    void easy_print();

  private:
    Mode mode;
    fs::path file_path;

    bool check_permissions();
};

#endif // FILE_HPP
