# Feuille de route — FSH

Cette feuille de route est issue d'une première **revue statique** du dépôt. Elle ne prouve pas que les scénarios ci-dessous ont tous été exécutés ou reproduits.

## P0 — Corriger les défauts pouvant provoquer un plantage

- [ ] Dans `src/redirections.c`, supprimer l'appel à `free(old_token)` sur un token provenant du tampon découpé par `strtok()` et clarifier la propriété des allocations.
- [ ] Dans `src/command_executor.c`, ne pas accéder à `args[0]` quand aucune commande n'a été découpée (ligne vide/espaces).
- [ ] Vérifier les bornes des tableaux d'arguments, de segments de pipeline et de commandes.
- [ ] Tester les sorties d'erreur de `fork()`, `pipe()`, `dup2()` et `waitpid()`, notamment en cas d'échec partiel.

## P1 — Validation reproductible

- [ ] Ajouter des tests d'intégration pour les commandes internes, les commandes externes, `;`, `|` et les redirections.
- [ ] Ajouter les cas négatifs : commandes introuvables, entrée vide, pipeline incomplet et fichier inaccessible.
- [ ] Compiler avec `-Wall -Wextra -Wpedantic` et examiner les diagnostics.
- [ ] Tester avec AddressSanitizer et UndefinedBehaviorSanitizer quand l'environnement le permet.
- [ ] Documenter les différences voulues avec Bash/POSIX.

## P2 — Portfolio et maintenance

- [ ] Ajouter une procédure de tests automatisés et un workflow CI.
- [ ] Ajouter une courte démonstration terminal et un schéma d'architecture.
- [ ] Vérifier l'historique du dépôt avant toute publication de données personnelles.
- [ ] Séparer les contributions individuelles et collectives dans la présentation du portfolio.

**Principe :** ne pas annoncer une correction ou un test comme réussi avant de l'avoir réellement vérifié.
