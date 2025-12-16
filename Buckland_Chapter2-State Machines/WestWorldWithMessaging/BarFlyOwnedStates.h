#pragma once
#include "BaseGameEntity.h"
#include "fsm/State.h"
#include "Messaging/Telegram.h"

class BarFly;


class DrinkAtTheBar : public State<BarFly>
{
private:

    DrinkAtTheBar() {}

    //copy ctor and assignment should be private
    DrinkAtTheBar(const DrinkAtTheBar&);
    DrinkAtTheBar& operator=(const DrinkAtTheBar&);

public:

    //this is a singleton
    static DrinkAtTheBar* Instance();

    virtual void Enter(BarFly* agent);

    virtual void Execute(BarFly* agent);

    virtual void Exit(BarFly* agent);

    virtual bool OnMessage(BarFly* agent, const Telegram& msg);

};

class FightWithMiner : public State<BarFly>
{
private:

    FightWithMiner() {}

    //copy ctor and assignment should be private
    FightWithMiner(const FightWithMiner&);
    FightWithMiner& operator=(const FightWithMiner&);

public:

    //this is a singleton
    static FightWithMiner* Instance();

    virtual void Enter(BarFly* agent);

    virtual void Execute(BarFly* agent);

    virtual void Exit(BarFly* agent);

    virtual bool OnMessage(BarFly* agent, const Telegram& msg);

};

class RestOnTheFloor : public State<BarFly>
{
private:

    RestOnTheFloor() {}

    //copy ctor and assignment should be private
    RestOnTheFloor(const RestOnTheFloor&);
    RestOnTheFloor& operator=(const RestOnTheFloor&);

public:

    //this is a singleton
    static RestOnTheFloor* Instance();

    virtual void Enter(BarFly* agent);

    virtual void Execute(BarFly* agent);

    virtual void Exit(BarFly* agent);

    virtual bool OnMessage(BarFly* agent, const Telegram& msg);

};