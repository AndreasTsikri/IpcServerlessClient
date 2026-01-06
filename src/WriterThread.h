#ifndef WRITER_THREAD_H
#define WRITER_THREAD_H

#include "SharedMemorySegment.h"
#include <thread>
#include <atomic>
#include <iostream>
#include <string>
#include <chrono>

class WriterThread {
public:
    //WriterThread(SharedMemorySegment& shm_segment);
    WriterThread(std::string& sender);
    ~WriterThread();

    void start();
    void stop();
    void join();

    bool isRunning() const;

private:
    void initializeSegment(SharedMessageData* d);
    void fillSegment(SharedMessageData* d, const char src[]);
    void waitUpdateSegment(SharedMessageData* d);
    void removeSegment(const char * seg_name);
    void run();
    bool getUserInput(std::string& input);

    //SharedMemorySegment& shm_segment_;
    std::thread thread_;
    std::string client_id_;
    bip::managed_shared_memory managed_shm_;
    SharedMessageData* data_;
   std::atomic<bool> running_{false};
};
#endif // WRITER_THREAD_H
