# Unrolled Linked List. STL-совместимый контейнер

## Описание

Реализован STL-совместимый контейнер для [UnrolledLinkedList](https://en.wikipedia.org/wiki/Unrolled_linked_list)

Контейнер предоставляет из себя шаблон, праметрезируемый типом хранимых объектов, максимальным количеством элементов в ноде и аллокатором, а так же частично(см ниже) удовлетворяет следующим требованиям к stl-совместимым контейнерам:

  - требования [контейнера](https://en.cppreference.com/w/cpp/named_req/Container)
  - требования [последовательного контейнера](https://en.cppreference.com/w/cpp/named_req/SequenceContainer), кроме
     - emplace
     - assign_range
     - emplace_front
     - emplace_back
     - prepend_range
     - operator[]
  - требования [контейнера с обратным итератором](https://en.cppreference.com/w/cpp/named_req/ReversibleContainer)
  - требования [контейнера поддерживающего аллокатор](https://en.cppreference.com/w/cpp/named_req/AllocatorAwareContainer)
  - обладает [двунаправленным итератом](https://en.cppreference.com/w/cpp/named_req/BidirectionalIterator)


Помимо этого обладает следующими методами 

| Метод     |  Алгоритмическая сложность        | Гарантии исключений |
| --------  | -------                          | -------             |
| insert    |  O(1) для 1 элемента, O(M) для M |  strong             |
| erase     |  O(1) для 1 элемента, O(M) для M |  noexcept           |
| clear     |  O(N)                            |  noexcept           |
| push_back |  O(1)                            |  strong             |
| pop_back  |  O(1)                            |  noexcept           |
| push_front|  O(1)                            |  strong             |
| pop_front |  O(1)                            |  noexcept           |


## Тесты

Все вышеуказанные требования покрыты тестами, с помощью фреймворка [Google Test](http://google.github.io/googletest).