#include <winsock2.h>
#include <ws2tcpip.h>

#include <iostream>

int main()
{
  WSADATA wsaData;
  WSAStartup(MAKEWORD(2, 2), &wsaData);
  SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

  sockaddr_in serverAddr {};
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_port = htons(8080);
  serverAddr.sin_addr.s_addr = INADDR_ANY;

  bind(listenSocket, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
  listen(listenSocket, SOMAXCONN);
  std::cout << "Waiting for client...\n";
  SOCKET clientSocket = accept(listenSocket, nullptr, nullptr);
  std::cout << "Client connected!\n";

  char buffer[1024];
  int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
  if (bytesReceived > 0)
  {
    buffer[bytesReceived] = '\0';
    std::cout << "Received:\n";
    std::cout << buffer << std::endl;
  }
  const char* response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 13\r\n"
    "\r\n"
    "Hello, world!";
  send(clientSocket, response, strlen(response), 0);
  closesocket(clientSocket);
  closesocket(listenSocket);
  WSACleanup();
}