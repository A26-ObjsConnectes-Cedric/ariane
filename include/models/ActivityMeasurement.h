#pragma once

// Résultat d'une période de mesure d'activité.
struct ActivityMeasurement
{
    int count;                // nombre d'appuis pendant la période
    unsigned long windowMs;   // durée de la période (ms)
    double ratePerSec;        // moyenne d'appuis par seconde
    unsigned long uptimeMs;   // temps depuis le démarrage à la fin de la période (ms)
};
