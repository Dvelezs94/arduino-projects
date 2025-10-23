# Arduino UNO projects

Github repo to centralize all arduino UNO projects I am doing as an introduction.

You can open the folder for each project using the arduino IDE, or any other tool you want.

Scripts for building and uploading code to arduino are written in bash so you can use them on Linux.

## Structure

Each folder is a project, where core .ino file and dependencies go into these folders

## Requirements

- arduino ide

- arduino-cli

## Getting started

1. Connect your arduino UNO

1. run `setup.sh`. This will install all required dependencies

1. Develop your code or create a new folder with the `.ino` file in it

1. To compile your code run `./compile.sh`

1. to upload to arduino run `./upload.sh`

## Changing boards

1. install the board from arduino ide

1. run `arduino-cli core list` to list your installed boards

1. change file `setup.sh` to your board name

## Importing libraries

By default when building, all libraries will be loaded from ~/Arduino/libraries, so make sure you have all necessary libraries there by cloning the repositories, for example:

```shell
mkdir -p ~/Arduino/libraries
cd ~/Arduino/libraries
git clone https://github.com/amcewen/HttpClient
```