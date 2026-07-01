#ifndef LAB2_IMMUTABLE_ARRAY_SEQUENCE_H
#define LAB2_IMMUTABLE_ARRAY_SEQUENCE_H

#include "array_sequence.h"

template<class T>
class ImmutableArraySequence : public ArraySequence<T>
{
public:
    using ArraySequence<T>::ArraySequence;

    Sequence<T>* Instance() override {
        return this->Clone();
    }

    Sequence<T>* Clone() const override {
        return new ImmutableArraySequence<T>(*this);
    }

    Sequence<T>* CreateFromData(T* data, int size) const override
    {
        if(size == 0) return new ImmutableArraySequence<T>();
        return new ImmutableArraySequence<T>(data, size);
    }

    // Деструктор
    ~ImmutableArraySequence() override = default;
};

#endif