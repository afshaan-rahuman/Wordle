## Requirements

Make sure the following software is installed:

- **C++ Compiler:** GCC with C++17 support.
- **CMake:** Build configuration tool.
- **Ninja:** Build system.
- **Qt 6:** With the Qt Widgets module.

The project was developed and tested using GCC, CMake, Ninja, and Qt 6 on Windows.

## Setup and Installation

1. Download or clone the repository.

2. Open a terminal in the `wordle_endsem_version` directory.

3. Ensure that `words.txt` is present in the same directory as `CMakeLists.txt`.

4. Configure the project using:

   ```bash
   cmake -S . -B build -G Ninja
   ```

   If CMake cannot locate Qt 6 automatically, set `CMAKE_PREFIX_PATH` to the Qt 6 installation directory.

5. Build the project:

   ```bash
   cmake --build build
   ```

## Running the Application

After a successful build, run the application from the `wordle_endsem_version` directory:

**Windows:**

```powershell
.\build\WordleEndsem.exe
```

## How to Play

- Type letters using your physical keyboard.
- Press **Backspace** to remove the last letter.
- Press **Enter** to submit your guess.
- Use the **New Game** button to start a new game.

