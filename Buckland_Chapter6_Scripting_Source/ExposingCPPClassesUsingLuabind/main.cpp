/* Commented original code and replaced with SOL version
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

#include "LuaHelperFunctions.h"
#include "Animal.h"
#include "Pet.h"




void RegisterAnimalWithLua(lua_State* pLua)
{
  module(pLua)
  [
    class_<Animal>("Animal")
    .def(constructor<string, int>())
    .def("Speak", &Animal::Speak)
    .def("NumLegs", &Animal::NumLegs)   
  ];  
}

void RegisterPetWithLua(lua_State* pLua)
{
  module(pLua)
    [
      class_<Pet, bases<Animal> >("Pet")
      .def(constructor<string, string, int>())
      .def("GetName", &Pet::GetName)  
    
    ];  
}


int main()
{
  //create a lua state
  lua_State* pLua = lua_open();

  //open the libraries
  OpenLuaLibraries(pLua);

  //open luabind
  open(pLua);

  RegisterAnimalWithLua(pLua);
  RegisterPetWithLua(pLua);
 
  //load and run the script
  RunLuaScript(pLua, "ExposingCPPClassesToLua.lua");

  lua_close(pLua);



  
    
  return 0;
}
*/

#include <iostream>
#include <string>
#include <stdexcept>
#include "sol.hpp"

#include "Animal.h"
#include "Pet.h"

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

    // Open standard Lua libraries (replaces OpenLuaLibraries)
    lua.open_libraries(sol::lib::base);

    // Register Animal class (replaces RegisterAnimalWithLua)
    lua.new_usertype<Animal>("Animal",
        // Constructor: Sol2 automatically matches C++ signature
        sol::constructors<Animal(std::string, int)>(),
        // Methods
        "Speak", &Animal::Speak,
        "NumLegs", &Animal::NumLegs
    );

    // Register Pet class with inheritance (replaces RegisterPetWithLua)
    lua.new_usertype<Pet>("Pet",
        sol::bases<Animal>(), // Explicit inheritance
        // Constructor
        sol::constructors<Pet(std::string, std::string, int)>(),
        // Methods
        "GetName", &Pet::GetName
    );
    
    try
    {
        RunLuaScript(lua, "ExposingCPPClassesToLua.lua");
    }
    catch (const std::exception& e)
    {
        std::cerr << "\nException caught: " << e.what() << std::endl;
    }

    // sol::state automatically closes the Lua state upon exiting main (RAII)
    std::cout << "\n\n\n";

    return 0;
}
