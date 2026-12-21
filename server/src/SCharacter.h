#ifndef SCHARACTER_H
#define SCHARACTER_H

#include <stdbool.h>
#include "SUtilities/SUtilities.h"

#define HISTORY_SIZE 6
typedef struct PlayerSnapshot {
    double timeStamp;
    SVector2 pos;
} PlayerSnapshot;
typedef struct PlayerHistory {
    PlayerSnapshot history[HISTORY_SIZE];
    int currentIndex;
} PlayerHistory;
enum SCharacterState {
    Attacking,
    Idle,
    Walking,
    Running,
};
enum SCharacterDirection {
    Left,
    Right,
    Up,
    Down,
};
typedef struct SCharacter {
    int onlineID;
    bool isActive;
    PlayerHistory playerHistory;
    SVector2 pos;
    enum SCharacterState characterState;
    enum SCharacterDirection characterDirection;
    char* (*getCharacterDataAsString)(struct SCharacter* character);
} SCharacter;

char* getCharacterDataAsString(SCharacter* character);
SCharacter createCharacter(int onlineID, SVector2 pos, bool isActive);
void recordCharacterSnapShot(SCharacter* character, PlayerSnapshot snapshot);
PlayerSnapshot* retrievedCharacterSnapShop(SCharacter* character, double timeStamp);
void updateCharacter(SCharacter* character, SVector2 pos, enum SCharacterState state, enum SCharacterDirection direction, double timeStamp);
char* getCharacterSnapshotsAsString(SCharacter* character);

#endif