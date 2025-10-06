#include <iostream>
#include <string>
#include <vector>
#include <memory> 
#include <array>
#include <cstdio> 
#include <algorithm>
#include <windows.h>

std::string exec(const char* cmd) 
{
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(cmd, "r"), _pclose);
    if (!pipe) 
    {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) 
    {
        result += buffer.data();
    }
    return result;
}

int findTargetDisk() 
{
    std::string output = exec("echo list disk | diskpart");
    int lastDisk = -1;

    for(int i = output.length() - 1; i > 0; --i) 
    {
        if(isdigit(output[i]) && output.substr(i-4, 4) == "Disk") 
        {
            lastDisk = std::stoi(output.substr(i));
            break;
        }
    }
    return lastDisk;
}

char findAvailableLetter() 
{
    std::string output = exec("echo list volume | diskpart");
    std::vector<char> usedLetters;

    for (size_t i = 0; i < output.length(); ++i) 
    {
        if (output[i] == ':' && i > 0 && isalpha(output[i - 1])) 
        {
            usedLetters.push_back(toupper(output[i - 1]));
        }
    }

    for (char letter = 'D'; letter <= 'Z'; ++letter) {
        if (std::find(usedLetters.begin(), usedLetters.end(), letter) == usedLetters.end()) 
        {
            return letter; 
        }
    }
    return '?';
}

bool isRunningAsAdmin() 
{
    BOOL isAdmin = FALSE;
    PSID administratorsGroup = NULL;
    SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
    
    if (AllocateAndInitializeSid(&NtAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &administratorsGroup)) 
    {
        CheckTokenMembership(NULL, administratorsGroup, &isAdmin);
        FreeSid(administratorsGroup);
    }
    return isAdmin == TRUE;
}

int main() 
{
    try {
        if (!isRunningAsAdmin()) 
        {
            std::cerr << "\033[1;31m[ERROR] Program needs to be run as Administrator.\033[0m" << std::endl;
            return 1;
        }

        std::cout << "[INFO] Scanning system for disks and volumes..." << std::endl;

        int targetDisk = findTargetDisk();
        char targetLetter = findAvailableLetter();

        if (targetDisk == -1) 
        {
            std::cerr << "\033[1;31m[ERROR] No suitable target disk found.\033[0m" << std::endl;
            return 1;
        }

        if (targetLetter == '?') 
        {
            std::cerr << "\033[1;31m[ERROR] No available drive letters found.\033[0m" << std::endl;
            return 1;
        }

        std::cout << "\n\033[1;33m--- Automated Plan ---\033[0m" << std::endl;
        std::cout << "\033[1;32mTarget Disk Found:   \033[0m" << targetDisk << std::endl;
        std::cout << "\033[1;32mAvailable Letter:    \033[0m" << targetLetter << std::endl;
        std::cout << "\033[1;32mPartition Size:      512 MB\033[0m" << std::endl;
        std::cout << "----------------------" << std::endl;

        std::cout << "\033[1;34m[INFO] Executing commands...\033[0m" << std::endl;
        
        std::string commands = "select disk " + std::to_string(targetDisk) + "\n" +
                               "create partition primary size=512\n" +
                               "format fs=ntfs quick\n" + 
                               "assign letter=" + targetLetter + "\n" +
                               "exit\n";
        
        std::string command_str = "echo " + commands + " | diskpart";
        int result = system(command_str.c_str());

        if (result == 0) 
        {
            std::cout << "\033[1;32m[SUCCESS] Partition created successfully on Disk " << targetDisk << " with letter " << targetLetter << ":\033[0m" << std::endl;
        } else 
        {
            std::cout << "\033[1;31m[ERROR] An error occurred. Please run diskpart manually to check disk status.\033[0m" << std::endl;
            std::cout << "\033[1;33m[INFO] Ensure you are running this program as Administrator.\033[0m" << std::endl;
        }

    } catch (const std::exception& e) 
    {
        std::cerr << "\033[1;31m[FATAL ERROR] " << e.what() << "\033[0m" << std::endl;
        return 1;
    }

    return 0;
}
