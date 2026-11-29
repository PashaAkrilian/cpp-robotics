#pragma once
#include <cstddef>
#include <utility>

template <typename T>
class MySmartPtr {
public:
    MySmartPtr() = default;

    explicit MySmartPtr(T* ptr) : ptr_(ptr) {}

    ~MySmartPtr() {
        delete ptr_;
    }

    // Kepemilikan tunggal: copy dilarang
    MySmartPtr(const MySmartPtr&) = delete;
    MySmartPtr& operator=(const MySmartPtr&) = delete;

    // Kepemilikan dipindah
    MySmartPtr(MySmartPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    MySmartPtr& operator=(MySmartPtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    T* get() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }

    T* release() {
        T* p = ptr_;
        ptr_ = nullptr;
        return p;
    }

    void reset(T* ptr = nullptr) {
        if (ptr_ != ptr) {
            delete ptr_;
            ptr_ = ptr;
        }
    }

private:
    T* ptr_ = nullptr;
};