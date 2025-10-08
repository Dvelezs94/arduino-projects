#!/bin/bash

arduino-cli config init 2>/dev/null || echo "You already have a config file"
arduino-cli core update-index
arduino-cli core install esp32:esp32 # arduino-cli core list - to switch between installed boards 
arduino-cli core list
