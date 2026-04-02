#include <iostream>
#include <string>
#include <memory>

class Entity
{
public:
    Entity()
    {
        std::cout << "Created Entity!" << std::endl;
    }

    ~Entity()
    {
        std::cout << "Destroyed Entity" << std::endl;
    }

    void Print()
    {
        std::cout << "HIIIII" << std::endl;
        return 1;
    }
};

int main()
{
    {
        std::shared_ptr<Entity> e0;
        {
            // std::unique_ptr<Entity> entity = std::make_unique<Entity>(); // std::unique_ptr<Entity> entity(new Entity());
            std::shared_ptr<Entity> sharedEntity = std::make_shared<Entity>();
            e0 = sharedEntity;

            // entity->Print();
        }
    }

    return 0;
}
