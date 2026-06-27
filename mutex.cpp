#include "mutex.h"
#include "Thread.h"

void Mutex::lock() {
    while (m_locked) { yield(); }
    m_locked = true;
}

void Mutex::unlock() {
    m_locked = false;
}