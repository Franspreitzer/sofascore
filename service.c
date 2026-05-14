#include "service.h"

#include "storage.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline int pointsFormula(int wins, int draws)
{
    return wins * 3 + draws;
}

static int compareClubById(const void *a, const void *b)
{
    const Club *left = (const Club *)a;
    const Club *right = (const Club *)b;
    return left->id - right->id;
}

static int compareClubStanding(const void *a, const void *b)
{
    const Club *left = (const Club *)a;
    const Club *right = (const Club *)b;
    const int leftDiff = left->goalsFor - left->goalsAgainst;
    const int rightDiff = right->goalsFor - right->goalsAgainst;

    if (left->points != right->points)
    {
        return right->points - left->points;
    }
    if (leftDiff != rightDiff)
    {
        return rightDiff - leftDiff;
    }
    return right->goalsFor - left->goalsFor;
}

static int compareMatchByDate(const Match *a, const Match *b)
{
    return strcmp(a->date, b->date);
}

static void recursiveMergeMatches(Match *arr, Match *temp, int left, int mid, int right)
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        if (compareMatchByDate(&arr[i], &arr[j]) <= 0)
        {
            temp[k++] = arr[i++];
        }
        else
        {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid)
    {
        temp[k++] = arr[i++];
    }
    while (j <= right)
    {
        temp[k++] = arr[j++];
    }
    for (i = left; i <= right; ++i)
    {
        arr[i] = temp[i];
    }
}

static void recursiveMergeSortMatches(Match *arr, Match *temp, int left, int right)
{
    int mid = 0;
    if (arr == NULL || temp == NULL || left >= right)
    {
        return;
    }
    mid = left + (right - left) / 2;
    recursiveMergeSortMatches(arr, temp, left, mid);
    recursiveMergeSortMatches(arr, temp, mid + 1, right);
    recursiveMergeMatches(arr, temp, left, mid, right);
}

static Club *findClubByIdBsearch(Club *clubs, size_t count, int id)
{
    Club key = {0};
    key.id = id;
    qsort(clubs, count, sizeof(Club), compareClubById);
    return (Club *)bsearch(&key, clubs, count, sizeof(Club), compareClubById);
}

static void printClubHeader(void)
{
    printf("\n%-4s %-24s %-16s %-14s %-6s %-16s %-3s %-3s %-3s %-4s %-4s %-4s\n",
           "ID", "KLUB", "LIGA", "GRAD", "GOD", "STADION", "W", "D", "L", "GF", "GA", "PTS");
    printf("---------------------------------------------------------------------------------------------------------\n");
}

void showClubs(void)
{
    Club *clubs = NULL;
    size_t count = 0U;
    size_t i = 0U;

    if (!loadClubs(&clubs, &count))
    {
        printf("Ne mogu ucitati klubove.\n");
        return;
    }

    if (count == 0U)
    {
        printf("Nema klubova.\n");
        return;
    }

    printClubHeader();
    for (i = 0U; i < count; ++i)
    {
        printf("%-4d %-24s %-16s %-14s %-6d %-16s %-3d %-3d %-3d %-4d %-4d %-4d\n",
               clubs[i].id, clubs[i].name, leagueToString(clubs[i].league), clubs[i].city,
               clubs[i].foundedYear, clubs[i].stadium, clubs[i].wins, clubs[i].draws, clubs[i].losses,
               clubs[i].goalsFor, clubs[i].goalsAgainst, clubs[i].points);
    }
    SAFE_FREE(clubs);
}

