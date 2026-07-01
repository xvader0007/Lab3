#ifndef LAB3_LIST_QUEUE_H
#define LAB3_LIST_QUEUE_H

#include "queue.h"
#include "mutable_list_sequence.h"

template<typename T>
class ListQueue : public Queue<T> {
private:
    Sequence<T>* seq;

    void _removeFirst()
    {
        int len = seq->GetLen();

        if (len == 1)
        {
            delete seq;
            seq = new MutableListSequence<T>();
        }
        else
        {
            Sequence<T>* newSeq = seq->GetSubsequence(1, len - 1);
            delete seq;
            seq = newSeq;
        }
    }

public:
    ListQueue() { seq = new MutableListSequence<T>(); }
    ~ListQueue() override { delete seq; }

    void Enqueue(const T& item) override { seq->Append(item); }

    T Dequeue() override
    {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");

        T item = seq->GetFirst();
        _removeFirst();
        return item;
    }

    T Peek() const override
    {
        if (IsEmpty()) throw std::out_of_range("Queue is empty");

        return seq->GetFirst();
    }

    bool IsEmpty() const override { return seq->GetLen() == 0; }
    int GetCount() const override { return seq->GetLen(); }

    Sequence<T>* Map(T (*f)(T)) const override { return seq->Map(f); }
    T Reduce(T (*f)(T, T), T init) const override { return seq->Reduce(f, init); }
    Sequence<T>* Where(bool (*pred)(T)) const override { return seq->Where(pred); }
};

#endif // LAB3_LIST_QUEUE_H