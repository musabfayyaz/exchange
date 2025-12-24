# Crypto & Gold Exchange Simulator

This is a C++ command-line application that simulates a crypto and gold exchange, designed to look like a professional trading terminal.

## Setup Instructions

This project requires two external, header-only libraries: `nlohmann/json` and `tabulate`.

1.  **Create an `include` directory** in the root of the project if it doesn't exist. The provided `CMakeLists.txt` will create this for you automatically when you first run cmake.

2.  **Download `nlohmann/json`:**
    *   Go to [https://github.com/nlohmann/json/releases](https://github.com/nlohmann/json/releases).
    *   Download the `json.hpp` file from the latest release.
    *   Place the `json.hpp` file inside the `include/` directory.

3.  **Download `tabulate`:**
    *   Go to [https://github.com/p-ranav/tabulate](https://github.com/p-ranav/tabulate).
    *   Download the entire project as a ZIP file.
    *   From the downloaded and unzipped folder, copy the `include/tabulate` directory into your project's `include/` directory.
    *   Your final structure should look like this: `include/tabulate/table.hpp`.

## Build Instructions

Once the libraries are in place, you can build the project using CMake:

```bash
# Create a build directory
mkdir build
cd build

# Generate build files
cmake ..

# Compile the project
make

# Run the simulator
./exchange
```
