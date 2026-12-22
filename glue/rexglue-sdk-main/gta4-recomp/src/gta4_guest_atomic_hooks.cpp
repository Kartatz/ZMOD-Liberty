#include <cstdint>

#include <rex/hook.h>

#include "gta4_init.h"

namespace {

inline void CpuRelax() {
#if defined(__aarch64__)
  __asm__ volatile("yield");
#elif defined(__x86_64__) || defined(__i386__)
  __builtin_ia32_pause();
#endif
}

inline bool IsFastGuestWord(uint32_t address) {
  return (address & 3u) == 0 && !REX_IS_MMIO_ADDR(address);
}

inline bool CompareExchangeGuestWord(uint32_t* word, uint32_t expected, uint32_t desired) {
  return __atomic_compare_exchange_n(word, &expected, desired, false, __ATOMIC_SEQ_CST,
                                     __ATOMIC_SEQ_CST);
}

}

REX_HOOK_RAW(sub_821D5F70) {
  const uint32_t address = ctx.r3.u32;
  if (!IsFastGuestWord(address)) {
    __imp__sub_821D5F70(ctx, base);
    return;
  }

  ctx.r4.u64 = 1;
  ctx.r5.u64 = 0;
  uint32_t* word = reinterpret_cast<uint32_t*>(REX_RAW_ADDR(address));
  uint32_t delay = 8;

  for (;;) {
    const uint32_t raw = __atomic_load_n(word, __ATOMIC_SEQ_CST);
    const uint32_t value = __builtin_bswap32(raw);
    const uint32_t desired = value == 0 ? __builtin_bswap32(1) : raw;
    if (CompareExchangeGuestWord(word, raw, desired)) {
      if (value == 1) {
        REX_PPC_LWSYNC();
        ctx.r3.u64 = 1;
        return;
      }
    }

    for (uint32_t i = 0; i < delay; ++i) {
      CpuRelax();
    }
    if (delay < 1024) {
      delay <<= 1;
    }
  }
}
