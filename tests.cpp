#include <iostream>
#include <cassert>
#include "sequence.h"
#include "option.h"
#include "mutable_array_sequence.h"
#include "immutable_array_sequence.h"
#include "stack.h"
#include "array_stack.h"
#include "list_stack.h"
#include "queue.h"
#include "array_queue.h"
#include "list_queue.h"
#include "deque.h"
#include "array_deque.h"
#include "list_deque.h"

int double_value(int x) { return x * 2; }
int sum_accumulator(int acc, int x) { return acc + x; }
bool is_even(int x) { return x % 2 == 0; }

Sequence<int>* duplicate_element(int x) {
    int* data = new int[2]{x, x + 10};
    return new ArraySequence<int>(data, 2);
}

void test_basic_append_get()
{
    int arr[] = {10, 20, 30};
    Sequence<int>* seq = new MutableArraySequence<int>(arr, 3);

    assert(seq->GetLen() == 3 && "Неверная длина");
    assert(seq->Get(0) == 10 && "Get(0) неверно");
    assert(seq->Get(2) == 30 && "Get(2) неверно");

    seq->Append(40);
    assert(seq->GetLen() == 4 && "Неверная длина после добавления элемента");
    assert(seq->Get(3) == 40 && "Get(3) неверно");

    delete seq;
}

void test_operator()
{
    int arr[] = {5, 10 ,15};
    MutableArraySequence<int> seq(arr, 3);

    assert(seq[1] == 10 && "Чтение провалено");

    seq[1] = 999;
    assert(seq[1] == 999 && "Запись провалена");
}

void test_immutable()
{
    int arr[] = {1, 2, 3};
    Sequence<int>* original = new ImmutableArraySequence<int>(arr, 3);

    Sequence<int>* mod = original->Append(4);

    assert(original->GetLen() == 3 && "Оригинал изменен");
    assert(original->Get(0) == 1 && "Исходные данные изменены");

    assert(mod->GetLen() == 4 && "Неправильно измененная длина");
    assert(mod->Get(3) == 4 && "Неправильно измененные данные");

    delete original;
    delete mod;
}

void test_map()
{
    int arr[] = {1, 2, 3};
    Sequence<int>* seq = new ArraySequence<int>(arr, 3);

    Sequence<int>* doubled = seq->Map(&double_value);

    assert(doubled->GetLen() == 3 && "Неверная длина Map");
    assert(doubled->Get(0) == 2 && "неверный элемент 0 Map");
    assert(doubled->Get(1) == 4 && "неверный элемент 1 Map");
    assert(doubled->Get(2) == 6 && "неверный элемент 2 Map");

    delete seq;
    delete doubled;
}

void test_reduce()
{
    int arr[] = {1, 2, 3, 4};
    Sequence<int>* seq = new ListSequence<int>(arr, 4);

    int sum = seq->Reduce(&sum_accumulator, 0);

    assert(sum == 10 && "Неправильная сумма Reduce");

    delete seq;
}

void test_where()
{
    int arr[] = {1, 2, 3, 4, 5};
    Sequence<int>* seq = new ArraySequence<int>(arr, 5);

    Sequence<int>* res = seq->Where(&is_even);

    assert(res->GetLen() == 2 && "Неверная длина Where");
    assert(res->Get(0) == 2 && "Неверный элемент 0 Where");
    assert(res->Get(1) == 4 && "Неверный элемент 0 Where");

    delete seq;
    delete res;
}

void test_zip()
{
    int nums[] = {1, 2};
    std::string strs[] = {"A", "B"};

    Sequence<int>* s1 = new ArraySequence<int>(nums, 2);
    Sequence<std::string>* s2 = new ArraySequence<std::string>(strs, 2);

    auto* zipped = s1->Zip(s2);

    assert(zipped->GetLen() == 2 && "Неверная длина Zip");

    auto pair = zipped->Get(0);
    assert(std::get<0>(pair) == 1 && "Первая пара 0 неверна");
    assert(std::get<1>(pair) == "A" && "Вторая пара 0 неверна");

    auto pair1 = zipped->Get(1);
    assert(std::get<0>(pair1) == 2 && "Первая пара 1 неверна");
    assert(std::get<1>(pair1) == "B" && "Вторая пара 1 неверна");

    delete s1;
    delete s2;
    delete zipped;
}

