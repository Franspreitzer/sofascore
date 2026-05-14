#include "storage.h"

#include "utils.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int s_cachedNextClubId = 1;
static int s_cachedNextMatchId = 1;

static long getFileSize(FILE *file)
{
    long currentPos = 0L;
    long size = 0L;
    if (file == NULL)
    {
        return -1L;
    }

    currentPos = ftell(file);
    if (currentPos < 0L)
    {
        return -1L;
    }

    if (fseek(file, 0L, SEEK_END) != 0)
    {
        return -1L;
    }
    size = ftell(file);
    rewind(file);
    return size;
}

int ensureDataFiles(void)
{
    FILE *file = fopen(g_appConfig.clubsFile, "ab+");
    if (file == NULL)
    {
        printAppError("ensureDataFiles clubs");
        return 0;
    }
    fclose(file);

    file = fopen(g_appConfig.matchesFile, "ab+");
    if (file == NULL)
    {
        printAppError("ensureDataFiles matches");
        return 0;
    }
    fclose(file);
    return 1;
}

int loadClubs(Club **clubs, size_t *count)
{
    FILE *file = NULL;
    Club temp = {0};
    Club *local = NULL;
    size_t localCount = 0U;
    int readFields = 0;

    if (clubs == NULL || count == NULL)
    {
        return 0;
    }
    *clubs = NULL;
    *count = 0U;

    file = fopen(g_appConfig.clubsFile, "r");
    if (file == NULL)
    {
        if (errno == ENOENT)
        {
            return 1;
        }
        printAppError("loadClubs/fopen");
        return 0;
    }

    if (getFileSize(file) <= 0L)
    {
        fclose(file);
        return 1;
    }

    while ((readFields = fscanf(file, "%d;%63[^;];%d;%63[^;];%d;%63[^;];%d;%d;%d;%d;%d;%d\n",
                                &temp.id, temp.name, (int *)&temp.league, temp.city, &temp.foundedYear,
                                temp.stadium, &temp.wins, &temp.draws, &temp.losses, &temp.goalsFor,
                                &temp.goalsAgainst, &temp.points)) == 12)
    {
        Club *resized = (Club *)realloc(local, (localCount + 1U) * sizeof(Club));
        if (resized == NULL)
        {
            SAFE_FREE(local);
            fclose(file);
            return 0;
        }
        local = resized;
        local[localCount++] = temp;

        if (temp.id >= s_cachedNextClubId)
        {
            s_cachedNextClubId = temp.id + 1;
        }
    }

    if (!feof(file) && ferror(file))
    {
        printAppError("loadClubs/fscanf");
        SAFE_FREE(local);
        fclose(file);
        return 0;
    }

    fclose(file);
    *clubs = local;
    *count = localCount;
    return 1;
}

int saveClubs(const Club *clubs, size_t count)
{
    FILE *temp = NULL;
    size_t i = 0U;

    temp = fopen("clubs.tmp", "w");
    if (temp == NULL)
    {
        printAppError("saveClubs/fopen tmp");
        return 0;
    }

    for (i = 0U; i < count; ++i)
    {
        if (fprintf(temp, "%d;%s;%d;%s;%d;%s;%d;%d;%d;%d;%d;%d\n",
                    clubs[i].id, clubs[i].name, (int)clubs[i].league, clubs[i].city,
                    clubs[i].foundedYear, clubs[i].stadium, clubs[i].wins, clubs[i].draws,
                    clubs[i].losses, clubs[i].goalsFor, clubs[i].goalsAgainst, clubs[i].points) < 0)
        {
            fclose(temp);
            remove("clubs.tmp");
            return 0;
        }
    }
    fclose(temp);

    if (remove(g_appConfig.clubsFile) != 0 && errno != ENOENT)
    {
        printAppError("saveClubs/remove old");
        return 0;
    }
    if (rename("clubs.tmp", g_appConfig.clubsFile) != 0)
    {
        printAppError("saveClubs/rename");
        return 0;
    }
    return 1;
}

int addClub(const Club *club)
{
    Club *clubs = NULL;
    size_t count = 0U;
    Club *resized = NULL;
    int ok = 0;

    if (club == NULL)
    {
        return 0;
    }

    if (!loadClubs(&clubs, &count))
    {
        return 0;
    }

    resized = (Club *)realloc(clubs, (count + 1U) * sizeof(Club));
    if (resized == NULL)
    {
        SAFE_FREE(clubs);
        return 0;
    }

    clubs = resized;
    clubs[count] = *club;
    ok = saveClubs(clubs, count + 1U);
    SAFE_FREE(clubs);
    return ok;
}

int updateClubById(int id, const Club *updatedClub)
{
    Club *clubs = NULL;
    size_t count = 0U;
    size_t i = 0U;
    int found = 0;
    int ok = 0;

    if (updatedClub == NULL)
    {
        return 0;
    }

    if (!loadClubs(&clubs, &count))
    {
        return 0;
    }

    for (i = 0U; i < count; ++i)
    {
        if (clubs[i].id == id)
        {
            clubs[i] = *updatedClub;
            found = 1;
            break;
        }
    }

    if (!found)
    {
        SAFE_FREE(clubs);
        return 0;
    }

    ok = saveClubs(clubs, count);
    SAFE_FREE(clubs);
    return ok;
}

