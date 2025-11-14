#pragma once

#include <cstddef>
#include <memory_resource>
#include <list>


/*
Методы которые надо переопределить из библиотеки <memory_resource>:
  protected:
    void*
    do_allocate(size_t __bytes, size_t __alignment) override;

    void
    do_deallocate(void* __p, size_t __bytes, size_t __alignment) override;

    bool
    do_is_equal(const memory_resource& __other) const noexcept override
    { return this == &__other; }
*/

class CustomAllocator: public std::pmr::memory_resource
{
    private:
        struct MemoryBlock
        {
            void* ptr{nullptr}; // указатель на блок памяти
            size_t size{0}; // размер блока 
            size_t alignment{0}; // выраванивание блока
            bool free; // флаг, который показывает свободен ли блок или нет
        };

        std::list<MemoryBlock> allocated_blocks; 

    protected:
        // аллокатор выделения памяти под блок
        void* do_allocate(size_t bytes, size_t alignment) override; 
        // деаллокатор очистки памяти из блока, при этом блок не будет удалён из условия задания:
        // - memory_resource должен позволять переиспользовать освобождаемую память (освобожденную ранее с помощью do_deallocate) 
        void do_deallocate(void* pointer, size_t bytes, size_t alignment) override; 
        // проверка на то что, относятся ли аллокаторы к одной области памяти
        bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
        
    public:
        // функция для печати информации о выделенных блоках памяти
        void print_allocated_blocks() const;
        
        CustomAllocator(const CustomAllocator&) = delete;
        CustomAllocator& operator=(const CustomAllocator&) = delete;
        
        CustomAllocator() = default;
        ~CustomAllocator();
};