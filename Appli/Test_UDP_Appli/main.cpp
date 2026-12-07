#include <QCoreApplication>
#include <stdio.h>
#include <conio.h>
#include "radar_client.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int n,i,r;
    float cm;
    int angles[100];            // 100 = nombre max de mesures d'un SCAN
    float distances[100];


    if (radar_init("127.0.0.1", 5000) < 0) {
        printf("Erreur : initialisation du reseau impossible\n");
        return 1;
    }

    // 1) ANGLE
    r = radar_angle(45);
    printf("ANGLE 45 -> code %d\n", r);

    // 2) DIST
    r = radar_distance(&cm);
    if (r == 0) printf("DIST -> %.1f cm\n", cm);
    else        printf("DIST -> erreur %d\n", r);

    // 3) SCAN
    n = radar_scan(0, 180, 10, angles, distances, 100);
    if (n < 0) {
        printf("SCAN -> erreur %d\n", n);
    } else {
        printf("SCAN -> %d mesures\n", n);
        for (i = 0; i < n; i++) {
            printf("  %3d deg : %.1f cm\n", angles[i], distances[i]);
        }
    }

    // 4) SCAN invalide, pour voir la gestion d'erreur
    n = radar_scan(0, 500, 10, angles, distances, 100);
    printf("SCAN 0 500 10 -> code %d\n", n);

    while(!getch()); // Garde la fenêtre noire ouverte

    radar_fermer();
    return 0;
}