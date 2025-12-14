import socket


def run_client():
    host = "0.0.0.0"
    port = 5000

    client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    client_socket.connect((host, port))
    print(f"Подключено к серверу {host}:{port}")

    message = "Hello World!"

    while message.lower().strip() != "bye":
        client_socket.send(message.encode())

        data = client_socket.recv(1024).decode()
        print(f"Получено от сервера: {data}")

        message = input("Введите сообщение (bye для выхода): ")

    client_socket.close()
    print("Соединение закрыто")


if __name__ == "__main__":
    run_client()
