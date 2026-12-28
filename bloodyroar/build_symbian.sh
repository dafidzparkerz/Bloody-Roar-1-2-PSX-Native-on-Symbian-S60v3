#!/bin/bash
# build_symbian.sh [e6]: dist/BloodyRoar_S60v3.sisx, or with e6 dist/BloodyRoar_E6_640x480.sisx (Symbian^3, full screen, touch launcher) = the program alone. The game reads the user's own disc (.cdz or .bin) from the folder Data\broar of the memory card.
# Machine paths can be put in ./local.env: SYMBIAN_ENV (script that sets EPOCROOT and PATH), SIGNKEY (.cer/.key without extension)
set -e; cd "$(dirname "$0")"; R=$(pwd); [ -f local.env ] && . ./local.env; . "${SYMBIAN_ENV:-$HOME/symbian/env.sh}"; E=${EPOCROOT%/}/epoc32; mkdir -p build dist symbian/sis
OUT=BloodyRoar_S60v3; MAP=broar; IDS=; if [ "$1" = e6 ]; then OUT=BloodyRoar_E6_640x480; MAP=broar_e6; IDS=$'\n[0x1028315F], 0, 0, 0, {"S60ProductID"}\n[0x20022E6D], 0, 0, 0, {"Symbian^3ProductID"}'; M=symbian/group/broar.mmp; cp $M build/mmp.keep; trap "cp $R/build/mmp.keep $R/symbian/group/broar.mmp" EXIT; echo 'MACRO           E6' >> $M; fi
[ -f build/broar/gen/lib.h ] || bash tools/mk.sh broar; bash tools/arm.sh broar > build/arm.log || { tail build/arm.log; exit 1; }; grep -iE "undefined|rror" build/arm.log | head;  V=$(sed -n 's/^#define VERSION "\([0-9]*\)\.\([0-9]*\)".*/\1,\2,0/p' symbian/src/main.cpp)
mkdir -p $E/release/armv5/urel;
rm -f $E/release/armv5/urel/pmcore.lib; arm-none-symbianelf-ar rcs $E/release/armv5/urel/pmcore.lib build/broar/all.o
rm -f $E/release/gcce/urel/broar.exe; (cd symbian/group; bldmake bldfiles; abld clean gcce urel; abld build gcce urel) > build/symbian.log 2>&1 || true
grep -iE "error|undefined ref|multiple def" build/symbian.log | head -40 || true; [ -f $E/release/gcce/urel/broar.exe ] || { tail -30 build/symbian.log; exit 1; }
cp $E/release/gcce/urel/broar.exe.map dist/$MAP.map
cat > symbian/sis/broar.pkg <<P
&EN
#{"Bloody Roar"},(0xE0A7B019),$V
%{"Port"}
:"Port"
[0x101F7961], 0, 0, 0, {"S60ProductID"}$IDS
"$E/release/gcce/urel/broar.exe" - "!:\\sys\\bin\\broar.exe"
"$E/data/z/resource/apps/broar.rsc" - "!:\\resource\\apps\\broar.rsc"
"$E/data/z/resource/apps/broar_aif.mbm" - "!:\\resource\\apps\\broar_aif.mbm"
"$E/data/z/private/10003a3f/apps/broar_reg.rsc" - "!:\\private\\10003a3f\\import\\apps\\broar_reg.rsc"
"$R/symbian/data/ui0.bin" - "!:\\data\\broar\\ui0.bin"
"$R/symbian/data/ui1.bin" - "!:\\data\\broar\\ui1.bin"
P
cd symbian/sis; K=${SIGNKEY:?put SIGNKEY=<path of the .cer/.key without extension> in local.env}; makesis broar.pkg broar_u.sis; signsis broar_u.sis $R/dist/$OUT.sisx $K.cer $K.key; rm -f broar_u.sis; ls -l $R/dist/*.sisx
