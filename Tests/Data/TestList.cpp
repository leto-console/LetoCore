#include <gtest/gtest.h>

#include <Data/ArenaAllocator.hpp>
#include <Data/List.hpp>

static ArenaAllocator<1024> allocator;
static ArenaAllocator<1024> other_allocator;

static void* Alloc(uint32_t size) { return allocator.Alloc(size); }
static void Free(const void* ptr) { return allocator.Free(ptr); }

static void* OtherAlloc(uint32_t size) { return other_allocator.Alloc(size); }
static void OtherFree(const void* ptr) { return other_allocator.Free(ptr); }

class TestList : public ::testing::Test
{
public:
    LetoAllocator_V1 leto_alloc { &Alloc, &Free };
    LetoAllocator_V1 other_leto_alloc { &OtherAlloc, &OtherFree };

    int TestValue()
    {
        return 123456789;
    }

    void SetUp() override 
    {
        allocator.Clear();
        other_allocator.Clear();
    }

    void TearDown() override 
    {

    }
};

/*
    Проверка начальной инициализации
*/
TEST_F(TestList, InitCheck) 
{
    // Arrange
    List<int> list;

    List<int>::ConstIterator c_begin = list.begin();
    List<int>::ConstIterator c_end = list.begin();

    // Act, assert
    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(list.begin(), list.end());
    EXPECT_EQ(list.cbegin(), list.cend());
    EXPECT_EQ(c_begin, c_end);
    EXPECT_TRUE(list.empty());
}

/*
    Добавление элементов в список без аллокатора
*/
TEST_F(TestList, PushBackWithoutAllocator) 
{
    // Arrange
    List<int> list;

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(list.begin(), list.end());
    EXPECT_TRUE(list.empty());
}

/*
    Добавление элементов в конец списка с аллокатором
*/
TEST_F(TestList, PushBack) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 3);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);
    
    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(2, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(list.get(3, value));

    EXPECT_TRUE(list.get(-1, value));
    EXPECT_EQ(value, 6);
    EXPECT_TRUE(list.get(-2, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(-3, value));
    EXPECT_EQ(value, 4);
    EXPECT_FALSE(list.get(-4, value));

    int* value_ptr;
    EXPECT_TRUE(list.get(0, value_ptr));
    *value_ptr = 777;
    
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 777);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(2, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(list.get(3, value));

    EXPECT_TRUE(list.get(-1, value));
    EXPECT_EQ(value, 6);
    EXPECT_TRUE(list.get(-2, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(-3, value));
    EXPECT_EQ(value, 777);
    EXPECT_FALSE(list.get(-4, value));
}

/*
    Добавление элементов в начало списка с аллокатором
*/
TEST_F(TestList, PushFront) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    list.push_front(111);
    
    // Assert
    EXPECT_EQ(list.size(), 4);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);
    
    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 111);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(2, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(3, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(list.get(4, value));

    EXPECT_TRUE(list.get(-1, value));
    EXPECT_EQ(value, 6);
    EXPECT_TRUE(list.get(-2, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(-3, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(-4, value));
    EXPECT_EQ(value, 111);
    EXPECT_FALSE(list.get(-5, value));
}

/*
    Удаление элемента из конца списка с аллокатором
*/
TEST_F(TestList, PopBack) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 3);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);

    // Act
    list.pop_back();
    
    // Assert
    EXPECT_EQ(list.size(), 2);

    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 5);
    EXPECT_FALSE(list.get(2, value));
}

/*
    Удаление элемента из начала списка с аллокатором
*/
TEST_F(TestList, PopFront) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 3);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);

    // Act
    list.pop_front();
    
    // Assert
    EXPECT_EQ(list.size(), 2);

    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 5);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(list.get(2, value));
}

/*
    Удаление элемента по итератору с аллокатором
*/
TEST_F(TestList, EraseAfter) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 3);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);

    // Act
    list.erase_after(list.begin());
    
    // Assert
    EXPECT_EQ(list.size(), 2);

    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(list.get(2, value));
}

