#include <gtest/gtest.h>
#include "../include/custom_allocator.h"
#include "../include/queue.h"
#include <string>

// Тестовая структура
struct TestPerson {
    std::string name;
    int age;
    double salary;
    
    TestPerson(const std::string& n = "", int a = 0, double s = 0.0)
        : name(n), age(a), salary(s) {}
    
    bool operator==(const TestPerson& other) const {
        return name == other.name && age == other.age && salary == other.salary;
    }
};

// Тесты для CustomAllocator
TEST(FixedMemoryResourceTest, BasicAllocation) {
    CustomAllocator mr;
    
    void* ptr1 = mr.allocate(100, 8);
    ASSERT_NE(ptr1, nullptr);
    
    void* ptr2 = mr.allocate(200, 8);
    ASSERT_NE(ptr2, nullptr);
    ASSERT_NE(ptr1, ptr2);
    
    mr.deallocate(ptr1, 100, 8);
    mr.deallocate(ptr2, 200, 8);
}

TEST(FixedMemoryResourceTest, MemoryReuse) {
    CustomAllocator mr;
    
    void* ptr1 = mr.allocate(100, 8);
    ASSERT_NE(ptr1, nullptr);
    
    mr.deallocate(ptr1, 100, 8);
    
    // Повторное выделение должно переиспользовать освобожденный блок
    void* ptr2 = mr.allocate(100, 8);
    ASSERT_EQ(ptr1, ptr2); // Должен вернуть тот же указатель
}

TEST(FixedMemoryResourceTest, DifferentSizes) {
    CustomAllocator mr;
    
    void* ptr1 = mr.allocate(50, 8);
    mr.deallocate(ptr1, 50, 8);
    
    // Выделение большего размера должно использовать тот же блок
    void* ptr2 = mr.allocate(40, 8);
    ASSERT_EQ(ptr1, ptr2);
}

// Тесты для Queue с простыми типами
TEST(QueueTest, EmptyQueue) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0);
}

TEST(QueueTest, PushAndSize) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    q.push(10);
    EXPECT_FALSE(q.empty());
    EXPECT_EQ(q.size(), 1);
    
    q.push(20);
    q.push(30);
    EXPECT_EQ(q.size(), 3);
}

TEST(QueueTest, FrontElement) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    q.push(42);
    EXPECT_EQ(q.front(), 42);
    
    q.push(100);
    EXPECT_EQ(q.front(), 42); 
}

TEST(QueueTest, PopOperation) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    q.push(1);
    q.push(2);
    q.push(3);
    
    EXPECT_EQ(q.front(), 1);
    q.pop();
    EXPECT_EQ(q.front(), 2);
    EXPECT_EQ(q.size(), 2);
    
    q.pop();
    EXPECT_EQ(q.front(), 3);
    EXPECT_EQ(q.size(), 1);
    
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, PopEmptyThrows) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    EXPECT_THROW(q.pop(), std::runtime_error);
}

TEST(QueueTest, FrontEmptyThrows) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    EXPECT_THROW(q.front(), std::runtime_error);
}

// Тесты итератора
TEST(QueueIteratorTest, BasicIteration) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    q.push(1);
    q.push(2);
    q.push(3);
    
    std::vector<int> result;
    for (auto it = q.begin(); it != q.end(); ++it) {
        result.push_back(*it);
    }
    
    ASSERT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
}

TEST(QueueIteratorTest, RangeBasedFor) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    q.push(10);
    q.push(20);
    q.push(30);
    
    int sum = 0;
    for (const auto& val : q) {
        sum += val;
    }
    
    EXPECT_EQ(sum, 60);
}

TEST(QueueIteratorTest, EmptyIteration) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    int count = 0;
    for (auto it = q.begin(); it != q.end(); ++it) {
        count++;
    }
    
    EXPECT_EQ(count, 0);
}

TEST(QueueIteratorTest, PostIncrement) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    q.push(5);
    q.push(10);
    
    auto it = q.begin();
    auto old_it = it++;
    
    EXPECT_EQ(*old_it, 5);
    EXPECT_EQ(*it, 10);
}

// Тесты со сложными типами
TEST(QueueComplexTest, StructPushPop) {
    CustomAllocator mr;
    Queue<TestPerson> q(&mr);
    
    q.push(TestPerson("Alice", 25, 50000.0));
    q.push(TestPerson("Bob", 30, 60000.0));
    
    EXPECT_EQ(q.size(), 2);
    EXPECT_EQ(q.front().name, "Alice");
    EXPECT_EQ(q.front().age, 25);
    
    q.pop();
    EXPECT_EQ(q.front().name, "Bob");
}

TEST(QueueComplexTest, StructIteration) {
    CustomAllocator mr;
    Queue<TestPerson> q(&mr);
    
    q.push(TestPerson("Alice", 25, 50000.0));
    q.push(TestPerson("Bob", 30, 60000.0));
    q.push(TestPerson("Charlie", 35, 70000.0));
    
    std::vector<std::string> names;
    for (const auto& person : q) {
        names.push_back(person.name);
    }
    
    ASSERT_EQ(names.size(), 3);
    EXPECT_EQ(names[0], "Alice");
    EXPECT_EQ(names[1], "Bob");
    EXPECT_EQ(names[2], "Charlie");
}

TEST(QueueComplexTest, MoveSemantics) {
    CustomAllocator mr;
    Queue<TestPerson> q(&mr);
    
    TestPerson p("Diana", 28, 55000.0);
    q.push(std::move(p));
    
    EXPECT_EQ(q.front().name, "Diana");
    EXPECT_EQ(q.front().age, 28);
}

// Тесты на переиспользование памяти
TEST(QueueMemoryTest, MemoryReuseAfterPop) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    for (int i = 0; i < 5; ++i) {
        q.push(i);
    }
    
    for (int i = 0; i < 5; ++i) {
        q.pop();
    }
    
    EXPECT_TRUE(q.empty());
    
    for (int i = 0; i < 5; ++i) {
        q.push(i * 10);
    }
    
    EXPECT_EQ(q.size(), 5);
    EXPECT_EQ(q.front(), 0);
}

TEST(QueueMemoryTest, LargeQueue) {
    CustomAllocator mr;
    Queue<int> q(&mr);
    
    const int count = 1000;
    for (int i = 0; i < count; ++i) {
        q.push(i);
    }
    
    EXPECT_EQ(q.size(), count);
    
    for (int i = 0; i < count; ++i) {
        EXPECT_EQ(q.front(), i);
        q.pop();
    }
    
    EXPECT_TRUE(q.empty());
}

// Тесты деструктора и очистки памяти
TEST(QueueMemoryTest, DestructorCleansUp) {
    CustomAllocator mr;
    {
        Queue<int> q(&mr);
        for (int i = 0; i < 100; ++i) {
            q.push(i);
        }
    }
    SUCCEED();
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}