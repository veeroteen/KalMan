#pragma once
#include <list>
#include "MISC.h"

template <typename T>
class SlipperyQueue
{
	size_t _maxSize;
	std::list<T> queue;

public:
	SlipperyQueue(size_t maxSize) : _maxSize(maxSize) {};
	SlipperyQueue() = default;
	void push (const T &elem)
	{
		queue.push_back(elem);
		if(queue.size() > 3)
		{
			pop();
		}
	}
	void pop ()
	{
		queue.pop_front();
	}
	auto begin()
	{
		return queue.begin();
	}
	auto end()
	{
		return queue.end();
	}
	size_t size()
	{
		return queue.size();
	}
	size_t maxSize()
	{
		return _maxSize;
	}
};