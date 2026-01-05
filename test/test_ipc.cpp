#include <boost/interprocess/shared_memory_object.hpp>
#include <boost/interprocess/mapped_region.hpp>
#include <boost/interprocess/sync/interprocess_mutex.hpp>
#include <boost/interprocess/sync/scoped_lock.hpp>
#include <iostream>
#include <cassert>
#include <cstring>
#include <thread>
#include <chrono>
#include <atomic>

namespace bip = boost::interprocess;

struct TestMessageData {
    bip::interprocess_mutex mutex;
    char message[256];
};

void test_shared_memory_creation() {
    const char* test_segment = "TestIPC_Segment_12345";
    
    try {
        bip::shared_memory_object::remove(test_segment);
        
        bip::shared_memory_object shm(
            bip::create_only,
            test_segment,
            bip::read_write
        );
        
        shm.truncate(sizeof(TestMessageData));
        
        bip::mapped_region region(shm, bip::read_write);
        void* addr = region.get_address();
        
        TestMessageData* data = new (addr) TestMessageData();
        memset(data->message, 0, sizeof(data->message));
        
        strncpy(data->message, "Test message", sizeof(data->message) - 1);
        
        bip::shared_memory_object shm2(
            bip::open_only,
            test_segment,
            bip::read_write
        );
        
        bip::mapped_region region2(shm2, bip::read_write);
        TestMessageData* data2 = static_cast<TestMessageData*>(region2.get_address());
        
        assert(strcmp(data2->message, "Test message") == 0);
        
        bip::shared_memory_object::remove(test_segment);
        
        std::cout << "✓ test_shared_memory_creation passed" << std::endl;
        
    } catch (const std::exception& ex) {
        std::cerr << "test_shared_memory_creation failed: " << ex.what() << std::endl;
        bip::shared_memory_object::remove(test_segment);
        throw;
    }
}

void test_mutex_operations() {
    const char* test_segment = "TestIPC_Mutex_12345";
    
    try {
        bip::shared_memory_object::remove(test_segment);
        
        bip::shared_memory_object shm(
            bip::create_only,
            test_segment,
            bip::read_write
        );
        
        shm.truncate(sizeof(TestMessageData));
        
        bip::mapped_region region(shm, bip::read_write);
        void* addr = region.get_address();
        
        TestMessageData* data = new (addr) TestMessageData();
        
        {
            bip::scoped_lock<bip::interprocess_mutex> lock(data->mutex);
            strncpy(data->message, "Locked message", sizeof(data->message) - 1);
        }
        
        {
            bip::scoped_lock<bip::interprocess_mutex> lock(data->mutex);
            assert(strcmp(data->message, "Locked message") == 0);
        }
        
        bip::shared_memory_object::remove(test_segment);
        
        std::cout << "✓ test_mutex_operations passed" << std::endl;
        
    } catch (const std::exception& ex) {
        std::cerr << "test_mutex_operations failed: " << ex.what() << std::endl;
        bip::shared_memory_object::remove(test_segment);
        throw;
    }
}

void test_message_buffer_overflow() {
    const char* test_segment = "TestIPC_Overflow_12345";
    
    try {
        bip::shared_memory_object::remove(test_segment);
        
        bip::shared_memory_object shm(
            bip::create_only,
            test_segment,
            bip::read_write
        );
        
        shm.truncate(sizeof(TestMessageData));
        
        bip::mapped_region region(shm, bip::read_write);
        void* addr = region.get_address();
        
        TestMessageData* data = new (addr) TestMessageData();
        
        std::string long_message(300, 'X');
        strncpy(data->message, long_message.c_str(), sizeof(data->message) - 1);
        data->message[sizeof(data->message) - 1] = '\0';
        
        assert(strlen(data->message) == 255);
        assert(data->message[255] == '\0');
        
        bip::shared_memory_object::remove(test_segment);
        
        std::cout << "✓ test_message_buffer_overflow passed" << std::endl;
        
    } catch (const std::exception& ex) {
        std::cerr << "test_message_buffer_overflow failed: " << ex.what() << std::endl;
        bip::shared_memory_object::remove(test_segment);
        throw;
    }
}

void test_thread_synchronization() {
    const char* test_segment = "TestIPC_Thread_12345";
    
    try {
        bip::shared_memory_object::remove(test_segment);
        
        bip::shared_memory_object shm(
            bip::create_only,
            test_segment,
            bip::read_write
        );
        
        shm.truncate(sizeof(TestMessageData));
        
        bip::mapped_region region(shm, bip::read_write);
        void* addr = region.get_address();
        
        TestMessageData* data = new (addr) TestMessageData();
        memset(data->message, 0, sizeof(data->message));
        
        std::atomic<bool> writer_done{false};
        std::atomic<int> reader_count{0};
        
        std::thread writer([&]() {
            for (int i = 0; i < 5; i++) {
                bip::scoped_lock<bip::interprocess_mutex> lock(data->mutex);
                snprintf(data->message, sizeof(data->message), "Message %d", i);
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            writer_done = true;
        });
        
        std::thread reader([&]() {
            while (!writer_done || reader_count < 5) {
                bip::scoped_lock<bip::interprocess_mutex> lock(data->mutex);
                if (strlen(data->message) > 0) {
                    reader_count++;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        });
        
        writer.join();
        reader.join();
        
        assert(reader_count >= 5);
        
        bip::shared_memory_object::remove(test_segment);
        
        std::cout << "✓ test_thread_synchronization passed" << std::endl;
        
    } catch (const std::exception& ex) {
        std::cerr << "test_thread_synchronization failed: " << ex.what() << std::endl;
        bip::shared_memory_object::remove(test_segment);
        throw;
    }
}

int main() {
    std::cout << "Running IPC tests..." << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    try {
        test_shared_memory_creation();
        test_mutex_operations();
        test_message_buffer_overflow();
        test_thread_synchronization();
        
        std::cout << std::string(50, '=') << std::endl;
        std::cout << "All tests passed!" << std::endl;
        return 0;
        
    } catch (const std::exception& ex) {
        std::cout << std::string(50, '=') << std::endl;
        std::cerr << "Tests failed: " << ex.what() << std::endl;
        return 1;
    }
}
