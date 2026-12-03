#!/bin/bash

echo "Ingrese la IP del servidor:"
read ip

ttl=$(ping -c 1 "$ip" | grep -o "ttl=[0-9]*" | cut -d= -f2)

if [ -z "$ttl" ]; then
    echo "No se pudo obtener respuesta del servidor"
elif [ "$ttl" -le 64 ]; then
    echo "Sistema probable: Linux/Unix"
elif [ "$ttl" -le 128 ]; then
    echo "Sistema probable: Windows"
else
    echo "Sistema operativo desconocido"
fi
