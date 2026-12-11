import socket

HOST = "127.0.0.1"
PORT = 8080

commands = [
    "ATTACK boss_1 35",
    "HEAL boss_1 10",
    "ATTACK goblin_1 50",   # проверка, что HP не уходит в минус
    "ATTACK dragon 10",     # цели нет -> ERR unknown target
    "ATTACK boss_1 -50",    # битый пакет -> ERR bad command
]

with socket.create_connection((HOST, PORT)) as sock:
    print(f"[BOT] Подключился к {HOST}:{PORT}")

    for cmd in commands:
        sock.sendall((cmd + "\n").encode("utf-8"))
        responce = sock.recv(1024).decode("utf-8").strip()
        print(f"[BOT] {cmd:<20} -> {responce}")

print("[BOT] Отключился.")
