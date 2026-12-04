#include "core/Config.h"

#include <fstream>
#include <stdexcept>

namespace uarms
{

namespace
{
std::string trim(const std::string& s)
{
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return "";
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}
} // namespace

std::map<std::string, std::string> Config::parse(const std::string& path)
{
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open config file '" + path +
                                 "'. Copy config/db.example.ini to config/db.ini and edit it.");

    std::map<std::string, std::string> values;
    std::string line;
    while (std::getline(in, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';' || line[0] == '[')
            continue;
        const auto eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        values[trim(line.substr(0, eq))] = trim(line.substr(eq + 1));
    }
    return values;
}

DbConfig Config::loadDbConfig(const std::string& path)
{
    const auto values = parse(path);
    DbConfig cfg;
    auto take = [&](const char* key, std::string& out) {
        if (auto it = values.find(key); it != values.end())
            out = it->second;
    };
    take("host", cfg.host);
    take("user", cfg.user);
    take("password", cfg.password);
    take("database", cfg.database);
    if (auto it = values.find("port"); it != values.end() && !it->second.empty())
        cfg.port = static_cast<unsigned int>(std::stoul(it->second));
    return cfg;
}

} // namespace uarms
