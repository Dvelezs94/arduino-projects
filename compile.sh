#!/bin/bash

echo "Available projects:"
i=1
for d in */; do
    if [ -d "$d" ]; then
        echo "$i) ${d%/}"
        ((i++))
    fi
done

read -p "Enter the number of the project to compile: " project_number

project_name=$(ls -d */ | sed -n "${project_number}p" | sed 's/\///')

echo "Compiling $project_name"

board_fqbn="esp32:esp32:esp32"
# board_fqbn="arduino:avr:uno"

arduino-cli compile --fqbn $board_fqbn $project_name
