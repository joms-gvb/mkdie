# mkdie

`mkdie` is a simple command-line tool written in C that creates a directory as well as an ASCII art file within
that directory. The tool is designed to generate a file at the path `dirname/filename`, where both `dirname` and
`filename` are the same user-provided argument. The `dirname' and the `filename` are prefixed by `dead_`.
This provides a humorous twist for those who mistype the common `mkdir` command. 

## Table of Contents

- [Features](#features)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [Code Overview](#code-overview)
- [Contributing](#contributing)
- [License](#license)
- [Acknowledgments](#acknowledgments)

### Features

- **Directory Creation**: Creates a directory based on user input.
- **ASCII Art File**: Inside the created directory, it generates a file with simple ASCII art.
- **Humorous Twist**: Serves as a reminder when the user mistypes commonly used commands like `mkdir`.

## Getting Started

### Prerequisites

Before you begin, ensure you have the following installed:

- **C Compiler**: The project has been tested with various compilers, including:
  - **GCC** (GNU Compiler Collection) - Default target in the Makefile.
  - **Clang** - Another popular compiler with excellent support.
  - **TCC** (Tiny C Compiler) - A lightweight alternative.
  
  You can install these compilers using the following commands based on your operating system:
  - **Ubuntu/Debian**: 
    ```bash
    sudo apt install build-essential clang tcc
    ```
  - **Fedora**: 
    ```
    sudo dnf install gcc clang tcc
    ```
  - **macOS**: Install Xcode Command Line Tools with:
    ```bash
    xcode-select --install
    ```
    
- **Make**: While optional, having `make` installed can simplify the build process.

### Installation

1. **Clone the repository** to your local machine using Git:
   ```bash
     git clone https://github.com/username/mkdie.git
2. **Navigate to the project directory**:
   ```bash
    cd mkdie
   ```
3. ** Compile the Code:** If you have make, you can simply run:
   ```bash
   make
   ```
   The default target in the Makefile is set to use GCC.
   Alternativley, you can manually compile it using;
   ```bash
   gcc mkdie.c -o mkdie
   ```
   If you did use the Makefile, the compiled program will be in `path/to/mkdie/bin/`

### Running the Tool
After compiling, you can run the tool using the following command pattern:
```bash
./mkdie <dir_name>
```
Replace `<dir_name>` with the name you want for your directory and file. For example:
```bash
./mkdie examplename
```
This command will create a directory named dead_examplename, and within that directory, it will create a file 
dead_examplename containing simple ASCII art. 

### Troubleshooting

If you encounter issues while using `mkdie`, here are some common problems and their solutions:
- **Permission Denied**: If you receive a permission error, ensure you have the necessary permissions to 
create directories and files in the specified location.
- **Compiler Errors**: If you face compilation errors, ensure you have the correct compiler installed and that 
it's accessible in your PATH.

### Contributing
1. Fork the repository.
2. Create a new branch (```git checkout -b feature-branch```).
3. Make your changes.
4. Commit your changes (```git commit -m 'Add new features' or 'Fix typos' etc. ).
5. Push to the branch (```git push origin feature-branch```).
6. Open a pull request.

### License
This project is licensed under the [MIT License](LICENSE).

