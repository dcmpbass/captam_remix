// v1.01 — Store the byte count of a finished file read before its "finished" mark.
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 dcmpbass
//
// The game reads its packed files on a worker thread. The original code ends a read with two stores:
//     overlapped->Internal     = status;  // "finished"
//     overlapped->InternalHigh = count;
// The game polls both words from another thread without a lock. A poll between the two stores sees a finished
// read of 0 bytes, and the game then fills the rest of its buffer with unrelated memory.
//
// This hook writes the count first, then the status, and skips the original pair. Nothing is written to the
// request after it is marked finished.
#include <rex/memory/mapped_ptr.h>
#include <rex/ppc/midasm.h>
#include <rex/types.h>

REX_MIDASM_BRANCH(CapamFinishRead,
                  (rex::memory::MappedPtr<rex::u32> overlapped, rex::u32 status, rex::u32 count)) {
  if (!overlapped) {
    return false;  // Keep the original behavior for a null request.
  }
  rex::u32* const words = overlapped.GetHostPtr();
  __atomic_store_n(words + 1, __builtin_bswap32(count), __ATOMIC_RELAXED);
  __atomic_store_n(words, __builtin_bswap32(status), __ATOMIC_RELEASE);
  return true;
}
REX_MIDASM_AT(CapamFinishRead, 0x824B2504, before, 0x824B2510, r11, r14, r25);
