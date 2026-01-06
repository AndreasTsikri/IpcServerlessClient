#include "ReaderThread.h"
#include "ThreadSafeOutput.h"
#include <iostream>
#include <chrono>

#include "SharedSegmentCommon.h"

ReaderThread::ReaderThread(std::string& sender){
	try{
		SharedSegmentCommon::init(managed_shm_, data_);
		SharedSegmentCommon::initializeSegment(data_, true);
		thread_message_counter_ = 0;
	}
	catch(const std::exception& ex){
		std::cout << "An exception occured in reader thread (Initialization) : " << ex.what()<< std::endl;
		throw;
	}
}

ReaderThread::~ReaderThread() {
	stop();
	join();
}

void ReaderThread::start() {
	running_ = true;
	thread_ = std::thread(&ReaderThread::run, this);
}

void ReaderThread::stop() {
	std::cout << "READER STOPPED" << std::endl;
	running_ = false;
	ThreadSafeOutput::shuttDown();
	if(data_)
		data_->cond_var.notify_all();
}

void ReaderThread::join() {
	if (thread_.joinable()) {
		thread_.join();
	}
}

bool ReaderThread::isRunning() const {
	return running_.load();
}

void ReaderThread::run(){
	try{
		bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
		while (running_ && !ThreadSafeOutput::shutting_down.load()) {
			//std::cout << "READIIIIIING" <<  std::endl;
			data_->cond_var.wait(lock);		
			//if(SharedSegmentCommon::readSegment(data_, thread_message_counter_))
			SharedSegmentCommon::readSegment(data_, thread_message_counter_);
			//thread_message_counter_++;
		}
	}catch (const std::exception& ex) { 
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		std::cout << "An exception occured in reader thread : " << ex.what()<< std::endl;
	}		
}
//ReaderThread::ReaderThread(){
//		const char *seg_name = "test_segment";
//		const char *obj_name = "test_obj";
//		bip::managed_shared_memory managed_shm(bip::open_or_create, seg_name, 65536);
//		SharedMessageData* data_ = managed_shm.find_or_construct<SharedMessageData>(obj_name)();
//		managed_shm_ = std::move(managed_shm);
//	
//    thread_message_counter_ = 0;
//}

//void ReaderThread::initializeSegment(SharedMessageData* d){
//	bip::scoped_lock<bip::interprocess_mutex> lock(d->mutex);
//    if(d->counter && d->counter > 0)
//		return;
//	Message m{};
//    d->counter = 0;
//    memset(d->sender_id, 0, sizeof(d->sender_id));
//    memset(m.message, 0, sizeof(m.message));
//    std::fill(std::begin(d->msgs),std::end(d->msgs), m);
//}
//bool ReaderThread::readSegment(SharedMessageData* d, size_t& local_counter){
//	//std::cout << "READER TRIED TO READ!"<< std::endl;
//	if(d->counter > local_counter)
//	{
//		std::cout << "Local counter is:  " << local_counter << std::endl; 
//		std::cout << "Shared counter is:  " << d->counter << std::endl; 
//		std::cout << "THE MESSAGE IS : "<< d->msgs[local_counter].message << std::endl;
//		return true;
//	}
//	return false;
//}
//
//void ReaderThread::run() {
//	//while (running_.load()) {
//	while (running_ && !ThreadSafeOutput::shutting_down.load()) {
//		bip::scoped_lock<bip::interprocess_mutex> lock(data_->mutex);
//		std::cout << "READIIIIIING " <<  std::endl;
//		std::this_thread::sleep_for(std::chrono::milliseconds(500));
//		try {
//			//char src[100];
//			std::string src;
//			std::cout << "[user]:" << std::flush;
//			if(!std::getline(std::cin, src))
//				break;
//
//			//char src[] = "hello world";
//			if(src.empty()) 
//				continue;
//			fillSegment(data_, src.c_str());
//			//std::cout << "THE MESSAGE IS : "<< data_->msgs[0].message << std::endl;
//			readSegment(data_);
//		}catch (const std::exception& ex) { 
//			std::this_thread::sleep_for(std::chrono::milliseconds(100));
//		}
//	}
//}
