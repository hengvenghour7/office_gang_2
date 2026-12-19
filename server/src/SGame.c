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
void updateSPlayers(SGame* game, int onlineID, int x, int y, double timeStamp)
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
        // PlayerHistory* p_history = &p->playerHistory;
        // p_history->currentIndex = p_history->currentIndex++;
        // p_history->history[p_history->currentIndex] = 
        // (PlayerSnapshot){
        //     .pos = (SVector2){x, y}, 
        //     .timeStamp = timeStamp
        // };
        // if (p_history->currentIndex > HISTORY_SIZE)
        // {
        //     p_history->currentIndex = 0;
        // } else {
        //     p_history->currentIndex = p_history->currentIndex++;
        // }
        printf("time stamp updated");
    }
}