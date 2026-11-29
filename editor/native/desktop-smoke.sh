#!/usr/bin/env bash
set -euo pipefail
jar=../../ow-lang/target/OwIDE.jar
ext=""
case "$(uname -s)" in MSYS*|MINGW*|UCRT*) ext=".exe";; esac
java -jar "$jar" deps install
git diff --exit-code -- dependencies.lock.yml
mkdir -p target
for test in model history; do
  java -jar "$jar" llvm "tests/$test.ow" "target/$test.ll"
  clang "target/$test.ll" -o "target/$test$ext"
  "./target/$test$ext"
done
java -jar "$jar" llvm tests/scene_io.ow target/scene.ll
clang target/scene.ll native/scene.c -o "target/scene$ext"
"./target/scene$ext"
"./target/scene$ext" # overwrite an existing scene
for test in gpu integration; do
  bash ../native/build.sh "$jar" "tests/$test.ow" "target/$test$ext" native/smoke.c
  "./target/$test$ext"
done
bash ../native/build.sh "$jar" tests/browser.ow "target/browser$ext" native/scene.c native/browser.c
"./target/browser$ext"
bash ../native/build.sh "$jar" main.ow "target/ow-editor$ext" native/scene.c native/browser.c native/smoke.c
rm -f scene.owscene
OW_EDITOR_SMOKE=1 "./target/ow-editor$ext" | tee target/editor-smoke.log
grep -F 'PASS: complete editor interactive render loop' target/editor-smoke.log
test -s scene.owscene
case "$(uname -s)" in
  Darwin) otool -L "target/ow-editor$ext" ;;
  *) objdump -p "target/ow-editor$ext" ;;
esac > target/native-deps.txt
! grep -Ei 'libjvm|libjava|jvm\.dll|java\.dll' target/native-deps.txt
