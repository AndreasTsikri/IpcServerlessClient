#ifndef SHARED_SEGMENT_COMMON_H
#define SHARED_SEGMENT_COMMON_H

#include <iostream>
#include "SharedMemorySegment.h"
#include "ThreadSafeOutput.h"
namespace SharedSegmentCommon{
	inline void init(bip::managed_shared_memory& shm, SharedMessageData*& d)
	{
		const char *seg_name = "test_segment";
		const char *obj_name = "test_obj";
		bip::managed_shared_memory managed_shm(bip::open_or_create, seg_name, 65536);
		SharedMessageData* data = managed_shm.find_or_construct<SharedMessageData>(obj_name)();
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
		memset(d->sender_id, 0, sizeof(d->sender_id));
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
			ThreadSafeOutput::printPrompt("User:");
			std::cout <<  d->msgs[local_counter++].message << std::endl;
		}
		return readMessage;
	}
	inline void removeSegment(SharedMessageData* d, const char seg_name[]){
		bip::scoped_lock<bip::interprocess_mutex> lock(d->mutex);
		if(d->clientCounter > 1)	
		{	
			std::cout << "DECRESED CLIENT" << std::endl;
			d->clientCounter--;
			return;
		}
		bip::shared_memory_object::remove(seg_name);
	}
	inline void fillSegment(SharedMessageData* d, const char src[]){
		bip::scoped_lock<bip::interprocess_mutex> lock(d->mutex);
		auto pos = d->counter;
		std::strncpy(d->msgs[pos].message, src, sizeof(d->msgs[pos].message) - 1);
		d->msgs[pos].message[99] = '\0';
		d->counter++;
		d->cond_var.notify_all();
		//std::cout << "WRITE WRITTEN : " << src << std::endl;
	}
}
#endif//SHARED_SEGMENT_COMMON_H
