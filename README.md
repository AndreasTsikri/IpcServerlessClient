# IPC Client Application

A simple Inter-Process Communication (IPC) console application using Boost.Interprocess.
An extensive use of an openCode LLM agent(Mini Max M2 & Big Pickle) has been made. The agent output the initial skeleton of the project which was not working but was good enough for scaffolding and initial implementation. Check this for similar project with bare minimum implementation
## Features

- Multiple clients can exchange messages via shared memory
- Thread-based architecture (reader + writer threads per client)
- Synchronized access using mutex and condition variables
- Graceful shutdown with signal handling
- Automatic cleanup of shared memory when last client exits

## Requirements

- C++17 or newer
- Boost libraries (interprocess, thread, system)
- CMake 3.10 or newer
- POSIX-compliant system (Linux, macOS)

## Building

```bash
mkdir build && cd build
cmake ..
make
```

## Running

```bash
./IPCClient <client_id>
```

Example:
```bash
./IPCClient Alice &
./IPCClient Bob
./IPCClient Charlie
```

## Architecture

### Shared Memory Structure
- Mutex for synchronized access
- Condition variable for efficient thread signaling
- Message counter (uint64_t)
- Message buffer (256 chars)
- Sender ID (32 chars)

### Classes

1. **SharedMemorySegment** - Manages shared memory lifecycle
2. **ReaderThread** - Monitors and displays incoming messages
3. **WriterThread** - Captures and sends user input
4. **IPCClient** - Coordinates all components

## License

MIT
