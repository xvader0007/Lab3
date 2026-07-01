#ifndef LAB3_ARRAY_STACK_H
#define LAB3_ARRAY_STACK_H

#include "stack.h"
#include "mutable_array_sequence.h"

template<typename T>
class ArrayStack : public Stack<T> {
private:
    Sequence<T>* seq;

    void removeLast()
    {
        int len = seq->GetLen();

        if (len == 1)
        {
            delete seq;
            seq = new MutableArraySequence<T>();
        }
        else
        {
            Sequence<T>* newSeq = seq->GetSubsequence(0, len - 2);
            delete seq;
            seq = newSeq;
        }
    }

public:
    ArrayStack() { seq = new MutableArraySequence<T>(); }
    ~ArrayStack() override { delete seq; }

    void Push(const T& item) override { seq->Append(item); }

    T Pop() override
    {
        if (IsEmpty()) throw std::out_of_range("Stack is empty");
        T item = seq->GetLast();
        removeLast();

        return item;
    }

    T Peek() const override
    {
        if (IsEmpty()) throw std::out_of_range("Stack is empty");

        return seq->GetLast();
    }

    bool IsEmpty() const override { return seq->GetLen() == 0; }
    int GetCount() const override { return seq->GetLen(); }

    Sequence<T>* Map(T (*f)(T)) const override { return seq->Map(f); }
    T Reduce(T (*f)(T, T), T init) const override { return seq->Reduce(f, init); }
    Sequence<T>* Where(bool (*pred)(T)) const override { return seq->Where(pred); }
};

#endif // LAB3_ARRAY_STACK_H