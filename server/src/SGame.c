#include "SGame.h"
#include <networkHelpers.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

SGame createGame ()
{
    SGame game = {
        .allPlayers = {0},
    };
    int index = 0;
    while (index < MAX_PLAYERS)
    {
        game.allPlayers[index] = createCharacter(0, (SVector2){0, 0}, false);
        index++;
    }
    
    return game;
}
char* getGameDataAsString(SGame* game)
{
    char* s = malloc(2048);
    s[0] = '\0';
    int index = 0;
    while (index < MAX_PLAYERS)
    {
        SCharacter* p = &game->allPlayers[index];
        addIntToString(s, p->onlineID);
        strcat(s, ",");
        addIntToString(s, p->pos.x);
        strcat(s, ",");
        addIntToString(s, p->pos.y);
        strcat(s, ",");
        addIntToString(s, p->characterState);
        strcat(s, ",");
        index++;
    }
    return s;
}
void addSPlayer(SGame* game, int onlineID)
{
    int i = 0;
    while (i < MAX_PLAYERS)
    {
        if (!game->allPlayers[i].isActive)
        {
            game->allPlayers[i] = createCharacter(onlineID, (SVector2){onlineID * 20, 0}, true);
            return;
        }
        i++;
    }
}
void updateSPlayers(SGame* game, int onlineID, int x, int y, int state, double timeStamp, double latency)
{
    int i = 0;
    while (i < MAX_PLAYERS)
    {
        SCharacter* p =  &game->allPlayers[i];
        if (!p->isActive || p->onlineID != onlineID) {
            i++;
            continue;
        }
        p->pos.x = p->pos.x + x * 10;
        p->pos.y = p->pos.y + y * 10;
        i++;
        PlayerHistory* p_history = &p->playerHistory;
        p_history->currentIndex = p_history->currentIndex + 1;
        if (p_history->currentIndex >= HISTORY_SIZE)
        {
            // printf("index is not increa");
            p_history->currentIndex = 0;
        }
        p_history->history[p_history->currentIndex] = 
        (PlayerSnapshot){
            .pos = p->pos, 
            .timeStamp = timeStamp
        };
        p->characterState = state;
        if (state == 0)
        {
            // printf("checking old record at ... %f \n", timeStamp);
            PlayerSnapshot* checkSnapShot = retrievedCharacterSnapShop(p, timeStamp - latency);
            // printf("player location is %d %d at %f \n", checkSnapShot->pos.x, checkSnapShot->pos.y, checkSnapShot->timeStamp);
        }
        char* snapshotStr = getCharacterSnapshotsAsString(p);
        // printf("snapp %s \n", snapshotStr);
        free(snapshotStr);
        // printf("increase indexx \n");     
        // printf("time stamp updated %d \n", p_history->currentIndex);
        
    }
}