void test_flatmap()
{
    int arr[] = {1, 2};
    Sequence<int>* seq = new ArraySequence<int>(arr, 2);

    auto* result = seq->FlatMap<int>(&duplicate_element);

    assert(result->GetLen() == 4 && "FlatMap неверная длина");
    assert(result->Get(0) == 1 && "FlatMap элемент 0 неверный");
    assert(result->Get(1) == 11 && "FlatMap элемент 1 неверный");
    assert(result->Get(2) == 2 && "FlatMap элемент 2 неверный");
    assert(result->Get(3) == 12 && "FlatMap элемент 3 неверный");

    delete seq;
    delete result;
}

void test_exception()
{
    int arr[] = {1};
    Sequence<int>* seq = new ArraySequence<int>(arr, 1);

    bool thrown = false;
    try
    {
        seq->Get(100);
    }
    catch(const std::out_of_range&)
    {
        thrown = true;
    }

    assert(thrown && "Исключение не генерируется при недопустимом индексе");

    delete seq;
}

void single_test(const std::string& name, void (*test_f)())
{
    std::cout << "# " << name << " ";
    std::cout.flush(); //чтобы тест появился сразу

    test_f();

    std::cout << "Passed!" << std::endl;
}

void test_get_out_of_bounds()
{
    int arr[] = {1, 2, 3};
    Sequence<int>* seq = new ArraySequence<int>(arr, 3);

    bool thrown = false;
    try { seq->Get(10); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "Get(10) должен выбрасывать out_of_range");

    thrown = false;
    try { seq->Get(-1); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "Get(-1) должен выбрасывать out_of_range");

    delete seq;
}

void test_insert_at_invalid_index()
{
    int arr[] = {1, 2, 3};
    Sequence<int>* seq = new ArraySequence<int>(arr, 3);

    bool thrown = false;
    try { seq->InsertAt(999, 100); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "InsertAt с индексом > size должен выбрасывать исключение");

    delete seq;
}

void test_zip_nullptr()
{
    int arr[] = {1, 2, 3};
    Sequence<int>* seq = new ArraySequence<int>(arr, 3);

    bool thrown = false;
    try { seq->Zip<int>(nullptr); } catch (const std::invalid_argument&) { thrown = true; }
    assert(thrown && "Zip(nullptr) должен выбрасывать invalid_argument");

    delete seq;
}

void test_reduce_empty_sequence()
{
    // Создаём пустую последовательность
    int empty[] = {};
    Sequence<int>* seq = new ArraySequence<int>(empty, 0);

    int result = seq->Reduce(&sum_accumulator, 42);
    assert(result == 42 && "Reduce на пустой последовательности должен вернуть начальное значение");

    delete seq;
}

void test_try_get_invalid_index()
{
    int arr[] = {1, 2, 3};
    Sequence<int>* seq = new ArraySequence<int>(arr, 3);

    Option<int> opt = seq->TryGet(100);

    assert(!opt.is_exist() && "TryGet(100) должен вернуть None");
    assert(opt.Value_or(-999) == -999 && "ValueOr должен вернуть значение по умолчанию");

    delete seq;
}

void test_get_first_last_empty()
{
    int empty[] = {};
    Sequence<int>* seq = new ArraySequence<int>(empty, 0);

    bool thrown = false;
    try { seq->GetFirst(); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "GetFirst на пустой последовательности должен выбрасывать исключение");

    thrown = false;
    try { seq->GetLast(); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "GetLast на пустой последовательности должен выбрасывать исключение");

    delete seq;
}

