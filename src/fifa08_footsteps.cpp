// [footsteps] A crash in an online match while another program loaded the PC (FIFA 08, 26 Dec 2026: read of guest 0x2F in sub_82453B08). Every footstep of the player with the ball is a
// node (sub_824502C0, 72 bytes) with two sound instances (+64, +68); it goes when its sound is over. The table of sound instances has 192 places for the whole game and is nearly full without them. On a busy PC the
// sound comes late (a tenth of the speed was measured), the steps pile up, the table is full, the next sound gets no instance (0) and the game reads through it. Here: no more than 16
// steps wait at a time, the next ones are silent. While both feet touch the ground the game makes one step in EVERY picture (left, right, left ...): 60 a second on the console, 240 here,
// so a high frame rate came close to the end of the table by itself (14 at a time seen at 100 a second). So also at most one step every 16 ms, as at 60 pictures a second.
// Test only: STEPS_STUCK=1 no step ever ends, STEPS_CAP_OFF=1 without the limit (crashes at 30 steps, a few seconds after the arena appears).
#include <windows.h>

#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/ppc/func.h>

#include <atomic>

namespace {
constexpr int kMost = 16;
std::atomic<int> g_steps{0};
uint32_t Get(uint8_t* base, uint32_t a) { return __builtin_bswap32(*reinterpret_cast<volatile uint32_t*>(base + a)); }
bool Env(const char* name) { return GetEnvironmentVariableA(name, nullptr, 0) != 0; }
}  // namespace

REX_EXTERN(sub_82276550);  // free
REX_EXTERN(__imp__sub_824502C0);  // makes a step in the memory r3; nobody uses the answer
REX_EXTERN(sub_824502C0) {
  static const bool off = Env("STEPS_CAP_OFF");
  static int most = 0;
  static ULONGLONG last = 0;  // 100 ns
  FILETIME t;
  GetSystemTimePreciseAsFileTime(&t);
  const ULONGLONG time = ULONGLONG(t.dwHighDateTime) << 32 | t.dwLowDateTime;
  if (!off && time - last < 160000) {
    sub_82276550(ctx, base);
    ctx.r3.u64 = 0;
    return;
  }
  last = time;
  if (g_steps >= kMost && !off) {
    static uint32_t left_out = 0;
    if (++left_out == 1 || left_out % 200 == 0) REXLOG_WARN("[footsteps] the sound is late: {} steps left out so far", left_out);
    sub_82276550(ctx, base);
    ctx.r3.u64 = 0;
    return;
  }
  const int now = ++g_steps;
  if (now > most) {
    most = now;
    REXLOG_INFO("[footsteps] {} at a time", now);
  }
  __imp__sub_824502C0(ctx, base);
}

REX_EXTERN(__imp__sub_824504C0);  // a step's end
REX_EXTERN(sub_824504C0) {
  --g_steps;
  __imp__sub_824504C0(ctx, base);
}

REX_EXTERN(__imp__sub_82453B08);  // a step's turn, once a picture
REX_EXTERN(sub_82453B08) {
  static const bool stuck = Env("STEPS_STUCK");
  if (stuck && Get(base, ctx.r3.u32 + 40)) return;
  __imp__sub_82453B08(ctx, base);
}
