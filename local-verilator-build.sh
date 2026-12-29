#!/bin/bash

export VERILATOR_ROOT="/opt/verilator/share/verilator"
export PATH="$PATH:$VERILATOR_ROOT/bin"

# --binary will generate the driver code (eg. sim_main.cpp) automatically in cpp
# but i keep the sim_main.cpp for emscripten-porting
# verilator -Wall --no-timing --cc --top-module top adder.v top.v
rm -rf ./obj_dir/ && \
verilator -Wall --no-timing --cc --top-module sar_ctrl sar_ctrl.v


cat << 'EOF' > lib_stubs.js
mergeInto(LibraryManager.library, {
  pthread_getaffinity_np: function() { return -1; },
  pthread_setaffinity_np: function() { return -1; },
  sched_getcpu: function() { return 0; }
});
EOF

em++ -O3 -std=c++17 \
  -I$VERILATOR_ROOT/include \
  -I$VERILATOR_ROOT/include/vltstd \
  -I./obj_dir \
  sim_main.cpp \
  $VERILATOR_ROOT/include/verilated.cpp \
  $VERILATOR_ROOT/include/verilated_threads.cpp \
  ./obj_dir/Vsar_ctrl*.cpp \
  --js-library lib_stubs.js \
  --no-entry \
  -sMODULARIZE \
  -sEXPORT_ES6 \
  -sEXPORT_NAME=createDigitalBackend \
  -sINITIAL_MEMORY=16MB \
  -sSTACK_SIZE=1MB \
  -sALLOW_MEMORY_GROWTH=1 \
  -o ./wwwroot/sar-adc-digital-emscripten-prebuilt/sim_main.js