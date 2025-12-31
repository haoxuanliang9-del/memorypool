#include "memorypool.h"
#include <chrono>

class MyClass
{
private:
    int x = 0;
    double y = 0;

public:
    MyClass() {}

    void *operator new(size_t size);
    void operator delete(void *ptr);

    static MemoryPool &getPool();
};

MemoryPool &MyClass::getPool()
{
    static MemoryPool pool(4096, 8, 8);
    return pool;
}
void *MyClass::operator new(size_t size)
{
    void *p = getPool().allocate();
    return p;
}
void MyClass::operator delete(void *ptr)
{
    if (!ptr)
        return;
    getPool().deallocate(ptr);
}

class YourClass
{
private:
    int x = 0;
    double y = 0;
};

// --- 测试函数模板 ---
template <typename T>
void testAllocation(size_t count, const std::string &name)
{
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<T *> objects;
    objects.reserve(count);

    // 分配 + 构造
    for (size_t i = 0; i < count; ++i)
    {
        objects.push_back(new T());
    }

    // 析构 + 释放
    for (auto *obj : objects)
    {
        delete obj;
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << name << " (" << count << " allocations): "
              << duration.count() << " μs\n";
}

// --- 主函数 ---
int main()
{
    const size_t N = 100000;

    // 预热（避免首次调用开销影响）
    {
        auto *p = new MyClass();
        delete p;
        auto *q = new YourClass();
        delete q;
    }

    // 测试内存池版本
    testAllocation<MyClass>(N, "MyClass (MemoryPool)");

    // 测试默认版本
    testAllocation<YourClass>(N, "YourClass (Default new/delete)");

    return 0;
}
