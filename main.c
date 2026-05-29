#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOLS 100
#define MAX_RESERVATIONS 200

typedef struct {
    int numero_vol;
    char ville_depart[50];
    char ville_arrivee[50];
    char date_depart[11];
    char heure_depart[6];
    int duree_vol;
    int nb_places_total;
    int nb_places_disponibles;
    int statut;
} Vol;

typedef struct {
    int numero_reservation;
    int numero_vol;
    char cin_passager[20];
    char nom_passager[50];
    char prenom_passager[50];
    int numero_place;
    int statut;
} Reservation;

Vol vols[MAX_VOLS];
Reservation reservations[MAX_RESERVATIONS];
int nb_vols = 0, nb_reservations = 0;

void afficher_liste_vols() {
    printf("\nListe des vols disponibles :\n");
    for (int i = 0; i < nb_vols; i++) {
        printf("Vol N° %d : %s -> %s, Depart: %s a %s, Duree: %d min, Places restantes: %d, Statut: %s\n",
               vols[i].numero_vol,vols[i].ville_depart,vols[i].ville_arrivee,vols[i].date_depart,vols[i].heure_depart,vols[i].duree_vol,vols[i].nb_places_disponibles,vols[i].statut == 1 ? "Actif" : "Annule");
    }
}
void ajouter_vol() {
    if (nb_vols < MAX_VOLS) {
        Vol vol;
        printf("Ajouter un nouveau vol:\n");
        printf("Numero du vol : ");
        scanf("%d", &vol.numero_vol);
        printf("Ville de depart : ");
        scanf("%s", vol.ville_depart);
        printf("Ville d arrivee : ");
        scanf("%s", vol.ville_arrivee);
        printf("Date de depart (jj/mm/aaaa) : ");
        scanf("%s", vol.date_depart);
        printf("Heure de depart (hh:mm) : ");
        scanf("%s", vol.heure_depart);
        printf("Duree du vol (en minutes) : ");
        scanf("%d", &vol.duree_vol);
        printf("Nombre total de places disponibles : ");
        scanf("%d", &vol.nb_places_total);

        vol.nb_places_disponibles = vol.nb_places_total;
        vol.statut = 1;
        vols[nb_vols++] = vol;
        printf("Vol ajoute avec succes !\n");
    } else {
        printf("Le nombre maximum de vols est atteint.\n");
    }
}

void modifier_vol() {
    int numero_vol;
    printf("Entrez le numero du vol a modifier : ");
    scanf("%d", &numero_vol);

    for (int i = 0; i < nb_vols; i++) {
        if (vols[i].numero_vol == numero_vol) {
            printf("Modifier le vol N° %d\n", vols[i].numero_vol);
            printf("Ville de depart (%s) : ", vols[i].ville_depart);
            scanf("%s", vols[i].ville_depart);
            printf("Ville d arrivee (%s) : ", vols[i].ville_arrivee);
            scanf("%s", vols[i].ville_arrivee);
            printf("Date de depart (%s) : ", vols[i].date_depart);
            scanf("%s", vols[i].date_depart);
            printf("Heure de depart (%s) : ", vols[i].heure_depart);
            scanf("%s", vols[i].heure_depart);
            printf("Duree du vol (%d min) : ", vols[i].duree_vol);
            scanf("%d", &vols[i].duree_vol);
            printf("Nombre total de places (%d) : ", vols[i].nb_places_total);
            scanf("%d", &vols[i].nb_places_total);

            if (vols[i].nb_places_total < vols[i].nb_places_disponibles) {
                printf("Erreur : Le nombre de places disponibles ne peut pas exceder le nombre total de places.\n");
                return;
            }

            vols[i].nb_places_disponibles = vols[i].nb_places_total;
            printf("Vol modifie avec succes !\n");
            return;
        }
    }
    printf("Vol non trouve.\n");
}

void supprimer_vol() {
    int numero_vol;
    printf("Entrez le numero du vol a supprimer : ");
    scanf("%d", &numero_vol);

    for (int i = 0; i < nb_vols; i++) {
        if (vols[i].numero_vol == numero_vol) {
            if (vols[i].nb_places_total - vols[i].nb_places_disponibles > 0) {
                char confirmation;
                printf("Des reservations existent pour ce vol. Voulez-vous vraiment supprimer ce vol ? (o/n) : ");
                scanf(" %c", &confirmation);
                if (confirmation == 'n' || confirmation == 'N') {
                    return;
                }
            }
            for (int j = i; j < nb_vols - 1; j++) {
                vols[j] = vols[j + 1];
            }
            nb_vols--;
            printf("Vol supprimer avec succes.\n");
            return;
        }
    }
    printf("Vol non trouve.\n");
}

void rechercher_vol() {
    int choix;
    printf("Rechercher un vol par :\n");
    printf("1. Numero de vol\n");
    printf("2. Destination\n");
    printf("Veuillez choisir une option (1-2) : ");
    scanf("%d", &choix);

    if (choix == 1) {
        int numero_vol;
        printf("Entrez le numero du vol a rechercher : ");
        scanf("%d", &numero_vol);

        for (int i = 0; i < nb_vols; i++) {
            if (vols[i].numero_vol == numero_vol) {
                printf("Vol trouve :\n");
                printf("Vol N° %d : %s -> %s, Depart: %s à %s, Duree: %d min, Places restantes: %d, Statut: %s\n",
                       vols[i].numero_vol,
                       vols[i].ville_depart,
                       vols[i].ville_arrivee,
                       vols[i].date_depart,
                       vols[i].heure_depart,
                       vols[i].duree_vol,
                       vols[i].nb_places_disponibles,
                       vols[i].statut == 1 ? "Actif" : "Annule");
                return;
            }
        }
        printf("Vol non trouve.\n");
    } else if (choix == 2) {
        char ville[50];
        printf("Entrez la ville de destination : ");
        scanf("%s", ville);

        int found = 0;
        for (int i = 0; i < nb_vols; i++) {
            if (strcmp(vols[i].ville_arrivee, ville) == 0) {
                printf("Vol trouve :\n");
                printf("Vol N° %d : %s -> %s, Depart: %s à %s, Duree: %d min, Places restantes: %d, Statut: %s\n",
                       vols[i].numero_vol,
                       vols[i].ville_depart,
                       vols[i].ville_arrivee,
                       vols[i].date_depart,
                       vols[i].heure_depart,
                       vols[i].duree_vol,
                       vols[i].nb_places_disponibles,
                       vols[i].statut == 1 ? "Actif" : "Annule");
                found = 1;
            }
        }
        if (!found) {
            printf("Aucun vol trouve vers %s.\n", ville);
        }
    }
}

