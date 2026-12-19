// v1.00 — CapAm Hor+ host state. init() runs once in OnInit, after TitleApp::OnInit (window exists)
// and before LaunchTitle (no guest projection built yet).
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 dcmpbass
#include "capwide_v1_00.h"
#include <SDL3/SDL_video.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace capwide {
bool trace = false;
int mode = 0;
float ratio = 1;

namespace {
// Optional explicit aspect, "21:9", "32:9" or a decimal such as 2.3703704. Window pixels otherwise.
double parse_aspect(const char* text) {
  if (!text || !*text) return 0;
  char* end = nullptr;
  const double a = std::strtod(text, &end);
  if (end && *end == ':') {
    const double b = std::strtod(end + 1, &end);
    return (end && !*end && a > 0 && b > 0) ? a / b : 0;
  }
  return (end && !*end && a > 0) ? a : 0;
}

struct Entry {
  const char* site;
  unsigned lr;
  double v[4];
  unsigned long count;
};
std::mutex lock;
Entry table[128];
int used = 0;
}  // namespace

void init() {
  const char* t = std::getenv("CAPAM_WIDE_TRACE");
  trace = t && std::strcmp(t, "1") == 0;
  const char* m = std::getenv("CAPAM_WIDE");
  if (m && (!std::strcmp(m, "1") || !std::strcmp(m, "2"))) mode = *m - '0';
  if (!mode && !trace) return;
  int count = 0, width = 0, height = 0;
  SDL_Window** windows = SDL_GetWindows(&count);
  for (int i = 0; windows && i < count; ++i) {
    int w = 0, h = 0;
    if (SDL_GetWindowSizeInPixels(windows[i], &w, &h) && w > 0 && h > 0 &&
        1LL * w * h > 1LL * width * height) {
      width = w;
      height = h;
    }
  }
  SDL_free(windows);
  double aspect = height ? double(width) / height : 0;
  const char* source = "window";
  if (const double forced = parse_aspect(std::getenv("CAPAM_WIDE_ASPECT")); forced > 0) {
    aspect = forced;
    source = "env";
  }
  if (mode && aspect > 16.0 / 9.0 && std::isfinite(aspect)) ratio = float(aspect * 9.0 / 16.0);
  std::fprintf(stderr,
               "capwide mode=%d trace=%d windows=%d pixels=%dx%d aspect=%.8g source=%s ratio=%.8g\n",
               mode, int(trace), count, width, height, aspect, source, ratio);
}

void log(const char* site, unsigned lr, double a, double b, double c, double d) {
  const double v[4] = {a, b, c, d};
  unsigned long n = 0;
  {
    std::lock_guard<std::mutex> guard(lock);
    Entry* e = nullptr;
    for (int i = 0; i < used; ++i)
      if (table[i].site == site && table[i].lr == lr) e = &table[i];
    if (!e && used < 128) {
      e = &table[used++];
      *e = Entry{site, lr, {NAN, NAN, NAN, NAN}, 0};
    }
    if (e) {
      n = ++e->count;
      const bool same = !std::memcmp(e->v, v, sizeof v);
      std::memcpy(e->v, v, sizeof v);
      if (same && n % 1024) return;
    }
  }
  std::fprintf(stderr, "capwide %s lr=%08x n=%lu %.9g %.9g %.9g %.9g\n", site, lr, n, a, b, c, d);
}

void log_text(const char* site, unsigned lr, const char* text) {
  char safe[129];
  int i = 0;
  for (; text && text[i] && i < 128; ++i) safe[i] = (text[i] >= 32 && text[i] < 127) ? text[i] : '?';
  safe[i] = 0;
  std::fprintf(stderr, "capwide %s lr=%08x %s\n", site, lr, safe);
}
}  // namespace capwide
