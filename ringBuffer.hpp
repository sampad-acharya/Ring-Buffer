#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <stdexcept>
#include <iostream>

template<typename T>
class RingBuffer{
    private:
    static constexpr size_t DEFAULT_BUFFER_SIZE = 10;
        std::vector<T> buffer;
        size_t head{};
        size_t tail{};
        size_t capacity;
        size_t count{};
        std::mutex mtx;
        std::condition_variable not_full;
        std::condition_variable not_empty;

    public:
        RingBuffer(size_t buffer_size): buffer(buffer_size), capacity{buffer_size}{}
        RingBuffer(): RingBuffer(DEFAULT_BUFFER_SIZE){}
        ~RingBuffer() = default;

        T read(){
            std::unique_lock<std::mutex> lock(mtx);
            not_empty.wait(lock, [this](){ return count > 0;});
            T val = buffer[head];
            head = (head + 1) % capacity;
            --count;
            std::cout << "Consumer value read: " << val << std::endl;
            not_full.notify_one();
            return val;
        };

        void write(const T &value){
            std::unique_lock<std::mutex> lock(mtx);
            not_full.wait(lock, [this](){ return count < capacity;});
            buffer[tail] = value;
            tail = (tail + 1) % capacity;
            ++count;
            std::cout << "Producer value write: " << value << std::endl;
            not_empty.notify_one();
            return;
        };

        bool empty() const{
            std::lock_guard<std::mutex> lock(mtx);
            return count == 0;
        }

        bool full() const{
            std::lock_guard<std::mutex> lock(mtx);
            return count == capacity;
        }

        size_t size() const{ 
            std::lock_guard<std::mutex> lock(mtx);
            return count;
        }
};