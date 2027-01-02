RailLab
Simulateur pédagogique d'une liaison ferroviaire, écrit en C avec les sockets TCP de Linux.

But
Un calculateur embarqué envoie la vitesse du train à un serveur. Le serveur affiche chaque message reçu et répond par un accusé de réception.

calculateur  --- VITESSE 078 --->  serveur (127.0.0.1, port 5000)
             <------ ACK --------
Le calculateur envoie cinq vitesses, de 78 à 82, à raison d'un message par seconde.

Fichiers
Fichier	Rôle
serveur.c	Attend une connexion, affiche les vitesses, répond ACK
calculateur.c	Se connecte, envoie les vitesses, attend chaque ACK
rafale.c	Envoie les cinq vitesses sans attendre, pour observer le regroupement des messages par TCP
Compilation
Sous Ubuntu, avec le paquet build-essential :

gcc -Wall -Wextra -Wpedantic -std=gnu11 -g serveur.c -o serveur
gcc -Wall -Wextra -Wpedantic -std=gnu11 -g calculateur.c -o calculateur
Lancement
Lancer le serveur en premier : il doit être en écoute avant que le calculateur se connecte.

./serveur        # terminal 1
./calculateur    # terminal 2
Pannes testées
Panne	Comportement observé
Calculateur lancé sans serveur	connect: Connection refused, code de retour 1
Serveur arrêté pendant l'échange	Le calculateur affiche « Liaison perdue avec le serveur », code de retour 1
Calculateur arrêté pendant l'échange	Le serveur détecte la fermeture de la connexion
Serveur relancé aussitôt	Il redémarre, grâce à l'option SO_REUSEADDR
Limites connues
Limites des messages. TCP transporte un flux d'octets : plusieurs messages peuvent arriver dans un seul recv, ou un message être coupé en deux. Le serveur ne les sépare pas encore.
Fin normale ou panne. Le serveur ne distingue pas un calculateur qui a terminé d'un calculateur tombé en panne.
Coupure du réseau. Un câble débranché n'est pas détecté : recv attend sans délai maximal.
Un seul client. Le serveur traite une connexion, puis s'arrête.
Le protocole est inventé pour l'apprentissage et ne représente aucun système ferroviaire réel.
