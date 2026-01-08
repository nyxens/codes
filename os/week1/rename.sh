#!/bin/bash
echo -n "Directory: "
read dir
for f in "$dir"/*; do
    [ -f "$f" ] || continue
    mv "$f" "$f.bak"
    echo "$f → $f.bak"
done
