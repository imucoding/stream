#pragma once

extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
}

#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>

#include "Logger.h"

using namespace std;

template<typename T>
class Queue
{
    private:
        string name;
        
        queue<T> queue_;
        mutex mutex_;
        condition_variable not_empty;
        condition_variable not_full;

        bool running = false;

        size_t capacity = 0;

    public:
        Queue(string name)
        {
            this->name = name;
            if(name.find("packet") != string::npos)
            {
                capacity = 0;
            }
            else if(name.find("frame") != string::npos)
            {
                capacity = 50;
            }
        }

        Queue(){}

        void push(T item)
        {
            unique_lock<mutex> lock(mutex_);
            if(capacity > 0 && queue_.size() >= capacity)
            {
                not_full.wait(lock, [this]{return !running || queue_.size() < capacity;});
                
                if(!running) return;
            }

            queue_.push(move(item));

            lock.unlock();
            not_empty.notify_one();
        }

        bool pop(T& item)
        {
            unique_lock<mutex> lock(mutex_);
            not_empty.wait(lock, [this]{return !running || !queue_.empty();})

            if(queue_.empty()) return false;

            item = move(queue_.front());
            queue_.pop();

            lock.unlock();
            not_full.notify_one();
            return true;
        }

        void stop()
        {
            unique_lock<mutex> lock(mutex_);
            running = false;
            not_empty.notify_all();
            not_full.notify_all();

            BOOST_LOG(debug) << "[" << name << "] queue stopped.";
        }

};