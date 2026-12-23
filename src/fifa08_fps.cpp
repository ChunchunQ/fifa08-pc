// [cut60] Cutscenes, replays and set pieces at the normal frame rate. The same two limits as in
// Euro 2008, whose engine is this game's: sub_8260DD90 asks for present interval 2 (30 fps) and sub_8227EA48 calls the busy-wait
// limiter sub_82276D50 with 40 fps while a scene plays. The game keeps time by its clock: only the number of pictures changes.
#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>

#include <atomic>
#include <chrono>
#include <format>
#include <map>
#include <mutex>
#include <string>

REXCVAR_DEFINE_BOOL(fifa08_60fps_cutscenes, true, "Fifa08", "Cutscenes, replays and set pieces at the normal frame rate instead of 30 / 40 fps");

// config/fifa08_overrides.toml, right after "li r4, 2" at 0x8260DEE0.
void FifaPresentIntervalHook(PPCRegister& r4) {
  if (!REXCVAR_GET(fifa08_60fps_cutscenes)) return;
  static std::atomic<bool> logged{false};
  if (!logged.exchange(true, std::memory_order_relaxed)) REXLOG_INFO("[fps] cutscene asked for present interval {}; keeping 1", r4.u32);
  r4.u64 = 1;
}
// right after "li r4, 40" at 0x8227EAC8.
void FifaCutsceneLimitHook(PPCRegister& r4) {
  if (!REXCVAR_GET(fifa08_60fps_cutscenes)) return;
  static std::atomic<bool> logged{false};
  if (!logged.exchange(true, std::memory_order_relaxed))
    REXLOG_INFO("[fps] cutscene frame limit {} fps lifted (the Frame rate row sets the rate)", r4.u32);
  r4.u64 = 1000;
}

// ---- diagnostics: fixed-step tickers (--fifa08_trace_ticks) --------------------------------------------------------
// sub_82277318 waits for the next step of a fixed-rate ticker (simulation, AI). Steps per second and per caller go to the log: they
// must be the same at every frame rate.
REXCVAR_DEFINE_BOOL(fifa08_trace_ticks, false, "Fifa08", "Diagnostics: log the fixed-step tickers' steps per second");
void FifaTickerTraceHook(PPCRegister& r3, PPCRegister& r12) {
  static const bool on = REXCVAR_GET(fifa08_trace_ticks);
  if (!on) return;
  static std::mutex mu;
  static std::map<uint32_t, uint32_t> n;
  static auto t0 = std::chrono::steady_clock::now();
  std::lock_guard<std::mutex> lock(mu);
  ++n[r12.u32];
  const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  if (s < 5.0) return;
  std::string out;
  for (auto& [lr, c] : n) out += " " + std::to_string(int(c / s * 10 + 0.5) / 10.0).substr(0, 5) + "/s from " + std::format("{:08X}", lr);
  REXLOG_INFO("[ticks]{}", out);
  n.clear();
  t0 = std::chrono::steady_clock::now();
}

// [goalnets] Euro 2008 reads "goal nets disabled" as 1 when no file sets it (EuroGoalNetsHook); the same compare here.
REXCVAR_DEFINE_BOOL(fifa08_goal_nets, true, "Fifa08", "Draw the goal nets");
void FifaGoalNetsHook(PPCRegister& r11) {
  static std::atomic<bool> logged{false};
  if (!logged.exchange(true)) REXLOG_INFO("[goalnets] disabled byte {}", r11.u32);
  if (REXCVAR_GET(fifa08_goal_nets)) r11.u64 = 0;
}
