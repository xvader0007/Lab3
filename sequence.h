#ifndef LAB2_SEQUENCE_H
#define LAB2_SEQUENCE_H

#include <string>
#include <tuple>
#include "i_collection.h"
#include "option.h"
#include "linked_list.h"
#include "list_sequence.h"
#include "array_sequence.h"
#include "ienumerable.h"

template<class T> class ArraySequence;

template<class T>
class Sequence : public ICollection<T>, public IEnumerable<T>
{
public:
    virtual Sequence<T>* Instance() = 0;
    virtual ~Sequence() = default; //деструктор для полиморфизма

    virtual Sequence<T>* CreateFromData(T* data, int size) const = 0;

    //-------геттеры-------
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(int index) const = 0;
    virtual Sequence<T>* GetSubsequence(int start, int end) const = 0;
    virtual int GetLen() const = 0;
    virtual const T& operator[](int index) const = 0;

    //операции
    virtual Sequence<T>* Append(T object) = 0;
    virtual Sequence<T>* Prepend(T object) = 0;
    virtual Sequence<T>* InsertAt(T object, int index) = 0;
    virtual Sequence<T>* Concat(Sequence<T>* other) const = 0;
    virtual T& operator[](int index) = 0;

    int GetCount() const override
    {
        return static_cast<int>(this->GetLen());
    }

    //создание копии объекта
    virtual Sequence<T>* Clone() const = 0;

    Sequence<T>* Map(T (*f)(T)) const
    {
        if(this->GetLen() == 0)
        {
            return this->CreateFromData(nullptr, 0);
        }

        T* results = new T[this->GetLen()];
        IEnumerator<T>* it = this->GetEnumerator();
        int i = 0;

        while(it->MoveNext())
        {
            results[i++] = f(it->GetCurrent());
        }

        delete it;

        Sequence<T>* result = this->CreateFromData(results, this->GetLen());
        delete[] results;

        return result;
    }

    T Reduce(T (*f)(T, T), T init) const
    {
        T acc = init;
        IEnumerator<T>* it = this->GetEnumerator();

        while(it->MoveNext())
        {
            acc = f(acc, it->GetCurrent());
        }

        delete it;

        return acc;
    }

    //option + try
    Option<T> TryGet(int index) const
    {
        if(index < 0 || index >= this->GetLen())
        {
            return Option<T>::no_exist();
        }

        return Option<T>::exist(this->Get(index));
    }

    Option<T> TryLast() const
    {
        if(this->GetLen() == 0)
        {
            return Option<T>::no_exist();
        }

        return Option<T>::exist(this->GetLast());
    }

    Option<T> TryFind(bool (*pred)(T)) const
    {
        IEnumerator<T>* it = this->GetEnumerator();

        while(it->MoveNext())
        {
            T val = it->GetCurrent();
            if(pred(val))
            {
                delete it;
                return Option<T>::exist(val);
            }
        }

        delete it;
        return Option<T>::no_exist();
    }

    //=====================доп операции==================
    Sequence<T>* Where(bool (*pred)(T)) const
    {
        //считаем количество подходящих элементов
        int count = 0;
        IEnumerator<T>* it = this->GetEnumerator();

        while(it->MoveNext())
        {
            if(pred(it->GetCurrent())) count++;
        }

        delete it;

        //собираем подходящие элементы
        T* filtered = new T[count];
        int indx = 0;
        it = this->GetEnumerator();

        while(it->MoveNext())
        {
            T val = it->GetCurrent();
            if(pred(val)) filtered[indx++] = val;
        }

        delete it;

        Sequence<T>* result = this->CreateFromData(filtered, count);
        delete[] filtered;

        return result;
    }

    template<typename U>
    Sequence<std::tuple<T, U>>* Zip(Sequence<U>* other) const
    {
        if(other == nullptr) throw std::invalid_argument("Zip: nullptr");

        int len1 = this->GetLen();
        int len2 = other->GetLen();
        int min_len = (len1 < len2) ? len1 : len2;

        using Pair = std::tuple<T, U>;
        Pair* pairs = new Pair[min_len];

        for(int i = 0; i < min_len; i++)
        {
            pairs[i] = std::make_tuple(this->Get(i), other->Get(i));
        }

        Sequence<Pair>* result = new ArraySequence<Pair>(pairs, min_len);
        delete[] pairs;

        return result;
    }

    template<typename U>
    Sequence<U>* FlatMap(Sequence<U>* (*f)(T)) const
    {
        if(this->GetLen() == 0)
        {
            return new ListSequence<U>();
        }

        LinkedList<U>* temp = new LinkedList<U>();
        IEnumerator<T>* outerIt = this->GetEnumerator();

        while(outerIt->MoveNext())
        {
            Sequence<U>* inner = f(outerIt->GetCurrent());
            if(inner != nullptr)
            {
                IEnumerator<U>* innerIt = inner->GetEnumerator();
                while(innerIt->MoveNext())
                {
                    temp->Append(innerIt->GetCurrent());
                }
                delete innerIt;
                delete inner;
            }
        }

        delete outerIt;

        Sequence<U>* result = new ListSequence<U>(*temp);
        delete temp;

        return result;
    }

    virtual IEnumerator<T>* GetEnumerator() const = 0;
};

#endif //LAB2_SEQUENCE_H
