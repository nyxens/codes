#!/bin/bash
echo -n "Enter directory path: "
read dir
file_count=$(ls -l "$dir" 2>/dev/null | grep ^- | wc -l)
subfolder_count=$(ls -l "$dir" 2>/dev/null | grep ^d | wc -l)
echo "Directory: $dir"
echo "Files: $file_count"
echo "Subfolders: $subfolder_count"
