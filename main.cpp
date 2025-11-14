#include <thread>
#include <iostream>
#include "ringBuffer.hpp"

const static size_t BUFFER_SIZE = 10;
const static size_t NUMBER_OF_OPERATIONS = 20;

int main(){
    RingBuffer<int> ring_buffer{BUFFER_SIZE};

    std::thread producer([&](){
        for (int i = 0; i < NUMBER_OF_OPERATIONS; ++i){
            ring_buffer.write(i);
            std::cout << "Produced: " << i << std::endl;
        };
    });

    std::thread consumer([&](){
        for (int i = 0; i < NUMBER_OF_OPERATIONS; ++i){
            int val = ring_buffer.read();
            std::cout << "Consumer: " << val << std::endl;
        };
    });
    producer.join();
    consumer.join();
};