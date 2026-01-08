#!/bin/bash
echo -n "Enter filename: "
read filename
if [ ! -f "$filename" ]; then
    echo "File does not exist."
    exit 1
elif [ ! -r "$filename" ]; then
    echo "File is not readable."
    exit 1
fi
nl -ba "$filename"