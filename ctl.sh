#!/data/data/com.termux/files/usr/bin/bash
CMD_FILE="/data/data/com.termux/files/home/doom_lab/doomgeneric/doomgeneric/key.cmd"
PPM_FILE="/data/data/com.termux/files/home/doom_lab/doomgeneric/doomgeneric/frame_latest.ppm"

case "$1" in
  snap)
    cp "$PPM_FILE" ~/storage/shared/Download/frame_latest.ppm && echo "SAVED_TO_DOWNLOAD"
    ;;
  enter|up|down|left|right|fire|use)
    echo "$1" > "$CMD_FILE"
    echo "SENT:$1"
    ;;
  status)
    ps -p 17010 || pgrep -f doomgeneric || echo "NOT_RUNNING"
    ;;
  stop)
    pkill -f doomgeneric && echo "STOPPED"
    ;;
  *)
    echo "Usage: ./ctl.sh {up|down|left|right|enter|fire|use|snap|status|stop}"
    ;;
esac
