#include "IPCClient.h"
#include "ThreadSafeOutput.h"
#include <iostream>
#include <csignal>
#include <thread>

std::atomic<bool> IPCClient::stop_requested_{false};
IPCClient* IPCClient::instance_ = nullptr;

IPCClient::IPCClient(const std::string& client_id)
	: client_id_(client_id),
	shm_manager_(nullptr), 
	reader_thread_(nullptr),
	writer_thread_(nullptr) {
		instance_ = this;
		setupSignalHandlers();
	}

IPCClient::~IPCClient() {
	cleanup();
	instance_ = nullptr;
}

void IPCClient::signalHandler(int signal) {
	ThreadSafeOutput::printLine("Received signal " + std::to_string(signal) + ", shutting down...");
	stop_requested_ = true;
	ThreadSafeOutput::shutting_down.store(true);

	if (instance_) {
		instance_->cleanup();
	}
}

bool IPCClient::shouldStop() {
	return stop_requested_.load();
}

void IPCClient::setupSignalHandlers() {
	struct sigaction sa;
	sa.sa_handler = signalHandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	sigaction(SIGINT, &sa, nullptr);
	sigaction(SIGTERM, &sa, nullptr);
}

void IPCClient::cleanup() {

	std::this_thread::sleep_for(std::chrono::milliseconds(300));

	if (reader_thread_) {
		delete reader_thread_;
		reader_thread_ = nullptr;
	}
	ThreadSafeOutput::printLine("READER : REMOVED");

	if (writer_thread_) {
		delete writer_thread_;
		writer_thread_ = nullptr;
	}   
	ThreadSafeOutput::printLine("WRITER : REMOVED");

	//   if (shm_manager_) {
	//       delete shm_manager_;
	//       shm_manager_ = nullptr;
	//   }
	//   ThreadSafeOutput::printLine("SEGMENT : REMOVED");

	ThreadSafeOutput::printLine("Cleanup completed for client: " + client_id_);
}

int IPCClient::run() {
	try {
		//shm_manager_ = new SharedMemorySegment(client_id_);
		//ThreadSafeOutput::printLine("Memory Manager Created ok!! Initializing Threads");
		//reader_thread_ = new ReaderThread(*shm_manager_);
		//writer_thread_ = new WriterThread(*shm_manager_);
		ThreadSafeOutput::printLine("Starting IPC Client: " + client_id_);

		reader_thread_ = new ReaderThread(client_id_);
		ThreadSafeOutput::printLine("READER : Initialized");

		std::this_thread::sleep_for(std::chrono::milliseconds(100));

		writer_thread_ = new WriterThread(client_id_);
		ThreadSafeOutput::printLine("WRITER : Initialized");
		
		reader_thread_->start();
		writer_thread_->start();

		//std::this_thread::sleep_for(std::chrono::milliseconds(9000));
		while(!shouldStop() && writer_thread_->isRunning() && reader_thread_->isRunning()){
		}

	} catch (const std::exception& ex) {
		ThreadSafeOutput::printLine(std::string("Fatal error: ") + ex.what());
		cleanup();
		return 1;
	}
	ThreadSafeOutput::printLine("TRY CLEANUP!!");
	return 0;
}
