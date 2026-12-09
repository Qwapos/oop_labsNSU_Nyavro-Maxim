#ifndef RTS_PLAYERID_H
#define RTS_PLAYERID_H

struct PlayerId
{
    int value = 0;   // 0 = нейтральный (ничей) объект
    bool operator==(const PlayerId&) const = default;
};

#endif