"""
Program : Networks: TCP client and multithreaded server
Idea    : Server listens, client connects, both send bytes. Each client is served by its own thread.
"""

# Server and clients are in one file, so one click runs everything.
import socket
import threading

HOST = "127.0.0.1"                      # this computer only


def serve_client(conn):
    """Runs in its own thread, one for each client."""
    with conn:
        message = conn.recv(1024).decode()          # bytes -> text
        conn.sendall(("Hello " + message).encode()) # text -> bytes


def server(sock, clients):
    for _ in range(clients):
        conn, address = sock.accept()               # wait for a client
        threading.Thread(target=serve_client, args=(conn,)).start()


def client(name, port):
    # SOCK_STREAM = TCP (for UDP it is SOCK_DGRAM)
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.connect((HOST, port))
        s.sendall(name.encode())
        print(f"Client sent '{name}', server replied '{s.recv(1024).decode()}'")


with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server_sock:
    server_sock.bind((HOST, 0))                     # 0 = any free port
    server_sock.listen()
    port = server_sock.getsockname()[1]
    print("Server is listening")

    t = threading.Thread(target=server, args=(server_sock, 2))
    t.start()
    client("Amit", port)
    client("Priya", port)
    t.join()                                        # wait for the server thread
print("Server closed")

"""
OUTPUT
------
Server is listening
Client sent 'Amit', server replied 'Hello Amit'
Client sent 'Priya', server replied 'Hello Priya'
Server closed
"""