/*
    Удаление элемента по итератору с аллокатором
*/
TEST_F(TestList, Erase) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 3);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);

    // Act
    list.erase(list.begin()+1);
    
    // Assert
    EXPECT_EQ(list.size(), 2);

    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(list.get(2, value));
}

/*
    Удаление всех элементов с заданным значением
*/
TEST_F(TestList, Remove) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(4);
    list.insert_after(list.begin()+1, 777);
    list.push_front(4);
    list.push_front(2);
    list.push_front(1);

    // Act
    list.remove(4);

    // Assert
    //int check[] { 1, 2, 4, 4, 5, 777, 4 };
    int check[] { 1, 2, 5, 777 };

    size_t idx = 0;
    for (int& val : list)
    {
        EXPECT_EQ(val, check[idx++]);
    }

}

/*
    Вставка элемента после итератора с аллокатором
*/
TEST_F(TestList, InsertAfter) 
{
    // Arrange
    List<int> list{ &leto_alloc };
    EXPECT_TRUE(allocator.GetUsedBytes() == 0);

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    
    // Assert
    EXPECT_EQ(list.size(), 3);
    EXPECT_NE(list.begin(), list.end());
    EXPECT_FALSE(list.empty());
    EXPECT_TRUE(allocator.GetUsedBytes() > 0);

    // Act
    list.insert_after(list.begin(), 777);
    
    // Assert
    EXPECT_EQ(list.size(), 4);

    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 777);
    EXPECT_TRUE(list.get(2, value));
    EXPECT_EQ(value, 5);
    EXPECT_FALSE(list.get(6, value));
}

/*
    Проверка for-each
*/
TEST_F(TestList, ForeachCheck) 
{
    // Arrange
    List<int> list{ &leto_alloc };

    // Act
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    list.insert_after(list.begin()+1, 777);
    list.push_front(3);
    list.push_front(2);
    list.push_front(1);

    // Assert
    int check[] { 1, 2, 3, 4, 5, 777, 6 };

    size_t idx = 0;
    for (int& val : list)
    {
        EXPECT_EQ(val, check[idx++]);
    }
    
    idx = 0;
    for (const int& val : list)
    {
        EXPECT_EQ(val, check[idx++]);
    }

}




/*
    Копия получает собственные узлы: значения, размер и аллокатор переходят
    от оригинала, а правка одного списка не видна в другом
*/
TEST_F(TestList, CopyConstructor)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);

    // Act
    List<int> copy{ list };

    // Assert
    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(copy.get_allocator(), &leto_alloc);
    EXPECT_NE(copy.begin(), copy.end());

    int check[] { 4, 5, 6 };
    size_t idx = 0;
    for (const int& val : copy)
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);

    int value;
    EXPECT_TRUE(copy.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(copy.get(2, value));
    EXPECT_EQ(value, 6);
    EXPECT_FALSE(copy.get(3, value));

    // Act: правим оригинал
    list.pop_back();

    // Assert: копия не изменилась
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(copy.size(), 3);
    EXPECT_TRUE(copy.get(2, value));
    EXPECT_EQ(value, 6);
}

/*
    Копия пустого списка пуста, но помнит аллокатор оригинала
*/
TEST_F(TestList, CopyConstructorEmpty)
{
    // Arrange
    List<int> list{ &leto_alloc };

    // Act
    List<int> copy{ list };

    // Assert
    EXPECT_EQ(copy.size(), 0);
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(copy.begin(), copy.end());
    EXPECT_EQ(copy.get_allocator(), &leto_alloc);
}

