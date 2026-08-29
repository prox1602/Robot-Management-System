#pragma once
#include "IDataBase.h"
#include <vector>

template <typename T>
class DataBase : public IDataBase
{
    std::vector<T> _Datas;

public:
    DataBase(String name) : IDataBase(name) {};

    void add(T element)
    {
        _Datas.push_back(element);
    }

    std::vector<T>& getAll()
    {
        return _Datas;
    }
};