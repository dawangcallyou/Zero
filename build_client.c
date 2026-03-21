/*
 * build_client.c - Get IP and port from user, build client.c via CMake
 * Build: gcc -o build_client.exe build_client.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD 2048
#define MAX_IP  64
#define BUILD_DIR "build"

/* Parse IP x.x.x.x, return 0 on success, -1 on fail */
static int parse_ip(const char* ip, int* a1, int* a2, int* a3, int* a4)
{
    unsigned int v1, v2, v3, v4;
    if (sscanf(ip, "%u.%u.%u.%u", &v1, &v2, &v3, &v4) != 4)
        return -1;
    if (v1 > 255 || v2 > 255 || v3 > 255 || v4 > 255)
        return -1;
    *a1 = (int)v1;
    *a2 = (int)v2;
    *a3 = (int)v3;
    *a4 = (int)v4;
    return 0;
}

int main(void)
{
    char ip[MAX_IP];
    char ip_saved[MAX_IP];
    int  port1, port2;
    int  a1, a2, a3, a4;
    char cmd[MAX_CMD];


    printf("IP (e.g. 192.168.10.230): ");
    if (fgets(ip, sizeof(ip), stdin) == NULL) {
        printf("Input error\n");
        return 1;
    }
    ip[strcspn(ip, "\r\n")] = '\0';
    strncpy(ip_saved, ip, sizeof(ip_saved) - 1);
    ip_saved[sizeof(ip_saved) - 1] = '\0';

    if (parse_ip(ip, &a1, &a2, &a3, &a4) != 0) {
        printf("Error: invalid IP, use x.x.x.x\n");
        return 1;
    }

    printf("Port (e.g. 44565): ");
    if (scanf("%d", &port1) != 1 || port1 <= 0 || port1 > 65535) {
        printf("Error: invalid port (1-65535)\n");
        return 1;
    }

    while (getchar() != '\n');

    printf("Port two (Enter = same): ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\r\n")] = '\0';
    if (ip[0] == '\0') {
        port2 = port1;
    } else if (sscanf(ip, "%d", &port2) != 1 || port2 <= 0 || port2 > 65535) {
        port2 = port1;
    }

    printf("\nConfig: IP=%s, port1=%d, port2=%d\n", ip_saved, port1, port2);

    /* cmake configure */
    snprintf(cmd, sizeof(cmd),
        "cmake -B " BUILD_DIR
        " -DCLIENT_ADDR1=%d -DCLIENT_ADDR2=%d -DCLIENT_ADDR3=%d -DCLIENT_ADDR4=%d "
        "-DCLIENT_PORT=%d -DCLIENT_PORT_TWO=%d",
        a1, a2, a3, a4, port1, port2);
    printf("Run: %s\n", cmd);
    if (system(cmd) != 0) {
        printf("CMake configure failed\n");
        return 1;
    }

    /* cmake build */
    snprintf(cmd, sizeof(cmd), "cmake --build " BUILD_DIR);
    printf("Run: %s\n", cmd);
    if (system(cmd) != 0) {
        printf("Build failed\n");
        return 1;
    }

    printf("\nDone: " BUILD_DIR "/client.exe\n");
    return 0;
}
