#include "BarFly.h"
#include "misc/ConsoleUtils.h"

static const int m_MaxDrinks = 5;

bool BarFly::HandleMessage(const Telegram& msg)
{
    return m_pStateMachine->HandleMessage(msg);
}

void BarFly::Update()
{
    SetTextColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    m_pStateMachine->Update();
}

void BarFly::Drink()
{
    if (m_DrinksConsumed < m_MaxDrinks)
    {
        m_DrinksConsumed++;
    }
}

bool BarFly::IsDrunk()
{
    return m_DrinksConsumed >= m_MaxDrinks;
}

bool BarFly::IsSober()
{
    return 0 == m_DrinksConsumed;
}

void BarFly::RestOnTheFloor()
{
    if (m_DrinksConsumed > 0)
    {
        m_DrinksConsumed--;
    }
}