#include "Glory/Event/EventBus.hpp"

namespace Glory
{

    void EventBuss::UnregisterEventListener(const ID_t &id)
    {
        m_Register.UnregisterEventListener(id);
    }

    void EventBuss::PublishEvent(EventQueue &eventQueue) const
    {
        while (auto event = eventQueue.Pop())
        {
            const auto listeners = m_Register.GetSnapshot();
            for (const auto &listener : listeners)
            {
                if (listener->IsEventType(*event))
                    if (listener->DispatchEvent(*event))
                        break;
            }
        }
    }
} // namespace Glory