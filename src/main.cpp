/**
 * @file main.cpp
 * @brief Entry point for UARMS: connect to MySQL, log in, show the role's menu.
 */
#include "core/Config.h"
#include "db/Database.h"
#include "services/AuthService.h"
#include "ui/ConsoleIO.h"
#include "ui/Menus.h"

#include <iostream>

using namespace uarms;

int main(int argc, char* argv[])
{
    const std::string configPath = argc > 1 ? argv[1] : "config/db.ini";

    try
    {
        Database db(Config::loadDbConfig(configPath));
        std::cout << "Connected to MySQL " << db.serverVersion() << '\n';

        AuthService auth(db);
        while (true)
        {
            io::printHeader("UARMS - University Academic Record Management System");
            std::cout << "(leave username empty to exit)\n";
            const std::string username = io::readLine("Username: ");
            if (username.empty())
                break;
            const std::string password = io::readPassword("Password: ");

            auto session = auth.login(username, password);
            if (!session)
            {
                std::cout << "Invalid username or password.\n";
                continue;
            }
            Menu::forSession(db, *session)->run();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
