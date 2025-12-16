#ifndef MESSAGE_TYPES
#define MESSAGE_TYPES

#include <string>

enum message_type
{
  Msg_HiHoneyImHome = 1,
  Msg_StewReady,
  Msg_MinerEntersSaloon,
  Msg_Insult,
  Msg_Punch,
};


inline std::string MsgToStr(int msg)
{
  switch (msg)
  {
  case 1:
    
    return "HiHoneyImHome"; 

  case 2:
    
    return "StewReady";

  case 3:
      return "MinerEntersSaloon";

  case 4:

    return "Insult";

  case 5:

      return "Punch";

  default:

    return "Not recognized!";
  }
}

#endif