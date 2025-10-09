#!/bin/bash

arduino-cli config init 2>/dev/null || echo "You already have a config file"
# arduino-cli core update-index
i=1
boards=$(arduino-cli core list | grep ":" | cut -d' ' -f1)
echo "$boards" | while IFS= read -r line; do
    # if [ -d "$d" ]; then
        echo "$i) ${line}"
        ((i++))
    # fi
done
read -p "select the board you use: " chosen_board

board_name=$(echo "$boards" | sed -n "${chosen_board}p")

echo "board chosen: ${board_name}"
arduino-cli core install $board_name # arduino-cli core list - to switch between installed boards 