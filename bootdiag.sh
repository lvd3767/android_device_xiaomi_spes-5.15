#!/system/bin/sh
for t in 1 2; do
  sleep 45
  {
    date
    echo "== modules_ready=$(getprop vendor.all.modules.ready)"
    echo "== cards"; cat /proc/asound/cards
    echo "== remoteproc"; for r in /sys/class/remoteproc/*; do echo "$r $(cat $r/name) $(cat $r/state)"; done
    echo "== modules"; cut -d' ' -f1 /proc/modules
    echo "== dmesg"; dmesg | tail -n 5000
    for p in $(pidof android.hardware.audio.service) $(pidof audioserver); do echo "== stack $p"; debuggerd -b $p; done
  } > /metadata/bootlog/diag$t.txt 2>&1
  sync
done
