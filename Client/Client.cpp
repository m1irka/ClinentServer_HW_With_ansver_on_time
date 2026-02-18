#define WIN32_LEAN_AND_MEAN
#include <iostream>
#include <windows.h>
#include <ws2tcpip.h>
#include <string>
using namespace std;

#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")

#define DEFAULT_BUFLEN 512
#define DEFAULT_PORT "27015"

int main() {
    system("title CLIENT SIDE");
    cout << "Client started!\n";

    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        cout << "WSAStartup failed: " << iResult << "\n";
        return 1;
    }

    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    addrinfo* result = NULL;
    const char* ip = "localhost";
    iResult = getaddrinfo(ip, DEFAULT_PORT, &hints, &result);
    if (iResult != 0) {
        cout << "getaddrinfo failed: " << iResult << "\n";
        WSACleanup();
        return 2;
    }

    SOCKET ConnectSocket = INVALID_SOCKET;
    for (addrinfo* ptr = result; ptr != NULL; ptr = ptr->ai_next) {
        ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
        if (ConnectSocket == INVALID_SOCKET) {
            cout << "Socket failed: " << WSAGetLastError() << "\n";
            WSACleanup();
            return 3;
        }

        iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
        if (iResult == SOCKET_ERROR) {
            closesocket(ConnectSocket);
            ConnectSocket = INVALID_SOCKET;
            continue;
        }
        break;
    }
    freeaddrinfo(result);

    if (ConnectSocket == INVALID_SOCKET) {
        cout << "Unable to connect to server.\n";
        WSACleanup();
        return 4;
    }
    cout << "Connected to server!\n";

    // 🔹 Интерактивный ввод
    string input;
    while (true) {
        cout << "Enter message (or 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit") break;

        iResult = send(ConnectSocket, input.c_str(), (int)input.size(), 0);
        if (iResult == SOCKET_ERROR) {
            cout << "Send failed: " << WSAGetLastError() << "\n";
            break;
        }

        char answer[DEFAULT_BUFLEN];
        iResult = recv(ConnectSocket, answer, DEFAULT_BUFLEN, 0);
        if (iResult > 0) {
            answer[iResult] = '\0';
            cout << "Server replied: " << answer << "\n";
        }
        else if (iResult == 0) {
            cout << "Connection closed by server.\n";
            break;
        }
        else {
            cout << "Receive failed: " << WSAGetLastError() << "\n";
            break;
        }
    }

    shutdown(ConnectSocket, SD_SEND);
    closesocket(ConnectSocket);
    WSACleanup();
    cout << "Client shutting down.\n";
    return 0;
}
