#!/bin/bash

echo -n "Enter filename: "
read filename

if [ ! -f "$filename" ]; then
    echo "Error: File not found"
    exit 1
elif [ ! -r "$filename" ]; then
    echo "Error: File not readable"
    exit 1
fi

lines=$(wc -l < "$filename")
words=$(wc -w < "$filename")
chars=$(wc -m < "$filename")

echo "Number of lines: $lines"
echo "Number of words: $words"
echo "Number of characters: $chars"
