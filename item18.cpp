#include <cassert>
#include <iostream>
#include <memory>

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

std::unique_ptr<Entity, decltype(deleteEntity)> CreateEntity(EntityType type)
{
    switch (type)
    {
    case EntityType::Entity: return std::unique_ptr<Entity, decltype(deleteEntity)>(new Entity, deleteEntity);
    case EntityType::Player: return std::unique_ptr<Player, decltype(deleteEntity)>(new Player, deleteEntity);
    case EntityType::Enemy: return std::unique_ptr<Enemy, decltype(deleteEntity)>(new Enemy, deleteEntity);
    }

    return std::unique_ptr<Entity, decltype(deleteEntity)>(nullptr, deleteEntity);
}

void EntityDeleterFunc(Entity* entity)
{
    delete entity;
}

int main()
{
    {
        auto entity = CreateEntity(EntityType::Entity);
        auto player = CreateEntity(EntityType::Player);
        auto enemy = CreateEntity(EntityType::Enemy);
    }

    assert(Player::destroyedCounter == 1);
    assert(Enemy::destroyedCounter == 1);


    auto capturelessDeleter = [](Entity* entity) {
        delete entity;
    };

    

    static_assert(sizeof(std::default_delete<Entity>) == 1);
    static_assert(sizeof(capturelessDeleter) == 1);

    {

        
        std::unique_ptr<Entity, std::default_delete<Entity>> e1(nullptr);
        std::unique_ptr<Entity, void(*)(Entity*)> e2(nullptr, EntityDeleterFunc);

        // function pointers have to be stored at runtime since they could point to anything
        // default deleters are inlined into the destructor when the compiler optimizes, so it doesnt waste space

        static_assert(sizeof(e1) == 8); 
        static_assert(sizeof(e2) == 16);
    }


    {

        std::unique_ptr<Entity> e1(new Entity());

        Entity* ptr1 = e1.get();
        assert(ptr1 != nullptr);
        
        e1.reset(new Entity());

        assert(e1.get() != ptr1);

        Entity* ePtr = e1.release();

        delete ePtr;
    }

    std::unique_ptr<int[]> arr(new int[3]);

    arr[0] = 1;
    arr[1] = 2;
    arr[3] = 3;

    {
        std::shared_ptr<Entity> e1 = CreateEntity(EntityType::Player);
    }
}