void createClubFlow(void)
{
    Club club = {0};
    club.id = getNextClubId();
    readString("Naziv kluba: ", club.name, sizeof(club.name));
    club.league = (League)readInt("Liga (1 Premier,2 LaLiga,3 Bundesliga,4 SerieA,5 Ligue1,6 HNL): ", 1, 6);
    readString("Grad: ", club.city, sizeof(club.city));
    club.foundedYear = readInt("Godina osnutka: ", 1850, 2026);
    readString("Stadion: ", club.stadium, sizeof(club.stadium));
    club.wins = readInt("Pobjede: ", 0, 100);
    club.draws = readInt("Nerijeseno: ", 0, 100);
    club.losses = readInt("Porazi: ", 0, 100);
    club.goalsFor = readInt("Golovi za: ", 0, 300);
    club.goalsAgainst = readInt("Golovi protiv: ", 0, 300);
    club.points = pointsFormula(club.wins, club.draws);

    if (addClub(&club))
    {
        printf("Klub uspjesno dodan.\n");
    }
    else
    {
        printf("Dodavanje kluba nije uspjelo.\n");
    }
}

void updateClubFlow(void)
{
    Club *clubs = NULL;
    size_t count = 0U;
    Club *found = NULL;
    Club updated = {0};
    int id = 0;

    if (!loadClubs(&clubs, &count) || count == 0U)
    {
        printf("Nema klubova za azuriranje.\n");
        return;
    }
    id = readInt("ID kluba za azuriranje: ", 1, 100000);
    found = findClubByIdBsearch(clubs, count, id);
    if (found == NULL)
    {
        printf("Klub nije pronaden.\n");
        SAFE_FREE(clubs);
        return;
    }

    updated = *found;
    readString("Novi naziv kluba: ", updated.name, sizeof(updated.name));
    updated.league = (League)readInt("Nova liga (1-6): ", 1, 6);
    readString("Novi grad: ", updated.city, sizeof(updated.city));
    updated.foundedYear = readInt("Nova godina osnutka: ", 1850, 2026);
    readString("Novi stadion: ", updated.stadium, sizeof(updated.stadium));
    updated.wins = readInt("Pobjede: ", 0, 100);
    updated.draws = readInt("Nerijeseno: ", 0, 100);
    updated.losses = readInt("Porazi: ", 0, 100);
    updated.goalsFor = readInt("Golovi za: ", 0, 300);
    updated.goalsAgainst = readInt("Golovi protiv: ", 0, 300);
    updated.points = pointsFormula(updated.wins, updated.draws);

    if (updateClubById(id, &updated))
    {
        printf("Klub azuriran.\n");
    }
    else
    {
        printf("Azuriranje nije uspjelo.\n");
    }
    SAFE_FREE(clubs);
}

void deleteClubFlow(void)
{
    int id = readInt("ID kluba za brisanje: ", 1, 100000);
    if (!readYesNo("Potvrdi brisanje (da/ne): "))
    {
        printf("Brisanje otkazano.\n");
        return;
    }
    if (deleteClubById(id))
    {
        printf("Klub obrisan.\n");
    }
    else
    {
        printf("Brisanje nije uspjelo.\n");
    }
}

void showMatches(void)
{
    Match *matches = NULL;
    size_t count = 0U;
    size_t i = 0U;
    Match *temp = NULL;

    if (!loadMatches(&matches, &count))
    {
        printf("Ne mogu ucitati utakmice.\n");
        return;
    }
    if (count == 0U)
    {
        printf("Nema utakmica.\n");
        return;
    }

    temp = (Match *)calloc(count, sizeof(Match));
    if (temp == NULL)
    {
        SAFE_FREE(matches);
        return;
    }
    recursiveMergeSortMatches(matches, temp, 0, (int)count - 1);

    printf("\n%-4s %-8s %-8s %-6s %-6s %-12s %-8s\n", "ID", "HOME", "AWAY", "HG", "AG", "DATUM", "STATUS");
    printf("----------------------------------------------------------------\n");
    for (i = 0U; i < count; ++i)
    {
        printf("%-4d %-8d %-8d %-6d %-6d %-12s %-8s\n", matches[i].id, matches[i].homeClubId,
               matches[i].awayClubId, matches[i].homeGoals, matches[i].awayGoals,
               matches[i].date, matches[i].played ? "ODIGR." : "BUDUCA");
    }
    SAFE_FREE(temp);
    SAFE_FREE(matches);
}

