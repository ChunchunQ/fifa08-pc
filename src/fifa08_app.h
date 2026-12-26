// fifa08 - FIFA 08 (Xbox 360, Europe) on ReXGlue: the app, public (offline) build. Paths and settings: src/offline.

#pragma once

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/logging.h>
#include <rex/rex_app.h>
#include <rex/input/input_system.h>
#include <rex/system/gpu_plugin.h>
#include <rex/ui/imgui_drawer.h>
#include <rex/ui/windowed_app_context.h>
#include <imgui.h>  // F1 panel fonts (OnConfigureFonts)

void Fifa08FixDiscPointers(rex::Runtime* rt);  // fifa08_discptr.cpp
#include "offline/offline_setup.h"  // paths, settings

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <thread>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

// [quitwd] if the shutdown is not over 4 s after it began, the process ends at once (settings are
// saved as they change). Euro 2008's window also ignored its first close click without it.
inline void StartQuitWatchdog() {
  std::thread([] {
    std::this_thread::sleep_for(std::chrono::seconds(4));
    REXLOG_WARN("[fifa08] shutdown still running after 4 s: ending the process");
    std::_Exit(0);
  }).detach();
}

struct ImFont;
struct ImFontAtlas;

void Fifa08ConfigureXmaFix(rex::RuntimeConfig& config);         // xma_fix/factory.cpp
void Fifa08ConfigureGraphics(rex::RuntimeConfig& config);       // fifa08_graphics_defaults.cpp (Xenos only)

inline constexpr const char* kWindowTitle = "FIFA 08";

class Fifa08App : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<Fifa08App>(new Fifa08App(ctx, "fifa08", PPCImageConfig));
  }

  // <root>\Game, <root>\userdata and the log are found here (offline_setup.cpp).
  void OnConfigurePaths(rex::PathConfig& paths) override { fifa08::ConfigurePaths(paths); }

  void OnCreateDialogs(rex::ui::ImGuiDrawer* drawer) override {
    fifa08::CreateSetupUi(
        drawer,
        [this]() -> rex::input::InputSystem* {
          return runtime() ? static_cast<rex::input::InputSystem*>(runtime()->input_system()) : nullptr;
        },
        [this] { app_context().QuitFromUIThread(); });
  }

  void OnPreSetup(rex::RuntimeConfig& config) override {
    // ReGPU, frame rate, render resolution (offline_setup.cpp)
    fifa08::ApplyStartSettings(config);
    if (config.gpu_plugin.empty())
      config.gpu_plugin = "xenos";
    Fifa08ConfigureXmaFix(config);
    Fifa08ConfigureGraphics(config);
  }

#if defined(_WIN32)
  // ReGPU (rexgpu-regpu.dll) has no ReXGlue presenter: its own drawer records the ImGui overlays (F1 panel,
  // notices) on the UI thread and ReGPU's Present draws the latest one. (The plugin's exports keep MK9's names.)
  std::unique_ptr<rex::ui::ImmediateDrawer> OnCreateImmediateDrawer() override {
    HMODULE regpu = GetModuleHandleW(L"rexgpu-regpu.dll");
    if (!regpu)
      return nullptr;
    using CreateFn = rex::ui::ImmediateDrawer* (*)();
    using SetCallbackFn = void (*)(bool (*)(void*, uint32_t, uint32_t), void*);
    auto create = reinterpret_cast<CreateFn>(GetProcAddress(regpu, "mk9_regpu_create_overlay_drawer"));
    auto set_callback =
        reinterpret_cast<SetCallbackFn>(GetProcAddress(regpu, "mk9_regpu_set_overlay_callback"));
    overlay_capture_ = reinterpret_cast<CaptureFn>(GetProcAddress(regpu, "mk9_regpu_overlay_capture"));
    if (!create || !set_callback || !overlay_capture_) {
      REXLOG_WARN("ReGPU overlay exports missing: no F1 panel");
      return nullptr;
    }
    std::unique_ptr<rex::ui::ImmediateDrawer> drawer(create());
    overlay_drawer_ = drawer.get();
    set_callback(&Fifa08App::OverlayAtPresent, this);
    REXLOG_INFO("ReGPU overlay: ImGui dialogs drawn at Present");
    return drawer;
  }
#endif

  void OnPostLoadXexImage() override { Fifa08FixDiscPointers(runtime()); }

  void OnShutdown() override {
#if defined(_WIN32)
    overlay_drawer_ = nullptr;
#endif
    StartQuitWatchdog();
  }

  // Fonts of the overlay.
  void OnConfigureFonts(ImFontAtlas* atlas) override {
    ImFont* body = nullptr;
    ImFont* title = nullptr;
    fifa08::LoadUiFonts(atlas, &body, &title);
    fifa08::SetSetupFonts(body, title);
  }

  // The game files the pre-game screen asked for (offline_setup.cpp), when none were found.
  std::optional<rex::PathConfig> OnFinalizePaths(const rex::PathConfig& defaults,
                                                 std::function<void(rex::PathConfig)> resume) override {
    (void)resume;
    return fifa08::FinalizePaths(defaults);
  }

  void OnPostSetup() override {
    if (window())
      window()->SetTitle(kWindowTitle);
    fifa08::ApplyNobkTexts(runtime(), fifa08::GameRoot());
  }

 private:
#if defined(_WIN32)
  using CaptureFn = void (*)(rex::ui::ImmediateDrawer*, uint32_t, uint32_t,
                             void (*)(void*, rex::ui::UIDrawContext&), void*);

  // ReGPU's Present thread: says whether anything is to be drawn and records the next frame on the UI thread.
  static bool OverlayAtPresent(void* user, uint32_t w, uint32_t h) {
    fifa08::NotePresent();   // the Show FPS corner counts presented frames
    auto* app = static_cast<Fifa08App*>(user);
    if (!app->overlay_drawer_ || !app->imgui_drawer() || !app->imgui_drawer()->HasDialogs())
      return false;
    if (!app->overlay_capture_pending_.exchange(true)) {
      app->app_context().CallInUIThread([app, w, h] {
        if (app->overlay_drawer_ && app->imgui_drawer())
          app->overlay_capture_(app->overlay_drawer_, w, h,
                                [](void* u, rex::ui::UIDrawContext& ctx) {
                                  static_cast<Fifa08App*>(u)->imgui_drawer()->Draw(ctx);
                                },
                                app);
        app->overlay_capture_pending_.store(false);
      });
    }
    return true;
  }

  rex::ui::ImmediateDrawer* overlay_drawer_ = nullptr;  // owned by ReXApp
  CaptureFn overlay_capture_ = nullptr;
  std::atomic<bool> overlay_capture_pending_{false};
#endif
};
