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

	SOCKET client_socket = socket(AF_INET, SOCK_STREAM, 0);

	if (client_socket == INVALID_SOCKET) {
		cout << "Ошибка создании сокета" << WSAGetLastError() << endl;
		WSACleanup();
		return 1;
	}

	sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(1280);
	server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

	if (connect(client_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
		cout << "Ошибка подключения: " << WSAGetLastError() << endl;
		closesocket(client_socket);
		WSACleanup();
		return 1;
	}
	cout << "Подключение к серверу установлено!" << endl;

	char request[100];
	cout << "Введите число, математическую операцию, число: ";
	cin.getline(request, sizeof(request));

	int bytes_sent = send(client_socket, request, strlen(request) + 1, 0);
	if (bytes_sent == SOCKET_ERROR) {
		cout << "Ошибка отправки: " << WSAGetLastError() << endl;
	}
	else {
		cout << "Отправлено " << bytes_sent << " байт" << endl;
	}

	char result[1024];
	int bytes_received = recv(client_socket, result, sizeof(result), 0);
	if (bytes_received > 0) {
		result[bytes_received] = '\0';
		cout << "Получено: " << result << endl;
	}

	closesocket(client_socket);
	WSACleanup();
}