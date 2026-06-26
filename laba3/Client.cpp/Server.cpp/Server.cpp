#pragma comment(lib, "ws2_32.lib")
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int main() {
    setlocale(LC_ALL, "rus");

    HANDLE CreateThread (
        LPSECURITY_ATTRIBUTES lpThreadAttributes, // указатель на атрибуты безопасности
        DWORD dwStackSize, // размер стека начального потока 
        LPVOID lpParameter, // аргумент для нового потока
        DWORD dwCreationFlags, // создание флагов
        LPDWORD lpThreadId // указатель на ID поток для его получения
    );


    
    return 0;
}