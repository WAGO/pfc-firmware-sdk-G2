#!/bin/sh

# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.
#
# Copyright (c) 2026 WAGO GmbH & Co. KG


GUARDED_DIR="/var/log"
REQUIRED_KB_MIN=200
LOGGER="/usr/bin/logger -t wago-log-guard"
LEVEL_WARN="[WARNING]"
LEVEL_ERR="[ERROR]"


# get available log space, if not a number then quit with error log entry
AVAILABLE_KB=$(df -kP "$GUARDED_DIR" | awk 'NR==2 {print $4}')
case "$AVAILABLE_KB" in
    ''|*[!0-9]*)
        $LOGGER "${LEVEL_ERR} Failed to determine free log space for ${GUARDED_DIR}."
        exit 1
        ;;
esac

MAX_ITER=30
ITER=0
while [ "$AVAILABLE_KB" -le "$REQUIRED_KB_MIN" ]; do
    # avoid endless loop in case of unexpected issues
    ITER=$((ITER+1))
    if [ "$ITER" -gt "$MAX_ITER" ]; then
        $LOGGER "${LEVEL_ERR} Maximum iterations ($MAX_ITER) reached while trying to free log space. Available space: ${AVAILABLE_KB}KB."
        exit 2
    fi

    # identify the log spammer candidate as biggest file (ignore logrotate.status)
    MSG_LOW_SPACE="Free log space is low (${AVAILABLE_KB}KB)."
    SPAMMER_PATH=$(
        find "$GUARDED_DIR" -type f -not -name 'logrotate.status' -exec du -k {} + 2>/dev/null \
        | sort -rn \
        | head -n1 \
        | cut -f2-
    )
    if [ -z "$SPAMMER_PATH" ]; then
        $LOGGER "${LEVEL_ERR} ${MSG_LOW_SPACE} but no log files found to delete."
        exit 3
    fi

    # find oldest rotation of the spammer
    SPAMMER_ORIGIN_PATH=${SPAMMER_PATH%.[0-9]*}
    OLDEST_ROTATION=""
    for f in "${SPAMMER_ORIGIN_PATH}".[0-9]; do
        [ -e "$f" ] || continue
        OLDEST_ROTATION="$f"
    done

    # delete rotation file if found, otherwise truncate the active log file and signal syslog-ng to reopen it
    if [ -n "$OLDEST_ROTATION" ]; then
        ROTATION_SIZE=$(du -k "$OLDEST_ROTATION" | awk '{print $1}')
        $LOGGER "${LEVEL_WARN} ${MSG_LOW_SPACE} Deleting ${OLDEST_ROTATION} (${ROTATION_SIZE}KB) ..."
        [ -f "$OLDEST_ROTATION" ] && rm -f -- "$OLDEST_ROTATION"
    else
        ACTIVE_SIZE=$(du -k "$SPAMMER_PATH" | awk '{print $1}')
        $LOGGER "${LEVEL_WARN} ${MSG_LOW_SPACE} Truncating ${SPAMMER_PATH} (${ACTIVE_SIZE}KB) ..."
        [ -f "$SPAMMER_PATH" ] && : > "$SPAMMER_PATH"
        
        if [ -r /var/run/syslog-ng.pid ]; then
            read PID < /var/run/syslog-ng.pid
            if kill -0 "$PID" 2>/dev/null; then
                kill -USR1 "$PID"
            fi
        fi
    fi

    # get available log space, if not a number then quit with error log entry
    AVAILABLE_KB=$(df -kP "$GUARDED_DIR" | awk 'NR==2 {print $4}')
    case "$AVAILABLE_KB" in
        ''|*[!0-9]*)
            $LOGGER "${LEVEL_ERR} Failed to determine free log space for ${GUARDED_DIR}."
            exit 4
            ;;
    esac
done
