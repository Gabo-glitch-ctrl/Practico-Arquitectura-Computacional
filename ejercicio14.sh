#!/bin/bash

read -p "Ingrese bitcoin o ethereum: " moneda
read -p "Ingrese la cantidad: " cantidad

anterior=0

while true; do
    precio=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=$moneda&vs_currencies=usd" | jq -r ".${moneda}.usd")

    if ! [[ "$precio" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
        echo "No se pudo obtener el precio."
        sleep 10
        continue
    fi

    total=$(echo "$precio * $cantidad" | bc -l)

    echo "Precio: $precio USD"
    echo "Valor total: $total USD"

    if [ "$anterior" != "0" ]; then
        if (( $(echo "$precio > $anterior" | bc -l) )); then
            echo -e "\033[32mEl precio subió\033[0m"
        elif (( $(echo "$precio < $anterior" | bc -l) )); then
            echo -e "\033[31mEl precio bajó\033[0m"
        else
            echo "El precio se mantiene"
        fi
    fi

    anterior=$precio
    sleep 10
done
