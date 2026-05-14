#ifndef STORAGE_H
#define STORAGE_H

#include "models.h"

int ensureDataFiles(void);

int loadClubs(Club **clubs, size_t *count);
int saveClubs(const Club *clubs, size_t count);
int addClub(const Club *club);
int updateClubById(int id, const Club *updatedClub);
int deleteClubById(int id);
int getNextClubId(void);

int loadMatches(Match **matches, size_t *count);
int saveMatches(const Match *matches, size_t count);
int addMatch(const Match *matchItem);
int updateMatchById(int id, const Match *updatedMatch);
int deleteMatchById(int id);
int getNextMatchId(void);

#endif
