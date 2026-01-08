#!/bin/bash

echo -n "Enter filename: "
read filename

if [ ! -f "$filename" ]; then
    echo "Error 404: File not found"
    exit 1
elif [ ! -r "$filename" ]; then
    echo "Error 403: File not readable"
    exit 1
fi

nl -ba "$filename"
