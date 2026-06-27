#include <windows.h>
#include <iostream>
#include <string>
#include "Thread.h"
#include "mutex.h"

int shared_resource = 0;

void* operator new(size_t size) {
    InterlockedIncrement(&g_preempt_lock);
    void* ptr = malloc(size);
    InterlockedDecrement(&g_preempt_lock);
    return ptr;
}
void operator delete(void* ptr) noexcept {
    InterlockedIncrement(&g_preempt_lock);
    free(ptr);
    InterlockedDecrement(&g_preempt_lock);
}
void* operator new[](size_t size) {
    InterlockedIncrement(&g_preempt_lock);
    void* ptr = malloc(size);
    InterlockedDecrement(&g_preempt_lock);
    return ptr;
}
void operator delete[](void* ptr) noexcept {
    InterlockedIncrement(&g_preempt_lock);
    free(ptr);
    InterlockedDecrement(&g_preempt_lock);
}

namespace my_namespace {
    static Mutex cout_mutex;
    void cout(const std::string s) {
        MutexGuard guard(cout_mutex);
        std::cout << s << std::endl;
    }
}

void thread_function(void*) {
    while (true) {
        shared_resource++;
        my_namespace::cout("Increment");
    }
}

void main_function(void*) {
    while (true) {
        std::string s = std::to_string(shared_resource) + "\n";
        my_namespace::cout(s);
        Sleep(1000);
    }
}

int main() {
    HANDLE real_handle;
    DuplicateHandle(
        GetCurrentProcess(), GetCurrentThread(),
        GetCurrentProcess(), &real_handle,
        0, FALSE, DUPLICATE_SAME_ACCESS
    );

    CreateThread(nullptr, 0, preempt_thread, real_handle, 0, nullptr);

    Thread thread(&thread_function, nullptr);
    Thread main_thread(&main_function, nullptr);
    run_scheduler();

    CloseHandle(real_handle);
    return 0;
}