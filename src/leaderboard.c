#include <stdio.h>
#include <stdlib.h>
#include "leaderboard.h"

int fileExists(const char *filename) {
	FILE *file;
	if (fopen_s(&file, filename, "r")) {
		return 0;
	}
	fclose(file);
	return 1;
}
void createFile(const char* filename) {
	FILE* fp;
	fopen_s(&fp, filename, "w");
	fclose(fp);
}

Leaderboard createLeaderboard() {
	Leaderboard leaderboard;
	leaderboard._capacity = 10;
	leaderboard.itemsCount = 0;
	leaderboard.entries = malloc(sizeof(LeaderboardEntry) * 10);
	return leaderboard;
}
int leaderboardEntryComparator(const void *a, const void *b) {
	LeaderboardEntry *entryA = (LeaderboardEntry *) a;
	LeaderboardEntry *entryB = (LeaderboardEntry *) b;

	return entryB->score - entryA->score;
}

int addEntry(Leaderboard *leaderboard, LeaderboardEntry entry) {
	if (leaderboard->itemsCount == leaderboard->_capacity) {
		void *result = realloc(leaderboard->entries, leaderboard->_capacity * 2 * sizeof(LeaderboardEntry));
		if (result == NULL) {
			return 0;
		}
		leaderboard->entries = result;
		leaderboard->_capacity *= 2;
	}
	leaderboard->entries[leaderboard->itemsCount++] = entry;
	return 1;
}
Leaderboard getLeaderboard() {

	FILE *fp;

	if(!fileExists(LEADERBOARD_FILE)){
		createFile(LEADERBOARD_FILE);
	}

	if (fopen_s(&fp, LEADERBOARD_FILE, "r")) {
		printf("Error opening file leaderboard!\n");
		return (Leaderboard) {0};
	}

	LeaderboardEntry entry;
	Leaderboard leaderboard = createLeaderboard();

	while (fscanf_s(fp, "%s %d\n", entry.name, MAX_NICKNAME_LEN, &entry.score) != EOF) {
		addEntry(&leaderboard, entry);
	}

	fclose(fp);
	qsort(leaderboard.entries, leaderboard.itemsCount, sizeof(LeaderboardEntry), leaderboardEntryComparator);

	return leaderboard;
}

void insertLeaderboardEntry(LeaderboardEntry entry) {

	FILE *fp;
	if(!fileExists(LEADERBOARD_FILE)){
		createFile(LEADERBOARD_FILE);
	}

	if (fopen_s(&fp, LEADERBOARD_FILE, "a")) {
		printf("Error opening file leaderboard!\n");
		return;
	}
	fprintf(fp, "%s %d\n", entry.name, entry.score);
	fclose(fp);
}


void destroyLeaderboard(Leaderboard* leaderboard) {
	free(leaderboard->entries);
	leaderboard->entries = NULL;
	leaderboard->itemsCount = 0;
	leaderboard->_capacity = 0;
}