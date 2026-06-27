#pragma once
#include <stdint.h>
#include <vector>
#include <iostream>
#include <windows.h>

using std::vector;
using uint8 = uint8_t;
using uint64 = uint64_t;

struct Context {
    uint64 rbx, rbp, rdi, rsi, r12, r13, r14, r15, rsp, rip, rcx;
};

class Thread {
    vector<uint8> m_stack;
public:
    Context m_context;
    Thread(void (*function)(void*), void* args);
    ~Thread();
};

extern volatile bool g_in_scheduler;
extern volatile bool g_in_yield;
extern volatile long  g_preempt_lock;

extern "C" void switch_context(Context* old_context, Context* new_context);
void run_scheduler();
void yield();
DWORD WINAPI preempt_thread(LPVOID main_thread_handle);