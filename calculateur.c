#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 5000

int main(void) {

    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in adresse;
    memset(&adresse, 0, sizeof adresse);
    adresse.sin_family = AF_INET;
    adresse.sin_port = htons(PORT);
    adresse.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(s, (struct sockaddr *)&adresse, sizeof adresse) == -1) {

        perror("connect");
        return EXIT_FAILURE;
    }


    printf("[CALCULATEUR] Connecté\n");

    for (int vitesse = 78; vitesse <= 82; vitesse++){

        char message[32];
        int longueur = snprintf(message, sizeof message, "VITESSE %03d\n", vitesse);

        if (send(s, message, longueur, MSG_NOSIGNAL) == -1) {
            perror("send");
            return EXIT_FAILURE;
        }

        char reponse[32];

        ssize_t n = recv(s, reponse, sizeof reponse - 1, 0);
        if (n == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }

        if (n == 0) {
            fprintf(stderr, "[CALCULATEUR] Liaison perdue avec le serveur\n");
            close(s);
            return EXIT_FAILURE;
        }

        reponse[n] = '\0';
        printf("[CALCULATEUR] Reçu (%zd octets) : %s", n, reponse);

        sleep(1);

    }
    close(s);
    return EXIT_SUCCESS;
}