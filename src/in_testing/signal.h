#pragma once
#include "EASTL/functional.h"
#include "EASTL/hash_map.h"
#include "EASTL/fixed_vector.h"
#include "EASTL/string_view.h"
#include "psyqo/bump-allocator.hh"


template<typename T>
struct SignalData
{
    SignalData* pNext = nullptr;
    eastl::function<void(const T&)> callback;
};

struct SignalHeader
{
    uint32_t id;
    uint8_t* pMemory;
    // rolling id for disconnect?
};

template<typename T>
class Signal
{
friend class SignalSystem;
public:
    void Emit(const T& data)
    {
        for(auto* current = head; current != nullptr; current = current->pNext)
        {
            head->callback(data);
        }
    }
private:
    uint32_t id;
    SignalData<T>* head = nullptr;
};



class SignalSystem
{
public:
    SignalSystem(const SignalSystem&) = delete;
    SignalSystem& operator=(const SignalSystem&) = delete;
    static void Initialize();
    static SignalSystem& Instance() { return *m_instance; }

    template <typename T>
    void Connect(eastl::string_view name, const eastl::function<void(const T&)>& callback)
    {
        Signal<T>* pSignal = GetSignal<T>(name);
        if(pSignal)
        {
            SignalData<T>* pSignalData = pSignal->head;
            while (pSignalData->pNext != nullptr)
            {
                pSignalData = pSignalData->pNext;
            }
            auto& newSub = subscriberData.allocate<SignalData<T>>(SignalData<T>{nullptr, eastl::move(callback)});
            pSignalData->pNext = &newSub;
        }
        else
        {
            if(signals.size() < MAX_SIGNALS)
            {
                uint32_t id = eastl::hash<eastl::string_view>{}(name);
                auto* ref = &signalData.allocate<Signal<T>>();
                signals.emplace_back(SignalHeader{id, reinterpret_cast<uint8_t*>(ref)});

                auto& newSub = subscriberData.allocate<SignalData<T>>(SignalData<T>{nullptr, callback});
                ref->head = &newSub;
            }
            else{
                psyqo::Kernel::assert(false, "signals full!");
            }
        }
    }
    template<typename T>
    Signal<T>* GetSignal(eastl::string_view name)
    {
        uint32_t id = eastl::hash<eastl::string_view>{}(name);
        for (size_t i = 0; i < signals.size(); i++)
        {
            if(id == signals[i].id)
            {
                return reinterpret_cast<Signal<T>*>(signals[i].pMemory);
            }
        }
        return nullptr;
    }
    // not supported
    void Disconnect();
private:
    SignalSystem() = default;
    ~SignalSystem() = default;
    static SignalSystem* m_instance;

    static constexpr uint16_t SIGNAL_ALIGNMENT = 8;
    static constexpr uint8_t MAX_SIGNALS = 5;
    static constexpr uint16_t SUBSCRIBER_ALIGNMENT = 5;
    static constexpr uint8_t MAX_SUBSCRIBERS = 10;

    eastl::fixed_vector<SignalHeader, MAX_SIGNALS, false> signals;
    psyqo::BumpAllocator<SIGNAL_ALIGNMENT * MAX_SIGNALS> signalData;
    psyqo::BumpAllocator<SUBSCRIBER_ALIGNMENT * MAX_SUBSCRIBERS> subscriberData;
};
