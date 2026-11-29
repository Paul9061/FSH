#include "../include/redirections.h"
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <stdlib.h>

#define PATH_MAX 4096

// Détecte le type de redirection en fonction d'une chaîne isolée ("<", ">>", etc.)
TypeDeRedirection getTypeRed(const char *token) {
    if (strcmp(token, "<")   == 0) return REDIR_INPUT;
    if (strcmp(token, ">")   == 0) return REDIR_OUTPUT;
    if (strcmp(token, ">|")  == 0) return REDIR_FORCE_OUTPUT;
    if (strcmp(token, ">>")  == 0) return REDIR_APPEND_OUTPUT;
    if (strcmp(token, "2>")  == 0) return REDIR_ERROR;
    if (strcmp(token, "2>|") == 0) return REDIR_FORCE_ERROR;
    if (strcmp(token, "2>>") == 0) return REDIR_APPEND_ERROR;
    return REDIR_INCONNU;
}

// Applique la redirection indiquée
int appliqueRedirection(TypeDeRedirection type, const char *filename) {
    int fd = -1;
    int target_fd;

    switch (type) {
        case REDIR_INPUT:
            target_fd = STDIN_FILENO;
            fd = open(filename, O_RDONLY);
            break;

        case REDIR_OUTPUT:
            target_fd = STDOUT_FILENO;
            // O_EXCL => échoue si le fichier existe déjà
            fd = open(filename, O_WRONLY | O_CREAT | O_EXCL, 0664);
            break;

        case REDIR_FORCE_OUTPUT:
            target_fd = STDOUT_FILENO;
            fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0664);
            break;

        case REDIR_APPEND_OUTPUT:
            target_fd = STDOUT_FILENO;
            fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0664);
            break;

        case REDIR_ERROR:
            target_fd = STDERR_FILENO;
            fd = open(filename, O_WRONLY | O_CREAT | O_EXCL, 0664);
            break;

        case REDIR_FORCE_ERROR:
            target_fd = STDERR_FILENO;
            fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0664);
            break;

        case REDIR_APPEND_ERROR:
            target_fd = STDERR_FILENO;
            fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0664);
            break;

        case REDIR_INCONNU:
        default:
            perror("Redirection inconnue");
            return 1;
    }

    if (fd == -1) {
        perror("open");
        return 1;
    }

    if (dup2(fd, target_fd) == -1) {
        perror("dup2");
        close(fd);
        return 1;
    }

    close(fd);
    return 0;
}


/*
 * Reconnaît les redirections, avec ou sans espace entre l'opérateur
 * et le nom de fichier. Les arguments pointent vers le tampon de la
 * commande initiale : on ne doit donc pas les free() ici.
 */
static int redirection_prefix(const char *token,
                              TypeDeRedirection *type, size_t *op_len)
{
    static const char *ops[] = {"2>>", "2>|", "2>", ">>", ">|", ">", "<"};
    for (size_t j = 0; j < sizeof(ops) / sizeof(ops[0]); ++j) {
        size_t n = strlen(ops[j]);
        if (strncmp(token, ops[j], n) == 0) {
            *type = getTypeRed(ops[j]);
            *op_len = n;
            return 1;
        }
    }
    return 0;
}

int manage_redirections(char **args, int *arg_count,
                        char **infile, char **outfile, char **errfile,
                        TypeDeRedirection *out_type,
                        TypeDeRedirection *err_type)
{
    *infile = NULL;
    *outfile = NULL;
    *errfile = NULL;
    *out_type = REDIR_INCONNU;
    *err_type = REDIR_INCONNU;

    for (int i = 0; i < *arg_count;) {
        TypeDeRedirection type;
        size_t op_len = 0;
        if (!redirection_prefix(args[i], &type, &op_len)) {
            ++i;
            continue;
        }

        /* Le nom peut être dans le même token (">fichier")
           ou dans le token suivant ("> fichier"). */
        char *filename = args[i] + op_len;
        int consumed = 1;
        if (*filename == '\0') {
            if (i + 1 >= *arg_count || args[i + 1] == NULL ||
                args[i + 1][0] == '\0') {
                errno = EINVAL;
                perror("Redirection sans fichier");
                return 1;
            }
            filename = args[i + 1];
            consumed = 2;
        }

        switch (type) {
            case REDIR_INPUT:
                if (*infile != NULL) {
                    errno = EEXIST;
                    perror("Redirection input multiple");
                    return 1;
                }
                *infile = filename;
                break;
            case REDIR_OUTPUT:
            case REDIR_FORCE_OUTPUT:
            case REDIR_APPEND_OUTPUT:
                if (*outfile != NULL && strcmp(*outfile, filename) != 0) {
                    errno = EEXIST;
                    perror("Redirection output multiple");
                    return 1;
                }
                *outfile = filename;
                *out_type = type;
                break;
            case REDIR_ERROR:
            case REDIR_FORCE_ERROR:
            case REDIR_APPEND_ERROR:
                if (*errfile != NULL && strcmp(*errfile, filename) != 0) {
                    errno = EEXIST;
                    perror("Redirection error multiple");
                    return 1;
                }
                *errfile = filename;
                *err_type = type;
                break;
            case REDIR_INCONNU:
            default:
                errno = EINVAL;
                perror("Redirection inconnue");
                return 1;
        }

        /* Supprimer l'opérateur (et éventuellement le nom séparé),
           en déplaçant également le pointeur NULL de fin. */
        memmove(&args[i], &args[i + consumed],
                (size_t)(*arg_count - i - consumed + 1) * sizeof(*args));
        *arg_count -= consumed;
    }
    return 0;
}
