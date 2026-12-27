#ifndef RTS_BUILDING_H
#define RTS_BUILDING_H
#include "core/CellPos.h"
#include "core/GameObject.h"

class Building : public GameObject
{
public:
    ObjectKind kind() const override { return ObjectKind::Building; }
    CellPos topLeft() const { return topLeft_; }
    int sizeCells() const { return size_; }
    virtual int supplyProvided() const { return 0; }   // сколько юнитов "вмещает" здание
    virtual int queuedUnits() const { return 0; }      // сколько заказов в очереди
protected:
    Building(CellPos topLeft, int sizeCells, float health, PlayerId owner);
private:
    CellPos topLeft_;
    int size_;
};

#endif