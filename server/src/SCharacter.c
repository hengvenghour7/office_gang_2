#include "SCharacter.h"
#include <stdio.h>
#include <stdlib.h>
#include <networkHelpers.h>
#include <string.h>

SCharacter createCharacter(int onlineID, SVector2 pos, bool isActive)
{
    SCharacter character = {
        .onlineID = onlineID,
        .isActive = isActive,
        .pos = pos,
        .playerHistory = (PlayerHistory){0}
    };
    return character;
};
char* getCharacterDataAsString(SCharacter* character)
{
    char* stringData = malloc(100);
    stringData = "";
    stringData += character->pos.x;
    return stringData;
}
void recordCharacterSnapShot(SCharacter* character, PlayerSnapshot snapshot)
{
    character->playerHistory.history[character->playerHistory.currentIndex] = snapshot;
    character->playerHistory.currentIndex++;
    if (character->playerHistory.currentIndex > HISTORY_SIZE)
    {
        character->playerHistory.currentIndex = 0;
    }
}
PlayerSnapshot* retrievedCharacterSnapShop(SCharacter* character, double timeStamp)
{
    double beforeTimeStamp, afterTimeStamp;
    for (int i = 0; i < HISTORY_SIZE; i++)
    {
        PlayerSnapshot* currentSnapshot = &character->playerHistory.history[i];
        if (currentSnapshot->timeStamp == timeStamp) return currentSnapshot;
        beforeTimeStamp = currentSnapshot->timeStamp;
        if ((i + 1) >= HISTORY_SIZE) return currentSnapshot;
        afterTimeStamp = character->playerHistory.history[i + 1].timeStamp;
        // if (timeStamp > afterTimeStamp) return &character->playerHistory.history[i + 1];
        if (timeStamp < afterTimeStamp && timeStamp >= currentSnapshot->timeStamp)
        {
            return &character->playerHistory.history[i];
        }
    }
    return NULL;
}
void updateCharacter(SCharacter* character, SVector2 pos, enum SCharacterState state, enum SCharacterDirection direction, double timeStamp)
{
    PlayerSnapshot snapshot = {timeStamp, pos};
    recordCharacterSnapShot(character, snapshot);
    character->pos = pos;
    character->characterState = state;
    character->characterDirection = direction;
    
}
char* getCharacterSnapshotsAsString(SCharacter* character)
{
    PlayerHistory* PHistory = &character->playerHistory;
    char* s = malloc(1024);
    s[0] = '\0';
    int i = 0;
    while (i < HISTORY_SIZE)
    {
        PlayerSnapshot snapshot = PHistory->history[i];
        addIntToString(s, snapshot.pos.x);
        strcat(s, ",");
        addIntToString(s, snapshot.pos.y);
        strcat(s, ",");
        addIntToString(s, snapshot.timeStamp);
        if (i != HISTORY_SIZE - 1)
        {
            strcat(s, ",");
        }
        i++;
    }
    return s;
}