/*
    Копия списка без аллокатора не выделяет память
*/
TEST_F(TestList, CopyConstructorWithoutAllocator)
{
    // Arrange
    List<int> list;
    list.push_back(1);

    // Act
    List<int> copy{ list };

    // Assert
    EXPECT_EQ(copy.size(), 0);
    EXPECT_TRUE(copy.empty());
    EXPECT_EQ(copy.get_allocator(), nullptr);
    EXPECT_EQ(allocator.GetUsedBytes(), 0);
}

/*
    extend_back дописывает значения источника в конец, сохраняя их порядок,
    не трогая уже лежащие элементы и не меняя сам источник
*/
TEST_F(TestList, ExtendBack)
{
    // Arrange
    List<int> source{ &leto_alloc };
    source.push_back(4);
    source.push_back(5);

    List<int> target{ &leto_alloc };
    target.push_back(1);

    // Act
    target.extend_back(source);

    // Assert
    EXPECT_EQ(target.size(), 3);

    int check[] { 1, 4, 5 };
    size_t idx = 0;
    for (const int& val : target)
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);

    EXPECT_EQ(source.size(), 2);

    int value;
    EXPECT_TRUE(source.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_TRUE(source.get(1, value));
    EXPECT_EQ(value, 5);
}

/*
    extend_front ставит значения источника перед прежними элементами;
    порядок внутри добавленной группы обратный, потому что push_front
    вставляет каждый следующий элемент перед предыдущим
*/
TEST_F(TestList, ExtendFront)
{
    // Arrange
    List<int> source{ &leto_alloc };
    source.push_back(4);
    source.push_back(5);

    List<int> target{ &leto_alloc };
    target.push_back(1);

    // Act
    target.extend_front(source);

    // Assert
    EXPECT_EQ(target.size(), 3);

    int check[] { 5, 4, 1 };
    size_t idx = 0;
    for (const int& val : target)
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);

    EXPECT_EQ(source.size(), 2);
}

/*
    extend_back пустого источника оставляет приёмник без изменений
*/
TEST_F(TestList, ExtendBackEmpty)
{
    // Arrange
    List<int> empty_list{ &leto_alloc };

    List<int> target{ &leto_alloc };
    target.push_back(1);
    target.push_back(2);

    // Act
    target.extend_back(empty_list);

    // Assert
    EXPECT_EQ(target.size(), 2);

    int value;
    EXPECT_TRUE(target.get(0, value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(target.get(1, value));
    EXPECT_EQ(value, 2);
    EXPECT_FALSE(target.get(2, value));
}

/*
    extend_front пустого источника оставляет приёмник без изменений
*/
TEST_F(TestList, ExtendFrontEmpty)
{
    // Arrange
    List<int> empty_list{ &leto_alloc };

    List<int> target{ &leto_alloc };
    target.push_back(1);
    target.push_back(2);

    // Act
    target.extend_front(empty_list);

    // Assert
    EXPECT_EQ(target.size(), 2);

    int value;
    EXPECT_TRUE(target.get(0, value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(target.get(1, value));
    EXPECT_EQ(value, 2);
    EXPECT_FALSE(target.get(2, value));
}

/*
    extend_back дописывает в пустой приёмник, а extend_front — то же, но
    порядок группы обратный
*/
TEST_F(TestList, ExtendEmptyTarget)
{
    // Arrange
    List<int> source{ &leto_alloc };
    source.push_back(1);
    source.push_back(2);

    List<int> back_target{ &leto_alloc };
    List<int> front_target{ &leto_alloc };

    // Act
    back_target.extend_back(source);
    front_target.extend_front(source);

    // Assert
    EXPECT_EQ(back_target.size(), 2);
    EXPECT_EQ(front_target.size(), 2);

    int check_back[] { 1, 2 };
    int check_front[] { 2, 1 };

    size_t idx = 0;
    for (const int& val : back_target)
    {
        EXPECT_EQ(val, check_back[idx++]);
    }
    EXPECT_EQ(idx, 2);

    idx = 0;
    for (const int& val : front_target)
    {
        EXPECT_EQ(val, check_front[idx++]);
    }
    EXPECT_EQ(idx, 2);
}

/*
    clear освобождает все узлы, но оставляет список пригодным к работе:
    аллокатор сохраняется, новые элементы встают на место старых
*/
TEST_F(TestList, Clear)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);

    const int used_before = allocator.GetUsedBytes();
    EXPECT_GT(used_before, 0);
    const LetoAllocator_V1* list_allocator = list.get_allocator();

    // Act
    list.clear();

    // Assert
    EXPECT_EQ(list.size(), 0);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
    EXPECT_EQ(list.cbegin(), list.cend());
    EXPECT_EQ(list.get_allocator(), list_allocator);
    EXPECT_LT(allocator.GetUsedBytes(), used_before);

    // Act
    list.push_back(7);

    // Assert
    int value;
    EXPECT_EQ(list.size(), 1);
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 7);
    EXPECT_FALSE(list.get(1, value));
}

/*
    Арена возвращает память только сверху: при вставке в начало узлы лежат в
    обратном порядке, и clear освобождает всю занятую списком память
*/
TEST_F(TestList, ClearReclaimsArena)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_front(6);
    list.push_front(5);
    list.push_front(4);
    EXPECT_GT(allocator.GetUsedBytes(), 0);

    // Act
    list.clear();

    // Assert
    EXPECT_EQ(list.size(), 0);
    EXPECT_EQ(allocator.GetUsedBytes(), 0);
}

