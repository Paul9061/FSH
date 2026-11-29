# FSH — Mini-shell Unix en C

> Projet universitaire réalisé en équipe : un interpréteur de commandes Unix simplifié, développé en C pour explorer les processus, les descripteurs de fichiers et l'exécution de commandes sous Linux.

## Objectif

FSH met en pratique plusieurs mécanismes fondamentaux des systèmes Unix : création de processus avec `fork()`, exécution de programmes avec `execvp()`, communication entre processus avec `pipe()`, redirection de flux via `dup2()` et récupération des codes de retour.

Il s'agit d'un **projet pédagogique**, et non d'un shell POSIX complet ou d'un interpréteur destiné à un usage en production.

## Fonctionnalités implémentées

- Exécution de commandes externes (`execvp`).
- Commandes internes, notamment `cd`, `pwd`, `exit` et `ftype`.
- Pipelines reliant plusieurs commandes avec `|`.
- Redirections d'entrée, de sortie et d'erreurs (`<`, `>`, `>|`, `>>`, `2>`, `2>|`, `2>>`).
- Enchaînement de commandes séparées par `;`.
- Structures de contrôle `if` et `for` spécifiques à ce mini-shell.
- Invite interactive avec GNU Readline et historique des commandes.

**Attention :** la syntaxe de certaines redirections n'est pas identique à Bash. Dans ce projet, `>` refuse d'écraser un fichier existant, tandis que `>|` autorise son remplacement.

## Environnement et compilation

Prérequis : **Linux**, un compilateur **GCC**, **make** et la bibliothèque de développement **GNU Readline**.

Sur Debian / Ubuntu :

```bash
sudo apt update
sudo apt install build-essential libreadline-dev
```

Sur Fedora :

```bash
sudo dnf install gcc make readline-devel
```

Cloner puis compiler :

```bash
git clone https://github.com/Paul9061/FSH.git
cd FSH
make
./fsh
```

Nettoyer les objets compilés :

```bash
make clean
# ou : make distclean
```

## Exemples d'utilisation

Une fois dans `./fsh`, quelques commandes simples à essayer :

```text
pwd
ls
ls | wc -l
echo bonjour >| exemple.txt
cat < exemple.txt
exit
```

Ces exemples sont **indicatifs** : il n'existe pas encore de suite de tests automatisés validant systématiquement leur comportement.

## Organisation du code

| Chemin | Responsabilité principale |
| --- | --- |
| `src/fsh.c` | Boucle interactive, Readline et gestion des signaux |
| `src/command_parser.c` | Découpage des commandes et prise en compte des blocs |
| `src/command_executor.c` | Exécution interne/externe, processus, pipelines |
| `src/redirections.c` | Analyse et application des redirections |
| `src/commandes_internes.c` | Commandes internes |
| `src/commandes_structurees.c` | Structures conditionnelles |
| `src/for.c` | Boucles et parcours de répertoires |
| `src/prompt.c` | Affichage de l'invite |
| `include/` | En-têtes des modules |
| `Makefile` | Compilation du programme |

Une description plus détaillée est disponible dans [Architecture.md](Architecture.md).

## État du projet et limites

Le dépôt correspond à un travail universitaire. L'analyse initiale du code a identifié des améliorations nécessaires avant de le qualifier de robuste :

- Corriger la gestion mémoire lors du découpage de redirections accolées à leur fichier.
- Gérer les lignes vides ou composées uniquement d'espaces.
- Renforcer les vérifications des limites de tableaux et des erreurs système.
- Ajouter des tests unitaires et des tests d'intégration (commandes, pipes, redirections, signaux).
- Vérifier le comportement avec les sanitizers et un analyseur statique.

L'interpréteur ne prétend pas couvrir toutes les règles de parsing, d'expansion ou de citation d'un shell POSIX.

La feuille de route proposée se trouve dans [docs/ROADMAP.md](docs/ROADMAP.md).

## Travail en équipe

Projet réalisé dans le cadre de la licence Informatique, avec plusieurs contributeurs. Voir [AUTHORS.md](AUTHORS.md) pour les crédits.
