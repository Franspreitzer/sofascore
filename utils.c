#include "utils.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

int readInt(const char *prompt, int min, int max)
{
    int value = 0;
    int scanned = 0;

    if (prompt == NULL)
    {
        return min;
    }

    for (;;)
    {
        printf("%s", prompt);
        scanned = scanf("%d", &value);
        clearInputBuffer();
        if (scanned != 1)
        {
            printf("Neispravan unos. Pokusaj ponovno.\n");
            continue;
        }

        if (value < min || value > max)
        {
            printf("Vrijednost mora biti u rasponu [%d, %d].\n", min, max);
            continue;
        }
        return value;
    }
}

void readString(const char *prompt, char *buffer, size_t size)
{
    if (prompt == NULL || buffer == NULL || size == 0U)
    {
        return;
    }

    for (;;)
    {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) == NULL)
        {
            clearerr(stdin);
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0U)
        {
            printf("Unos ne moze biti prazan.\n");
            continue;
        }
        break;
    }
}

int readYesNo(const char *prompt)
{
    char answer[8];
    if (prompt == NULL)
    {
        return 0;
    }
    readString(prompt, answer, sizeof(answer));
    return (answer[0] == 'd' || answer[0] == 'D' || answer[0] == 'y' || answer[0] == 'Y');
}

const char *leagueToString(League league)
{
    switch (league)
    {
    case LEAGUE_PREMIER:
        return "Premier League";
    case LEAGUE_LALIGA:
        return "LaLiga";
    case LEAGUE_BUNDESLIGA:
        return "Bundesliga";
    case LEAGUE_SERIE_A:
        return "Serie A";
    case LEAGUE_LIGUE_1:
        return "Ligue 1";
    case LEAGUE_HNL:
        return "HNL";
    default:
        return "Nepoznata liga";
    }
}

void clearInputBuffer(void)
{
    int c = 0;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int copyFile(const char *srcPath, const char *dstPath)
{
    FILE *src = NULL;
    FILE *dst = NULL;
    char buffer[1024];
    size_t readCount = 0U;

    if (srcPath == NULL || dstPath == NULL)
    {
        return 0;
    }

    src = fopen(srcPath, "rb");
    if (src == NULL)
    {
        printAppError("copyFile/fopen src");
        return 0;
    }

    dst = fopen(dstPath, "wb");
    if (dst == NULL)
    {
        printAppError("copyFile/fopen dst");
        fclose(src);
        return 0;
    }

    for (;;)
    {
        readCount = fread(buffer, 1U, sizeof(buffer), src);
        if (readCount > 0U)
        {
            if (fwrite(buffer, 1U, readCount, dst) != readCount)
            {
                printAppError("copyFile/fwrite");
                fclose(src);
                fclose(dst);
                return 0;
            }
        }

        if (feof(src))
        {
            break;
        }

        if (ferror(src))
        {
            printAppError("copyFile/fread");
            fclose(src);
            fclose(dst);
            return 0;
        }
    }

    fclose(src);
    fclose(dst);
    return 1;
}

void printAppError(const char *context)
{
    if (context == NULL)
    {
        return;
    }

    fprintf(stderr, "[GRESKA] %s: errno=%d (%s)\n", context, errno, strerror(errno));
    perror("Detalji");
}

int validateDateIso(const char *dateText)
{
    size_t i = 0U;
    if (dateText == NULL || strlen(dateText) != 10U)
    {
        return 0;
    }

    for (i = 0U; i < 10U; ++i)
    {
        if (i == 4U || i == 7U)
        {
            if (dateText[i] != '-')
            {
                return 0;
            }
        }
        else if (!isdigit((unsigned char)dateText[i]))
        {
            return 0;
        }
    }
    return 1;
}

int recursiveCountDigits(int value)
{
    if (value < 0)
    {
        value = -value;
    }
    if (value < 10)
    {
        return 1;
    }
    return 1 + recursiveCountDigits(value / 10);
}
