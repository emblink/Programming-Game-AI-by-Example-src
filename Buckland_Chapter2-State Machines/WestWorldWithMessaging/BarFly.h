#pragma once
#include "BaseGameEntity.h"
#include "Locations.h"
#include "fsm/StateMachine.h"
#include "BarFlyOwnedStates.h"

class BarFly : public BaseGameEntity
{
private:
    StateMachine<BarFly>* m_pStateMachine = nullptr;

    location_type m_Location;

    int m_DrinksConsumed = 0;

public:
    BarFly(int id):BaseGameEntity(id),
             m_Location(shack),
             m_DrinksConsumed(0)
    {
        m_pStateMachine = new StateMachine<BarFly>(this);

        m_pStateMachine->SetCurrentState(DrinkAtTheBar::Instance());
    };

    void Update();
    virtual bool HandleMessage(const Telegram& msg);
    void Drink();
    bool IsDrunk();
    bool IsSober();
    void RestOnTheFloor();

    StateMachine<BarFly>* GetFSM() const { return m_pStateMachine; };
    location_type Location() const { return m_Location; };

    ~BarFly()
    {
        if (m_pStateMachine)
        {
            delete(m_pStateMachine);
        }
    };
};