#!/bin/bash
rpicam-hello --list-cameras
rpicam-hello -t 10000 --info-text "%fps"
time rpicam-still -o test.jpg
time rpicam-still -t 1 -o test_fast.jpg
