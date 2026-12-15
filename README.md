# philosophers 📚

- Actual Status : validated.
- Result : 100% (28/08/2022)

[Watch](https://youtu.be/-R8DrqAnOEk)

<img src="https://github.com/42cursus/Philosophers/blob/master/philosophers.gif" width="80%">

If you get inspiration from this repository, make sure you add better handling for wrong arguments.

This repository is a basic implementation of the dining philosophers problem. It is a classic synchronization problem that is used to illustrate the challenges of avoiding deadlock and coordinating resources shared by multiple threads.

## Windows

Use [WSL 2 with Ubuntu 24.04](WINDOWS.md) to build and run this POSIX project on Windows.

## Lancer la simulation et les tests

```sh
make -C philo
./philo/philo 5 800 150 150 3
make -C philo test
```

Les arguments indiquent le nombre de philosophes, le délai avant de mourir, la durée d'un repas et la durée de sommeil, en millisecondes pour les trois durées. Le dernier argument est facultatif et fixe le nombre de repas par philosophe. Les tests utilisent un compilateur C et Python 3. Le [rapport d'audit](philo/AUDIT.md) explique la synchronisation avec des extraits avant et après.
