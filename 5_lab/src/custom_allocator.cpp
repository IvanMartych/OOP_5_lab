#include "../include/custom_allocator.h"
#include <cstddef>
#include <memory_resource>
#include <new>
#include <iostream>

void* CustomAllocator::do_allocate(size_t bytes, size_t alignment) {
    /*
    Сначала пытаемся найти свободный блок подходящего размера и выравнивания
    И если нет подходящего блока, выделяем новый
    */
    for (auto it = allocated_blocks.begin(); it != allocated_blocks.end(); ++it) {
        if (it->free && it->size >= bytes && it->alignment >= alignment) {
            it->free = false;
            return it->ptr;
        }
    }

    
    void* ptr = ::operator new(bytes);

    if (!ptr) {
        throw std::bad_alloc();
    }

    allocated_blocks.push_back({ptr, bytes, alignment, false});
    return ptr;
}

void CustomAllocator::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    // условие: memory_resource должен позволять периспользовать освобождаемую память
    // Следовательно, при освобождении помечаем блок как свободный, чтобы его можно было переиспользовать
    for (auto &block : allocated_blocks) {
        if (block.ptr == ptr && block.size == bytes && block.alignment == alignment) {
            block.free = true;
            return;
        }
    }
}

bool CustomAllocator::do_is_equal(const std::pmr::memory_resource& other) const noexcept{
    return this == &other;
}

void CustomAllocator::print_allocated_blocks() const {
    std::cout << "Всего блоков в списке: " << allocated_blocks.size()<< std::endl;
    
    int block_number = 1;
    for (const auto& block : allocated_blocks) {
        std::cout << " Блок №" << block_number++ << ":" << std::endl;
        std::cout << "Адрес: " << block.ptr << std::endl;
        std::cout << "Размер: " << block.size << " байт" << std::endl;
        std::cout << "Выравнивание: " << block.alignment << " байт" << std::endl;
        std::cout << "Статус: " << (block.free ? "свободен" : "занят") << "\n"<<std::endl;
    }
}

CustomAllocator::~CustomAllocator() {
    // Освобождаем всю оставшуюся память (и свободную, и занятую)
    for (auto& block : allocated_blocks) {
        ::operator delete(block.ptr);
    }
    allocated_blocks.clear();
}