/*
    clear пустого списка безопасен
*/
TEST_F(TestList, ClearEmpty)
{
    // Arrange
    List<int> list{ &leto_alloc };

    // Act
    list.clear();

    // Assert
    EXPECT_EQ(list.size(), 0);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(allocator.GetUsedBytes(), 0);
}

/*
    init_allocator привязывает аллокатор к свежему списку: до вызова список
    ничего не принимает, после — принимает и берёт память из этой арены
*/
TEST_F(TestList, InitAllocator)
{
    // Arrange
    List<int> list;
    EXPECT_EQ(list.get_allocator(), nullptr);

    // Act
    list.init_allocator(&leto_alloc);

    // Assert
    EXPECT_EQ(list.get_allocator(), &leto_alloc);
    EXPECT_EQ(allocator.GetUsedBytes(), 0);

    // Act
    list.push_back(4);

    // Assert
    int value;
    EXPECT_EQ(list.size(), 1);
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 4);
    EXPECT_GT(allocator.GetUsedBytes(), 0);
    EXPECT_EQ(other_allocator.GetUsedBytes(), 0);
}

/*
    init_allocator на пустом сконструированном списке не перепривязывает:
    аллокатор уже задан конструктором, вызов игнорируется
*/
TEST_F(TestList, InitAllocatorKeepsExisting)
{
    // Arrange
    List<int> list{ &leto_alloc };

    // Act
    list.init_allocator(&other_leto_alloc);

    // Assert
    EXPECT_EQ(list.get_allocator(), &leto_alloc);
    EXPECT_EQ(other_allocator.GetUsedBytes(), 0);

    // Act
    list.push_back(1);

    // Assert
    EXPECT_EQ(list.size(), 1);
    EXPECT_GT(allocator.GetUsedBytes(), 0);
    EXPECT_EQ(other_allocator.GetUsedBytes(), 0);
}

/*
    Повторный init_allocator не меняет уже привязанный аллокатор, содержимое
    остаётся на месте
*/
TEST_F(TestList, InitAllocatorOnlyOnce)
{
    // Arrange
    List<int> list;
    list.init_allocator(&leto_alloc);
    list.push_back(1);
    list.push_back(2);

    // Act
    list.init_allocator(&other_leto_alloc);

    // Assert
    EXPECT_EQ(list.get_allocator(), &leto_alloc);
    EXPECT_EQ(list.size(), 2);
    EXPECT_EQ(other_allocator.GetUsedBytes(), 0);

    int value;
    EXPECT_TRUE(list.get(0, value));
    EXPECT_EQ(value, 1);
    EXPECT_TRUE(list.get(1, value));
    EXPECT_EQ(value, 2);
}

