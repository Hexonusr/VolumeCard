#!/bin/bash

PORT="/dev/ttyUSB0"
#Set COM port of your device

BAUD="9600"
#Set speed foor COM port (NB: must be the smae as SPEED value in VolumeCard.ino file)

#COM port settings
stty -F $PORT $BAUD cs8 -cstopb -parenb clocal cread

#Loop of reading info from Arduino 
cat "$PORT" | while read -r line; do
    # Delete carriage return and new line symbols
    cmd=$(echo "$line" | tr -d '\r\n')
    
    #Set the volume 
    pactl set-sink-volume @DEFAULT_SINK@ "$cmd"
done

#End of loop