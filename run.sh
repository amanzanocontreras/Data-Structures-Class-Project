#!/bin/bash
set -e

gen_make=false
build=false

for arg in "$@"; do
  case "$arg" in
    --gen-make) gen_make=true ;;
    --build)    build=true ;;
  esac
done

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build_dir="$script_dir/build"
app="$build_dir/ds_app"

if $gen_make; then
  cmake -B "$build_dir" -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
fi

if $build; then
  echo "Compiling $script_dir project..."
  make -C "$build_dir" -j"$(nproc)"
fi

echo ""
"$app" < "$script_dir/dummyData.txt" > "${app}_run.log"
