#!/usr/bin/env bash

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

CC=$1
if [[ -z "$CC" ]]; then
    CC=gcc
fi

(cd ${SCRIPT_DIR} && $CC $2 -Wall -Wextra -I../../c -g main.c -lm)
