#ifndef SHARED_SEGMENT_COMMON_H
#define SHARED_SEGMENT_COMMON_H

#include <iostream>
#include "SharedMemorySegment.h"
#include "ThreadSafeOutput.h"

//const char* SEGMENT_NAME  = "IPCMessageSegment";
//const char* OBJ_SEGM_NAME  = "ObjectSegment";
//const char* MUTEX_NAME    = "IPCMessageMutex";
//const char* COND_VAR_NAME = "IPCConditionVar";

namespace SharedSegmentCommon{
	constexpr const char* SEG_NAME  = "IPCMessageSegment";
	constexpr const char* OBJ_NAME  = "IPCMessageSegment";
	constexpr const uint32_t SEG_SIZE  = 65536; //65kb 
	inline void init(bip::managed_shared_memory& shm, SharedMessageData*& d)
	{
		//const char *seg_name = "test_segment";
		//const char *obj_name = "test_obj";
		bip::managed_shared_memory managed_shm(bip::open_or_create, SEG_NAME, SEG_SIZE);
		SharedMessageData* data = managed_shm.find_or_construct<SharedMessageData>(OBJ_NAME)();
		shm = std::move(managed_shm);
		d = data;
	}
	inline void initializeSegment(SharedMessageData* d, bool updateClCounter){
		if(!d) throw("Message Segment must not be null");
		bip::scoped_lock<bip::interprocess_mutex> lock(d->mutex);
		if(updateClCounter) ++d->clientCounter;
		std::cout << "CLIENTS : " << d->clientCounter << std::endl;
		if(d->counter > 0)
			return;
		Message m{};
		d->counter       = 0;
		memset(m.sender, 0, sizeof(m.sender));
		memset(m.message, 0, sizeof(m.message));
		std::fill(std::begin(d->msgs),std::end(d->msgs), m);
	} 
	inline bool readSegment(SharedMessageData* d, size_t& local_counter){
		//std::cout << "READER TRIED TO READ!"<< std::endl;
		bool readMessage = false;
		while(d->counter > local_counter)//if(d->counter > local_counter)
		{
			readMessage = true;
			//std::cout << "Local counter is:  " << local_counter << std::endl; 
			//std::cout << "Shared counter is:  " << d->counter << std::endl; 
			//std::cout << "THE MESSAGE IS : "<< d->msgs[local_counter].message << std::endl;
			ThreadSafeOutput::printPrompt(d->msgs[local_counter].sender);
			std::cout <<  d->msgs[local_counter++].message << std::endl;
		}
		return readMessage;
	}
	inline void removeSegment(SharedMessageData* d){
		bip::scoped_lock<bip::interprocess_mutex> lock(d->mutex);
		if(d->clientCounter > 1)	
		{	
			std::cout << "DECREASED CLIENT" << std::endl;
			d->clientCounter--;
			return;
		}
		bip::shared_memory_object::remove(SEG_NAME);
	}
	inline void fillSegment(SharedMessageData* d, const char src[], const char sndr[]){
		bip::scoped_lock<bip::interprocess_mutex> lock(d->mutex);
		auto pos = d->counter;
		size_t ms_size = sizeof(d->msgs[pos].message);
		size_t s_size  = sizeof(d->msgs[pos].sender);
		std::strncpy(d->msgs[pos].message, src, ms_size - 1);
		std::strncpy(d->msgs[pos].sender, sndr, s_size - 1);
		d->msgs[pos].message[ms_size - 1] = '\0';
		d->msgs[pos].sender[s_size - 1]   = '\0';
		d->counter++;
		d->cond_var.notify_all();
		//std::cout << "WRITE WRITTEN : " << src << std::endl;
	}

}
#endif//SHARED_SEGMENT_COMMON_H
