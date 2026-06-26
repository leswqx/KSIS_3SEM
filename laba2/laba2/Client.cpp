#pragma comment(lib, "ws2_32.lib")
#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>
#include <iostream>

using namespace std;

int main() {
	setlocale(LC_ALL, "rus");

	WSADATA wsaData;
	WORD wVersionRequested = MAKEWORD(2, 2);

	if (WSAStartup(wVersionRequested, &wsaData) != 0) {
		cout << "Ошибка версии WinSOCK" << endl;
		return 1;
	}

	SOCKET client_socket = socket(AF_INET, SOCK_DGRAM, 0);

	if (client_socket == INVALID_SOCKET) {
		cout << "Ошибка создании сокета" << WSAGetLastError() << endl;
		WSACleanup();
		return 1;
	}

	// Адрес сервера (куда отправляем)
	sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(1280);
	server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

	char request[100];
	cout << "Введите строку символов: ";
	cin.getline(request, 100, '\n');

	// Отправляем данные на сервер
	int bytes_sent = sendto(client_socket, request, strlen(request) + 1, 0, (sockaddr*)&server_addr, sizeof(server_addr));
	if (bytes_sent == SOCKET_ERROR) {
		cout << "Ошибка отправки: " << WSAGetLastError() << endl;
	}
	else {
		cout << "Отправлено " << bytes_sent << " байт" << endl;
	}

	char result[1024];
	int len = sizeof(server_addr);

	int bytes_received = recvfrom(client_socket, result, sizeof(result), 0, (sockaddr*)&server_addr, &len);
	result[bytes_received] = '\0';
	cout << result << endl;


	closesocket(client_socket);
	WSACleanup();
	return 0;
}