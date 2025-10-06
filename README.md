# Automated Disk Partitioning Utility

A command-line utility for Windows designed to automate the creation of a new disk partition. The tool intelligently scans the system to suggest a target disk and an available drive letter, then prompts the user for final confirmation before executing any changes.

-----

## ** Disclaimer**

**This is a powerful tool that directly modifies your system's disk partition structure. Incorrect use can lead to irreversible data loss and may render your operating system unbootable. The author is not responsible for any damage caused by the use of this software. Use it at your own risk and only if you fully understand what it does. Always back up your data before performing any disk operations.**

## Features

  - **No Temporary Files**: Interacts directly with the Windows `diskpart` utility via pipes, avoiding the need for temporary script files.
  - **Intelligent Target Selection**: Automatically identifies a suitable target disk (based on the last available disk index) and the first available drive letter for the new partition.
  - **Safety Confirmation**: Implements a critical confirmation step where the user must explicitly approve the proposed partitioning plan before any destructive actions are taken.
  - **Scriptable**: As a command-line tool, it can be integrated into larger automation scripts, while still providing essential feedback and safety checks.
  - **Self-Contained**: Written in standard C++ with no external library dependencies.

## Prerequisites

  - **Operating System**: Windows 10 / Windows 11.
  - **Compiler**: A C++ compiler that supports C++11 or later (e.g., MinGW g++, MSVC from Visual Studio).
  - **Administrator Privileges**: The compiled executable must be run with administrative rights to interact with `diskpart`.

## Building the Project

1.  Clone the repository or save the source code as `main.cpp`.

2.  Open a command prompt or terminal with access to your C++ compiler.

3.  Compile the source code using the following command (example with g++):

    ```sh
    g++ -o partition_tool.exe main.cpp -std=c++11 -static
    ```

    This will create an executable file named `partition_tool.exe`.

## Usage

1.  Open a Command Prompt (CMD) or PowerShell **as an Administrator**.

2.  Navigate to the directory where you compiled `partition_tool.exe`.

3.  Run the executable:

    ```sh
    .\partition_tool.exe
    ```

4.  The tool will scan your system and present a proposed plan, for example:

    ```
    --- Automated Plan ---
    Target Disk Found:   1
    Available Letter:    E
    Partition Size:      512 MB
    ----------------------
    Do you want to execute this plan? (Type 'YES' to continue):
    ```

5.  Carefully review the plan. To proceed, type `YES` and press Enter. Any other input will safely cancel the operation.

## How It Works

The utility operates by programmatically interacting with the standard Windows `diskpart.exe` command-line tool.

1.  **System Scanning**: It uses `_popen()` to execute `echo list disk | diskpart` and `echo list volume | diskpart`. The standard output from these commands is captured as a string.
2.  **Output Parsing**: The captured string output is parsed to determine the index of the last available disk and to compile a list of currently used drive letters.
3.  **Target Logic**: Based on the parsed data, it suggests a target disk and the first alphabetically available drive letter (from D to Z).
4.  **Confirmation**: The proposed operation is displayed to the user, and the program waits for explicit confirmation before proceeding.
5.  **Execution**: Upon confirmation, a final command string is constructed and piped directly into a new `diskpart` instance for execution.

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.
