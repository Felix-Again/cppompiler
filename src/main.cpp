#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <string>
#include <vector>

void help(){
    
    std::cout << "Welcome to C(++)ompiler. Please, use cppompiler --set PATH, where PATH is your source folder." << std::endl;
    std::cout << std::endl;
    std::cout << "When you are ready to compile, simply use cppompiler --compile (or cppompiler -c). This will generate a file named \"exec.out\" on your directoy." << std::endl;
    std::cout << "If you would like to change the default file name, please use the \"-o\" flag, followed by the desired name when compiling with cppompiler." << std::endl;
    std::cout << "If you want to add additional flags supported by g++ to the standard local compiler, please, use the --appendFlags flag when using --set PATH." << std::endl;
    std::cout << std::endl;
    std::cout << "Please note that C(++)ompiler will not work if g++ is not installed." << std::endl;

}


void getFilesPaths(std::vector<std::string>& vector, std::string directoryPath){

    for (const auto& entry : std::filesystem::directory_iterator(directoryPath)){
        if (entry.is_directory()){
            getFilesPaths(vector, entry.path().string());
        }
        else if (entry.is_regular_file()){
            vector.push_back(entry.path().string());
        }
    }

    return;
}

int main(int argc, char* argv[]){

    if (argc == 1){
        help();
    }
    else{
        if (argc < 2){
            std::cerr << "Error: too few arguments." << std::endl;
            return 1;
        }
        int gInstalled = std::system("g++ --version > /dev/null 2>&1");
        if (gInstalled != 0){
            std::cerr << "Error: g++ is not installed on your current device. Please, install it." << std::endl;
            return 1;
        }

        std::string arg2 = argv[1];

        if (!(arg2 == "--set" || arg2 == "-s" || arg2 == "--compile" || arg2 == "-c")){
            std::cerr << "Error: " << arg2 << " is not a valid argument." << std::endl;
            return 1;
        }


        if (arg2 == "-s" || arg2 == "--set"){

            std::string arg3 = argv[2];

            if(!std::filesystem::exists(arg3)){
                std::cerr << "Error: " << arg3 << " is not a valid path." << std::endl;
                return 1;
            }
            else if (!std::filesystem::is_directory(arg3)){
                std::cerr << "Error, expected a directory file." << std::endl;
                return 1;
            }

            std::ofstream cppompiler("./cppompilerpath.txt", std::ios_base::trunc);

            std::string appendable = "PATH ";
            appendable.append(arg3);

            if (argc >= 4){
                std::string arg4 = argv[3];
                if (arg4 == "--appendFlags"){
                    appendable.append("\nFLAGS");
                    for (int i = 4; i < argc; i++){
                        std::string toAppend = argv[i];
                        appendable.append(" ");
                        appendable.append(toAppend);
                    }
                } 
                
            }

            cppompiler << appendable;
            cppompiler.close();
        }
        else if (arg2 == "-c" || arg2 == "--compile"){

            if (!std::filesystem::exists("./cppompilerpath.txt")){
                std::cerr << "Error: C(++)ompiler path not set. Please use cppompiler --set PATH." << std::endl;
                return 1;
            }

            std::ifstream cppompiler("./cppompilerpath.txt");
            std::vector<std::string> sourceFilesPath;

            std::string line = "";
            std::string dirPath = "";
            std::string flags = "";

            while(std::getline(cppompiler, line)){
                if (line.substr(0, 4) == "PATH"){
                    dirPath = line.erase(0,5);
                }
                else if (line.substr(0,5) == "FLAGS"){
                    flags = line.erase(0,5);
                }
            }

            getFilesPaths(sourceFilesPath, dirPath);

            std::string command = "g++";

            for (std::string path : sourceFilesPath){

                std::cout << "Adding " << path << " to g++ command." << std::endl;

                command.append(" ");
                command.append(path);

            }

            
            if (flags != ""){

                command.append(flags);                
            }
            else{       
                command.append(" -o exec.out");
            }

            system(command.c_str());
            std::cout << "Successfully used the following g++ command: " << command << std::endl;

            cppompiler.close();
        }
        
    }


    return 0;
}