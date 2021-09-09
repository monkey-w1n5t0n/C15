#!/bin/sh

BINARY_DIR=$(realpath $1)
SOURCE_DIR=$(realpath $2)
DOWNLOAD_CACHE_DIR=$(realpath $3)
SCRIPT=$(realpath $4)

TMPSCRIPT=$(mktemp)
TMPSCRIPTBASE=$(basename $TMPSCRIPT)
TMPDIRNAME="$BINARY_DIR/tmp"
TMPSCRIPT="$TMPDIRNAME/$TMPSCRIPTBASE"
mkdir -p $TMPDIRNAME
trap "rm -rf $TMPDIRNAME" EXIT

DOCKERNAME="nl-epc-build-environment"

cp $SCRIPT $TMPSCRIPT

GROUP_ID=$(id -g $USER)
USER_ID=$(id -u $USER)

if tty; then
    TTY_OPTION=" -ti "
fi

docker run $TTY_OPTION -e GROUP_ID=$GROUP_ID -e USER_ID=$USER_ID --privileged --rm -v $DOWNLOAD_CACHE_DIR:/download-cache -v $TMPDIRNAME:/script -v $BINARY_DIR:/bindir -v $SOURCE_DIR:/sources $DOCKERNAME bash /script/$TMPSCRIPTBASE
