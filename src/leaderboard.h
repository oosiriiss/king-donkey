
#ifndef DONKEY_KONG_LEADERBOARD_H
#define DONKEY_KONG_LEADERBOARD_H
#include "constants.h"

#define LEADERBOARD_FILE "leaderboard.txt"

typedef struct LeaderboardEntry_t {
	char name[MAX_NICKNAME_LEN];
	int score;
}LeaderboardEntry;

typedef struct Leaderboard_t {
	LeaderboardEntry *entries;
	int itemsCount;
	int _capacity;


} Leaderboard;


Leaderboard getLeaderboard();

void insertLeaderboardEntry(LeaderboardEntry entry);

void destroyLeaderboard(Leaderboard *leaderboard);


#endif //DONKEY_KONG_LEADERBOARD_H
