#!/bin/bash
set -e

echo "Available projects:"
i=1
for d in */; do
    if [ -d "$d" ]; then
        echo "$i) ${d%/}"
        ((i++))
    fi
done

read -p "Enter the number of the project to upload: " project_number
read -p "Run serial debug after upload (y/n. Default N): " monitor

project_name=$(ls -d */ | sed -n "${project_number}p" | sed 's/\///')

board_fqbn="esp32:esp32:esp32"
# board_fqbn="arduino:avr:uno"

usb_port=$(arduino-cli board list | sed -n "2p" | cut -d' ' -f1)

echo "Compiling $project_name"
arduino-cli compile --fqbn $board_fqbn $project_name

echo "Uploading $project_name"
arduino-cli upload -p $usb_port --fqbn $board_fqbn $project_name

if [[ $monitor == "Y" ]] || [[ $monitor == "y" ]]; then
  arduino-cli monitor -p $usb_port --fqbn $board_fqbn $project_name
fi