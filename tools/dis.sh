#!/bin/sh
# Disassemble one function from the x86 libcocos2dcpp.so by (partial) demangled name.
# Usage: tools/dis.sh 'GJGroundLayer::showGround'
# GD_SO=apk18/extracted/lib/x86/libcocos2dcpp.so picks another version's library
so=${GD_SO:-apk/extracted/lib/x86/libcocos2dcpp.so}
syms=apk/x86_syms.txt; [ -n "$GD_SO" ] && syms="$GD_SO.syms.txt"
# generated once; atomic so parallel callers never see a half-written file
[ -s "$syms" ] || { readelf -W --dyn-syms "$so" | awk '$4=="FUNC" && $7!="UND" {print $2, $3, $8}' > "$syms.$$" && mv -f "$syms.$$" "$syms"; }
c++filt < "$syms" | grep -F -- "$1" | while read -r addr size name; do
  echo "=== $name  @0x$addr size=$size"
  objdump -d -C -M intel --no-show-raw-insn --start-address=0x$addr --stop-address=$((0x$addr + size)) "$so" | sed -n '8,$p'
done
