#! /usr/bin/env bash
gn gen out/Release --root=src  --args='is_official_build=true skia_pdf_subset_harfbuzz=false is_debug=false skia_use_system_harfbuzz=false skia_use_partition_alloc=false cc="clang" cxx="clang++"'
ninja -C out/Release
