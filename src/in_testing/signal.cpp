#include "signal.h"

SignalSystem* SignalSystem::m_instance = nullptr;

void SignalSystem::Initialize()
{
     if (m_instance == nullptr) 
    {
        m_instance = new SignalSystem();
    }
}

