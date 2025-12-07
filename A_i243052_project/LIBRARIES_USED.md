# Comprehensive List of Libraries Used in Humans vs Aliens Project

## Standard C++ Libraries (STL Headers)

### Input/Output Streams
- **`<iostream>`** - Used in multiple files
  - **Purpose**: Standard input/output stream operations
  - **Used for**: Console output (`std::cout`), console input (`std::cin`)
  - **Files**: `main.cpp`, `GameEngine.cpp`, `Human.cpp`, `Alien.cpp`, `ColorUtils.cpp`, `ColorUtils.h`

### File Operations
- **`<fstream>`** - Used in `GameEngine.cpp`
  - **Purpose**: File stream operations for reading/writing files
  - **Used for**: Reading input files (`humans.txt`, `aliens.txt`, `weapons.txt`, `superpowers.txt`, `environment.txt`)
  - **Functions**: `std::ifstream`, `std::getline()`, `is_open()`, `close()`

### String Operations
- **`<string>`** - Used in multiple files
  - **Purpose**: String class and string operations
  - **Used for**: Character names, types, special abilities, file parsing
  - **Files**: `main.cpp`, `GameEngine.cpp`, `GameEngine.h`, `Character.h`, `Human.h`, `Alien.h`, `Weapon.h`, `Power.h`, `Environment.h`
  - **Functions**: `std::string`, `std::stoi()` (string to integer conversion)

### String Stream Operations
- **`<sstream>`** - Used in `GameEngine.cpp`
  - **Purpose**: String stream operations for parsing
  - **Used for**: Parsing lines from input files into individual tokens
  - **Functions**: `std::istringstream`, `operator>>` for token extraction

### Mathematical Operations
- **`<cmath>`** - Used in `GameEngine.cpp` and `Human.cpp`
  - **Purpose**: Mathematical functions
  - **Used for**: 
    - `std::ceil()` - Calculate stamina cost (ceiling division)
    - Rounding up damage calculations
  - **Functions**: `std::ceil()`

### Random Number Generation
- **`<cstdlib>`** - Used in `Utils.cpp`
  - **Purpose**: Standard library functions including random number generation
  - **Used for**: 
    - `rand()` - Generate random numbers
    - `srand()` - Seed random number generator
  - **Functions**: `rand()`, `srand()`

### Time Operations
- **`<ctime>`** - Used in `Utils.cpp`
  - **Purpose**: Time-related functions
  - **Used for**: 
    - `time()` - Get current time for random seed
    - `nullptr` - Null pointer constant
  - **Functions**: `time()`

### Algorithm Operations
- **`<algorithm>`** - Used in `Character.cpp`
  - **Purpose**: Standard algorithm functions
  - **Used for**: Array manipulation, sorting, searching (though minimal usage in this project)
  - **Note**: Included but not heavily used due to no STL containers restriction

### Limits
- **`<climits>`** - Used in `GameEngine.cpp` and `Alien.cpp`
  - **Purpose**: Integer limits and constants
  - **Used for**: 
    - `INT_MAX` - Maximum integer value for finding minimum health
    - `INT_MIN` - Minimum integer value (if needed)
  - **Constants**: `INT_MAX`

## Windows-Specific Libraries

### Windows API
- **`<windows.h>`** - Used in `ColorUtils.cpp` and `ColorUtils.h`
  - **Purpose**: Windows API functions and types
  - **Used for**: 
    - Console manipulation for ANSI color support
    - `HANDLE` - Handle to console output
    - `GetStdHandle()` - Get standard output handle
    - `GetConsoleMode()` - Get current console mode
    - `SetConsoleMode()` - Set console mode (enable virtual terminal processing)
    - `DWORD` - Windows data type
    - `STD_OUTPUT_HANDLE` - Standard output handle constant
    - `ENABLE_VIRTUAL_TERMINAL_PROCESSING` - Console mode flag
  - **Functions**: `GetStdHandle()`, `GetConsoleMode()`, `SetConsoleMode()`
  - **Types**: `HANDLE`, `DWORD`
  - **Note**: Windows-specific, required for color output on Windows console

## Project-Specific Headers (Custom Libraries)

### Core Game Classes
- **`Constants.h`** - Global constants (MAX_HUMANS, MAX_ALIENS, etc.)
- **`Character.h`** - Base character class
- **`Human.h`** - Human character class
- **`Alien.h`** - Alien character class
- **`GameEngine.h`** - Main game engine class
- **`Weapon.h`** - Weapon data class
- **`Power.h`** - Superpower data class
- **`Environment.h`** - Environment area data class

### Utility Classes
- **`Utils.h`** - Random number generation utilities
- **`ColorUtils.h`** - Color output utilities for console

## Summary by Category

### Standard C++ Library Headers (9 total)
1. `<iostream>` - Input/output streams
2. `<fstream>` - File operations
3. `<string>` - String operations
4. `<sstream>` - String stream parsing
5. `<cmath>` - Mathematical functions
6. `<cstdlib>` - Random numbers and general utilities
7. `<ctime>` - Time operations
8. `<algorithm>` - Algorithm functions
9. `<climits>` - Integer limits

### Platform-Specific Headers (1 total)
1. `<windows.h>` - Windows API (for color support)

### Custom Headers (11 total)
1. `Constants.h`
2. `Character.h`
3. `Human.h`
4. `Alien.h`
5. `GameEngine.h`
6. `Weapon.h`
7. `Power.h`
8. `Environment.h`
9. `Utils.h`
10. `ColorUtils.h`
11. (Various forward declarations and includes)

## Library Usage Statistics

- **Total Standard Libraries**: 9
- **Platform-Specific Libraries**: 1 (Windows only)
- **Custom Headers**: 11
- **Total Headers**: 21

## Notes

- **No STL Containers**: As per requirements, no `<vector>`, `<list>`, `<map>`, `<queue>`, `<stack>`, or `<set>` are used
- **Minimal STL Usage**: Only basic headers allowed per requirements
- **Windows Dependency**: `<windows.h>` is required for color output, making the project Windows-specific for color features (though core game logic is platform-independent)
- **File I/O**: Uses standard `<fstream>` for reading input files
- **Random Numbers**: Uses `<cstdlib>` and `<ctime>` for random number generation
- **String Parsing**: Uses `<sstream>` for parsing input file lines into tokens

## Compliance with Requirements

✅ **Allowed Libraries Used**:
- `<string>` ✓
- `<iostream>` ✓
- `<fstream>` ✓
- `<cstdlib>` ✓
- `<ctime>` ✓
- `<cmath>` ✓

❌ **STL Containers NOT Used** (as required):
- No `<vector>`
- No `<list>`
- No `<map>`
- No `<queue>`
- No `<stack>`
- No `<set>`

⚠️ **Additional Libraries Used** (beyond initial requirements):
- `<sstream>` - For string parsing (necessary for file input)
- `<climits>` - For integer limits (necessary for min/max calculations)
- `<algorithm>` - Included but minimally used
- `<windows.h>` - For Windows console color support (enhancement feature)


