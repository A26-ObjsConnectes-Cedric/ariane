# Ariane - Base V1 CPP

Première itération du projet Ariane avec des interfaces.

## Objectifs

- Présenter une architecture orientée objet propre;
- Séparer les déclarations et les implémentations;
- Introduire les interfaces;
- Utiliser le polymorphisme;
- Utiliser des entrées simulées;
- Utiliser une sortie série;
- Garder une boucle non bloquante.

## Contenu

Cette version contient :

- `SensorData`
- `IInputSource`
- `IOutputTarget`
- `MockInput`
- `SerialOutput`
- `Application`

## Compilation

```bash
pio run
```

## Moniteur série

```bash
pio device monitor
```

## REVUE DE CODE ET DE SÉCURITÉ

# 1. MessageDisplayService : n'importe quel client MQTT authentifié peut changer l'affichage ; aucune limite de fréquence
   (donnée insuffisamment validée / sécurité). Correction : limiter la fréquence des mises à jour.

# 2.Node-RED POST /message et /buzzer : sans authentification et avec CORS ouvert : n'importe qui peut commander l'ESP32
   (sécurité). Correction : jeton, httpNodeAuth ou accès réseau restreint.

# 3. MessageDisplayService::toDisplayText() : longue chaîne if/else pour les accents, caractères hors latin remplacés par « ? »
   (lisibilité / duplication). Correction : table de correspondance.