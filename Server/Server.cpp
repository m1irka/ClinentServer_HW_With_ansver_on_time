#define WIN32_LEAN_AND_MEAN
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <ws2tcpip.h>
#include <ctime>
using namespace std;

#pragma comment (lib, "Ws2_32.lib")

#define DEFAULT_BUFLEN 512
#define DEFAULT_PORT "27015"

int main() {
    system("title SERVER SIDE");
    cout << "Server started!\n";

    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        cout << "WSAStartup failed: " << iResult << "\n";
        return 1;
    }

    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    addrinfo* result = NULL;
    iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);
    if (iResult != 0) {
        cout << "getaddrinfo failed: " << iResult << "\n";
        WSACleanup();
        return 2;
    }

    SOCKET ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ListenSocket == INVALID_SOCKET) {
        cout << "Socket creation failed: " << WSAGetLastError() << "\n";
        freeaddrinfo(result);
        WSACleanup();
        return 3;
    }

    iResult = bind(ListenSocket, result->ai_addr, (int)result->ai_addrlen);
    freeaddrinfo(result);
    if (iResult == SOCKET_ERROR) {
        cout << "Bind failed: " << WSAGetLastError() << "\n";
        closesocket(ListenSocket);
        WSACleanup();
        return 4;
    }

    iResult = listen(ListenSocket, SOMAXCONN);
    if (iResult == SOCKET_ERROR) {
        cout << "Listen failed: " << WSAGetLastError() << "\n";
        closesocket(ListenSocket);
        WSACleanup();
        return 5;
    }
    cout << "Server is listening...\n";

    SOCKET ClientSocket = accept(ListenSocket, NULL, NULL);
    if (ClientSocket == INVALID_SOCKET) {
        cout << "Accept failed: " << WSAGetLastError() << "\n";
        closesocket(ListenSocket);
        WSACleanup();
        return 6;
    }
    cout << "Client connected!\n";

    closesocket(ListenSocket);

    // main loop
    do {
        char message[DEFAULT_BUFLEN] = { 0 };
        iResult = recv(ClientSocket, message, DEFAULT_BUFLEN, 0);
        if (iResult > 0) {
            message[iResult] = '\0';
            cout << "Client sent: " << message << "\n";

            const char* reply;
            static char buffer[64];

            if (strcmp(message, "How are you?") == 0) {
                reply = "GOOD :D";
            }
            else if (strcmp(message, "What time is now?") == 0) {
                time_t now = time(0);
                tm localtm;
                localtime_s(&localtm, &now); 

                char buffer[64];
                strftime(buffer, sizeof(buffer), "%H:%M", &localtm);
                reply = buffer;

            }
            else {
                reply = "i don't understend";
            }

            cout << "Server replying: " << reply << "\n";
            int iSendResult = send(ClientSocket, reply, (int)strlen(reply), 0);
            if (iSendResult == SOCKET_ERROR) {
                cout << "Send failed: " << WSAGetLastError() << "\n";
                break;
            }
        }
        else if (iResult == 0) {
            cout << "Connection closing...\n";
        }
        else {
            cout << "Receive failed: " << WSAGetLastError() << "\n";
            break;
        }
    } while (iResult > 0);

    shutdown(ClientSocket, SD_SEND);
    closesocket(ClientSocket);
    WSACleanup();
    cout << "Server shutting down.\n";
    return 0;
}
