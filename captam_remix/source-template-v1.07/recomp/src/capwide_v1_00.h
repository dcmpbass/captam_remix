// v1.00 — CapAm Hor+ state, included by the hooked generated units and the host (CAPAM_WIDE=0/1/2).
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 dcmpbass
#pragma once
namespace capwide {
extern bool trace;
extern int mode;     // 0 off, 1 gameplay cameras, 2 cameras + 2D/FE3D/movie canvases
extern float ratio;  // k = (window w/h) / (16/9), 1 when <= 16:9
void init();
// Logs on first hit, on any value change per (site, lr) and every 1024th repeat, to stderr.
void log(const char* site, unsigned lr, double a, double b, double c, double d);
void log_text(const char* site, unsigned lr, const char* text);
constexpr unsigned aspect169 = 0x3fe38e39u;  // 16/9 as float, 820C93D8
inline unsigned bits(float f) { return __builtin_bit_cast(unsigned, f); }
inline float as_float(unsigned b) { return __builtin_bit_cast(float, b); }

// Return addresses of the camera vtable slot-2 calls into 8230A9A0 (aspect = params+4).
constexpr bool camera_lr(unsigned lr) {
  return lr == 0x8215ba98u || lr == 0x82156e90u || lr == 0x821611d8u || lr == 0x8215b2f4u ||
         lr == 0x822c5f70u || lr == 0x822ecea0u || lr == 0x822f030cu;
}
constexpr unsigned fe3d_persp_lr = 0x82187574u;  // 821874F8, FE 3D 60 deg, aspect w/h
// Return addresses of 8230A900 (ortho) calls widened in mode 2.
constexpr unsigned canvas2d_lr = 0x82186e48u;    // 82186DC8, FE 2D / HUD / Bars camera 828E5160
constexpr unsigned fe3d_ortho_lr = 0x821703b0u;  // 82170190, FE 3D camera ortho mode
constexpr unsigned movie_lr = 0x8226a9f0u;       // 8226A960, Bink movie layers
}
