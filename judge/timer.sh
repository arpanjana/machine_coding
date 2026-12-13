#!/usr/bin/env bash
# Interview countdown: bash judge/timer.sh [minutes]
mins=${1:-45}
end=$(( $(date +%s) + mins * 60 ))
while :; do
    left=$(( end - $(date +%s) ))
    if [ "$left" -le 0 ]; then printf '\r⏰ TIME UP! Stop coding, commit and push.        \n\a'; break; fi
    note=""
    [ "$left" -le 600 ] && note="  (last 10 minutes: wrap up, test edge cases)"
    printf '\r⏱  %02d:%02d remaining%s   ' $((left / 60)) $((left % 60)) "$note"
    sleep 1
done
