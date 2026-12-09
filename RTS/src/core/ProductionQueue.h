#ifndef RTS_PRODUCTIONQUEUE_H
#define RTS_PRODUCTIONQUEUE_H

// Очередь одинаковых заказов: считает время, тип юнита решает здание.
class ProductionQueue
{
public:
    ProductionQueue(float timePerItem, int capacity);
    bool enqueue();            // false, если очередь полна
    bool update(float dt);     // true в кадр, когда очередной заказ готов
    int size() const { return queued_; }
    float progress() const;    // 0..1 для текущего заказа
private:
    float timePerItem_;
    int capacity_;
    int queued_ = 0;
    float timer_ = 0.f;
};

#endif