void createMatchFlow(void)
{
    Match item = {0};
    item.id = getNextMatchId();
    item.homeClubId = readInt("ID domaceg kluba: ", 1, 100000);
    item.awayClubId = readInt("ID gostujuceg kluba: ", 1, 100000);
    item.homeGoals = readInt("Golovi domaci: ", 0, 20);
    item.awayGoals = readInt("Golovi gosti: ", 0, 20);
    do
    {
        readString("Datum (YYYY-MM-DD): ", item.date, sizeof(item.date));
    } while (!validateDateIso(item.date));
    item.played = readInt("Status (1 odigrana, 0 buduca): ", 0, 1);

    if (addMatch(&item))
    {
        printf("Utakmica spremljena.\n");
    }
    else
    {
        printf("Spremanje nije uspjelo.\n");
    }
}

void updateMatchFlow(void)
{
    Match *matches = NULL;
    size_t count = 0U;
    size_t i = 0U;
    int id = 0;
    Match updated = {0};
    int found = 0;

    if (!loadMatches(&matches, &count) || count == 0U)
    {
        printf("Nema utakmica za azuriranje.\n");
        return;
    }

    id = readInt("ID utakmice: ", 1, 100000);
    for (i = 0U; i < count; ++i)
    {
        if (matches[i].id == id)
        {
            updated = matches[i];
            found = 1;
            break;
        }
    }
    if (!found)
    {
        printf("Utakmica nije pronadena.\n");
        SAFE_FREE(matches);
        return;
    }

    updated.homeClubId = readInt("ID domaceg kluba: ", 1, 100000);
    updated.awayClubId = readInt("ID gostujuceg kluba: ", 1, 100000);
    updated.homeGoals = readInt("Golovi domaci: ", 0, 20);
    updated.awayGoals = readInt("Golovi gosti: ", 0, 20);
    do
    {
        readString("Datum (YYYY-MM-DD): ", updated.date, sizeof(updated.date));
    } while (!validateDateIso(updated.date));
    updated.played = readInt("Status (1 odigrana, 0 buduca): ", 0, 1);

    if (updateMatchById(id, &updated))
    {
        printf("Utakmica azurirana.\n");
    }
    else
    {
        printf("Azuriranje nije uspjelo.\n");
    }

    SAFE_FREE(matches);
}

void deleteMatchFlow(void)
{
    int id = readInt("ID utakmice za brisanje: ", 1, 100000);
    if (!readYesNo("Potvrdi brisanje (da/ne): "))
    {
        printf("Brisanje otkazano.\n");
        return;
    }

    if (deleteMatchById(id))
    {
        printf("Utakmica obrisana.\n");
    }
    else
    {
        printf("Brisanje nije uspjelo.\n");
    }
}

static ClubNode *appendClubNode(ClubNode *head, const Club *club)
{
    ClubNode *newNode = NULL;
    ClubNode *it = NULL;
    if (club == NULL)
    {
        return head;
    }

    newNode = (ClubNode *)malloc(sizeof(ClubNode));
    if (newNode == NULL)
    {
        return head;
    }
    newNode->value = *club;
    newNode->next = NULL;

    if (head == NULL)
    {
        return newNode;
    }
    it = head;
    while (it->next != NULL)
    {
        it = it->next;
    }
    it->next = newNode;
    return head;
}

