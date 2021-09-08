#!/bin/sh

BINARY_DIR=$(realpath $1)
shift
SOURCE_DIR=$(realpath $1)
shift
DOWNLOAD_CACHE_DIR=$(realpath $1)
shift


SSH_DIR=$(realpath "$HOME/.ssh")

TMPSCRIPT=$(mktemp)
TMPSCRIPTBASE=$(basename $TMPSCRIPT)
TMPDIRNAME="$BINARY_DIR/tmp"
TMPSCRIPT="$TMPDIRNAME/$TMPSCRIPTBASE"
mkdir -p $TMPDIRNAME

# COPY local ssh files into the docker container to be able to push onto github
echo "
set -x
mkdir -p /docker-ssh
rsync -a /host-ssh/ /docker-ssh
chown -R root /docker-ssh
if ! grep \"/docker-ssh\" /etc/ssh/ssh_config; then
 echo \"IdentityFile /docker-ssh/id_rsa\" >> /etc/ssh/ssh_config
fi
set -e
" > $TMPSCRIPT

for var in "$@"
do
    echo $var >> $TMPSCRIPT
done

if tty; then
    TTY_OPTION=" -ti "
fi

GROUP_ID=$(id -g $USER)
USER_ID=$(id -u $USER)

mkdir -p $DOWNLOAD_CACHE_DIR

DOCKERNAME="nl-cross-build-environment"
docker run $TTY_OPTION --privileged --rm -e GROUP_ID=$GROUP_ID -e USER_ID=$USER_ID -v $DOWNLOAD_CACHE_DIR:/download-cache -v $SSH_DIR:/host-ssh -v $TMPDIRNAME:/script -v $BINARY_DIR:/workdir -v $SOURCE_DIR:/sources $DOCKERNAME bash -c "set -x && useradd -m -u ${USER_ID} bob-the-builder && cd /home/bob-the-builder && chmod +x /script/$TMPSCRIPTBASE && runuser -l bob-the-builder -c /script/$TMPSCRIPTBASE"
