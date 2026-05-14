#include "menu.h"

#include "models.h"
#include "service.h"
#include "storage.h"
#include "utils.h"

#include <stdio.h>

static void offerDemoIfDatabaseEmpty(void)
{
    Club *clubs = NULL;
    size_t count = 0U;

    if (!loadClubs(&clubs, &count))
    {
        printf("Upozorenje: ne mogu procitati listu klubova iz datoteke.\n");
        return;
    }

    if (count > 0U)
    {
        SAFE_FREE(clubs);
        return;
    }

    SAFE_FREE(clubs);

    printf("\n--- NAPOMENA ---\n");
    printf("Baza je prazna (jos nema zapisa u %s).\n", g_appConfig.clubsFile);
    printf("Tablica i lista klubova rade tek kad imas podatke:\n");
    printf("  • Glavni izbornik -> 5 Data alati -> 1 Insert demo podaci\n");
    printf("  • ili Klubovi -> 1 Create klub\n");
    printf("(U Visual Studiju se datoteke cesto kreiraju uz .exe u mapama Debug/Release.)\n\n");

    if (readYesNo("Zelis li odmah umetnuti DEMO klubove (sve lige + HNL)? (da/ne): "))
    {
        insertDemoDataFlow();
    }
}

static void clubsMenu(void)
{
    CrudChoice choice;
    do
    {
        printf("\n=== KLUBOVI (CRUID) ===\n");
        printf("1. Create klub\n");
        printf("2. Read svi klubovi\n");
        printf("3. Update klub\n");
        printf("4. Delete klub\n");
        printf("0. Nazad\n");
        choice = (CrudChoice)readInt("Odabir: ", 0, 4);

        switch (choice)
        {
        case CRUD_CREATE:
            createClubFlow();
            break;
        case CRUD_READ:
            showClubs();
            break;
        case CRUD_UPDATE:
            updateClubFlow();
            break;
        case CRUD_DELETE:
            deleteClubFlow();
            break;
        default:
            break;
        }
    } while (choice != CRUD_BACK);
}

static void matchesMenu(void)
{
    CrudChoice choice;
    do
    {
        printf("\n=== UTAKMICE (CRUID) ===\n");
        printf("1. Create utakmica\n");
        printf("2. Read sve utakmice\n");
        printf("3. Update utakmica\n");
        printf("4. Delete utakmica\n");
        printf("0. Nazad\n");
        choice = (CrudChoice)readInt("Odabir: ", 0, 4);

        switch (choice)
        {
        case CRUD_CREATE:
            createMatchFlow();
            break;
        case CRUD_READ:
            showMatches();
            break;
        case CRUD_UPDATE:
            updateMatchFlow();
            break;
        case CRUD_DELETE:
            deleteMatchFlow();
            break;
        default:
            break;
        }
    } while (choice != CRUD_BACK);
}

static void toolsMenu(void)
{
    DataToolsChoice choice;
    do
    {
        printf("\n=== ALATI PODATAKA ===\n");
        printf("1. Insert demo podaci (liga petice + HNL)\n");
        printf("2. Export backup\n");
        printf("3. Import backup\n");
        printf("4. Clear all data\n");
        printf("0. Nazad\n");
        choice = (DataToolsChoice)readInt("Odabir: ", 0, 4);

        switch (choice)
        {
        case TOOLS_INSERT_DEMO:
            insertDemoDataFlow();
            break;
        case TOOLS_EXPORT_BACKUP:
            backupDataFlow();
            break;
        case TOOLS_IMPORT_BACKUP:
            restoreDataFlow();
            break;
        case TOOLS_CLEAR_ALL:
            clearAllDataFlow();
            break;
        default:
            break;
        }
    } while (choice != TOOLS_BACK);
}

void runApplication(void)
{
    MenuChoice choice;
    if (!ensureDataFiles())
    {
        printf("Ne mogu inicijalizirati data datoteke.\n");
        return;
    }

    offerDemoIfDatabaseEmpty();

    do
    {
        printf("\n============================================\n");
        printf("   FOOTBALL SCORE MANAGER (SOFASCORE STYLE)\n");
        printf("============================================\n");
        printf("1. Klubovi\n");
        printf("2. Utakmice\n");
        printf("3. Tablica lige\n");
        printf("4. Statistika\n");
        printf("5. Data alati\n");
        printf("0. Izlaz\n");
        choice = (MenuChoice)readInt("Odaberi: ", 0, 5);

        switch (choice)
        {
        case MENU_CLUBS:
            clubsMenu();
            break;
        case MENU_MATCHES:
            matchesMenu();
            break;
        case MENU_STANDINGS:
            showStandingsFlow();
            break;
        case MENU_STATS:
            showStatisticsFlow();
            break;
        case MENU_DATA_TOOLS:
            toolsMenu();
            break;
        case MENU_EXIT:
            printf("Izlaz iz aplikacije.\n");
            break;
        default:
            printf("Nepoznat odabir.\n");
            break;
        }
    } while (choice != MENU_EXIT);
}
