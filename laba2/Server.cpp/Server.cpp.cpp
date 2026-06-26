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
    WSAStartup(wVersionRequested, &wsaData);

    SOCKET server_socket = socket(AF_INET, SOCK_DGRAM, 0);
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

    cout << "Сервер запущен. Ожидание данных..." << endl;

    int addr_size = sizeof(server_addr);
    char buf[200];
    int bytes_received = recvfrom(server_socket, buf, sizeof(buf), 0, (sockaddr*)&server_addr, &addr_size); // Принимаем данные
    buf[bytes_received] = '\0';
    int length = strlen(buf); //Длина строки
    cout << "Получена строка: " << buf << endl;
    cout << "Длина строки: " << length << endl;
    if (length % 3 == 0)
    {
        cout << "Длина кратна 3 - удаляем цифры, делящиеся на 3" << endl;

        char result[200] = { 0 };
        int result_index = 0;

        for (int i = 0; i < length; i++)
        {
            if (buf[i] >= '0' && buf[i] <= '9')
            {
                int digital = buf[i] - '0';

                if (digital % 3 == 0)
                {
                    cout << "Удаляем цифру: " << digital << " ";
                    continue;
                }
            }

            result[result_index++] = buf[i];
        }
        result[result_index] = '\0';  // Завершаем строку
        strcpy_s(buf, result);  // Копируем результат обратно в buf
        cout << "Результат после удаления: " << buf << endl;
    }
    else
    {
        cout << "Длина не кратна 3 - строка без изменений" << endl;
    }

    sendto(server_socket, buf, strlen(buf), 0, (sockaddr*)&server_addr, addr_size); // Отправляем данные

    closesocket(server_socket);
    WSACleanup();
    return 0;
}