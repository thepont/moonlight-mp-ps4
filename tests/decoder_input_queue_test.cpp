#include "moonlight/DecoderInputQueue.h"

#include <atomic>
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <chrono>
#include <deque>
#include <future>
#include <pthread.h>
#include <utility>
#include <unistd.h>

struct Unit { int frameType; int id; };

struct Fixture {
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_cond_t wake = PTHREAD_COND_INITIALIZER;
    std::deque<Unit> queue;
    std::atomic<bool> stopped{false};
    ~Fixture() { pthread_cond_destroy(&wake); pthread_mutex_destroy(&mutex); }

    bool push(Unit unit, size_t capacity = 32) {
        return ml::enqueueDecoderInput(mutex, wake, queue, stopped, std::move(unit), capacity);
    }
    bool pop(Unit& unit) {
        return ml::waitForDecoderInput(mutex, wake, queue, stopped, unit);
    }
    void stop() { ml::stopDecoderInput(mutex, wake, stopped); }
};

int main() {
    alarm(10); // Fail rather than hanging indefinitely on a missed wakeup.
    using namespace std::chrono_literals;
    {
        Fixture f;
        auto waiter = std::async(std::launch::async, [&] { Unit u{}; return f.pop(u) ? u.id : -1; });
        assert(waiter.wait_for(20ms) == std::future_status::timeout);
        assert(f.push({0, 42}));
        assert(waiter.wait_for(1s) == std::future_status::ready);
        assert(waiter.get() == 42);
    }
    {
        Fixture f;
        auto waiter = std::async(std::launch::async, [&] { Unit u{}; return f.pop(u); });
        assert(waiter.wait_for(20ms) == std::future_status::timeout);
        f.stop();
        assert(waiter.wait_for(1s) == std::future_status::ready);
        assert(!waiter.get());
        assert(!f.push({0, 1}));
    }
    {
        Fixture f;
        assert(f.push({1, 1}, 2));
        assert(f.push({0, 2}, 2));
        assert(!f.push({0, 3}, 2));
        assert(f.push({1, 4}, 2));
        Unit u{};
        assert(f.pop(u) && u.id == 1);
        assert(f.pop(u) && u.id == 4);
        f.stop();
        f.stopped = false; // A new decoder session starts with an empty queue.
        assert(f.push({0, 5}));
        assert(f.pop(u) && u.id == 5);
    }
    {
        Fixture f;
        assert(f.push({1, 1}, 2));
        assert(f.push({1, 2}, 2));
        assert(f.push({1, 3}, 2));
        Unit u{};
        assert(f.pop(u) && u.id == 2);
        assert(f.pop(u) && u.id == 3);
    }
    for (int i = 0; i < 200; ++i) {
        Fixture f;
        auto waiter = std::async(std::launch::async, [&] { Unit u{}; return f.pop(u); });
        f.stop(); // Exercise the stop-before-wait and stop-during-wait races.
        assert(waiter.wait_for(1s) == std::future_status::ready);
        assert(!waiter.get());
    }
}
