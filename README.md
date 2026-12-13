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
