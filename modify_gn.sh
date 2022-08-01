#! /bin/bash
for file in $(find -name "*.gn")
do
echo $file
../../../prebuilts/build-tools/linux-x86/bin/gn format $file
done
