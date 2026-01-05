#include "SharedMemorySegment.h"
#include <iostream>
#include <stdexcept>
#include "ThreadSafeOutput.h"

const char* SharedMemorySegment::SEGMENT_NAME  = "IPCMessageSegment";
const char* SharedMemorySegment::OBJ_SEGM_NAME  = "ObjectSegment";
const char* SharedMemorySegment::MUTEX_NAME    = "IPCMessageMutex";
const char* SharedMemorySegment::COND_VAR_NAME = "IPCConditionVar";

SharedMemorySegment::SharedMemorySegment(const std::string& client_id)
	: is_first_client_(false), owner_cleanup_(false), client_id_(client_id) {
		try {
			createSegment();
		} catch (const bip::interprocess_exception& ex) {
			if (ex.get_error_code() == bip::already_exists_error) {
				attachSegment();
			} else {
				throw;
			}
		}
	}

SharedMemorySegment::~SharedMemorySegment() {
//	if (owner_cleanup_) {
//		cleanup();
//}
	
	cleanup();
}

void SharedMemorySegment::removeSegment(const char * seg_name){
	bip::shared_memory_object::remove(seg_name);
}
//SharedMessageData* SharedMemorySegment::getSegment()
void SharedMemorySegment::getSegment()
{
    const char *seg_name = "test_segment";
    const char *obj_name = "test_obj";
    removeSegment(seg_name);
    bip::managed_shared_memory managed_shm(bip::open_or_create, seg_name, 65536);
    SharedMessageData* data = managed_shm.find_or_construct<SharedMessageData>(obj_name)();
    //return data;
    data_ = data;//std::move(data);
}
void SharedMemorySegment::readSegment(){

	//buf->mutex;
	//bip::scoped_lock<bip::interprocess_mutex> lock(buf->mutex);
	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	std::cout << "We are reading from segment!!"<< std::endl;
}

SharedMessageData* SharedMemorySegment::getData() {data_;}

void SharedMemorySegment::createSegment() {

	try {
	        bip::shared_memory_object shm(
	             bip::open_or_create,
	             "test_obj",
	             bip::read_write
	         );
	 
	         shm.truncate(sizeof(SharedMessageData));
	 
	         bip::mapped_region region(shm, bip::read_write);
	         void* addr = region.get_address();
	 
	         data_ = new (addr) SharedMessageData();


//		bip::shared_memory_object::remove(SEGMENT_NAME);
//		bip::managed_shared_memory managed_shm(bip::open_or_create, SEGMENT_NAME, 125536);
//		data_ = managed_shm.find_or_construct<SharedMessageData>(OBJ_SEGM_NAME)();
//		owner_cleanup_ = true;


		//if(!data_->isInitialized){
		//	Message m{};
		//	memset(data_->sender_id, 0, sizeof(data_->sender_id));
			//memset(m.message, 0, sizeof(m.message));
		//	std::fill(std::begin(data_->msgs),std::end(data_->msgs),m);
		//	owner_cleanup_ = true;
		//}
		//is_first_client_ = true;
	} catch (const bip::interprocess_exception& ex) {
		std::cerr << "Failed to get shared memory segment: " << ex.what() << std::endl;
	}
}

void SharedMemorySegment::attachSegment() {
	try {
		bip::shared_memory_object shm(
				bip::open_only,
				SEGMENT_NAME,
				bip::read_write
				);

		bip::mapped_region region(shm, bip::read_write);
//		void* addr = region.get_address();

//		data_ = static_cast<SharedMessageData*>(addr);
//
//		shm_ = std::move(shm);
//		region_ = std::move(region);
//		is_first_client_ = false;
//		owner_cleanup_ = false;

		std::cout << "Attached to existing shared memory segment" << std::endl;
	} catch (const bip::interprocess_exception& ex) {
		std::cerr << "Failed to attach to shared memory segment: " << ex.what() << std::endl;
		throw;
	}
}

void SharedMemorySegment::cleanup() {
	try {
		bip::shared_memory_object::remove(SEGMENT_NAME);
		std::cout << "Cleaned up shared memory segment" << std::endl;
	} catch (const bip::interprocess_exception& ex) {
		std::cerr << "Failed to cleanup shared memory: " << ex.what() << std::endl;
	}
}

void SharedMemorySegment::writeMessage(const std::string& sender, const std::string& content) {
	if (!data_) {
		throw std::runtime_error("Shared memory not initialized");
	}

	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);

	std::string truncated_sender  = sender.substr(0, sizeof(data_->sender_id) - 1);
	std::string truncated_content = content.substr(0, sizeof(data_->msgs[0]) - 1);

	strncpy(data_->sender_id, truncated_sender.c_str(), sizeof(data_->sender_id) - 1);
	data_->sender_id[sizeof(data_->sender_id) - 1] = '\0';

	//strncpy(data_->message, truncated_content.c_str(), sizeof(data_->message) - 1);
	//data_->message[sizeof(data_->message) - 1] = '\0';

	//data_->message_counter++;
	//data_->last_message_id = data_->message_counter;
	
	data_->cond_var.notify_all();
}

bool SharedMemorySegment::readMessage(std::string& sender, std::string& content, uint64_t& message_id) {
	if (!data_) {
		throw std::runtime_error("Shared memory not initialized");
	} 
	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	std::cout << "WE ARE READING THE MESSAGE" << std::flush;
	//return false;
	return true;
	//TODO
}

uint64_t SharedMemorySegment::getLastReadId() const {
	if (!data_) {
		return 0;
	}
	return 1;//data_->last_message_id;
	//TODO
}

void SharedMemorySegment::updateLastReadId(uint64_t id) {
	if (!data_) {
		return;
	}
	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	//data_->last_message_id = id;
	//TODO
}

void SharedMemorySegment::waitForNewMessage() {
	if (!data_) {
		return;
	}

	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);

	//uint64_t current_counter = data_->message_counter;

	//while (current_counter == data_->message_counter && !data_->quit_requested) {
	//	data_->cond_var.wait(lock);
	//}
}

void SharedMemorySegment::notifyNewMessage() {
	if (!data_) {
		return;
	}
	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	data_->cond_var.notify_all();
}

bool SharedMemorySegment::shouldQuit() const {
	if (!data_) {
		return true;
	}
	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	//return data_->quit_requested || data_->message_counter == UINT64_MAX;
	return false;//test
}

void SharedMemorySegment::requestQuit() {
	if (!data_) {
		return;
	}
	bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	//data_->quit_requested = true;
	//todo
	data_->cond_var.notify_all();
}

bool SharedMemorySegment::isFirstClient() const {
	return is_first_client_;
}

void SharedMemorySegment::shutdown() {
	if (!data_) {
		return;
	}
	//clean_up();
	//bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
	//data_->cond_var.notify_all();
	
	//data_->message_counter = UINT64_MAX;
	//data_->quit_requested = true;
	//TODO
}

bool SharedMemorySegment::isShuttingDown() const {
	if (!data_) {
		return false;
	}
	//return data_->message_counter == UINT64_MAX;
	//TODO
}
