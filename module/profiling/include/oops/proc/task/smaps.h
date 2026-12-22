#pragma once
#include <cstdint>
#include <iosfwd>
#include <vector>

#include "oops/enum_bitset.h"
#include "oops/proc/task/vma.h"
#include "oops/storage.h"

namespace oops {
namespace proc {
namespace task {
namespace smaps {
// clang-format off
enum class Field : uint8_t {
    VMA,              SIZE,             KERNEL_PAGE_SIZE, MMU_PAGE_SIZE,    RSS,              PSS,
    PSS_DIRTY,        SHARED_CLEAN,     SHARED_DIRTY,     PRIVATE_CLEAN,    PRIVATE_DIRTY,    REFERENCED,
    ANONYMOUS,        KSM,              LAZY_FREE,        ANON_HUGE_PAGES,  SHMEM_PMD_MAPPED, FILE_PMD_MAPPED,
    SHARED_HUGETLB,   PRIVATE_HUGETLB,  SWAP,             SWAP_PSS,         LOCKED,           THP_ELIGIBLE,
    VM_FLAGS,         COUNT
};
// clang-format on
using FieldMask = EnumBitset<Field>;
using oops::operator|;

struct VmaExt {
    vma::Info vma;

    // 核心内存统计
    KiBs size{};
    KiBs kernel_page_size{};
    KiBs mmu_page_size{};
    KiBs rss{};
    KiBs pss{};
    KiBs pss_dirty{};

    // 页面共享状态统计
    KiBs shared_clean{};
    KiBs shared_dirty{};
    KiBs private_clean{};
    KiBs private_dirty{};

    // 引用与内核统计
    KiBs referenced{};
    KiBs anonymous{};
    KiBs ksm{};
    KiBs lazy_free{};

    // 大页统计
    KiBs anon_huge_pages{};
    KiBs shmem_pmd_mapped{};
    KiBs file_pmd_mapped{};
    KiBs shared_hugetlb{};
    KiBs private_hugetlb{};

    // 交换区与锁定统计
    KiBs swap{};
    KiBs swap_pss{};
    KiBs locked{};

    // 标志统计
    bool thp_eligible{};
    struct VmFlags {
        bool rd : 1;
        bool wr : 1;
        bool ex : 1;
        bool sh : 1;
        bool mr : 1;
        bool mw : 1;
        bool me : 1;
        bool ms : 1;
        bool gd : 1;
        bool pf : 1;
        bool dw : 1;
        bool lo : 1;
        bool io : 1;
        bool sr : 1;
        bool rr : 1;
        bool dc : 1;
        bool de : 1;
        bool ac : 1;
        bool nr : 1;
        bool ht : 1;
        bool sf : 1;
        bool nl : 1;
        bool ar : 1;
        bool wf : 1;
        bool dd : 1;
        bool sd : 1;
        bool mm : 1;
        bool hg : 1;
        bool nh : 1;
        bool mg : 1;
        bool um : 1;
        bool uw : 1;
    } vm_flags{};

    FieldMask parsed;
};

struct Info {
    std::vector<VmaExt> vma_table;
};

[[nodiscard]] Info Get();
[[nodiscard]] Info Get(const FieldMask &field_mask);
[[nodiscard]] Info Get(std::istream &is);
[[nodiscard]] Info Get(std::istream &is, const FieldMask &field_mask);
[[nodiscard]] Info Get(pid_t pid);                                         // /proc/{pid}
[[nodiscard]] Info Get(pid_t pid, const FieldMask &field_mask);            // /proc/{pid}
[[nodiscard]] Info Get(pid_t pid, pid_t tid);                              // /proc/{pid}/task/{tid}
[[nodiscard]] Info Get(pid_t pid, pid_t tid, const FieldMask &field_mask); // /proc/{pid}/task/{tid}
std::ostream &operator<<(std::ostream &os, const Info &info);
} // namespace smaps
} // namespace task
} // namespace proc
} // namespace oops
