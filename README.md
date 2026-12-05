# 🍝 Philosophers — synchroniser des threads sans interblocage

> Cinq philosophes, des fourchettes partagées et un programme qui doit gérer le temps sans laisser la table se bloquer.

![Animation du projet Philosophers](./philosophers.gif)

## 🎯 Le défi

Cette implémentation du problème classique des philosophes crée un thread par philosophe et coordonne l’accès aux fourchettes. Le programme suit les actions, les délais et éventuellement un nombre de repas à atteindre.

Le sujet rend visibles les problèmes de concurrence : accès partagés, sections critiques, ordre des verrous, famine et détection de fin.

## 🧠 Notions travaillées

- threads POSIX (`pthread`);
- mutex et accès concurrent aux ressources;
- mesure du temps et échéances;
- arrêt coordonné et affichage partagé;
- analyse des interblocages et des courses de données.

## 🛠️ Compiler et lancer

Depuis la racine du dépôt :

```sh
make -C philo
./philo/philo 5 800 200 200 5
```

Les arguments sont : nombre de philosophes, temps avant décès, temps pour manger, temps pour dormir, puis nombre optionnel de repas par philosophe. Les durées sont en millisecondes.

## 📅 Repère historique

La validation archivée est datée du **28 août 2022** et indique **100 %**. L’ancien README contenait une coquille dans la période (« 2020-20201 »); je préfère conserver la date de validation plutôt que de déduire une année de réalisation.
