#include "BarFlyOwnedStates.h"
#include "BarFly.h"
#include "EntityNames.h"
#include "MessageTypes.h"
#include "Time/CrudeTimer.h"
#include "MessageDispatcher.h"

DrinkAtTheBar * DrinkAtTheBar::Instance()
{
    static DrinkAtTheBar instance;
    return &instance;
}

void DrinkAtTheBar::Enter(BarFly* barfly)
{
    std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "Haven't drink for a while, let's gooo";
}

void DrinkAtTheBar::Execute(BarFly* barfly)
{
    if (!barfly->IsDrunk())
    {
        barfly->Drink();
        std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "takes a drink";
    }

    static bool drunk = false;
    if (drunk != barfly->IsDrunk())
    {
        drunk = barfly->IsDrunk();
        if (drunk)
        {
            std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "Damn, I'm really drunk";
        }
    }
}

void DrinkAtTheBar::Exit(BarFly* barfly)
{

}

bool DrinkAtTheBar::OnMessage(BarFly* barfly, const Telegram& msg)
{
    SetTextColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    bool res = false;
    switch (msg.Msg)
    {
        case Msg_MinerEntersSaloon:
        {
            if (barfly->IsDrunk())
            {
                //std::cout << "\nMessage received by " << GetNameOfEntity(barfly->ID()) <<
                //    " at time: " << Clock->GetCurrentTime();
                std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "Hey miner, come here you rich ass and buy me a drink!";
                barfly->GetFSM()->ChangeState(FightWithMiner::Instance());
                Dispatch->DispatchMessage(SEND_MSG_IMMEDIATELY,
                    barfly->ID(),
                    ent_Miner_Bob,
                    Msg_Insult,
                    NO_ADDITIONAL_INFO);
            }
            else {
                std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "Hey buddy, how you doing, let's have a drink!";
            }
            res = true;
        } break;
    default:
        break;
    }
    return res;
}

FightWithMiner* FightWithMiner::Instance()
{
    static FightWithMiner instance;
    return &instance;
}

void FightWithMiner::Enter(BarFly* barfly)
{

}

void FightWithMiner::Execute(BarFly* barfly)
{
    // Wait for a punch message from a miner
}

void FightWithMiner::Exit(BarFly* barfly)
{
    std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "falls on the floor";
}

bool FightWithMiner::OnMessage(BarFly* barfly, const Telegram& msg)
{
    SetTextColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    bool res = false;
    switch (msg.Msg) {
    case Msg_Punch: {
        //std::cout << "\nMessage received by " << GetNameOfEntity(barfly->ID()) <<
        //    " at time: " << Clock->GetCurrentTime();

        std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "receives a strong punch from " << GetNameOfEntity(msg.Sender);
        barfly->GetFSM()->ChangeState(RestOnTheFloor::Instance());
        res = true;
    } break;

    default:
        break;
    }

    return res;
}

RestOnTheFloor* RestOnTheFloor::Instance()
{
    static RestOnTheFloor instance;
    return &instance;
}

void RestOnTheFloor::Enter(BarFly* barfly)
{
    std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "is resting on the floor";
}

void RestOnTheFloor::Execute(BarFly* barfly)
{
    std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "is still resting on the floor";
    barfly->RestOnTheFloor();
    if (barfly->IsSober())
    {
        std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "is sober now";
        barfly->GetFSM()->ChangeState(DrinkAtTheBar::Instance());
    }
}

void RestOnTheFloor::Exit(BarFly* barfly)
{
    std::cout << "\n" << GetNameOfEntity(barfly->ID()) << ": " << "is getting up from the floor";
}

bool RestOnTheFloor::OnMessage(BarFly* barfly, const Telegram& msg)
{
    return false;
}