#ifndef LAB3_QUEUE_H
#define LAB3_QUEUE_H

#include "sequence.h"

template<typename T>
class Queue {
public:
    virtual void Enqueue(const T& item) = 0;
    virtual T Dequeue() = 0;
    virtual T Peek() const = 0;
    virtual bool IsEmpty() const = 0;
    virtual int GetCount() const = 0;

    virtual Sequence<T>* Map(T (*f)(T)) const = 0;
    virtual T Reduce(T (*f)(T, T), T init) const = 0;
    virtual Sequence<T>* Where(bool (*pred)(T)) const = 0;

    virtual ~Queue() = default;
};

#endif // LAB3_QUEUE_H