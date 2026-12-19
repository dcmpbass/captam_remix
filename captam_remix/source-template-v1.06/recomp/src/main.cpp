// v1.02 — Title entry point with bounded shutdown and the optional ultrawide hooks.
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 dcmpbass
#include <rex/app/title_app.h>

#include "generated/default/capam_init.h"
#include "capwide_v1_00.h"
#include "shutdown_guard.h"

namespace {

class CaptainAmericaApp final : public rex::app::TitleApp {
 public:
  CaptainAmericaApp() : TitleApp("capam", kPPCImageConfig) {}
  ~CaptainAmericaApp() override { remix::DisarmShutdownGuard(); }

 protected:
  rex::Result<void> OnInit() override {
    REX_TRY_VOID(TitleApp::OnInit());
    capwide::init();  // Samples the window aspect before LaunchTitle; inactive unless CAPAM_WIDE is set.
    remix::InstallShutdownGuard();
    if (rex::app::IsShutdownRequested()) {
      remix::ArmShutdownDeadline();
    }
    return {};
  }

  void OnStop() override {
    remix::ArmShutdownDeadline();
    TitleApp::OnStop();
  }
};

}  // namespace

REX_TITLE_APP(CaptainAmericaApp)
