#pragma comment(lib, "ws2_32.lib")
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "rus");

    WSADATA wsaData;
    WORD wVersionRequested = MAKEWORD(2, 2); 
    if (WSAStartup(wVersionRequested, &wsaData) != 0) {
        cout << "Ошибка версии WinSOCK" << endl;
        return 1;
    }

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == 0) {
        cout << "Ошибка создания сокета: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1280);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Ошибка привязки: " << WSAGetLastError() << endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    if (listen(server_socket, 5) == SOCKET_ERROR) {

        cout << "Ошибка прослушивания: " << WSAGetLastError() << endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    cout << "Сервер запущен. Ожидание подключения..." << endl;

    sockaddr_in client_addr;
    int client_addr_size = sizeof(client_addr);
    SOCKET client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_addr_size);
    if (client_socket == INVALID_SOCKET) {
        cout << "Ошибка accept: " << WSAGetLastError() << endl;
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    cout << "Клиент подключен!" << endl;

    char buf[1024];
    int bytes_received = recv(client_socket, buf, sizeof(buf), 0);
    if (bytes_received > 0) {
        buf[bytes_received] = '\0';
        cout << "Полученные данные: " << buf << endl;

        int number1, number2;
        char symbol;

        if (sscanf_s(buf, "%d %c %d", &number1, &symbol, 1, &number2) == 3) {
            cout << "Разобрано: " << number1 << " " << symbol << " " << number2 << endl;

            int result;
            switch (symbol) {
            case '+':
                result = number1 + number2;
                break;
            case '-':
                result = number1 - number2;
                break;
            case '*':
                result = number1 * number2;
                break;
            case '/':
                if (number2 != 0) {
                    result = number1 / number2;
                }
                else {
                    result = 0;
                }
                break;
            default:
                result = 0;
            }

            cout << "Результат вычислений: " << result << endl;

            char respons[100];
            sprintf_s(respons, "%d", result);

            int bytes_sent = send(client_socket, respons, strlen(respons) + 1, 0);
            if (bytes_sent == SOCKET_ERROR) {
                cout << "Ошибка отправки: " << WSAGetLastError() << endl;
            }
            else {
                cout << "Отправлено " << bytes_sent << " байт" << endl;
            }

            cout << "Отправлено клиенту: " << respons << endl;

        }
        else {
            cout << "Ошибка разбора данных!" << endl;
            char error[] = "Ошибка: неверный формат";
            send(client_socket, error, strlen(error) + 1, 0);
        }
    }
    else {
        cout << "Ошибка приема данных" << endl;
    }

    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    return 0;
}