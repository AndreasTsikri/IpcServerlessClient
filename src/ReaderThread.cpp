#include "ReaderThread.h"
#include "ThreadSafeOutput.h"
#include <iostream>
#include <chrono>

#include "SharedSegmentCommon.h"

ReaderThread::ReaderThread(){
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
