# 🍝 Philosophers · Une table, cinq threads et cinq fourchettes

**42 · C et POSIX Threads · Validé à 100 % le 28 août 2022**

À table, chaque philosophe a besoin de deux fourchettes pour manger. Si tout
le monde prend sa fourchette de gauche en même temps, plus personne ne peut
prendre celle de droite. Le programme continue de tourner, mais aucun repas
ne commence. C’est un **interblocage**.

![Animation du projet Philosophers](./philosophers.gif)

[Vidéo du projet](https://youtu.be/-R8DrqAnOEk) · [Correctifs expliqués](philo/correctif.md) · [Windows via WSL 2](WINDOWS.md)

## Essayer la simulation

Avec un compilateur C et Make, depuis la racine du dépôt sous macOS ou Linux,
lance cette commande.

```sh
make -C philo
./philo/philo 5 800 150 150 3
```

| Argument | Valeur | Effet |
| --- | ---: | --- |
| Philosophes | 5 | Cinq threads partagent cinq fourchettes. |
| Délai de survie | 800 ms | Le délai repart au début de chaque repas. |
| Repas | 150 ms | Le philosophe garde les deux fourchettes. |
| Sommeil | 150 ms | Il libère les fourchettes et dort. |
| Quota facultatif | 3 | Chacun termine trois repas avant de se retirer. |

Sans quota, la simulation continue jusqu’au premier décès ou à une interruption
avec Ctrl+C. La limite du programme est de 200 philosophes.

## Deux expériences à comparer

```sh
./philo/philo 1 200 60 60
./philo/philo 2 800 60 60 3
```

Le premier philosophe ne peut prendre qu’une seule fourchette. Dans le
deuxième essai, les deux voisins doivent alterner. Regarde les lignes
`is eating` pour voir qui a obtenu les deux ressources.

Chaque fourchette est protégée par un **mutex**, un verrou qui n’autorise
qu’un seul propriétaire. Le [rapport illustré par le code](philo/correctif.md)
explique l’ordre de prise des verrous, le chronométrage et la fin des threads.

## 🧪 Vérifier le projet

```sh
make -C philo test
make -C philo fclean
```

Le testeur en C vérifie les conversions, les échéances et les échecs de
démarrage. Python 3 lance les simulations et contrôle leurs sorties, y compris
à 200 participants. Les workflows GitHub Actions sont à déclenchement manuel.
