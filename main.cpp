#include <iostream>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <array>
#include <optional>

template<typename T, std::size_t N>
class Queue {
public:
    Queue() : size(N){
    }

    void push(T& el)
    {
        std::unique_lock<std::mutex> lock(m);
        not_full.wait(lock, [this] {
            return m_queue.size() < size;
        });
        m_queue.push(el);
        not_empty.notify_one();
    }

    T pop()
    {
        std::unique_lock<std::mutex> lock(m);
        not_empty.wait_for(m, [this] {
            return !m_queue.empty();
        });
        not_full.notify_one();
        return m_queue.pop();
    }



private:
    std::mutex m;
    std::condition_variable not_full;
    std::condition_variable not_empty;
    std::queue<T> m_queue;
    std::size_t size;
};

template<typename T, std::size_t SIZE>
class SPSQAtomic {
public:

    SPSQAtomic( std::size_t cap ) : m_size(0)
    {

    }

    bool push( T& el )
    {
        std::size_t s = m_size.load(std::memory_order_acquire);
        if( s == SIZE )
            return false;
        m_array[head] = el;
        head = (head + 1) % SIZE;
        m_size.fetch_add(1, std::memory_order_release);
    }

    std::optional<T> pop()
    {
        std::size_t s = m_size.load(std::memory_order_acquire);
        if (s == SIZE)
            return std::nullopt;
        m_array[tail] = m_array[head];
        tail = (tail + 1) % SIZE;
        m_size.fetch_add(1, std::memory_order_relaxed);
    }

private:
    std::atomic<std::size_t> m_size;
    std::size_t head = 0;
    std::size_t tail = 0;
    std::array<T, SIZE> m_array;
};

int main()
{
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";

    for (int i = 1; i <= 5; i++)
    {
        std::cout << "i = " << i << std::endl;
    }
    return 0;
}