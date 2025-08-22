# Philosophers

Ce projet est une introduction aux problématiques de la programmation multi-threads. Il s'agit de résoudre le problème classique des "philosophes qui dînent" en évitant les `race conditions` et les `deadlocks`.

## Le Problème

Plusieurs philosophes sont assis autour d'une table. Entre chaque paire de philosophes se trouve une fourchette. Un philosophe passe son temps à penser, manger ou dormir. Pour manger, un philosophe a besoin de prendre les deux fourchettes situées à sa gauche et à sa droite. Le défi est d'orchestrer cette situation pour qu'aucun philosophe ne meure de faim.

## Concepts Clés

*   **Multi-threading:** Création et gestion de plusieurs threads d'exécution (un par philosophe).
*   **Mutex (Verrous Mutuels):** Utilisation de mutex pour protéger les ressources partagées (les fourchettes) et éviter que plusieurs philosophes les utilisent en même temps.
*   **Synchronisation:** Coordination des threads pour éviter les interblocages (`deadlocks`).
*   **Cycle de Vie:** Chaque philosophe doit manger, dormir et penser sans perturber le cycle des autres.

## Utilisation

Le programme prend plusieurs arguments en ligne de commande :
`number_of_philosophers` `time_to_die` `time_to_eat` `time_to_sleep` `[number_of_times_each_philosopher_must_eat]`

1.  **Compiler le projet (dans le dossier `philo`) :**
    ```bash
    cd philo && make
    ```
2.  **Lancer la simulation :**
    ```bash
    ./philo 5 800 200 200
    ```
