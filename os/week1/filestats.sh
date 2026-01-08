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
lines=$(wc -l < "$filename")
words=$(wc -w < "$filename")
chars=$(wc -m < "$filename")
echo "File: $filename"
echo "Lines: $lines"
echo "Words: $words"
echo "Characters: $chars"
