#!/bin/bash

echo "Available projects:"
i=1
for d in */; do
    if [ -d "$d" ]; then
        echo "$i) ${d%/}"
        ((i++))
    fi
done

read -p "Enter the number of the project to upload: " project_number

project_name=$(ls -d */ | sed -n "${project_number}p" | sed 's/\///')

echo "Monitoring $project_name"

arduino-cli monitor -p /dev/ttyACM0 --fqbn arduino:avr:uno $project_name
