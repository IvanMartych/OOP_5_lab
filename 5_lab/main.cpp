#include <iostream>
#include "./include/queue.h"
#include "./include/custom_allocator.h"


struct Person {
    std::string name;
    int age;
    double height;
    Person(const std::string& n, int a, double h): name(n), age(a), height(h){}
};


int main() {
    CustomAllocator memory_resource;
    
    std::cout << "Пример для типа int:" << std::endl;
    Queue<int> int_queue(&memory_resource);
    int_queue.push(10);
    int_queue.push(20);
    int_queue.push(30);
    
    std::cout << "Элементы: ";
    for (const auto& val : int_queue) {
        std::cout << val << " ";
    }
    std::cout << std::endl << std::endl;
    
    std::cout << "Пример очереди с элементом в виде структуры:" << std::endl;
    Queue<Person> person_queue(&memory_resource);
    person_queue.push(Person("Ваня", 25, 1.65));
    person_queue.push(Person("Максим", 30, 1.80));
    
    std::cout << "Элементы: " << std::endl;
    for (const auto& person : person_queue) {
        std::cout << "  " << person.name << ", " << person.age << " лет, " 
                  << person.height << "м" << std::endl;
    }
    
    memory_resource.print_allocated_blocks();
    
    return 0;
}