static void freeClubList(ClubNode **head)
{
    ClubNode *current = NULL;
    ClubNode *next = NULL;
    if (head == NULL || *head == NULL)
    {
        return;
    }
    current = *head;
    while (current != NULL)
    {
        next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

void showStandingsFlow(void)
{
    Club *clubs = NULL;
    size_t count = 0U;
    size_t i = 0U;
    League league = (League)readInt("Odaberi ligu (1-6): ", 1, 6);
    ClubNode *list = NULL;
    ClubNode *it = NULL;
    Club *table = NULL;
    size_t tableCount = 0U;

    if (!loadClubs(&clubs, &count))
    {
        printf("Greska kod ucitavanja klubova.\n");
        return;
    }

    for (i = 0U; i < count; ++i)
    {
        if (clubs[i].league == league)
        {
            list = appendClubNode(list, &clubs[i]);
        }
    }
    SAFE_FREE(clubs);

    for (it = list; it != NULL; it = it->next)
    {
        Club *resized = (Club *)realloc(table, (tableCount + 1U) * sizeof(Club));
        if (resized == NULL)
        {
            SAFE_FREE(table);
            freeClubList(&list);
            return;
        }
        table = resized;
        table[tableCount++] = it->value;
    }
    freeClubList(&list);

    if (tableCount == 0U)
    {
        printf("Nema klubova u odabranoj ligi.\n");
        SAFE_FREE(table);
        return;
    }

    qsort(table, tableCount, sizeof(Club), compareClubStanding);
    printf("\nTablica: %s\n", leagueToString(league));
    printClubHeader();
    for (i = 0U; i < tableCount; ++i)
    {
        printf("%-4d %-24s %-16s %-14s %-6d %-16s %-3d %-3d %-3d %-4d %-4d %-4d\n",
               table[i].id, table[i].name, leagueToString(table[i].league), table[i].city,
               table[i].foundedYear, table[i].stadium, table[i].wins, table[i].draws, table[i].losses,
               table[i].goalsFor, table[i].goalsAgainst, table[i].points);
    }
    SAFE_FREE(table);
}

void showStatisticsFlow(void)
{
    Club *clubs = NULL;
    size_t count = 0U;
    size_t i = 0U;
    int totalGoals = 0;
    int maxPoints = -1;
    const char *bestClub = "N/A";
    StatValue avgGoals = {0};

    if (!loadClubs(&clubs, &count) || count == 0U)
    {
        printf("Nema podataka za statistiku.\n");
        return;
    }

    for (i = 0U; i < count; ++i)
    {
        totalGoals += clubs[i].goalsFor;
        if (clubs[i].points > maxPoints)
        {
            maxPoints = clubs[i].points;
            bestClub = clubs[i].name;
        }
    }

    avgGoals.floatValue = (float)totalGoals / (float)count;
    printf("\nSTATISTIKA KLUBOVA\n");
    printf("Ukupno klubova: %u\n", (unsigned int)count);
    printf("Ukupno golova (GF): %d\n", totalGoals);
    printf("Prosjecni golovi po klubu: %.2f\n", avgGoals.floatValue);
    printf("Najuspjesniji klub po bodovima: %s (%d bodova)\n", bestClub, maxPoints);
    printf("Broj znamenki u max bodovima (rekurzija): %d\n", recursiveCountDigits(maxPoints));

    SAFE_FREE(clubs);
}

void insertDemoDataFlow(void)
{
    Club demoClubs[] = {
        {getNextClubId(), "Arsenal", LEAGUE_PREMIER, "London", 1886, "Emirates", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Aston Villa", LEAGUE_PREMIER, "Birmingham", 1874, "Villa Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Bournemouth", LEAGUE_PREMIER, "Bournemouth", 1899, "Vitality", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Brentford", LEAGUE_PREMIER, "London", 1889, "Gtech", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Brighton", LEAGUE_PREMIER, "Brighton", 1901, "Amex", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Chelsea", LEAGUE_PREMIER, "London", 1905, "Stamford Bridge", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Crystal Palace", LEAGUE_PREMIER, "London", 1905, "Selhurst Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Everton", LEAGUE_PREMIER, "Liverpool", 1878, "Goodison Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Fulham", LEAGUE_PREMIER, "London", 1879, "Craven Cottage", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Ipswich Town", LEAGUE_PREMIER, "Ipswich", 1878, "Portman Road", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Leicester City", LEAGUE_PREMIER, "Leicester", 1884, "King Power", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Liverpool", LEAGUE_PREMIER, "Liverpool", 1892, "Anfield", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Manchester City", LEAGUE_PREMIER, "Manchester", 1880, "Etihad", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Manchester United", LEAGUE_PREMIER, "Manchester", 1878, "Old Trafford", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Newcastle United", LEAGUE_PREMIER, "Newcastle", 1892, "St James Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Nottingham Forest", LEAGUE_PREMIER, "Nottingham", 1865, "City Ground", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Southampton", LEAGUE_PREMIER, "Southampton", 1885, "St Marys", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Tottenham", LEAGUE_PREMIER, "London", 1882, "Tottenham Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "West Ham", LEAGUE_PREMIER, "London", 1895, "London Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Wolves", LEAGUE_PREMIER, "Wolverhampton", 1877, "Molineux", 0, 0, 0, 0, 0, 0},

        {getNextClubId(), "Alaves", LEAGUE_LALIGA, "Vitoria", 1921, "Mendizorrotza", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Athletic Club", LEAGUE_LALIGA, "Bilbao", 1898, "San Mames", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Atletico Madrid", LEAGUE_LALIGA, "Madrid", 1903, "Metropolitano", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Barcelona", LEAGUE_LALIGA, "Barcelona", 1899, "Camp Nou", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Celta Vigo", LEAGUE_LALIGA, "Vigo", 1923, "Balaidos", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Espanyol", LEAGUE_LALIGA, "Barcelona", 1900, "RCDE", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Getafe", LEAGUE_LALIGA, "Getafe", 1983, "Coliseum", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Girona", LEAGUE_LALIGA, "Girona", 1930, "Montilivi", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Las Palmas", LEAGUE_LALIGA, "Las Palmas", 1949, "Gran Canaria", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Leganes", LEAGUE_LALIGA, "Leganes", 1928, "Butarque", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Mallorca", LEAGUE_LALIGA, "Palma", 1916, "Son Moix", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Osasuna", LEAGUE_LALIGA, "Pamplona", 1920, "El Sadar", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Rayo Vallecano", LEAGUE_LALIGA, "Madrid", 1924, "Vallecas", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Real Betis", LEAGUE_LALIGA, "Seville", 1907, "Benito Villamarin", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Real Madrid", LEAGUE_LALIGA, "Madrid", 1902, "Bernabeu", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Real Sociedad", LEAGUE_LALIGA, "San Sebastian", 1909, "Anoeta", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Sevilla", LEAGUE_LALIGA, "Seville", 1890, "Ramon Sanchez Pizjuan", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Valencia", LEAGUE_LALIGA, "Valencia", 1919, "Mestalla", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Valladolid", LEAGUE_LALIGA, "Valladolid", 1928, "Jose Zorrilla", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Villarreal", LEAGUE_LALIGA, "Villarreal", 1923, "La Ceramica", 0, 0, 0, 0, 0, 0},

        {getNextClubId(), "Augsburg", LEAGUE_BUNDESLIGA, "Augsburg", 1907, "WWK Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Bayer Leverkusen", LEAGUE_BUNDESLIGA, "Leverkusen", 1904, "BayArena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Bayern Munich", LEAGUE_BUNDESLIGA, "Munich", 1900, "Allianz Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Bochum", LEAGUE_BUNDESLIGA, "Bochum", 1848, "Ruhrstadion", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Borussia Dortmund", LEAGUE_BUNDESLIGA, "Dortmund", 1909, "Signal Iduna", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Borussia Monchengladbach", LEAGUE_BUNDESLIGA, "Monchengladbach", 1900, "Borussia Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Eintracht Frankfurt", LEAGUE_BUNDESLIGA, "Frankfurt", 1899, "Deutsche Bank Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Freiburg", LEAGUE_BUNDESLIGA, "Freiburg", 1904, "Europa-Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Heidenheim", LEAGUE_BUNDESLIGA, "Heidenheim", 1846, "Voith-Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Hoffenheim", LEAGUE_BUNDESLIGA, "Sinsheim", 1899, "PreZero Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Holstein Kiel", LEAGUE_BUNDESLIGA, "Kiel", 1900, "Holstein-Stadion", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Mainz", LEAGUE_BUNDESLIGA, "Mainz", 1905, "MEWA Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "RB Leipzig", LEAGUE_BUNDESLIGA, "Leipzig", 2009, "Red Bull Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "St Pauli", LEAGUE_BUNDESLIGA, "Hamburg", 1910, "Millerntor", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Stuttgart", LEAGUE_BUNDESLIGA, "Stuttgart", 1893, "MHPArena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Union Berlin", LEAGUE_BUNDESLIGA, "Berlin", 1966, "An der Alten Forsterei", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Werder Bremen", LEAGUE_BUNDESLIGA, "Bremen", 1899, "Weserstadion", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Wolfsburg", LEAGUE_BUNDESLIGA, "Wolfsburg", 1945, "Volkswagen Arena", 0, 0, 0, 0, 0, 0},

        {getNextClubId(), "Atalanta", LEAGUE_SERIE_A, "Bergamo", 1907, "Gewiss Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Bologna", LEAGUE_SERIE_A, "Bologna", 1909, "DallAra", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Cagliari", LEAGUE_SERIE_A, "Cagliari", 1920, "Unipol Domus", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Como", LEAGUE_SERIE_A, "Como", 1907, "Giuseppe Sinigaglia", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Empoli", LEAGUE_SERIE_A, "Empoli", 1920, "Carlo Castellani", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Fiorentina", LEAGUE_SERIE_A, "Florence", 1926, "Artemio Franchi", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Genoa", LEAGUE_SERIE_A, "Genoa", 1893, "Luigi Ferraris", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Hellas Verona", LEAGUE_SERIE_A, "Verona", 1903, "Bentegodi", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Inter", LEAGUE_SERIE_A, "Milan", 1908, "San Siro", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Juventus", LEAGUE_SERIE_A, "Turin", 1897, "Allianz Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Lazio", LEAGUE_SERIE_A, "Rome", 1900, "Olimpico", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Lecce", LEAGUE_SERIE_A, "Lecce", 1908, "Via del Mare", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Milan", LEAGUE_SERIE_A, "Milan", 1899, "San Siro", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Monza", LEAGUE_SERIE_A, "Monza", 1912, "U-Power Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Napoli", LEAGUE_SERIE_A, "Naples", 1926, "Diego Armando Maradona", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Parma", LEAGUE_SERIE_A, "Parma", 1913, "Ennio Tardini", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Roma", LEAGUE_SERIE_A, "Rome", 1927, "Olimpico", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Torino", LEAGUE_SERIE_A, "Turin", 1906, "Olimpico Grande Torino", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Udinese", LEAGUE_SERIE_A, "Udine", 1896, "Bluenergy Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Venezia", LEAGUE_SERIE_A, "Venice", 1907, "Pier Luigi Penzo", 0, 0, 0, 0, 0, 0},

        {getNextClubId(), "Angers", LEAGUE_LIGUE_1, "Angers", 1919, "Raymond Kopa", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Auxerre", LEAGUE_LIGUE_1, "Auxerre", 1905, "Abbe Deschamps", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Brest", LEAGUE_LIGUE_1, "Brest", 1950, "Francis-Le Ble", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Le Havre", LEAGUE_LIGUE_1, "Le Havre", 1872, "Stade Oceane", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Lens", LEAGUE_LIGUE_1, "Lens", 1906, "Bollaert-Delelis", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Lille", LEAGUE_LIGUE_1, "Lille", 1944, "Pierre-Mauroy", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Lyon", LEAGUE_LIGUE_1, "Lyon", 1950, "Groupama", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Marseille", LEAGUE_LIGUE_1, "Marseille", 1899, "Velodrome", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Monaco", LEAGUE_LIGUE_1, "Monaco", 1924, "Louis II", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Montpellier", LEAGUE_LIGUE_1, "Montpellier", 1919, "Mosson", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Nantes", LEAGUE_LIGUE_1, "Nantes", 1943, "La Beaujoire", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Nice", LEAGUE_LIGUE_1, "Nice", 1904, "Allianz Riviera", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Paris Saint-Germain", LEAGUE_LIGUE_1, "Paris", 1970, "Parc des Princes", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Reims", LEAGUE_LIGUE_1, "Reims", 1931, "Auguste-Delaune", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Rennes", LEAGUE_LIGUE_1, "Rennes", 1901, "Roazhon Park", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Saint-Etienne", LEAGUE_LIGUE_1, "Saint-Etienne", 1919, "Geoffroy-Guichard", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Strasbourg", LEAGUE_LIGUE_1, "Strasbourg", 1906, "Meinau", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Toulouse", LEAGUE_LIGUE_1, "Toulouse", 1970, "Stadium de Toulouse", 0, 0, 0, 0, 0, 0},

        {getNextClubId(), "Dinamo Zagreb", LEAGUE_HNL, "Zagreb", 1945, "Maksimir", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Hajduk Split", LEAGUE_HNL, "Split", 1911, "Poljud", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Rijeka", LEAGUE_HNL, "Rijeka", 1906, "Rujevica", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Osijek", LEAGUE_HNL, "Osijek", 1947, "Opus Arena", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Lokomotiva", LEAGUE_HNL, "Zagreb", 1914, "Kranjceviceva", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Slaven Belupo", LEAGUE_HNL, "Koprivnica", 1907, "Ivan Kusek Apas", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Istra 1961", LEAGUE_HNL, "Pula", 1948, "Aldo Drosina", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Varazdin", LEAGUE_HNL, "Varazdin", 1931, "Varazdin Stadium", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Gorica", LEAGUE_HNL, "Velika Gorica", 2009, "Radnik", 0, 0, 0, 0, 0, 0},
        {getNextClubId(), "Sibenik", LEAGUE_HNL, "Sibenik", 1932, "Subicevac", 0, 0, 0, 0, 0, 0}};
    Match demoMatches[] = {
        {getNextMatchId(), demoClubs[0].id, demoClubs[13].id, 2, 1, "2026-04-21", 1},
        {getNextMatchId(), demoClubs[34].id, demoClubs[24].id, 3, 0, "2026-04-20", 1},
        {getNextMatchId(), demoClubs[96].id, demoClubs[97].id, 1, 1, "2026-05-15", 0},
        {getNextMatchId(), demoClubs[74].id, demoClubs[84].id, 2, 2, "2026-05-11", 1}};
    size_t i = 0U;
    size_t clubSize = sizeof(demoClubs) / sizeof(demoClubs[0]);
    size_t matchSize = sizeof(demoMatches) / sizeof(demoMatches[0]);

    for (i = 0U; i < clubSize; ++i)
    {
        if (!addClub(&demoClubs[i]))
        {
            printf("Neuspjesno dodavanje demo kluba: %s\n", demoClubs[i].name);
        }
    }
    for (i = 0U; i < matchSize; ++i)
    {
        if (!addMatch(&demoMatches[i]))
        {
            printf("Neuspjesno dodavanje demo utakmice ID=%d\n", demoMatches[i].id);
        }
    }
    printf("Demo podaci su umetnuti (Insert dio CRUID-a).\n");
}

void backupDataFlow(void)
{
    if (copyFile(g_appConfig.clubsFile, g_appConfig.clubsBackupFile) &&
        copyFile(g_appConfig.matchesFile, g_appConfig.matchesBackupFile))
    {
        printf("Backup uspjesno napravljen.\n");
        return;
    }
    printf("Backup nije uspio.\n");
}

void restoreDataFlow(void)
{
    if (copyFile(g_appConfig.clubsBackupFile, g_appConfig.clubsFile) &&
        copyFile(g_appConfig.matchesBackupFile, g_appConfig.matchesFile))
    {
        printf("Restore iz backup datoteka je uspjesan.\n");
        return;
    }
    printf("Restore nije uspio.\n");
}

void clearAllDataFlow(void)
{
    if (!readYesNo("Sigurno obrisi sve datoteke podataka (da/ne): "))
    {
        printf("Operacija otkazana.\n");
        return;
    }
    if (remove(g_appConfig.clubsFile) != 0)
    {
        printAppError("clearAll/remove clubs");
    }
    if (remove(g_appConfig.matchesFile) != 0)
    {
        printAppError("clearAll/remove matches");
    }
    ensureDataFiles();
    printf("Podaci ocisceni.\n");
}
