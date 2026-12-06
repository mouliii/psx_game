#pragma once
#include "EASTL/functional.h"
#include "EASTL/hash_map.h"
#include "EASTL/vector.h"
#include "EASTL/string_view.h"

/*
SS - <string, pSignal[head]>
signal - id, callback, pNext
*/
/*

template<typename... Args>
using Callback = eastl::function<void(Args...)>;

class ISignalBase
{
public:
    virtual ~ISignalBase() = default;
};

template<typename... Args>
class Signal : public ISignalBase
{
public:
    //explicit Signal(eastl::string_view name, Callback<Args...> cb) : callback(eastl::move(cb)), id(eastl::hash<eastl::string_view>{}(name)) {};
    Callback<Args...> callback;
    Signal* pNext = nullptr;
    size_t id;
};

class SignalSystem
{
public:
    SignalSystem(const SignalSystem&) = delete;
    SignalSystem& operator=(const SignalSystem&) = delete;
    static void Initialize();
    static SignalSystem& Instance() { return *m_instance; }

    template<typename... Args>
    Signal<Args...>* Connect(eastl::string_view name, Callback<Args...> callback)
    {
        // signal* s = new Signal() 
        Signal<Args...> s;
        s.callback = eastl::move(callback);
        s.id = eastl::hash<eastl::string_view>{}(name);

        auto it = signals.find(s->id);
        if(it == signals.end()){
            signals[s->id] = s;
        }
        else{
            // find tail
        }
    }
    template<typename... Args>
    void Disconnect(Signal<Args...>& signal)
    {
        // TODO
    }
    template<typename... Args>
    void Emit(eastl::string_view name, Args&&... args)
    {
        Test(name, eastl::forward<Args>(args)...);
    }
    template<typename... Args>
    void Test(eastl::string_view name, const Args&... args);

private:
    SignalSystem() = default;
    ~SignalSystem() = default;
    static SignalSystem* m_instance;
    // ottaa pointterin ekaan signaaliin
    eastl::hash_map<size_t, ISignalBase*> signals;
};


class Tesmi
{
public:
    Tesmi()
    {
        // connect signal style
        //healthChanged = SignalSystem::Instance().Connect("hp", [this](int a){GetDamage(a);});
    };

    void GetDamage(int a)
    {
        health -= a;
        // emit signal style
        SignalSystem::Instance().Emit("hp", [this](int a){CalcDmg(a);});
    };
    int CalcDmg(int input){
        return input - 2;
    }

    void TestUpdate()
    {
    };

    int16_t health = 100;
    Signal<int> healthChanged;
};

*/
/*

#include <functional>
#include <vector>
#include <iostream>

class CommandBuffer
{
public:
    using Command = std::function<void()>;

    template<typename Callable>
    void Add(Callable&& command)
    {
        commands.emplace_back(std::forward<Callable>(command));
    }

    void Execute()
    {
        for (auto& command : commands)
            command();

        commands.clear();
    }

private:
    std::vector<Command> commands;
};

int main()
{
    CommandBuffer cb;
    int a = 4;
    int b = 0;
    cb.Add( [](){return 5;} );
    cb.Add([&a,&b]()
        {b = a;});
    cb.Execute();
    std::printf("%d", b);
}
*/