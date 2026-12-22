#include "oops/proc/task/vma.h"

#include <istream>
#include <ostream>
#include <string>
#include <tuple>

#include <sys/sysmacros.h>

#include "fmt/format.h"
#include "scn/scan.h"

#include "oops/str.h"

namespace oops {
namespace proc {
namespace task {
namespace vma {
std::uint32_t Info::MajorDev() const { return major(dev); }
std::uint32_t Info::MinorDev() const { return minor(dev); }

Info Get(std::istream &is) {
    Info info;
    std::string buf;
    if (!std::getline(is, buf)) {
        return info;
    }

    auto res{scn::scan<uintptr_t, uintptr_t, char, char, char, char, off_t, uint32_t, uint32_t, ino_t>(
        buf, "{:x}-{:x} {}{}{}{} {:x} {:x}:{:x} {}")};
    if (!res) {
        return info;
    }

    const auto &values{res->values()};
    info.address.start = std::get<0>(values);
    info.address.end = std::get<1>(values);

    info.perms.r = (std::get<2>(values) == 'r');
    info.perms.w = (std::get<3>(values) == 'w');
    info.perms.x = (std::get<4>(values) == 'x');
    info.perms.s = (std::get<5>(values) == 's');

    info.offset = std::get<6>(values);
    info.dev = makedev(std::get<7>(values), std::get<8>(values));
    info.inode = std::get<9>(values);

    // scan剩余字符串即pathname
    auto range{res->range()};
    info.pathname = Strip({&*range.begin(), range.size()});
    info.parsed = true;
    return info;
}

std::ostream &operator<<(std::ostream &os, const Info &info) {
    char r{info.perms.r ? 'r' : '-'};
    char w{info.perms.w ? 'w' : '-'};
    char x{info.perms.x ? 'x' : '-'};
    char p{info.perms.s ? 's' : 'p'};

    std::string prefix{fmt::format(
        "{:08x}-{:08x} {}{}{}{} {:08x} {:02x}:{:02x} {} ", info.address.start, info.address.end, r, w, x, p,
        info.offset, info.MajorDev(), info.MinorDev(), info.inode)};

    if (info.pathname.empty()) {
        os << prefix;
    } else {
        os << fmt::format("{:<{}}{}", prefix, 25 + 6 * sizeof(void *), info.pathname);
    }
    os << "\n";
    return os;
}
} // namespace vma
} // namespace task
} // namespace proc
} // namespace oops
