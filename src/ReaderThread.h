#ifndef READER_THREAD_H
#define READER_THREAD_H

#include "SharedMemorySegment.h"

#include <thread>
#include <atomic>
#include <iostream>
#include <chrono>

class ReaderThread {
public:
    //ReaderThread(SharedMemorySegment& shm_segment );
    ReaderThread(std::string& sender);
    ~ReaderThread();

    void start();
    void stop();
    void join();

    bool isRunning() const;

private:
    void run();
    void displayMessage(const std::string& sender, const std::string& content, uint64_t message_id);

	void initializeSegment(SharedMessageData* data);
    bool readSegment(SharedMessageData* data, size_t& local_counter);
   //SharedMemorySegment& shm_manager_;
    std::thread thread_;
    std::atomic<bool> running_{false};
    std::string client_id_;
    size_t thread_message_counter_;

    bip::managed_shared_memory managed_shm_;
    SharedMessageData* data_;
};
#endif // READER_THREAD_H
