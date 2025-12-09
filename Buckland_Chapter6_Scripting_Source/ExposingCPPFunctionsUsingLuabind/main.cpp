/* Commented original code and replaced with SOL version
* 
//include the libraries
#pragma comment(lib, "lua.lib")
#pragma comment(lib, "lualib.lib")

//turn off the inevitable warnings
#pragma warning (disable : 4786)

extern "C"
{
  #include <lua.h>
  #include <lualib.h>
  #include <lauxlib.h>
}

#include <iostream>
using namespace std;

//include the luabind headers. Make sure you have the paths set correctly
//to the lua, luabind and Boost files.
#include <luabind/luabind.hpp>
using namespace luabind;

//include the helper functions
#include "LuaHelperFunctions.h"


//define a couple of simple functions
void HelloWorld()
{
  cout << "\n[C++]: Hello World!" << endl;
}

int add(int a, int b)
{
  return a + b;
}



int main()
{
  //create a lua state
  lua_State* pLua = lua_open();

  //open the lua std libraries
  OpenLuaLibraries(pLua);

  //open luabind
  open(pLua);

  module(pLua)
  [
	  def("HelloWorld", &HelloWorld),
    def("add", &add)
  ];
 
  //load and run the script
  RunLuaScript(pLua, "ExposingCPPFunctionsToLua.lua");

  
  //tidy up
  lua_close(pLua);

    
  return 0;
}
*/

#include <iostream>
#include <string>
#include <stdexcept>

#include <sol.hpp> 

// Define a couple of simple functions (Standard C++ functions)
void HelloWorld()
{
    std::cout << "\n[C++]: Hello World!" << std::endl;
}

int add(int a, int b)
{
    return a + b;
}

/*
 * NOTE: The old OpenLuaLibraries function and RunLuaScript are replaced
 * by Sol2's functionality, which is included in the main logic below.
*/

// Helper function to load and run the script (Sol2 version)
static void RunLuaScript(sol::state& lua, const std::string& script_name)
{
    sol::protected_function_result result = lua.script_file(script_name);

    if (!result.valid())
    {
        sol::error err = result;
        std::string error_message = err.what();

        throw std::runtime_error("ERROR (Runtime): Problem with Lua script file " + script_name +
            "\nLua Error: " + error_message);
    }
}

int main()
{
    // Create a Sol2 state, which handles the underlying lua_State* and closing
    sol::state lua;

    // Open the Lua standard libraries (equivalent to luaL_openlibs, but using Sol2's safe wrappers)
    lua.open_libraries(sol::lib::base, sol::lib::package, sol::lib::math,
        sol::lib::string, sol::lib::table, sol::lib::io,
        sol::lib::os);

    // Register functions using Sol2's clean syntax (replaces luabind::module and luabind::def)
    lua.set_function("HelloWorld", &HelloWorld);
    lua.set_function("add", &add);

    try
    {
        RunLuaScript(lua, "ExposingCPPFunctionsToLua.lua");
    }
    catch (const std::exception& e)
    {
        std::cerr << "\nException caught: " << e.what() << std::endl;
    }

    // Sol2 automatically closes the Lua state upon exiting main (RAII)
    std::cout << "\n\n\n";

    return 0;
}