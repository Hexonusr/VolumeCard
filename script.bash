#!/bin/bash

PORT="/dev/ttyUSB0"
# Установите правильную скорость для вашего устройства
BAUD="9600"

# Настройка порта
stty -F $PORT $BAUD cs8 -cstopb -parenb clocal cread

# Бесконечный цикл чтения порта
cat "$PORT" | while read -r line; do
    # Удаляем символы возврата каретки, если они есть
    cmd=$(echo "$line" | tr -d '\r\n')
    
    # Реакция на команды
    wpctl set-volume @DEFAULT_AUDIO_SINK@ "$cmd"
done
