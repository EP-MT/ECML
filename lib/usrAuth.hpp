#ifndef USR_AUTH_HPP
#define USR_AUTH_HPP
#include <iostream>
#include <fstream>
#include <filesystem>
#include "json.hpp"

using json = nlohmann::json;
namespace fs  = std::filesystem;

inline fs::path getUsersPath() {
#ifdef _WIN32
    const char* home = std::getenv("USERPROFILE");
#else
    const char* home = std::getenv("HOME");
#endif
    return fs::path(home ? home : "") / "ECML" / "src" / "usrs.json";
}

extern bool LoginSuccess;

class UAuth{
    public:        
        void ADDUSR(std::string user, std::string pass){
            fs::path filePath = getUsersPath();
            json credentials;

            if(fs::exists(filePath)){
                std::ifstream usrs(filePath);
                usrs >> credentials;
                usrs.close();
            }

            if(!credentials.contains("users")){
                credentials["users"] = json::array();
            }

            credentials["users"].push_back({{"username", user}, {"password", pass}});

            fs::create_directories(filePath.parent_path());
            std::ofstream outputFile(filePath);
            outputFile << credentials.dump(4);
            outputFile.close();
        }

        void LOGN(std::string user, std::string pass){
            LoginSuccess = false;
            fs::path filePath = getUsersPath();

            if(fs::exists(filePath)){
                std::ifstream usrs(filePath);
                json credentials;
                usrs >> credentials;
                usrs.close();

                if(credentials.contains("users")){
                    for (const auto& element : credentials["users"]){
                        if (element["username"] == user && element["password"] == pass){
                            std::cout << "Root login sucessful." << std::endl;
                            LoginSuccess = true;
                            return;
                        }
                    }
                }
                std::cout << "Wrong usrename or password" << std::endl;
            } 

            else {
                std::cout << "You cant login because no credentials have been made yet" << std::endl
                        << "Please you the +usr command to make credentials" << std::endl;
            }
        }

        void DELUSR(std::string user, std::string pass){
            fs::path filepath = getUsersPath();

            std::ifstream usrs(filepath);
            json credentials;
            usrs >> credentials;
            usrs.close();

            if(credentials.contains("users")){
                auto& users = credentials["users"];
                const auto match = std::find_if(users.begin(), users.end(), [&user, &pass](const json& element) {return element.is_object() && element.contains("username") && element["username"].is_string() && element["username"] == user && element.contains("password") && element["password"].is_string() && element["password"] == pass;});

                if (match == users.end()) {
                    std::cout << "Wrong username or password.\n";
                    return;
                }

                users.erase(match);
                       
                std::ofstream output(filepath);                        
                output << credentials.dump(4);                        
                output.close();         
                std::cout << "user successfully deleted" << std::endl;//
            }

            else{
                    std::cout << "You Entered a wrong password or username." << std::endl;//
            }
        }
};

#endif