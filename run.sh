#!/bin/bash

./build/test_comm2 &
CPP_PID=$!

sleep 2

python3 -m http.server 8000 &
PYTHON_PID=$!

cleanup() {
    echo "Останавливаем серверы..."
    kill -9 $CPP_PID 2>/dev/null
    kill -9 $PYTHON_PID 2>/dev/null
    exit
}

trap cleanup SIGINT

echo "Система запущена:"
echo "  - SSE сервер (C++) на порту 8080"
echo "  - Фронтенд на http://localhost:8000"
echo "  Нажмите Ctrl+C для остановки."

wait