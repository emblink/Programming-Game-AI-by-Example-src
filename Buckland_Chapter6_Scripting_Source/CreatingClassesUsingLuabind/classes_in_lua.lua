--[[ Adapted script for SOL
-----------------------------Lua script to define the class: Animal

class 'Animal'

function Animal:__init(num_legs, noise_made)

    self.NoiseMade = noise_made
    self.NumLegs = num_legs

end

function Animal:Speak()

    print(self.NoiseMade)

end

function Animal:GetNumLegs()

    return self.NumLegs

end


-------------------------------- example of use

cat = Animal(4, "meow")

cat:Speak()

print ("a cat has "..cat:GetNumLegs().." legs")



------------------------------- an example of a derived class

class 'Pet' (Animal)

function Pet:__init(name, num_legs, noise_made) super(num_legs, noise_made)

    self.Name = name

end

function Pet:GetName()

    return self.Name

end

---------------------------------and an example of use

dog = Pet("Albert", 4, "woof")

dog:Speak()

print ("my dogs name is "..dog:GetName())
]]


--  Luabind's special 'class' function is not present in Sol2 ---
--  The original Lua script relies on Luabind providing the 'class' function and 'super' mechanism.
--  To make the script runnable, a Lua class utility must be loaded, 
--  OR the Lua script must be re-written using raw Lua metatables.

-- ======================================================================
-- Realization of classes and inheritance on metatables
-- ======================================================================

-- Base Class function (provides the new() and inheritance mechanism)
local function Class(base_class)
    local class = {}
    
    -- Set the class's metatable to itself, allowing it to act as a table
    class.__index = class 
    
    -- If an optional base class is provided, set up inheritance
    if base_class then
        -- The class inherits methods from the base class
        setmetatable(class, {__index = base_class})
    end

    -- Constructor function (mandatory method for creating new objects)
    -- This method is called like Animal:new(...)
    function class:new(...)
        -- Create the instance table
        local instance = {} 
        
        -- Set the instance's metatable to the class table itself
        setmetatable(instance, class)
        
        -- Call the initializer on the new instance
        if self.__init then
            self.__init(instance, ...)
        end
        
        return instance
    end

    return class
end

-- ======================================================================
-- Animal Class Definition
-- ======================================================================

Animal = Class()

function Animal.__init(self, num_legs, noise_made)
    self.NoiseMade = noise_made
    self.NumLegs = num_legs
end

function Animal:Speak()
    print("[Lua]: "..self.NoiseMade)
end

function Animal:GetNumLegs()
    return self.NumLegs
end

-- ======================================================================
-- Pet Class Definition (Derived from Animal)
-- ======================================================================

-- Pet is a subclass of Animal
Pet = Class(Animal) 

function Pet.__init(self, name, num_legs, noise_made)
    -- Call the base class constructor explicitly (replaces 'super')
    Animal.__init(self, num_legs, noise_made) 

    self.Name = name
end

function Pet:GetName()
    return self.Name
end

-- ======================================================================
-- Example of Use
-- ======================================================================

cat = Animal:new(4, "meow") 

print ("\n[Lua]: a cat has "..cat:GetNumLegs().." legs")
cat:Speak()


dog = Pet:new("Albert", 4, "woof")

print ("\n[Lua]: my dogs name is "..dog:GetName())
dog:Speak()