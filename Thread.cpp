#include "Thread.h"
#include <windows.h>
#include <list>

constexpr uint64      STACK_SIZE = 64 * 1024;
static std::list<Thread*> threads;
Thread* current_thread = nullptr;
Context               scheduler_context;
volatile bool         g_in_scheduler = false;
volatile bool         g_in_yield = false;
volatile long          g_preempt_lock = 0;

DWORD WINAPI preempt_thread(LPVOID param) {
    HANDLE target = (HANDLE)param;
    while (true) {
        Sleep(10);
        SuspendThread(target);
        if (!g_in_scheduler && !g_in_yield && g_preempt_lock == 0) {
            CONTEXT ctx = {};
            ctx.ContextFlags = CONTEXT_FULL;
            GetThreadContext(target, &ctx);
            ctx.Rsp -= 8;
            *(uint64_t*)ctx.Rsp = ctx.Rip;
            ctx.Rip = (uint64_t)&yield;
            SetThreadContext(target, &ctx);
        }
        ResumeThread(target);
    }
}

void run_scheduler() {
    while (!threads.empty()) {
        g_in_scheduler = true;
        Thread* next = threads.front();
        threads.pop_front();
        current_thread = next;
        g_in_scheduler = false;
        switch_context(&scheduler_context, &next->m_context);
    }
}

static void thread_entry(void* args_raw) {
    auto* packed = static_cast<std::pair<void(*)(void*), void*>*>(args_raw);
    packed->first(packed->second);
    delete packed;
    Thread* me = current_thread;
    current_thread = nullptr;
    switch_context(&me->m_context, &scheduler_context);
}

Thread::Thread(void (*function)(void*), void* args) {
    m_stack.resize(STACK_SIZE);
    uint8* stack_top = m_stack.data() + STACK_SIZE;
    uint64 rsp = (reinterpret_cast<uint64>(stack_top) & ~15ULL) - 8;
    *reinterpret_cast<uint64*>(rsp) = 0;

    m_context = {};
    m_context.rsp = rsp;
    m_context.rbp = rsp;
    m_context.rip = reinterpret_cast<uint64>(thread_entry);

    auto* packed = new std::pair<void(*)(void*), void*>(
        reinterpret_cast<void(*)(void*)>(function), args);
    m_context.rcx = reinterpret_cast<uint64>(packed);

    threads.push_back(this);
}

Thread::~Thread() {
    std::cout << "Thread destroyed" << std::endl;
}

void yield() {
    g_in_yield = true;
    Thread* me = current_thread;
    threads.push_back(me);
    current_thread = nullptr;
    switch_context(&me->m_context, &scheduler_context);
    g_in_yield = false;
}