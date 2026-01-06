#ifndef SHARED_MEMORY_SEGMENT_H
#define SHARED_MEMORY_SEGMENT_H

#include <boost/interprocess/shared_memory_object.hpp>
#include <boost/interprocess/managed_shared_memory.hpp>
#include <boost/interprocess/mapped_region.hpp>
#include <boost/interprocess/sync/interprocess_mutex.hpp>
#include <boost/interprocess/sync/interprocess_condition.hpp>
#include <boost/interprocess/sync/scoped_lock.hpp>
#include <cstdint>
#include <cstring>
#include <string>
#include <stdexcept>

namespace bip = boost::interprocess;

struct Message{
	char message[100];
	char sender[32];
};

struct SharedMessageData {
	Message msgs[100];
	size_t counter;//{0};
	char sender_id[32];
	int clientCounter;//{0};
	bip::interprocess_mutex mutex;
	bip::interprocess_condition cond_var;
};

////class SharedMemorySegment {
//	public:
//		static const char* SEGMENT_NAME;
//		static const char* OBJ_SEGM_NAME;
//		static const char* MUTEX_NAME;
//		static const char* COND_VAR_NAME;
//
//		explicit SharedMemorySegment(const std::string& client_id);
//		~SharedMemorySegment();
//
//		void writeMessage(const std::string& sender, const std::string& content);
//		bool readMessage(std::string& sender, std::string& content, uint64_t& message_id);
//		uint64_t getLastReadId() const;
//		void updateLastReadId(uint64_t id);
//		void waitForNewMessage();
//		void notifyNewMessage();
//		bool shouldQuit() const;
//		void requestQuit();
//		bool isFirstClient() const;
//		void shutdown();
//		bool isShuttingDown() const;
//
//		void getSegment();
//		void removeSegment(const char * seg_name);
//		void readSegment();
//		SharedMessageData* getData();
//
//	private:
//		void createSegment();
//		void attachSegment();
//		void cleanup();
//
//		//bip::shared_memory_object shm_;
//		bip::managed_shared_memory managed_shm_;
//		SharedMessageData* data_;
//		bool is_first_client_;
//		bool owner_cleanup_;
//		std::string client_id_;
//};
#endif // SHARED_MEMORY_SEGMENT_H
