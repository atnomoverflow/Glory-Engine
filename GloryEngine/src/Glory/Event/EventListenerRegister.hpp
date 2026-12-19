#pragma once
#include "pchge.hpp"
#include "Glory/Core.hpp"
#include "Glory/Event/Event.hpp"
#include "Glory/Event/EventListener.hpp"

namespace Glory
{

    class GLORY_API EventListenerRegister
    {

    public:
        using ListenerList = std::vector<std::shared_ptr<BaseEventListener>>;
        template <typename EventType>
            requires std::derived_from<EventType, Event> // C++20
        ID_t RegisterEventListenerFor(const typename EventListener<EventType>::EventHandler &callback)
        {
            ID_t ID(m_NextId++);
            std::shared_ptr<BaseEventListener> listener = std::make_shared<EventListener<EventType>>(callback, ID);
            m_Listeners.push_back(std::move(listener));
            return ID;
        }
        void UnregisterEventListener(const ID_t &id);
        ListenerList GetSnapshot() const { return m_Listeners; }
        auto begin() { return m_Listeners.begin(); }
        auto begin() const { return m_Listeners.begin(); }
        auto end() { return m_Listeners.end(); }
        auto end() const { return m_Listeners.end(); }

    private:
        size_t m_NextId = 0;
        ListenerList m_Listeners;
    };

} // namespace Glory
