#ifndef IPC_CLIENT_H
#define IPC_CLIENT_H

#include "SharedMemorySegment.h"
#include "ReaderThread.h"
#include "WriterThread.h"
#include <csignal>
#include <atomic>

class IPCClient {
public:
    explicit IPCClient(const std::string& client_id);
    ~IPCClient();

    int run();

    static void signalHandler(int signal);
    static bool shouldStop();

private:
    void setupSignalHandlers();
    void cleanup();

    std::string client_id_;
    //SharedMemorySegment* shm_manager_;
    ReaderThread* reader_thread_;
    WriterThread* writer_thread_;
    
    static std::atomic<bool> stop_requested_;
    static IPCClient* instance_;
};

#endif // IPC_CLIENT_H
