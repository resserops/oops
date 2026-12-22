#pragma once
#include <cstdint>
#include <iosfwd>
#include <string>

#include <sys/types.h>

namespace oops {
namespace proc {
namespace task {
namespace vma {
struct Info {
    std::size_t Size() const { return static_cast<std::size_t>(address.end - address.start); }
    std::uint32_t MajorDev() const;
    std::uint32_t MinorDev() const;
    explicit operator bool() const noexcept { return parsed; }

    struct Address {
        std::uintptr_t start{};
        std::uintptr_t end{};
    } address{};

    struct Perms {
        bool r : 1;
        bool w : 1;
        bool x : 1;
        bool s : 1; // s(shared) or p(private)
    } perms{};

    off_t offset{};
    dev_t dev{};
    ino_t inode{};
    std::string pathname{};

    bool parsed{false};
};

[[nodiscard]] Info Get(std::istream &is);
std::ostream &operator<<(std::ostream &os, const Info &info);
} // namespace vma
} // namespace task
} // namespace proc
} // namespace oops
