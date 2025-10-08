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

echo "Uploading $project_name"

arduino-cli compile --fqbn arduino:avr:uno $project_name
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno $project_name

if [[ $monitor == "Y" ]] || [[ $monitor == "y" ]]; then
  arduino-cli monitor -p /dev/ttyACM0 --fqbn arduino:avr:uno $project_name
fi