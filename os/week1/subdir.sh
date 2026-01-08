#!/bin/bash
echo -n "Enter directory path: "
read dir
for sub in "$dir"/*/; do
    [ -d "$sub" ] || continue
    count=$(ls -1 "$sub" 2>/dev/null | wc -l)
    echo "$(basename "$sub"): $count files"
done
