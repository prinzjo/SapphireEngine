#include <Core/Time.h>

namespace Sapphire
{
    void Time::Initialize()
    {
        m_LastTime = std::chrono::steady_clock::now();
    }

    F64 Time::Tick()
    {
        std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        const F64 ts = std::chrono::duration<F64>(now - m_LastTime).count();
        m_LastTime = now;

        return ts;
    }
}
