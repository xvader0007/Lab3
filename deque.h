#ifndef LAB3_DEQUE_H
#define LAB3_DEQUE_H

#include "sequence.h"

template<typename T>
class Deque {
public:
    virtual void PushFront(const T& item) = 0;
    virtual void PushBack(const T& item) = 0;
    virtual T PopFront() = 0;
    virtual T PopBack() = 0;
    virtual T PeekFront() const = 0;
    virtual T PeekBack() const = 0;
    virtual bool IsEmpty() const = 0;
    virtual int GetCount() const = 0;

    virtual Sequence<T>* Map(T (*f)(T)) const = 0;
    virtual T Reduce(T (*f)(T, T), T init) const = 0;
    virtual Sequence<T>* Where(bool (*pred)(T)) const = 0;

    virtual ~Deque() = default;
};

#endif // LAB3_DEQUE_H