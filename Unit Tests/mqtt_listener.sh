#!/bin/bash
stdbuf -oL mosquitto_sub -t camera/cmd | while read m; do
  echo "received: $m"
  mosquitto_pub -t camera/event -m "photo_taken:${m#capture:}"
done
