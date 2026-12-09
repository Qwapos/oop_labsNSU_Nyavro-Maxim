#include "core/ProductionQueue.h"

ProductionQueue::ProductionQueue(float timePerItem, int capacity)
    : timePerItem_(timePerItem), capacity_(capacity) {}

bool ProductionQueue::enqueue()
{
    if (queued_ >= capacity_) return false;
    ++queued_;
    return true;
}

bool ProductionQueue::update(const float dt)
{
    if (queued_ == 0) return false;
    timer_ += dt;
    if (timer_ < timePerItem_) return false;
    timer_ = 0.f;
    --queued_;
    return true;
}

float ProductionQueue::progress() const
{
    return queued_ == 0 ? 0.f : timer_ / timePerItem_;
}