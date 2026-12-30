#!/system/bin/sh
D=/metadata/bootlog
rm -f $D/*
logcat -b all -f $D/logcat.txt -r 1024 -n 4 &
L=$!
cat /dev/kmsg > $D/dmesg.txt &
K=$!
i=0
while [ $i -lt 180 ]; do
  getprop | grep -E 'init\.svc|boot' > $D/props.txt
  sync
  sleep 1
  i=$((i+1))
done
kill $L $K
sync
