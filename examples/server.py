import socket


def run_server():
    host = "0.0.0.0"
    port = 5000

    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

    server_socket.bind((host, port))

    server_socket.listen(5)
    print(f"Сервер запущен на {host}:{port}")
    print("Ожидание подключения клиента...")

    conn, address = server_socket.accept()
    print(f"Подключение от: {address}")

    while True:
        data = conn.recv(1024).decode()

        if not data:
            break

        print(f"Получено от клиента: {data}")

        response = f"Echo: {data}"
        conn.send(response.encode())

    conn.close()
    print("Соединение закрыто")


if __name__ == "__main__":
    run_server()
