#pragma once

#include <sys/timerfd.h>
#include <unistd.h>

#include <cerrno>
#include <chrono>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace ctl {

class PeriodicTimer {
public:
    explicit PeriodicTimer(std::chrono::microseconds period) {
        fd_ = ::timerfd_create(CLOCK_MONOTONIC, 0);
        if (fd_ < 0) throw std::runtime_error("timerfd_create gagal");

        const auto sec = std::chrono::duration_cast<std::chrono::seconds>(period);
        const auto nsec = std::chrono::duration_cast<std::chrono::nanoseconds>(period - sec);

        itimerspec its{};
        its.it_interval.tv_sec = sec.count();
        its.it_interval.tv_nsec = nsec.count();
        its.it_value = its.it_interval;

        if (::timerfd_settime(fd_, 0, &its, nullptr) < 0) {
            ::close(fd_);
            throw std::runtime_error("timerfd_settime gagal");
        }
    }

    ~PeriodicTimer() {
        if (fd_ >= 0) ::close(fd_);
    }

    PeriodicTimer(const PeriodicTimer&) = delete;
    PeriodicTimer& operator=(const PeriodicTimer&) = delete;

    // Blok sampai tick berikutnya. Mengembalikan jumlah tick yang terlewat (>= 1),
    // atau 0 jika terganggu sinyal (mis. Ctrl+C).
    std::uint64_t wait() {
        std::uint64_t expirations = 0;
        const ssize_t n = ::read(fd_, &expirations, sizeof expirations);
        if (n == static_cast<ssize_t>(sizeof expirations)) return expirations;
        if (n < 0 && errno == EINTR) return 0;
        throw std::runtime_error("read timerfd gagal");
    }

private:
    int fd_ = -1;
};

}  // namespace ctl