void test_stack_push_pop()
{
    Stack<int>* stack = new ArrayStack<int>();

    stack->Push(10);
    stack->Push(20);
    stack->Push(30);

    assert(stack->GetCount() == 3 && "Неверный размер стека");
    assert(stack->Pop() == 30 && "Pop должен вернуть 30");
    assert(stack->Pop() == 20 && "Pop должен вернуть 20");
    assert(stack->Pop() == 10 && "Pop должен вернуть 10");
    assert(stack->IsEmpty() && "Стек должен быть пуст");

    delete stack;
}

void test_stack_peek()
{
    Stack<int>* stack = new ListStack<int>();

    stack->Push(100);
    stack->Push(200);

    assert(stack->Peek() == 200 && "Peek должен вернуть 200");
    assert(stack->GetCount() == 2 && "Peek не должен изменять размер");

    delete stack;
}

void test_stack_empty_pop_exception()
{
    Stack<int>* stack = new ArrayStack<int>();

    bool thrown = false;
    try {
        stack->Pop();
    } catch (const std::out_of_range&) {
        thrown = true;
    }

    assert(thrown && "Pop из пустого стека должен выбрасывать исключение");

    delete stack;
}

void test_stack_empty_peek_exception()
{
    Stack<int>* stack = new ListStack<int>();

    bool thrown = false;
    try {
        stack->Peek();
    } catch (const std::out_of_range&) {
        thrown = true;
    }

    assert(thrown && "Peek из пустого стека должен выбрасывать исключение");

    delete stack;
}

void test_stack_map_reduce()
{
    Stack<int>* stack = new ArrayStack<int>();
    stack->Push(1);
    stack->Push(2);
    stack->Push(3);

    Sequence<int>* mapped = stack->Map(&double_value);
    assert(mapped->GetLen() == 3 && "Map должен вернуть 3 элемента");

    int sum = stack->Reduce(&sum_accumulator, 0);
    assert(sum == 6 && "Reduce должен вернуть сумму 1+2+3=6");

    delete stack;
    delete mapped;
}

void test_queue_enqueue_dequeue()
{
    Queue<int>* queue = new ArrayQueue<int>();

    queue->Enqueue(10);
    queue->Enqueue(20);
    queue->Enqueue(30);

    assert(queue->GetCount() == 3 && "Неверный размер очереди");
    assert(queue->Dequeue() == 10 && "Dequeue должен вернуть 10 (FIFO)");
    assert(queue->Dequeue() == 20 && "Dequeue должен вернуть 20");
    assert(queue->Dequeue() == 30 && "Dequeue должен вернуть 30");
    assert(queue->IsEmpty() && "Очередь должна быть пуста");

    delete queue;
}

void test_queue_peek()
{
    Queue<int>* queue = new ListQueue<int>();

    queue->Enqueue(100);
    queue->Enqueue(200);

    assert(queue->Peek() == 100 && "Peek должен вернуть 100 (первый элемент)");
    assert(queue->GetCount() == 2 && "Peek не должен изменять размер");

    delete queue;
}

void test_queue_empty_dequeue_exception()
{
    Queue<int>* queue = new ArrayQueue<int>();

    bool thrown = false;
    try {
        queue->Dequeue();
    } catch (const std::out_of_range&) {
        thrown = true;
    }

    assert(thrown && "Dequeue из пустой очереди должен выбрасывать исключение");

    delete queue;
}

void test_queue_map_where()
{
    Queue<int>* queue = new ListQueue<int>();
    queue->Enqueue(1);
    queue->Enqueue(2);
    queue->Enqueue(3);
    queue->Enqueue(4);

    Sequence<int>* mapped = queue->Map(&double_value);
    assert(mapped->GetLen() == 4 && "Map должен вернуть 4 элемента");

    Sequence<int>* filtered = queue->Where(&is_even);
    assert(filtered->GetLen() == 2 && "Where должен вернуть 2 четных элемента");

    delete queue;
    delete mapped;
    delete filtered;
}

