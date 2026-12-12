#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include "usrAuth.hpp"

namespace fs = std::filesystem;

class MakeDelete{
    private:
        std::string curDir = fs::current_path().string();

    public:
        void Make(std::string name){
            try{
                std::ofstream newfile(name);
                newfile << "";
                newfile.close();
                if(newfile){
                    std::cout << "new text file created:" << name << std::endl;//
                }
                else{
                    std::cout << "Error creating file:" << name << std::endl;//
                }
            }

            catch(const fs::filesystem_error& e){
            std::cerr << "Error: " << e.what() << std::endl;//
            };
        }

        void Makedir(std::string name){
            try{        
                if(fs::create_directory(name)){
                    std::cout << "new directory created:" << name << std::endl;//
                }
                else{
                    std::cout << "Error creating directory:" << name << std::endl;//
                }
            }
                
            catch(const fs::filesystem_error& e){
                std::cerr << "Error: " << e.what() << std::endl;//
            };
        }
        
        void Delete(std::string name){
            bool exists = false;
            if(LoginSuccess){
                if(!fs::exists(name)){
                    std::cout << "File or Directory does not exists:" << name << std::endl;//
                }
        
                try{
                    if(fs::is_directory(name)){
                        fs::remove_all(name);
                        std::cout << "Directory successfully Removed:" << name << std::endl;//
                    }
        
                    else{
                        fs::remove(name);
                        std::cout << "File Successfully removed:" << name << std::endl;//
                    }
                }
        
                catch(const fs::filesystem_error& e){
                    std::cerr << "Error: " << e.what() << std::endl;//
                };
            }
        
            else{
                std::cout << "You do not have Root access" << std::endl;//
            }
        }

        void Rename(std::string name, std::string newName){
            if(!fs::exists(name)){
                std::cout << "File or Directory does not exists:" << name << std::endl;//
            }

            std::string nameDir = fs::current_path().string() + "/" + name;
            std::string newnameDir = fs::current_path().string() + "/" + newName;

            try{
                fs::rename(nameDir, newnameDir);
                std::cout << "The File or directory has been renamed to:" << newName << std::endl;//
            }

            catch(const fs::filesystem_error& e){
                std::cerr << "Error: " << e.what() << std::endl;//
            };
        }

        void ListDir(const std::string& curDir){
            try{
                std::cout << "Listing files and directories in: " << curDir << "\n";//
                for(const auto& entry : fs::directory_iterator(curDir)){
                    std::cout << (entry.is_directory() ? "[DIR] " : "[FILE]")
                            << entry.path().filename().string() << std::endl;
                }
            }

            catch(fs::filesystem_error& e){
                std::cerr << "Error: " << e.what() << std::endl;//
            }
        }

        std::string ChangeDir(const std::string& curDir, std::string newpath){
            std::string Delim = "\\";
            
            if(newpath.empty()){
                std::cout << "Invalid Path" << std::endl;//
                return curDir;
            }
            
            if(newpath == "//"){
                int position = curDir.rfind(Delim);

                std::string prepath = fs::current_path().string().erase(position);
                fs::current_path(prepath);
                return fs::current_path().string();
            }
            
            try{
                fs::current_path(newpath);
                return fs::current_path().string();
            }

            catch(const std::exception& e){
                std::cerr << "Error: " << e.what() << std::endl;//
                return curDir;
            };
        }
};