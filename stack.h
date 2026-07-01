#ifndef LAB2_STACK_H
#define LAB2_STACK_H

#include "sequence.h"

template<typename T>
class Stack {
public:
    virtual void Push(const T& item) = 0;
    virtual T Pop() = 0;
    virtual T Peek() const = 0;
    virtual bool IsEmpty() const = 0;
    virtual int GetCount() const = 0;

    virtual Sequence<T>* Map(T (*f)(T)) const = 0;
    virtual T Reduce(T (*f)(T, T), T init) const = 0;
    virtual Sequence<T>* Where(bool (*pred)(T)) const = 0;

    virtual ~Stack() = default;
};

#endif //LAB2_STACK_H