void reserver_billet() {
    int numero_vol;
    printf("Entrez le numero du vol pour reserver un billet : ");
    scanf("%d", &numero_vol);

    for (int i = 0; i < nb_vols; i++) {
        if (vols[i].numero_vol == numero_vol) {
            if (vols[i].nb_places_disponibles > 0) {
                Reservation reservation;
                reservation.numero_vol = numero_vol;
                printf("CIN du passager : ");
                scanf("%s", reservation.cin_passager);
                printf("Nom du passager : ");
                scanf("%s", reservation.nom_passager);
                printf("Prenom du passager : ");
                scanf("%s", reservation.prenom_passager);
                reservation.numero_reservation = nb_reservations + 1;
                reservation.statut = 1;
                reservation.numero_place = vols[i].nb_places_total - vols[i].nb_places_disponibles + 1;

                reservations[nb_reservations++] = reservation;
                vols[i].nb_places_disponibles--;
                printf("Reservation effectuee avec succes. Numero de reservation : %d\n", reservation.numero_reservation);
                return;
            } else {
                printf("Desole, il n'y a plus de places disponibles pour ce vol.\n");
                return;
            }
        }
    }
    printf("Vol non trouve.\n");
}
void afficher_reservations_passager() {
    char cin[20];
    printf("Entrez le CIN du passager : ");
    scanf("%s", cin);

    int found = 0;
    printf("Reservations pour le passager %s :\n", cin);
    for (int i = 0; i < nb_reservations; i++) {
        if (strcmp(reservations[i].cin_passager, cin) == 0) {
            printf("Reservation N° %d pour le vol N° %d. Nom: %s %s, Place: %d\n",
                   reservations[i].numero_reservation,
                   reservations[i].numero_vol,
                   reservations[i].nom_passager,
                   reservations[i].prenom_passager,
                   reservations[i].numero_place);
            found = 1;
        }
    }
    if (!found) {
        printf("Aucune reservation trouvee pour ce passager.\n");
    }
}
void annuler_reservation() {
    int numero_reservation;
    printf("Entrez le numero de reservation a annuler : ");
    scanf("%d", &numero_reservation);

    for (int i = 0; i < nb_reservations; i++) {
        if (reservations[i].numero_reservation == numero_reservation) {
            reservations[i].statut = 0;
            for (int j = 0; j < nb_vols; j++) {
                if (vols[j].numero_vol == reservations[i].numero_vol) {
                    vols[j].nb_places_disponibles++;
                }
            }
            printf("Reservation annulee avec succes.\n");
            return;
        }
    }
    printf("Reservation non trouvee.\n");
}

void afficher_statistiques() {
    int vol_actif = 0, vol_annule = 0, total_reservations = 0, reservations_annulees = 0;
    int places_restantes = 0, places_totales = 0;

    for (int i = 0; i < nb_vols; i++) {
        if (vols[i].statut == 1) vol_actif++;
        else vol_annule++;
        places_totales += vols[i].nb_places_total;
        places_restantes += vols[i].nb_places_disponibles;
    }

    for (int i = 0; i < nb_reservations; i++) {
        if (reservations[i].statut == 0) reservations_annulees++;
        total_reservations++;
    }

    printf("\nStatistiques generales :\n");
    printf("Nombre de vols actifs : %d\n", vol_actif);
    printf("Nombre de vols annules : %d\n", vol_annule);
    printf("Nombre total de reservations : %d\n", total_reservations);
    printf("Reservations annulees : %d\n", reservations_annulees);
    printf("Places totales disponibles : %d\n", places_totales);
    printf("Places restantes : %d\n", places_restantes);
}
int main() {
    int choix;
    do {
        printf("\n---------------- Menu ----------------\n");
        printf("1. Afficher la liste des vols disponibles\n");
        printf("2. Ajouter un nouveau vol\n");
        printf("3. Modifier les informations d'un vol\n");
        printf("4. Supprimer un vol\n");
        printf("5. Rechercher un vol par destination ou numero\n");
        printf("6. Reserver un billet pour un passager\n");
        printf("7. Afficher les reservations d'un passager\n");
        printf("8. Annuler une reservation\n");
        printf("9. Statistiques (nombre de vols, places restantes, etc.)\n");
        printf("10. Quitter\n");
        printf("Veuillez choisir une option (1-10) : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                afficher_liste_vols();
                break;
            case 2:
                ajouter_vol();
                break;
            case 3:
                modifier_vol();
                break;
            case 4:
                supprimer_vol();
                break;
            case 5:
                rechercher_vol();
                break;
            case 6:
                reserver_billet();
                break;
            case 7:
                afficher_reservations_passager();
                break;
            case 8:
                annuler_reservation();
                break;
            case 9:
                afficher_statistiques();
                break;
            case 10:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide, essayez encore.\n");
        }
    } while (choix != 10);

    return 0;
}
