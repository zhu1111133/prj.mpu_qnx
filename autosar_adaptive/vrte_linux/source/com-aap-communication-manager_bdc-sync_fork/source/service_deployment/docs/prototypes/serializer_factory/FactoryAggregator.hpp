#ifndef SERIALIZE_FACTORY_HPP
#define SERIALIZE_FACTORY_HPP

#include <string>
#include <map>
#include <iostream>

#include "Serializer-Interface.hpp"

//This code would NOT be generated for the serializer-factory usecase

template <typename T>
class SerializerFactory
{
public:
    virtual serializer<T> *get() = 0;
    virtual ~SerializerFactory() = default;
};

//This code would NOT be generated for the serializer-factory usecase

template <typename T>
class FactoryAggregator
{
private:
    std::map<std::string, SerializerFactory<T> *> factorylist;
    FactoryAggregator() {std::cout << "CTOR FactoryAggregator" << std::endl; };
    FactoryAggregator(const FactoryAggregator &other) = delete;
    FactoryAggregator& operator=(const FactoryAggregator &other) = delete;
    FactoryAggregator(FactoryAggregator &&other) = delete;
    FactoryAggregator& operator=(FactoryAggregator &&other) = delete;

public:
    serializer<T> *get(const std::string& servicename)
    {
        auto search = factorylist.find(servicename);
        if (search != factorylist.end())
        {
            return (search->second)->get();
        }
        else
        {
            std::cout << "No serializer factory found for " << servicename << "\n";
            return nullptr;
        }
    }

    void registerFactory(SerializerFactory<T> *sf, const std::string& servicename)
    {
        factorylist.emplace(servicename, sf);
        std::cout << "Factory for " << servicename << " registered!\n";
        std::cout << "factorylist size: " << factorylist.size() << "\n";
    };
    static FactoryAggregator<T>& getFactoryAggregator();
};

#endif // SERIALIZE_FACTORY_HPP
