#ifndef THREAD_SAFE_OUTPUT_H
#define THREAD_SAFE_OUTPUT_H

#include <iostream>
#include <mutex>
#include <atomic>

namespace ThreadSafeOutput {
	extern std::mutex cout_mutex;
	extern std::atomic<bool> shutting_down;

	inline void shuttDown(){
		//std::lock_guard<std::mutex> lock(cout_mutex);
		ThreadSafeOutput::shutting_down = false;
	}

	inline void print(const std::string& message) {
		//std::lock_guard<std::mutex> lock(cout_mutex);
		if (!shutting_down.load()) {
			std::cout << message << std::flush;
		}
	}

	inline void printLine(const std::string& message) {
		//std::lock_guard<std::mutex> lock(cout_mutex);
		if (!shutting_down.load()) {
			std::cout << message << std::endl;
		}
	}

	inline void printMessage(const std::string& sender, const std::string& content, const std::string& client_id) {
		//std::lock_guard<std::mutex> lock(cout_mutex);
		if (!shutting_down.load()) {
			std::cout << "[" << sender << "]: " << content << std::endl;
			std::cout << "[" << client_id << "]: " << std::flush;
		}
	}

	inline void printPrompt(const std::string& client_id) {
		//std::lock_guard<std::mutex> lock(cout_mutex);
		if (!shutting_down.load()) {
			std::cout << "[" << client_id << "]: " << std::flush;
		}
	}
}

#endif // THREAD_SAFE_OUTPUT_H
