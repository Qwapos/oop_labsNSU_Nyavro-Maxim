#ifndef RTS_WORKER_H
#define RTS_WORKER_H
#include "core/CrystalId.h"
#include "core/Unit.h"

class Worker : public Unit
{
public:
    // basePoint: временная замена настоящей базе
    Worker(Vec2 pos, PlayerId owner, ObjectId base);
    void gather(CrystalId crystal);
private:
    ObjectId base_;
};

#endif