void test_deque_push_pop_both_ends()
{
    Deque<int>* deque = new ArrayDeque<int>();

    deque->PushFront(10);
    deque->PushBack(20);
    deque->PushFront(5);
    deque->PushBack(30);

    assert(deque->GetCount() == 4 && "Неверный размер дека");
    assert(deque->PopFront() == 5 && "PopFront должен вернуть 5");
    assert(deque->PopBack() == 30 && "PopBack должен вернуть 30");
    assert(deque->PopFront() == 10 && "PopFront должен вернуть 10");
    assert(deque->PopBack() == 20 && "PopBack должен вернуть 20");
    assert(deque->IsEmpty() && "Дек должен быть пуст");

    delete deque;
}

void test_deque_peek()
{
    Deque<int>* deque = new ListDeque<int>();

    deque->PushFront(100);
    deque->PushBack(200);

    assert(deque->PeekFront() == 100 && "PeekFront должен вернуть 100");
    assert(deque->PeekBack() == 200 && "PeekBack должен вернуть 200");
    assert(deque->GetCount() == 2 && "Peek не должен изменять размер");

    delete deque;
}

void test_deque_empty_exceptions()
{
    Deque<int>* deque = new ArrayDeque<int>();

    bool thrown = false;
    try { deque->PopFront(); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "PopFront из пустого дека должен выбрасывать исключение");

    thrown = false;
    try { deque->PopBack(); } catch (const std::out_of_range&) { thrown = true; }
    assert(thrown && "PopBack из пустого дека должен выбрасывать исключение");

    delete deque;
}

void test_deque_reduce()
{
    Deque<int>* deque = new ListDeque<int>();
    deque->PushBack(1);
    deque->PushBack(2);
    deque->PushBack(3);

    int sum = deque->Reduce(&sum_accumulator, 0);
    assert(sum == 6 && "Reduce должен вернуть сумму 1+2+3=6");

    delete deque;
}

void run_tests()
{
    std::cout << "_________Начало тестов_________" << std::endl;

    single_test("Append/Get", test_basic_append_get);
    single_test("Operator[]", test_operator);
    single_test("Immutable", test_immutable);
    single_test("Map", test_map);
    single_test("Reduce", test_reduce);
    single_test("Where", test_where);
    single_test("Zip", test_zip);
    single_test("FlatMap", test_flatmap);
    single_test("Exception", test_exception);

    single_test("Get out of bounds", test_get_out_of_bounds);
    single_test("InsertAt invalid index", test_insert_at_invalid_index);
    single_test("Zip nullptr", test_zip_nullptr);
    single_test("Reduce empty seq", test_reduce_empty_sequence);
    single_test("TryGet invalid index", test_try_get_invalid_index);
    single_test("GetFirst/Last empty", test_get_first_last_empty);

    std::cout << "\n_________Начало тестов Lab 3_________" << std::endl;

    single_test("Stack Push/Pop", test_stack_push_pop);
    single_test("Stack Peek", test_stack_peek);
    single_test("Stack empty Pop exception", test_stack_empty_pop_exception);
    single_test("Stack empty Peek exception", test_stack_empty_peek_exception);
    single_test("Stack Map/Reduce", test_stack_map_reduce);

    single_test("Queue Enqueue/Dequeue", test_queue_enqueue_dequeue);
    single_test("Queue Peek", test_queue_peek);
    single_test("Queue empty Dequeue exception", test_queue_empty_dequeue_exception);
    single_test("Queue Map/Where", test_queue_map_where);

    single_test("Deque Push/Pop both ends", test_deque_push_pop_both_ends);
    single_test("Deque Peek", test_deque_peek);
    single_test("Deque empty exceptions", test_deque_empty_exceptions);
    single_test("Deque Reduce", test_deque_reduce);

    std::cout << "_________Тесты завершены_________" << std::endl << std::endl;
}