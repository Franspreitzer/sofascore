#ifndef SERVICE_H
#define SERVICE_H

#include "models.h"

typedef struct ClubNode
{
    Club value;
    struct ClubNode *next;
} ClubNode;

void showClubs(void);
void createClubFlow(void);
void updateClubFlow(void);
void deleteClubFlow(void);

void showMatches(void);
void createMatchFlow(void);
void updateMatchFlow(void);
void deleteMatchFlow(void);

void showStandingsFlow(void);
void showStatisticsFlow(void);
void insertDemoDataFlow(void);
void backupDataFlow(void);
void restoreDataFlow(void);
void clearAllDataFlow(void);

#endif
