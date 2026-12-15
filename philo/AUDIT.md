# Philosophers audit

## Compilation et arguments

- Le programme utilise `printf` et se compile sans l'ancienne archive binaire macOS.
- Le testeur en C vérifie 20 cas du parseur, dont les signes isolés, les caractères invalides et les entrées valides signées.
- La CI compile le projet sous macOS, Linux et Windows via WSL.

## Pourquoi la simulation s'arrêtait trop tard

Avant, la boucle de contrôle vérifiait uniquement l'heure du dernier repas. Si tous les philosophes avaient atteint le quota, leurs threads s'arrêtaient mais la boucle continuait à les surveiller. Elle finissait par constater un dépassement du délai, puis le masquait lorsqu'un quota était fourni.

```c
if (m->option_specified == false)
    printf("%lums %d %s\n", get_time(m), p->id + 1, "is dead");
```

Maintenant, chaque repas est compté après sa durée complète. La boucle vérifie le délai uniquement pour les philosophes encore en jeu et termine dès que le dernier atteint son quota. Si l'un d'eux meurt avant, le programme annonce le décès même avec un quota.

```c
if (mem->meal_limit == 0 || philo->meals_eaten < mem->meal_limit)
{
    full = false;
    if (!is_alive_locked(philo, now))
        return ;
}
```

Le même mutex protège les compteurs, les heures des repas, le signal d'arrêt et les messages. Il est pris brièvement pour lire ou modifier l'état. Pendant une pause ou un repas, le thread dort sans ce mutex. Le contrôle peut ainsi signaler un décès sans attendre la fin du repas. Le message de décès est émis au moment où l'état passe à « arrêté », ce qui bloque les messages suivants.

## Pourquoi les fourchettes sont prises dans un ordre commun

Une prise circulaire permettait à chaque philosophe de garder une fourchette en attendant celle du voisin. Chaque thread prend désormais en premier la fourchette dont l'indice est le plus petit. Les attentes vont toutes dans le même sens et ne peuvent plus former de cycle.

Le temps de la simulation démarre après le lancement des threads. Si un thread ne peut pas être créé, seuls ceux qui ont démarré sont joints avant de libérer les mutex initialisés. La simulation utilise `gettimeofday` et `usleep`, comme la version étudiante. Un changement de l'heure système peut encore décaler les mesures.

## Tests de régression

`make -C philo test` lance aussi le testeur Python. Il vérifie l'ordre des messages, le cas d'un seul philosophe, la fin rapide quand le quota est atteint, le retrait des philosophes ayant atteint leur quota, le décès pendant un repas avec et sans quota et 31 philosophes actifs simultanément.
