#include "menu.h"
#include "models.h"

#include <stdio.h>
#include <string.h>

AppConfig g_appConfig = {
    "clubs.txt",
    "matches.txt",
    "clubs_backup.txt",
    "matches_backup.txt"};

int main(void)
{
    printf("Pokretanje projekta za pracenje nogometnih statistika...\n");
    runApplication();
    return 0;
}
