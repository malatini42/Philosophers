# Philosophers audit

## Compilation et arguments

- Le programme utilise `printf` et se compile sans l'ancienne archive binaire macOS.
- Le testeur en C vérifie 28 cas du parseur, dont les signes isolés, les caractères invalides et les entrées valides signées.
- La CI manuelle est configurée pour compiler le projet sous macOS, Linux et Windows via WSL.

## Pourquoi la simulation s'arrêtait trop tard

Avant, la boucle de contrôle vérifiait uniquement l'heure du dernier repas. Si tous les philosophes avaient atteint le quota, leurs threads s'arrêtaient mais la boucle continuait à les surveiller. Elle finissait par constater un dépassement du délai, puis le masquait lorsqu'un quota était fourni.

```c
if (m->option_specified == false)
    printf("%lums %d %s\n", get_time(m), p->id + 1, "is dead");
```

Maintenant, chaque repas est compté après sa durée complète. La boucle vérifie le délai uniquement pour les philosophes encore en jeu et termine dès que le dernier atteint son quota. Si l'un d'eux meurt avant, le programme annonce le décès même avec un quota.

### Pourquoi vérifier toute la table avant une action ?

Au temps 100 ms, le premier philosophe a commencé à manger à 80 ms et le
second attend depuis 0 ms. Le délai de survie est de 100 ms. Le premier
pouvait encore écrire un message avant le prochain réveil du surveillant.

```diff
- ready = is_alive_locked(philo, now);
+ ready = check_table_locked(mem, now);
```

Le [contrôle commun](srcs/monitor.c) cherche le repas le plus ancien parmi
les participants actifs. Tous ont le même délai de survie. Si ce repas
est encore assez récent, tous les autres le sont aussi. Sinon, le décès
devient la dernière ligne. Le test C reproduit exactement 99, 100 puis
101 ms sans dépendre de la vitesse de la machine.

Le même mutex protège les compteurs, les heures des repas, le signal d'arrêt et les messages. Il est pris brièvement pour lire ou modifier l'état. Pendant une pause ou un repas, le thread dort sans ce mutex. Le contrôle peut ainsi signaler un décès sans attendre la fin du repas. Le message de décès est émis au moment où l'état passe à « arrêté », ce qui bloque les messages suivants.

## Pourquoi les fourchettes sont prises dans un ordre commun

Une prise circulaire permettait à chaque philosophe de garder une fourchette en attendant celle du voisin. Chaque thread prend désormais en premier la fourchette dont l'indice est le plus petit. Les attentes vont toutes dans le même sens et ne peuvent plus former de cycle.

Le temps de la simulation démarre après le lancement des threads. Si un thread ne peut pas être créé, seuls ceux qui ont démarré sont joints avant de libérer les mutex initialisés.

## Horloge et affichage

```diff
- gettimeofday(&time, NULL);
+ clock_gettime(CLOCK_MONOTONIC, &time);
```

Cette horloge mesure des intervalles indépendamment des corrections de
l’heure civile. Le programme utilise aussi `setvbuf` pour transmettre chaque
ligne sans attendre la fermeture de la sortie redirigée. Ce sont des choix
de la révision portable. Vérifie la liste de fonctions autorisées de ta
promotion avant de réutiliser ces appels dans un rendu 42.

## Limites du parseur

En C, la valeur minimale de `long` peut avoir une unité de plus en valeur
absolue que son maximum. La précédente conversion de `-LONG_MAX` renvoyait
`LONG_MIN` et le véritable minimum était rejeté. Le parseur accumule les
chiffres en négatif et vérifie le seuil avant chaque multiplication.
La simulation accepte uniquement les arguments strictement positifs.

## Tests de régression

Lance `make -C philo test` avec Python 3 et un compilateur C.

- [Parseur](tests/test_philo.c) · 28 conversions, dont les bornes du type de la machine.
- [État de la table](tests/test_state.c) · ordre des fourchettes, fin du quota et décès à l’échéance.
- [Pannes simulées](tests/test_fault_main.c) · sur une table de cinq, le test fait échouer chacun des six mutex puis chacun des cinq lancements de thread. Il vérifie que les compteurs reviennent à zéro. Seules les copies compilées pour le test utilisent ces substitutions.
- [Parcours Python](tests/test_simulation.py) · 13 tests, dont 39 appels invalides, une table de 200 participants, le décès pendant le sommeil et le contrôle que deux voisins ne mangent pas simultanément.

Les tests vérifient des ordonnancements particuliers. L’ordre des verrous
empêche les attentes circulaires, mais ne garantit pas que le système
donnera à chaque thread le même temps processeur.
