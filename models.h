#ifndef MODELS_H
#define MODELS_H

/*
 * MSVC (Visual Studio) treats scanf/fopen/strerror as "unsafe" (C4996) unless this
 * is defined before any CRT headers are included. Keeps portable C for gcc/Clang too.
 */
#if defined(_MSC_VER)
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#endif

#include <stddef.h>
#include <stdlib.h>

#define MAX_NAME_LEN 64
#define MAX_CITY_LEN 64
#define MAX_STADIUM_LEN 64
#define MAX_DATE_LEN 11

#define SAFE_FREE(ptr)     \
    do {                   \
        if ((ptr) != NULL) \
        {                  \
            free(ptr);     \
            (ptr) = NULL;  \
        }                  \
    } while (0)

typedef enum League
{
    LEAGUE_PREMIER = 1,
    LEAGUE_LALIGA,
    LEAGUE_BUNDESLIGA,
    LEAGUE_SERIE_A,
    LEAGUE_LIGUE_1,
    LEAGUE_HNL
} League;

typedef enum MenuChoice
{
    MENU_EXIT = 0,
    MENU_CLUBS = 1,
    MENU_MATCHES = 2,
    MENU_STANDINGS = 3,
    MENU_STATS = 4,
    MENU_DATA_TOOLS = 5
} MenuChoice;

typedef enum CrudChoice
{
    CRUD_BACK = 0,
    CRUD_CREATE = 1,
    CRUD_READ = 2,
    CRUD_UPDATE = 3,
    CRUD_DELETE = 4
} CrudChoice;

typedef enum DataToolsChoice
{
    TOOLS_BACK = 0,
    TOOLS_INSERT_DEMO = 1,
    TOOLS_EXPORT_BACKUP = 2,
    TOOLS_IMPORT_BACKUP = 3,
    TOOLS_CLEAR_ALL = 4
} DataToolsChoice;

typedef union StatValue
{
    int intValue;
    float floatValue;
    double doubleValue;
} StatValue;

typedef struct Club
{
    int id;
    char name[MAX_NAME_LEN];
    League league;
    char city[MAX_CITY_LEN];
    int foundedYear;
    char stadium[MAX_STADIUM_LEN];
    int wins;
    int draws;
    int losses;
    int goalsFor;
    int goalsAgainst;
    int points;
} Club;

typedef struct Match
{
    int id;
    int homeClubId;
    int awayClubId;
    int homeGoals;
    int awayGoals;
    char date[MAX_DATE_LEN];
    int played;
} Match;

typedef struct AppConfig
{
    char clubsFile[128];
    char matchesFile[128];
    char clubsBackupFile[128];
    char matchesBackupFile[128];
} AppConfig;

extern AppConfig g_appConfig;

#endif
