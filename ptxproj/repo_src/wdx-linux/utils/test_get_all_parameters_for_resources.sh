#!/bin/bash

LOG_FILE="/root/log_get_all_params_check_$(date -Iseconds).log"
ERROR_LOG="/root/errors_$(basename "$LOG_FILE")"
CALL_URL='https://127.0.0.1/wda/parameters?parameter-errors-as-data-attributes=true&page[limit]=4096'
AUTHENTICATION="admin:wago"

echo "Inital system state:" >>"$LOG_FILE"
/usr/bin/top -b -n1 >>"$LOG_FILE" 2>>"$ERROR_LOG"
echo "" >>"$LOG_FILE"

echo "First call output:" >>"$LOG_FILE"
/usr/bin/curl --silent --insecure --user "$AUTHENTICATION" --include --globoff "$CALL_URL" >>"$LOG_FILE" 2>>"$ERROR_LOG"
echo "" >>"$LOG_FILE"

COUNT=1
while true
do
    /usr/bin/curl --silent --insecure --user "$AUTHENTICATION" --include --globoff "$CALL_URL" >>/dev/null 2>>"$ERROR_LOG"
    if [[ $((COUNT % 1000)) -le 3 ]]; then
        echo "Call count: $COUNT" >>"$LOG_FILE"
        /usr/bin/top -b -n1 >>"$LOG_FILE" 2>>"$ERROR_LOG"
        echo "" >>"$LOG_FILE"
    fi
    COUNT=$((COUNT + 1))
done
