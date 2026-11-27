#!/usr/bin/env bash
# runs one .sb3 in ScratchEverywhere with no window and prints "elapsed <seconds>"
#
# usage: run.sh project.sb3 [extra scratch-everywhere flags, like --runtime bytecode]
#
# knobs (all optional):
#   SE_BENCH_TIMEOUT=600   give up after this many seconds (exit code 124)
#   SE_BENCH_VERBOSE=1     show everything SE logs, not just say/elapsed lines
#   SE_BENCH_PACED=1       keep the normal 30 fps frame timing
set -uo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ "$#" -lt 1 ]; then
    echo "usage: run.sh project.sb3 [extra scratch-everywhere flags]" >&2
    exit 2
fi

project="$(realpath "$1")"
shift

if [ ! -f "$project" ]; then
    echo "run.sh: no such project: $project" >&2
    exit 2
fi

# keep SE's settings and saves inside se-build instead of the home folder
export XDG_CONFIG_HOME="$here/home/config"
export XDG_DATA_HOME="$here/home/data"
mkdir -p "$XDG_CONFIG_HOME" "$XDG_DATA_HOME"

# the headless build has no SDL at all, these are just here for good manners
export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy
export SE_BENCH=1

command=(timeout "${SE_BENCH_TIMEOUT:-600}" "$here/scratch-everywhere" --headless "$project" "$@")

if [ "${SE_BENCH_VERBOSE:-0}" = "1" ]; then
    "${command[@]}"
    exit "$?"
fi

"${command[@]}" 2>/dev/null | grep --line-buffered -E '^(elapsed |say: )'
status="${PIPESTATUS[0]}"

if [ "$status" -ne 0 ]; then
    echo "run.sh: scratch-everywhere exited with $status (124 means timeout), try SE_BENCH_VERBOSE=1" >&2
fi

exit "$status"
