#!/bin/bash

while true; do
    uso=$(free | awk '/Mem:/ {printf "%.0f", $3/$2 * 100}')

    echo "Uso de RAM: $uso%"

    if [ "$uso" -gt 85 ]; then
        proceso=$(ps -eo pid,comm,%mem --sort=-%mem | awk 'NR==2 {print $2}')
        pid=$(ps -eo pid,comm,%mem --sort=-%mem | awk 'NR==2 {print $1}')

        echo "$(date) - Proceso: $proceso - PID: $pid" >> alerta_ram.log

        echo "Alerta: uso elevado de RAM"
        echo "Proceso: $proceso"
        echo "PID: $pid"

        read -t 5 -p "¿Desea finalizar el proceso? (s/n): " respuesta

        if [ "$respuesta" = "s" ]; then
            kill -9 "$pid"
            echo "Proceso finalizado"
        fi
    fi

    sleep 5
done
