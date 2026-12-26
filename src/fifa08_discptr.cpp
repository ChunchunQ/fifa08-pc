// [discptr] The European discs hold the same game code; only the linker put a few zero-filled variables 8 to 32 bytes further on some of them
// (FIFA 08 Fr/De/It; the Es/Nl/Sv disc has our layout). The recompiled code has the base disc's addresses inside, but the disc's own image has pointers to those variables in its data:
// they would point beside them. Right after default.xex is loaded, those pointers get the base disc's values. Compared word by word, 26 Dec 2026.
#include <cstdint>
#include <cstring>
#include <iterator>
#include <string>

#include <rex/logging.h>
#include <rex/runtime.h>
#include <rex/system/xmemory.h>

namespace {
struct Ptr { uint32_t at, base; };
constexpr Ptr kPtrs[] = {
    {0x82F789C4, 0x831418F0},
    {0x82F78A9C, 0x831418F0}};
}  // namespace

void Fifa08FixDiscPointers(rex::Runtime* rt) {
  if (!rt || !rt->memory()) return;
  auto* mem = rt->memory();
  uint32_t fixed = 0, odd = 0;
  for (const Ptr& p : kPtrs) {
    uint32_t v;
    std::memcpy(&v, mem->TranslateVirtual<const uint8_t*>(p.at), 4);
    v = __builtin_bswap32(v);
    if (v == p.base) continue;
    if (v + 0x100 < p.base || v > p.base + 0x100) { ++odd; continue; }  // not this pointer: another build of the game, left alone
    auto* heap = mem->LookupHeap(p.at);
    const uint32_t ps = heap ? heap->page_size() : 0x1000, page = p.at & ~(ps - 1);
    uint32_t old = 0;
    const bool prot = heap && heap->Protect(page, ps, rex::memory::kMemoryProtectRead | rex::memory::kMemoryProtectWrite, &old);
    const uint32_t be = __builtin_bswap32(p.base);
    std::memcpy(mem->TranslateVirtual<uint8_t*>(p.at), &be, 4);
    if (prot) heap->Protect(page, ps, old);
    ++fixed;
  }
  if (odd) REXLOG_WARN("[discptr] an unknown build of the game: {} of {} pointers are not where they should be", odd, std::size(kPtrs));
  else REXLOG_INFO("[discptr] {}", fixed ? "another European disc: " + std::to_string(fixed) + " pointers set to the base disc's" : std::string("the base disc's layout"));
}
