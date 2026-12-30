#include <stdio.h>
#include <stdlib.h>

#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 5000

int main(void) {
    
    printf("[SERVEUR] Démarrage \n");

    int ecoute = socket(AF_INET, SOCK_STREAM, 0);
    if (ecoute == -1)  {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in adresse;
    memset(&adresse, 0, sizeof adresse);
    adresse.sin_family = AF_INET;
    adresse.sin_port = htons(PORT);
    adresse.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(ecoute, (struct sockaddr *)&adresse, sizeof adresse) == -1) {
        perror("bind");
        close(ecoute);
        return EXIT_FAILURE;
    }

    if (listen(ecoute, 10) == -1) {
        perror("listen");
        close(ecoute);
        return EXIT_FAILURE;
    }

    printf("[SERVEUR] En écoute sur 127.0.0.1:%d\n", PORT);
    printf("[SERVEUR] Appuyez sur Entrée pour arrêter\n");

    /* Provisoire : sera remplacé par une boucle accept(). */
    getchar();

    close(ecoute);
    return EXIT_SUCCESS;
}
