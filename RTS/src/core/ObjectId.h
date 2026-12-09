#ifndef RTS_OBJECTID_H
#define RTS_OBJECTID_H

struct ObjectId
{
    int value = 0;   // 0 = "объект ещё не в мире"
    bool operator==(const ObjectId&) const = default;
};

#endif //RTS_OBJECTID_H