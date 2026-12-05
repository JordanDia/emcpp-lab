#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

enum class EntityType { Entity, Player, Enemy };

class Entity
{
public:
    virtual ~Entity()
    {
        std::cout << "Entity destroyed!\n";
    }
};

class Player : public Entity
{
public:
    ~Player()
    {
        std::cout << "Player destroyed!\n";
        destroyedCounter++;
    }

    static inline int destroyedCounter = 0;
};

class Enemy : public Entity
{
public:
    ~Enemy()
    {
        std::cout << "Enemy destroyed!\n";
        destroyedCounter++;
    }

    static inline int destroyedCounter = 0;
};

auto deleteEntity = [](Entity* entity)
{
    std::cout << "Deleting entity from unique_ptr\n";
    delete entity; 
};

std::unique_ptr<Entity> CreateEntity(EntityType type)
{
    switch (type)
    {
    case EntityType::Entity: return std::unique_ptr<Entity>(new Entity);
    case EntityType::Player: return std::unique_ptr<Player>(new Player);
    case EntityType::Enemy: return std::unique_ptr<Enemy>(new Enemy);
    }

    return std::unique_ptr<Entity>(nullptr);
}

void EntityDeleterFunc(Entity* entity)
{
    delete entity;
}

class Item;
std::vector<std::shared_ptr<Item>> items;

class Item : public std::enable_shared_from_this<Item>
{
public:
    void Process()
    {
        items.emplace_back(shared_from_this());
    }
};




int main()
{
    static_assert(sizeof(std::shared_ptr<Entity>) == 2 * sizeof(Entity*));
    
    int x = 5;
    auto capturingDeleter = [&](Entity* entity)
    {
        x++;
        std::cout << "Deleting entity from unique_ptr\n";
        delete entity; 
    };

    // size doesnt change with capturing deleter
    static_assert(sizeof(std::shared_ptr<Entity>{nullptr, capturingDeleter}) == 2 * sizeof(Entity*));
    
    auto e1 = std::make_shared<Entity>();
    assert(e1.use_count() == 1);
    
    auto e2 = e1;
    assert(e1.use_count() == 2);
    assert(e2.use_count() == 2);
    
    auto e3 = std::move(e2);
    assert(e3.use_count() == 2);
    {
        auto e4 = e3;
        assert(e3.use_count() == 3);
        assert(e4.use_count() == 3);
    }
    assert(e3.use_count() == 2);

    int d1 = 0;
    int d2 = 0;

    auto deleter1 = [&d1](Entity* entity) {
        d1++;
        delete entity;
    };

    auto deleter2 = [&d2](Entity* entity) {
        d2++;
        delete entity;
    };

    {
        std::shared_ptr<Entity> s1(nullptr, deleter1);
        std::shared_ptr<Entity> s2(nullptr, deleter2);
    }

    assert(d1 == 1);
    assert(d2 == 1);

    auto item = std::make_shared<Item>();
    assert(item.use_count() == 1);
    item->Process();
    assert(item.use_count() == 2);


}