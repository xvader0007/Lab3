#ifndef LAB3_ARRAY_DEQUE_H
#define LAB3_ARRAY_DEQUE_H

#include "deque.h"
#include "mutable_array_sequence.h"

template<typename T>
class ArrayDeque : public Deque<T> {
private:
    Sequence<T>* seq;

    void removeFirst()
    {
        int len = seq->GetLen();

        if (len == 1)
        {
            delete seq;
            seq = new MutableArraySequence<T>();
        }
        else
        {
            Sequence<T>* newSeq = seq->GetSubsequence(1, len - 1);
            delete seq;
            seq = newSeq;
        }
    }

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
    ArrayDeque() { seq = new MutableArraySequence<T>(); }
    ~ArrayDeque() override { delete seq; }

    void PushFront(const T& item) override { seq->Prepend(item); }
    void PushBack(const T& item) override { seq->Append(item); }

    T PopFront() override
    {
        if (IsEmpty()) throw std::out_of_range("Deque is empty");

        T item = seq->GetFirst();
        removeFirst();

        return item;
    }

    T PopBack() override
    {
        if (IsEmpty()) throw std::out_of_range("Deque is empty");

        T item = seq->GetLast();
        removeLast();

        return item;
    }

    T PeekFront() const override
    {
        if (IsEmpty()) throw std::out_of_range("Deque is empty");

        return seq->GetFirst();
    }

    T PeekBack() const override
    {
        if (IsEmpty()) throw std::out_of_range("Deque is empty");

        return seq->GetLast();
    }

    bool IsEmpty() const override { return seq->GetLen() == 0; }
    int GetCount() const override { return seq->GetLen(); }

    Sequence<T>* Map(T (*f)(T)) const override { return seq->Map(f); }
    T Reduce(T (*f)(T, T), T init) const override { return seq->Reduce(f, init); }
    Sequence<T>* Where(bool (*pred)(T)) const override { return seq->Where(pred); }
};

#endif // LAB3_ARRAY_DEQUE_H