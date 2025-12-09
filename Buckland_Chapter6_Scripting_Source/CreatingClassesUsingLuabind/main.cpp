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



int main()
{
  //create a lua state
  lua_State* pLua = lua_open();

  //open the libraries
  OpenLuaLibraries(pLua);

  //open luabind
  open(pLua);
 
  //load and run the script
  RunLuaScript(pLua, "classes_in_lua.lua");

  lua_close(pLua);
    
  return 0;
}
*/

#include <iostream>
#include <string>
#include <stdexcept>
#include "sol.hpp"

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

    try
    {
        RunLuaScript(lua, "classes_in_lua.lua");
    }
    catch (const std::exception& e)
    {
        std::cerr << "\nException caught: " << e.what() << std::endl;
    }

    std::cout << "\n\n\n";

    return 0;
}