#include <AzCore/Debug/Trace.h>
#include <AzCore/Debug/TraceMessageBus.h>
#include <AzCore/Script/ScriptContext.h>
#include <AzCore/RTTI/BehaviorContext.h>

// This example demonstrates bidirectional communication between C++ and Lua

// C++ function
int CalculateSum(int a, int b)
{
    return a + b;
}

// Lua function
const char* LuaFunction =
R"(
    function CalculateSumInLua(a, b)
        return a + b
    end
)";

// Lua script
const char* LuaScript =
R"(
    local x = -3
    local y =  3
    local sum = x + y
    print("Lua: Hello from Lua script!")
    print(string.format("Lua: Sum of %d + %d is = %d", x, y, sum))
)";

int main()
{
    // Create and initialize the AZ::BehaviorContext for exposing C++ functions
    AZ::BehaviorContext behaviorContext;
    behaviorContext.Method("CalculateSum", &CalculateSum);

    // Initialize the script context and bind it to the behavior context.
    AZ::ScriptContext scriptContext;
    scriptContext.BindTo(&behaviorContext);

    // Execute a specific Lua function by name
    scriptContext.Execute(LuaFunction, "LuaFunction");

    // Execute a block of Lua code from a script
    scriptContext.Execute(LuaScript, "LuaScript");

    // Call the Lua function from C++
    AZ::ScriptDataContext call;
    if (scriptContext.Call("CalculateSumInLua", call))
    {
        // Add the arguments for the Lua function
        call.PushArg(-3);
        call.PushArg(3);

        // Execute the Lua function
        if (call.CallExecute())
        {
            // Check if the function returned a value
            if (call.GetNumResults() > 0)
            {
                int result = 0;
                call.ReadResult(0, result);
                AZ_Printf("C++", "Result from Lua: %d\n", result);
            }
        }
    }

    return 0;
}
