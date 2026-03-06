#ifndef THREADING_COMPAT_H
#define THREADING_COMPAT_H

// Minimal threading compatibility header for environments without full C++11 threading
// This is a simplified replacement for limited threading support

#include <atomic>
#include <functional>

namespace std {

// Minimal mutex stub (non-functional for actual thread safety)
class mutex {
public:
    void lock() {}
    void unlock() {}
    bool try_lock() { return true; }
};

// Minimal lock_guard implementation
template<typename Mutex>
class lock_guard {
private:
    Mutex& m_;
public:
    explicit lock_guard(Mutex& m) : m_(m) { m_.lock(); }
    ~lock_guard() { m_.unlock(); }
    lock_guard(const lock_guard&) = delete;
    lock_guard& operator=(const lock_guard&) = delete;
};

// Minimal unique_lock implementation  
template<typename Mutex>
class unique_lock {
private:
    Mutex& m_;
    bool owns_;
public:
    explicit unique_lock(Mutex& m) : m_(m), owns_(true) { m_.lock(); }
    ~unique_lock() { if (owns_) m_.unlock(); }
    unique_lock(const unique_lock&) = delete;
    unique_lock& operator=(const unique_lock&) = delete;
    
    void unlock() { if (owns_) { m_.unlock(); owns_ = false; } }
    bool owns_lock() const { return owns_; }
};

// Minimal condition_variable stub
class condition_variable {
public:
    void notify_one() {}
    void notify_all() {}
    template<typename Lock>
    void wait(Lock&) {}
    template<typename Lock, typename Predicate>
    void wait(Lock&, Predicate p) { while (!p()); }
};

// Thread stub - just executes function immediately
class thread {
private:
    std::function<void()> func_;
public:
    thread() : func_(nullptr) {}
    
    thread(thread&&) = default;
    thread& operator=(thread&&) = default;
    thread(const thread&) = delete;
    thread& operator=(const thread&) = delete;
    
    template<typename F, typename... Args>
    explicit thread(F&& f, Args&&... args) {
        // Create a bound function
        func_ = std::bind(f, args...);
        // In this stub version, we don't actually create a thread
        // Just call the function directly (non-concurrent!)
        // func_ is called when thread is destroyed or joined
    }
    
    ~thread() {
        if (func_) {
            try { func_(); } catch(...) {}
        }
    }
    
    void join() {
        if (func_) {
            func_();
            func_ = nullptr;
        }
    }
    
    void detach() {}
    bool joinable() const { return static_cast<bool>(func_); }
};


// this_thread namespace
namespace this_thread {
    inline void sleep_for(const std::chrono::milliseconds&) {
        // No-op in stub implementation
    }
    inline void yield() {}
}

} // namespace std

#endif // THREADING_COMPAT_H
