// Copyright (C) 2026 natko (github.com/natkokrasevac)
// This file is part of Moonlight MP for PlayStation 4, distributed under the
// GNU General Public License, version 3 or (at your option) any later version.
// See <https://www.gnu.org/licenses/>.
// Decoder input queue synchronization, shared by the PS4 worker and host tests.
#ifndef MOONLIGHT_DECODER_INPUT_QUEUE_H
#define MOONLIGHT_DECODER_INPUT_QUEUE_H

#include <atomic>
#include <cstddef>
#include <deque>
#include <pthread.h>
#include <utility>

namespace ml {

template <typename Unit>
bool waitForDecoderInput(pthread_mutex_t& mutex, pthread_cond_t& wake,
                         std::deque<Unit>& queue, const std::atomic<bool>& stopped,
                         Unit& out) {
    pthread_mutex_lock(&mutex);
    while (queue.empty() && !stopped.load()) {
        pthread_cond_wait(&wake, &mutex);
    }
    if (stopped.load()) {
        pthread_mutex_unlock(&mutex);
        return false;
    }
    out = std::move(queue.front());
    queue.pop_front();
    pthread_mutex_unlock(&mutex);
    return true;
}

template <typename Unit>
bool enqueueDecoderInput(pthread_mutex_t& mutex, pthread_cond_t& wake,
                         std::deque<Unit>& queue, const std::atomic<bool>& stopped,
                         Unit&& unit, size_t capacity) {
    pthread_mutex_lock(&mutex);
    if (stopped.load()) {
        pthread_mutex_unlock(&mutex);
        return false;
    }
    if (queue.size() >= capacity) {
        if (unit.frameType == 1) {
            for (auto it = queue.begin(); it != queue.end();) {
                if (it->frameType != 1) it = queue.erase(it);
                else ++it;
            }
            if (queue.size() >= capacity) queue.pop_front();
        } else {
            pthread_mutex_unlock(&mutex);
            return false;
        }
    }
    queue.push_back(std::move(unit));
    pthread_cond_signal(&wake);
    pthread_mutex_unlock(&mutex);
    return true;
}

inline void stopDecoderInput(pthread_mutex_t& mutex, pthread_cond_t& wake,
                             std::atomic<bool>& stopped) {
    pthread_mutex_lock(&mutex);
    stopped = true;
    pthread_cond_broadcast(&wake);
    pthread_mutex_unlock(&mutex);
}

} // namespace ml
#endif
