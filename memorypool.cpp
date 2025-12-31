
#include "memorypool.h"


MemoryPool::MemoryPool(size_t pS, size_t bS, size_t a)
: pageSize(pS)
,blockList(nullptr)
{
    // 向上对齐 blockSize 到 a
    size_t alignedBlockSize = (bS + a - 1) & ~(a - 1);
    // 确保至少能存一个 Node（next 指针）
    blockSize = (alignedBlockSize < sizeof(Node)) ? sizeof(Node) : alignedBlockSize;
    
    if (pageSize < blockSize)
    {
        pageSize = blockSize; // 自动调整
    }
}

MemoryPool::~MemoryPool()
{
    for(auto page : pages)
    {
        delete[] static_cast<char *>(page);//
    }
}

void MemoryPool::expand()
{
    char* page = new char[pageSize];
    pages.push_back(page); // new char[N] 返回的地址一定是 16 字节对齐的

    size_t numBlocks = pageSize / blockSize;
    for (size_t i = 0; i < numBlocks; ++i)
    {
        insert2List(page + i * blockSize);
    }
}

void MemoryPool::insert2List(void *p)
{
    Node *node = static_cast<Node *>(p);
    node->next = blockList;
    blockList = node;
}

void* MemoryPool::allocate()
{
    if(!blockList)
    {
        expand();
        if (!blockList)
        {
            return nullptr;
        }
    }
    Node *node = blockList;
    blockList = blockList->next;
    return node;
}

void MemoryPool::deallocate(void* ptr)
{
    if (ptr == nullptr)
        return;
    insert2List(ptr);
}



