#!/bin/sh
# Syntax-check decomp sources against the cocos2d-x fork headers with mingw g++.
# Usage: tools/check.sh Classes/GJGroundLayer.cpp [more.cpp ...]
R=$(cd "$(dirname "$0")/.." && pwd)                          # the repo
C=$(cd "$R/../.." && pwd); [ -d "$C/cocos2dx" ] || C=$(cd "$R/../cocos2d-x" && pwd)   # the engine it is cloned into, or one next to it
for f in "$@"; do
  echo "=== $f"
  g++ -fsyntax-only -std=gnu++11 -w -DWIN32 -D_WINDOWS -DCOCOS2D_DEBUG=0 \
    -I$R/Classes -I$R/Classes/RT_COCOS -I$R/proj.win32/fmod \
    -I$C/cocos2dx -I$C/cocos2dx/include -I$C/cocos2dx/kazmath/include \
    -I$C/cocos2dx/platform -I$C/cocos2dx/platform/win32 \
    -I$C/cocos2dx/platform/third_party/win32/OGLES \
    -I$C/cocos2dx/robtop/xml \
    -I$C/CocosDenshion/include -I$C/extensions -I$C/external \
    "$f" 2>&1 | grep -E 'error' | head -20
done