/*
    init_allocator(nullptr) на списке без аллокатора оставляет его без
    аллокатора: вставка молча ничего не делает
*/
TEST_F(TestList, InitAllocatorToNull)
{
    // Arrange
    List<int> list;

    // Act
    list.init_allocator(nullptr);

    // Assert
    EXPECT_EQ(list.get_allocator(), nullptr);
    EXPECT_TRUE(list.empty());

    // Act
    list.push_back(5);

    // Assert
    EXPECT_EQ(list.size(), 0);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(allocator.GetUsedBytes(), 0);
}

/*
    init_allocator(nullptr) не отвязывает уже привязанный аллокатор: список
    продолжает работать с ним
*/
TEST_F(TestList, InitAllocatorToNullKeepsExisting)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);

    // Act
    list.init_allocator(nullptr);

    // Assert
    EXPECT_EQ(list.get_allocator(), &leto_alloc);
    EXPECT_EQ(list.size(), 2);

    // Act
    list.push_back(6);

    // Assert
    EXPECT_EQ(list.size(), 3);

    int value;
    EXPECT_TRUE(list.get(2, value));
    EXPECT_EQ(value, 6);
}

/*
    reversed обходит непустой список в обратном порядке
*/
TEST_F(TestList, Reversed)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);

    // Assert
    int check[] { 6, 5, 4 };
    size_t idx = 0;
    for (int& val : list.reversed())
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);

    idx = 0;
    for (const int& val : list.reversed())
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);
}

/*
    reversed на списке из одного элемента возвращает этот элемент
*/
TEST_F(TestList, ReversedSingle)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(42);

    // Assert
    size_t count = 0;
    for (int& val : list.reversed())
    {
        EXPECT_EQ(val, 42);
        count++;
    }
    EXPECT_EQ(count, 1);
}

/*
    reversed пустого списка не содержит элементов
*/
TEST_F(TestList, ReversedEmpty)
{
    // Arrange
    List<int> list{ &leto_alloc };

    // Assert
    auto range = list.reversed();
    EXPECT_EQ(range.begin(), range.end());

    size_t count = 0;
    for (int& val : range)
    {
        (void)val;
        count++;
    }
    EXPECT_EQ(count, 0);

    const List<int>& const_list = list;
    auto const_range = const_list.reversed();
    EXPECT_EQ(const_range.begin(), const_range.end());
}

/*
    reversed на const-списке обходит элементы через ConstIterator
*/
TEST_F(TestList, ReversedConst)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);
    const List<int>& const_list = list;

    // Assert
    int check[] { 6, 5, 4 };
    size_t idx = 0;
    for (const int& val : const_list.reversed())
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);
}

/*
    Изменение элементов через reverse_iterator меняет исходный список
*/
TEST_F(TestList, ReversedModify)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);

    // Act
    for (int& val : list.reversed())
    {
        val += 10;
    }

    // Assert
    int check[] { 14, 15, 16 };
    size_t idx = 0;
    for (const int& val : list)
    {
        EXPECT_EQ(val, check[idx++]);
    }
    EXPECT_EQ(idx, 3);
}

/*
    Декремент end() попадает в последний элемент списка
*/
TEST_F(TestList, IteratorDecrementFromEnd)
{
    // Arrange
    List<int> list{ &leto_alloc };
    list.push_back(4);
    list.push_back(5);
    list.push_back(6);

    // Act, assert
    List<int>::Iterator it = list.end();
    --it;
    EXPECT_EQ(*it, 6);
    --it;
    EXPECT_EQ(*it, 5);
    --it;
    EXPECT_EQ(*it, 4);

    List<int>::ConstIterator cit = list.cend();
    --cit;
    EXPECT_EQ(*cit, 6);
}
