#include "SCharacter.h"
#include <stdio.h>
#include <stdlib.h>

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
        if ((i + 1) > HISTORY_SIZE) return currentSnapshot;
        afterTimeStamp = character->playerHistory.history[i + 1].timeStamp;
        if (timeStamp < afterTimeStamp) return &character->playerHistory.history[i + 1];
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
