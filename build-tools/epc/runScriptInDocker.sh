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

DOCKERNAME="nl-epc-build-environment"

cp $SCRIPT $TMPSCRIPT

GROUP_ID=$(id -g $USER)
USER_ID=$(id -u $USER)

if tty; then
    TTY_OPTION=" -ti "
fi

docker run $TTY_OPTION -e GROUP_ID=$GROUP_ID -e USER_ID=$USER_ID --privileged --rm -v $DOWNLOAD_CACHE_DIR:/download-cache -v $TMPDIRNAME:/script -v $BINARY_DIR:/bindir -v $SOURCE_DIR:/sources \
$DOCKERNAME bash -c "set -x && useradd -m -u ${USER_ID} bob-the-builder && echo 'bob-the-builder ALL=(ALL) NOPASSWD: ALL' >> /etc/sudoers && cd /home/bob-the-builder && chmod +x /script/$TMPSCRIPTBASE && runuser -l bob-the-builder -c /script/$TMPSCRIPTBASE"
