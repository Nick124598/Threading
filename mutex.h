#pragma once

class Mutex {
    volatile bool m_locked = false;
public:
    void lock();
    void unlock();
};

class MutexGuard {
    Mutex& m_mutex;
public:
    MutexGuard(Mutex& mutex) : m_mutex(mutex) { m_mutex.lock(); }
    ~MutexGuard() { m_mutex.unlock(); }
    MutexGuard(const MutexGuard&) = delete;
    MutexGuard& operator=(const MutexGuard&) = delete;
};