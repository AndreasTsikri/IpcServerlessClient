#include "WriterThread.h"
#include "ThreadSafeOutput.h"
#include <iostream>
#include <chrono>
#include <cstring>
#include "SharedSegmentCommon.h"

WriterThread::WriterThread(std::string& client_id){
	try{
		SharedSegmentCommon::init(managed_shm_, data_);
		SharedSegmentCommon::initializeSegment(data_, false);
		client_id_ = client_id;
	}catch (const std::exception& ex) { 
		std::cout << "An exception occured in writer thread (Initialization) : " << ex.what()<< std::endl;
		throw;
	}
}

WriterThread::~WriterThread() {
	stop();
	if(data_){
		SharedSegmentCommon::removeSegment(data_, "test_segment");
		data_->cond_var.notify_all();
	}
	join();
}

void WriterThread::start() {
	running_ = true;
	thread_ = std::thread(&WriterThread::run, this);
}

void WriterThread::stop() {
	std::cout << "WRITER STOPPED" << std::endl;
	running_ = false;
	ThreadSafeOutput::shuttDown();
}

void WriterThread::join() {
	if (thread_.joinable()) {
		thread_.join();
	}
}

bool WriterThread::isRunning() const {
	return running_.load();
}

void WriterThread::waitUpdateSegment(SharedMessageData* d){
	std::string input;
	while (running_ && !ThreadSafeOutput::shutting_down.load() && getUserInput(input)){
		if(input == "quit"){
			stop();
			break;
		}
		if(!input.empty()) 
			SharedSegmentCommon::fillSegment(d, input.c_str(), client_id_.c_str());
	}
}
void WriterThread::run() {
	try {

		waitUpdateSegment(data_);

	} catch (const std::exception& ex) {
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	} 
}

bool WriterThread::getUserInput(std::string& input) {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return false;
	}
	if(!line.empty()){
		// Move cursor up one line and clear it
		std::cout << "\033[A"   // cursor up
			<< "\033[2K"; // clear entire line
	}
	input = line;
	return true;
}
