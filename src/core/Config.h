#pragma once
/**
 * @file Config.h
 * @brief Loads key=value settings (database credentials) from config/db.ini.
 */
#include <map>
#include <string>

namespace uarms
{

/// Connection settings for the MySQL server.
struct DbConfig
{
    std::string host = "127.0.0.1";
    unsigned int port = 3306;
    std::string user = "root";
    std::string password;
    std::string database = "uarms";
};

class Config
{
  public:
    /// Reads a simple INI-style file. Lines starting with '#' or ';' are comments.
    /// @throws std::runtime_error if the file cannot be opened.
    static DbConfig loadDbConfig(const std::string& path);

  private:
    static std::map<std::string, std::string> parse(const std::string& path);
};

} // namespace uarms
