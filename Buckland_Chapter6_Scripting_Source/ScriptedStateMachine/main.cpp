/*
//include the libraries
#pragma comment(lib, "lua.lib")
#pragma comment(lib, "lualib.lib")
#pragma warning (disable : 4786)

extern "C"
{
  #include <lua.h>
  #include <lualib.h>
  #include <lauxlib.h>
}

#include <string>
#include <iostream>
using namespace std;

//include the luabind headers. Make sure you have the paths set correctly
//to the lua, luabind and Boost files.
#include <luabind/luabind.hpp>
using namespace luabind;

#include "Entity.h"
#include "Miner.h"
#include "LuaHelperFunctions.h"
#include "ScriptedStateMachine.h"


void RegisterScriptedStateMachineWithLua(lua_State* pLua)
{
  luabind::module(pLua)
    [
      class_<ScriptedStateMachine<Miner> >("ScriptedStateMachine")
    
        .def("ChangeState", &ScriptedStateMachine<Miner>::ChangeState)
        .def("CurrentState", &ScriptedStateMachine<Miner>::CurrentState)
        .def("SetCurrentState", &ScriptedStateMachine<Miner>::SetCurrentState)
    ];  
}


void RegisterEntityWithLua(lua_State* pLua)
{
  module(pLua)
    [
      class_<Entity>("Entity")

        .def("Name", &Entity::Name)
        .def("ID", &Entity::ID)   
    ];  
}


void RegisterMinerWithLua(lua_State* pLua)
{
  module(pLua)
    [   
      class_<Miner, bases<Entity> >("Miner")

        .def("GoldCarried", &Miner::GoldCarried)
        .def("SetGoldCarried", &Miner::SetGoldCarried)
        .def("AddToGoldCarried", &Miner::AddToGoldCarried)
        .def("Fatigued", &Miner::Fatigued)
        .def("DecreaseFatigue", &Miner::DecreaseFatigue)
        .def("IncreaseFatigue", &Miner::IncreaseFatigue) 
        .def("GetFSM", &Miner::GetFSM)
    ];  
}



int main()
{
  //create a lua state
  lua_State* pLua = lua_open();

  LuaExceptionGuard guard(pLua);

  //open the libraries
  OpenLuaLibraries(pLua);
  
  //open luabind
  open(pLua);
  
  //bind the relevant classes to Lua
  RegisterEntityWithLua(pLua);
  RegisterScriptedStateMachineWithLua(pLua);
  RegisterMinerWithLua(pLua);
 
  //load and run the script
  RunLuaScript(pLua, "StateMachineScript.lua");
  
  //create a miner
  Miner bob("bob");

  //grab the global table from the lua state. This will inlclude
  //all the functions and variables defined in the scripts run so far
  //(StateMachineScript.lua in this example)
  object states = get_globals(pLua);

  //make sure Bob's CurrentState object is set to a valid state.
  bob.GetFSM()->SetCurrentState(states["State_GoHome"]);

  //run him through a few update cycles
  for (int i=0; i<10; ++i)
  {
    bob.Update();
  }

  return 0;
}
*/

#include <iostream>
#include <string>
#include <stdexcept>
#include "sol.hpp"
#include "Entity.h"
#include "Miner.h"
#include "ScriptedStateMachine.h"

static void RunLuaScript(sol::state& lua, const std::string& script_name)
{
    sol::protected_function_result result = lua.script_file(script_name);

    if (!result.valid())
    {
        sol::error err = result;
        throw std::runtime_error("ERROR (Runtime): Problem with Lua script file " + script_name +
            "\nLua Error: " + err.what());
    }
}

int main()
{
    sol::state lua;
    lua.open_libraries(sol::lib::base);

    lua.new_usertype<Entity>("Entity",
        sol::no_constructor,
        "Name", sol::resolve<std::string() const>(&Entity::Name),
        "ID", &Entity::ID 
    );

    lua.new_usertype<ScriptedStateMachine<Miner>>("ScriptedStateMachine",
        sol::no_constructor, 
        // Methods required by Lua states (Enter/Execute/Exit)
        "ChangeState", &ScriptedStateMachine<Miner>::ChangeState,
        "CurrentState", &ScriptedStateMachine<Miner>::CurrentState,
        "SetCurrentState", &ScriptedStateMachine<Miner>::SetCurrentState
    );

    lua.new_usertype<Miner>("Miner",
        sol::bases<Entity>(), 
        sol::constructors<Miner(const std::string&)>(),
        
        "GoldCarried", &Miner::GoldCarried,
        "SetGoldCarried", &Miner::SetGoldCarried,
        "AddToGoldCarried", &Miner::AddToGoldCarried,
        "Fatigued", &Miner::Fatigued,
        "DecreaseFatigue", &Miner::DecreaseFatigue,
        "IncreaseFatigue", &Miner::IncreaseFatigue, 
        "Name", sol::resolve<std::string() const>(&Miner::Name),
        "GetFSM", &Miner::GetFSM
    );

    try
    {
        RunLuaScript(lua, "StateMachineScript.lua");

        //create a miner
        Miner bob("bob");

        sol::table states = lua.globals();

        // make sure Bob's CurrentState object is set to a valid state.
        // We set the state using the Sol2 table object retrieved from the global Lua environment.
        bob.GetFSM()->SetCurrentState(states["State_GoHome"]);

        for (int i=0; i<10; ++i)
        {
            std::cout << "\n--- Update Cycle " << i << " ---" << std::endl;
            
            auto state_name_before = bob.GetFSM()->GetCurrentStateName();
            if (state_name_before) {
                std::cout << "[C++]: Executing State: " << *state_name_before << std::endl;
            }

            bob.Update();
            
            auto state_name_after = bob.GetFSM()->GetCurrentStateName();
            if (state_name_after) {
                std::cout << "[C++]: Current State: " << *state_name_after << std::endl;
            }
        }
        std::cout << "[C++]: Loop finished" << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "\nException caught: " << e.what() << std::endl;
    }

    // sol::state automatically closes the Lua state upon exiting main (RAII)
    return 0;
}