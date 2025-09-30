# High-Frequency Logger

## 📌 Project Summary

The **High-Frequency Logger** is a low-latency C++ command-line logging
system.\
It is designed for scenarios where thousands of log messages per second
must be processed with minimal latency.

### Key Features

-   **Lock-Free Circular Buffer** for ultra-low-latency
    producer-consumer design.\
-   **Batch Disk Writes** to reduce I/O overhead and increase
    throughput.\
-   **Thread-Safe Logger** supporting multiple concurrent producers.\
-   **Real-Time CLI Viewer** that streams logs live without reading from
    disk.\
-   Built with **CMake** and organized into `include/`, `src/`, and
    `build/` folders.

------------------------------------------------------------------------

## 📂 Project Structure

    HighFreqLogger/
    ├── CMakeLists.txt
    ├── include/
    │   ├── Logger.h
    │   ├── LogBuffer.h
    │   ├── LogWriter.h
    │   ├── LogViewer.h
    ├── src/
    │   ├── main.cpp
    │   ├── Logger.cpp
    │   ├── LogBuffer.cpp
    │   ├── LogWriter.cpp
    │   ├── LogViewer.cpp
    ├── build/

------------------------------------------------------------------------

## ⚙️ Implementation

### Components

1.  **Logger** -- Producer that pushes messages into the buffer.\
2.  **LogBuffer** -- Lock-free circular buffer using atomics for
    ultra-fast push/pop.\
3.  **LogWriter** -- Consumer that writes logs to disk in efficient
    batches.\
4.  **LogViewer** -- Consumer that displays logs in real time on the
    CLI.

### Low-Latency Design

-   Circular buffer avoids locks and minimizes contention.\
-   Batch disk writes reduce syscall overhead.\
-   Real-time CLI viewer consumes directly from the buffer with sub-ms
    delay.

------------------------------------------------------------------------

## 🚀 Build and Run

### Requirements

-   **CMake \>= 3.16**\
-   **C++20 compatible compiler** (GCC, Clang, MSVC)

### Build Instructions

``` bash
# Clone repository
git clone <repo-url>
cd HighFreqLogger

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build project
cmake --build .
```

### Run

``` bash
./HighFreqLogger
```

Logs will be written to **logs.txt** and streamed live in the terminal.

------------------------------------------------------------------------

## 📖 Usage Notes

-   Adjust **buffer size** in `main.cpp` when creating `LogBuffer`.\
-   Tune **batch size** in `LogWriter` for latency vs throughput.\
-   Extend `LogViewer` to filter messages, show last N logs, or add
    color output.

------------------------------------------------------------------------

## 🔮 Future Improvements

-   Scrolling CLI dashboard for live logs.\
-   Support for log severity levels (INFO, WARN, ERROR).\
-   Network log streaming support (send logs over TCP/UDP).


## License 📜

[MIT](./LICENSE) © 2025 Bruno Maio