int deleteClubById(int id)
{
    Club *clubs = NULL;
    size_t count = 0U;
    size_t i = 0U;
    size_t target = (size_t)-1;
    int ok = 0;

    if (!loadClubs(&clubs, &count))
    {
        return 0;
    }

    for (i = 0U; i < count; ++i)
    {
        if (clubs[i].id == id)
        {
            target = i;
            break;
        }
    }

    if (target == (size_t)-1)
    {
        SAFE_FREE(clubs);
        return 0;
    }

    for (i = target; i + 1U < count; ++i)
    {
        clubs[i] = clubs[i + 1U];
    }

    ok = saveClubs(clubs, count - 1U);
    SAFE_FREE(clubs);
    return ok;
}

int getNextClubId(void)
{
    return s_cachedNextClubId++;
}

int loadMatches(Match **matches, size_t *count)
{
    FILE *file = NULL;
    Match temp = {0};
    Match *local = NULL;
    size_t localCount = 0U;
    int readFields = 0;

    if (matches == NULL || count == NULL)
    {
        return 0;
    }
    *matches = NULL;
    *count = 0U;

    file = fopen(g_appConfig.matchesFile, "r");
    if (file == NULL)
    {
        if (errno == ENOENT)
        {
            return 1;
        }
        printAppError("loadMatches/fopen");
        return 0;
    }

    if (getFileSize(file) <= 0L)
    {
        fclose(file);
        return 1;
    }

    while ((readFields = fscanf(file, "%d;%d;%d;%d;%d;%10[^;];%d\n",
                                &temp.id, &temp.homeClubId, &temp.awayClubId,
                                &temp.homeGoals, &temp.awayGoals, temp.date, &temp.played)) == 7)
    {
        Match *resized = (Match *)realloc(local, (localCount + 1U) * sizeof(Match));
        if (resized == NULL)
        {
            SAFE_FREE(local);
            fclose(file);
            return 0;
        }
        local = resized;
        local[localCount++] = temp;

        if (temp.id >= s_cachedNextMatchId)
        {
            s_cachedNextMatchId = temp.id + 1;
        }
    }

    if (!feof(file) && ferror(file))
    {
        printAppError("loadMatches/fscanf");
        SAFE_FREE(local);
        fclose(file);
        return 0;
    }

    fclose(file);
    *matches = local;
    *count = localCount;
    return 1;
}

int saveMatches(const Match *matches, size_t count)
{
    FILE *temp = fopen("matches.tmp", "w");
    size_t i = 0U;

    if (temp == NULL)
    {
        printAppError("saveMatches/fopen tmp");
        return 0;
    }

    for (i = 0U; i < count; ++i)
    {
        if (fprintf(temp, "%d;%d;%d;%d;%d;%s;%d\n",
                    matches[i].id, matches[i].homeClubId, matches[i].awayClubId,
                    matches[i].homeGoals, matches[i].awayGoals, matches[i].date, matches[i].played) < 0)
        {
            fclose(temp);
            remove("matches.tmp");
            return 0;
        }
    }
    fclose(temp);

    if (remove(g_appConfig.matchesFile) != 0 && errno != ENOENT)
    {
        printAppError("saveMatches/remove old");
        return 0;
    }
    if (rename("matches.tmp", g_appConfig.matchesFile) != 0)
    {
        printAppError("saveMatches/rename");
        return 0;
    }

    return 1;
}

int addMatch(const Match *matchItem)
{
    Match *matches = NULL;
    size_t count = 0U;
    Match *resized = NULL;
    int ok = 0;

    if (matchItem == NULL)
    {
        return 0;
    }
    if (!loadMatches(&matches, &count))
    {
        return 0;
    }
    resized = (Match *)realloc(matches, (count + 1U) * sizeof(Match));
    if (resized == NULL)
    {
        SAFE_FREE(matches);
        return 0;
    }
    matches = resized;
    matches[count] = *matchItem;
    ok = saveMatches(matches, count + 1U);
    SAFE_FREE(matches);
    return ok;
}

int updateMatchById(int id, const Match *updatedMatch)
{
    Match *matches = NULL;
    size_t count = 0U;
    size_t i = 0U;
    int found = 0;
    int ok = 0;

    if (updatedMatch == NULL)
    {
        return 0;
    }

    if (!loadMatches(&matches, &count))
    {
        return 0;
    }

    for (i = 0U; i < count; ++i)
    {
        if (matches[i].id == id)
        {
            matches[i] = *updatedMatch;
            found = 1;
            break;
        }
    }

    if (!found)
    {
        SAFE_FREE(matches);
        return 0;
    }

    ok = saveMatches(matches, count);
    SAFE_FREE(matches);
    return ok;
}

int deleteMatchById(int id)
{
    Match *matches = NULL;
    size_t count = 0U;
    size_t i = 0U;
    size_t target = (size_t)-1;
    int ok = 0;

    if (!loadMatches(&matches, &count))
    {
        return 0;
    }

    for (i = 0U; i < count; ++i)
    {
        if (matches[i].id == id)
        {
            target = i;
            break;
        }
    }

    if (target == (size_t)-1)
    {
        SAFE_FREE(matches);
        return 0;
    }

    for (i = target; i + 1U < count; ++i)
    {
        matches[i] = matches[i + 1U];
    }

    ok = saveMatches(matches, count - 1U);
    SAFE_FREE(matches);
    return ok;
}

int getNextMatchId(void)
{
    return s_cachedNextMatchId++;
}
