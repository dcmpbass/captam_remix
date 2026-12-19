#!/usr/bin/env bash
# v1.12 — Regenerate captam_remix locally.
set -euo pipefail
here=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)
exec bash "$here/../../common/install_owned_disc_v1_12.sh" capam captam_remix "$here" \
    capam_overrides_v1_11 capam_overrides_float_v1_08 "$@"
