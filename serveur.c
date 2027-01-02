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

    int oui = 1;
    setsockopt(ecoute, SOL_SOCKET, SO_REUSEADDR, &oui, sizeof oui);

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

    /* Provisoire : sera remplacé par une boucle accept(). */
    int client = accept(ecoute, NULL, NULL);
    if (client == -1) {
            perror("accept");
            return EXIT_FAILURE;
    }

    printf("[SERVEUR] Quelqu'un a appelé\n");
    sleep(1);

    char tampon[128];

    /*ssize_t n = recv(client, tampon, sizeof tampon - 1, 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }*/

    ssize_t n;
    while ((n = recv(client, tampon, sizeof tampon - 1, 0)) > 0) {

        tampon[n] = '\0';
        printf("[SERVEUR] Reçu (%zd octets) : %s", n, tampon);

        if (send(client, "ACK\n", sizeof "ACK\n"-1, MSG_NOSIGNAL) == -1) {
        perror("send");
        return EXIT_FAILURE;
        }
    }

    if (n == 0) {
        printf("[SERVEUR] Connexion fermée par le calculateur\n");
    }   
    else {
        perror("recv");
    }

    close(client);

    close(ecoute);
    return EXIT_SUCCESS;
}
