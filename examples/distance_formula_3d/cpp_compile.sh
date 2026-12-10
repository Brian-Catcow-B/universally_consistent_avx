#!/usr/bin/env bash

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

CPP=$1
if [[ -z "$CPP" ]]; then
    CPP=g++
fi

(cd ${SCRIPT_DIR} && $CPP -Wall -Wextra -I../../c -g main.cpp -lm)
