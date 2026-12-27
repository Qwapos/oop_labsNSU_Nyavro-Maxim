#ifndef RTS_AICONTROLLER_H
#define RTS_AICONTROLLER_H
#include "core/PlayerId.h"

class GameWorld;

// Простой противник: играет теми же командами мира, что и человек.
class AiController
{
public:
    explicit AiController(PlayerId me);
    void update(float dt, GameWorld& world);
private:
    void think(GameWorld& world);

    static constexpr float kThinkInterval = 1.f;   // секунд между решениями
    static constexpr int kWantedWorkers = 4;
    static constexpr int kWaveSize = 5;            // сколько бойцов нужно для атаки

    PlayerId me_;
    float timer_ = 0.f;
    bool attacking_ = false;    // включился один раз и остаётся включённым
    bool nextArcher_ = false;   // чередуем солдат и стрелков
};

#endif